/*
 * modbus_master.c
 */
#include "modbus_master.h"
#include "modbus_frame.h"
#include "modbus_config.h"
#include "bsp_usart2.h"
#include <string.h>

static volatile bool g_master_busy = false;
static bool g_master_initialized = false;

Gateway_Status_t ModbusMaster_Init(void)
{
    if (BSP_USART2_Init() != HAL_OK)
    {
        return GW_ERR_COMM;
    }

    g_master_busy        = false;
    g_master_initialized = true;
    return GW_OK;
}

bool ModbusMaster_IsBusy(void)
{
    return g_master_busy;
}

Modbus_Status_t ModbusMaster_ExecuteRead(
    const Modbus_TransactionConfig_t *tx_cfg,
    Modbus_TransactionResult_t *out_result
)
{
    uint8_t tx_buf[MODBUS_READ_REQ_FRAME_LEN];
    uint8_t rx_buf[MODBUS_MAX_ADU_SIZE];
    uint16_t tx_len = 0U;
    Modbus_Status_t st;
    HAL_StatusTypeDef hal_st;

    if ((!g_master_initialized) || (tx_cfg == NULL) || (out_result == NULL))
    {
        return MODBUS_ERR_PARAM;
    }

    if (g_master_busy)
    {
        return MODBUS_ERR_BUSY;
    }

    g_master_busy = true;
    memset(out_result, 0, sizeof(Modbus_TransactionResult_t));
    memset(rx_buf, 0, sizeof(rx_buf));

    /* Bước 1: Đóng gói khung Request + CRC-16 */
    st = Modbus_Frame_BuildReadRequest(tx_cfg, tx_buf, sizeof(tx_buf), &tx_len);
    if (st != MODBUS_OK)
    {
        out_result->status = st;
        g_master_busy = false;
        return st;
    }

    /* Bước 2: Xóa cờ lỗi/rác RX rồi phát khung hỏi lên bus RS-485 */
    BSP_USART2_FlushRx();

    hal_st = BSP_USART2_Transmit(tx_buf, tx_len, MODBUS_TX_TIMEOUT_MS);
    if (hal_st != HAL_OK)
    {
        st = (hal_st == HAL_TIMEOUT) ? MODBUS_ERR_TIMEOUT : MODBUS_ERR_UART;
        out_result->status = st;
        g_master_busy = false;
        return st;
    }

    /* Bước 3 (Pha 1): Đọc 3 byte đầu (SlaveAddr + FC + ByteCount/ExceptionCode) */
    hal_st = BSP_USART2_Receive(rx_buf, 3U, tx_cfg->timeout_ms);
    if (hal_st != HAL_OK)
    {
        st = (hal_st == HAL_TIMEOUT) ? MODBUS_ERR_TIMEOUT : MODBUS_ERR_UART;
        out_result->status = st;
        g_master_busy = false;
        return st;
    }

    /* Xác định số byte còn lại (2 byte CRC nếu Exception, hoặc ByteCount + 2 byte CRC) */
    uint16_t remaining_bytes = 0U;
    if ((rx_buf[1] & MODBUS_FC_EXCEPTION_MASK) != 0U)
    {
        remaining_bytes = 2U;
    }
    else
    {
        if (rx_buf[2] > (MODBUS_MAX_ADU_SIZE - 5U))
        {
            out_result->status = MODBUS_ERR_INVALID_RESPONSE;
            g_master_busy = false;
            return MODBUS_ERR_INVALID_RESPONSE;
        }
        remaining_bytes = (uint16_t)rx_buf[2] + 2U;
    }

    /* Bước 4 (Pha 2): Đọc phần dữ liệu còn lại + 2 byte CRC-16 */
    hal_st = BSP_USART2_Receive(&rx_buf[3], remaining_bytes, tx_cfg->timeout_ms);
    if (hal_st != HAL_OK)
    {
        st = (hal_st == HAL_TIMEOUT) ? MODBUS_ERR_TIMEOUT : MODBUS_ERR_UART;
        out_result->status = st;
        g_master_busy = false;
        return st;
    }

    /* Bước 5: Kiểm tra CRC, địa chỉ, FC và trích xuất mảng thanh ghi */
    uint16_t total_rx_len = (uint16_t)(3U + remaining_bytes);
    st = Modbus_Frame_ParseReadResponse(tx_cfg, rx_buf, total_rx_len, out_result);
    out_result->status = st;

    g_master_busy = false;
    return st;
}
