/*
 * modbus_frame.c
 */
#include "modbus_frame.h"
#include "modbus_crc.h"
#include "modbus_config.h"

Modbus_Status_t Modbus_Frame_BuildReadRequest(
    const Modbus_TransactionConfig_t *tx_cfg,
    uint8_t *out_frame,
    uint16_t max_len,
    uint16_t *out_len
)
{
    if ((tx_cfg == NULL) || (out_frame == NULL) || (out_len == NULL))
    {
        return MODBUS_ERR_PARAM;
    }

    if (max_len < MODBUS_READ_REQ_FRAME_LEN)
    {
        return MODBUS_ERR_PARAM;
    }

    if ((tx_cfg->slave_addr == 0U) || (tx_cfg->slave_addr > 247U) ||
        (tx_cfg->reg_qty == 0U) || (tx_cfg->reg_qty > MODBUS_MAX_READ_REGS))
    {
        return MODBUS_ERR_PARAM;
    }

    if ((tx_cfg->function_code != MODBUS_FC_READ_HOLDING_REGS) &&
        (tx_cfg->function_code != MODBUS_FC_READ_INPUT_REGS))
    {
        return MODBUS_ERR_PARAM;
    }

    out_frame[0] = tx_cfg->slave_addr;
    out_frame[1] = tx_cfg->function_code;
    out_frame[2] = (uint8_t)((tx_cfg->start_reg >> 8U) & 0xFFU);
    out_frame[3] = (uint8_t)(tx_cfg->start_reg & 0xFFU);
    out_frame[4] = (uint8_t)((tx_cfg->reg_qty >> 8U) & 0xFFU);
    out_frame[5] = (uint8_t)(tx_cfg->reg_qty & 0xFFU);

    uint16_t crc = Modbus_CRC16_Compute(out_frame, 6U);
    out_frame[6] = (uint8_t)(crc & 0xFFU);          /* CRC Low byte trước */
    out_frame[7] = (uint8_t)((crc >> 8U) & 0xFFU);  /* CRC High byte sau */

    *out_len = MODBUS_READ_REQ_FRAME_LEN;
    return MODBUS_OK;
}

Modbus_Status_t Modbus_Frame_ParseReadResponse(
    const Modbus_TransactionConfig_t *tx_cfg,
    const uint8_t *rx_frame,
    uint16_t rx_len,
    Modbus_TransactionResult_t *out_result
)
{
    if ((tx_cfg == NULL) || (rx_frame == NULL) || (out_result == NULL))
    {
        return MODBUS_ERR_PARAM;
    }

    if (rx_len < MODBUS_EXCEPTION_FRAME_LEN)
    {
        return MODBUS_ERR_INVALID_RESPONSE;
    }

    if (!Modbus_CRC16_Verify(rx_frame, rx_len))
    {
        return MODBUS_ERR_CRC;
    }

    if (rx_frame[0] != tx_cfg->slave_addr)
    {
        return MODBUS_ERR_INVALID_RESPONSE;
    }

    /* Kiểm tra khung Modbus Exception (5 byte: Addr, FC|0x80, ExCode, CRC_L, CRC_H) */
    if (rx_frame[1] == (uint8_t)(tx_cfg->function_code | MODBUS_FC_EXCEPTION_MASK))
    {
        if (rx_len != MODBUS_EXCEPTION_FRAME_LEN)
        {
            return MODBUS_ERR_INVALID_RESPONSE;
        }
        out_result->exception_code = rx_frame[2];
        return MODBUS_ERR_EXCEPTION;
    }

    if (rx_frame[1] != tx_cfg->function_code)
    {
        return MODBUS_ERR_INVALID_RESPONSE;
    }

    uint8_t expected_byte_count = (uint8_t)(tx_cfg->reg_qty * 2U);
    uint16_t expected_total_len = (uint16_t)(3U + expected_byte_count + 2U);

    if ((rx_frame[2] != expected_byte_count) || (rx_len != expected_total_len))
    {
        return MODBUS_ERR_INVALID_RESPONSE;
    }

    /* Trích xuất mảng thanh ghi 16-bit Big-Endian theo chuẩn Modbus */
    for (uint16_t i = 0U; i < tx_cfg->reg_qty; i++)
    {
        uint16_t idx = (uint16_t)(3U + (i * 2U));
        out_result->registers[i] = ((uint16_t)rx_frame[idx] << 8U) |
                                   (uint16_t)rx_frame[idx + 1U];
    }

    out_result->reg_count      = tx_cfg->reg_qty;
    out_result->exception_code = 0U;
    return MODBUS_OK;
}
