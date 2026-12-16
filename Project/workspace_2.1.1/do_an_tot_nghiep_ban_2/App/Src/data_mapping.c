/*
 * data_mapping.c
 */
#include "data_mapping.h"
#include "storage_service.h"
#include <string.h>
#include <math.h>

/* Đảo thứ tự 2 byte trong 1 thanh ghi 16-bit khi cấu hình Little-Endian */
static uint16_t DataMapping_ApplyByteOrder(uint16_t reg, Gateway_ByteOrder_t byte_order)
{
    if (byte_order == GW_BYTE_ORDER_LITTLE_ENDIAN)
    {
        return (uint16_t)(((reg & 0x00FFU) << 8U) | ((reg & 0xFF00U) >> 8U));
    }
    return reg;
}

/* Ghép 2 thanh ghi 16-bit thành 32-bit theo Word Order */
static uint32_t DataMapping_CombineWords(
    uint16_t reg0,
    uint16_t reg1,
    Gateway_ByteOrder_t byte_order,
    Gateway_WordOrder_t word_order
)
{
    uint16_t w0 = DataMapping_ApplyByteOrder(reg0, byte_order);
    uint16_t w1 = DataMapping_ApplyByteOrder(reg1, byte_order);

    if (word_order == GW_WORD_ORDER_CD_AB)
    {
        return ((uint32_t)w1 << 16U) | (uint32_t)w0;
    }
    return ((uint32_t)w0 << 16U) | (uint32_t)w1;
}

/* Giải mã 1 mục cấu hình trong Decoder Config */
static Gateway_Status_t DataMapping_DecodeItem(
    const Decoder_ItemConfig_t *item,
    const uint16_t *registers,
    uint16_t reg_count,
    int32_t *out_raw,
    float *out_scaled
)
{
    if ((item == NULL) || (registers == NULL) || (out_raw == NULL) || (out_scaled == NULL))
    {
        return GW_ERR_PARAM;
    }

    if (item->data_id == 0U)
    {
        return GW_ERR_CONFIG;
    }

    /* Kiểm tra không đọc vượt phạm vi mảng thanh ghi nhận được */
    if ((item->reg_count == 0U) ||
        (((uint16_t)item->reg_offset + (uint16_t)item->reg_count) > reg_count))
    {
        return GW_ERR_CONFIG;
    }

    float raw_as_float = 0.0f;
    int32_t raw_int    = 0;

    switch (item->data_type)
    {
        case GW_DTYPE_INT16:
        {
            if (item->reg_count != 1U)
            {
                return GW_ERR_CONFIG;
            }
            uint16_t w = DataMapping_ApplyByteOrder(registers[item->reg_offset], item->byte_order);
            int16_t val = (int16_t)w;
            raw_int      = (int32_t)val;
            raw_as_float = (float)val;
            break;
        }

        case GW_DTYPE_UINT16:
        {
            if (item->reg_count != 1U)
            {
                return GW_ERR_CONFIG;
            }
            uint16_t w = DataMapping_ApplyByteOrder(registers[item->reg_offset], item->byte_order);
            raw_int      = (int32_t)w;
            raw_as_float = (float)w;
            break;
        }

        case GW_DTYPE_INT32:
        {
            if (item->reg_count != 2U)
            {
                return GW_ERR_CONFIG;
            }
            uint32_t u32 = DataMapping_CombineWords(
                registers[item->reg_offset],
                registers[item->reg_offset + 1U],
                item->byte_order,
                item->word_order
            );
            int32_t val = (int32_t)u32;
            raw_int      = val;
            raw_as_float = (float)val;
            break;
        }

        case GW_DTYPE_UINT32:
        {
            if (item->reg_count != 2U)
            {
                return GW_ERR_CONFIG;
            }
            uint32_t u32 = DataMapping_CombineWords(
                registers[item->reg_offset],
                registers[item->reg_offset + 1U],
                item->byte_order,
                item->word_order
            );
            raw_int      = (int32_t)u32;
            raw_as_float = (float)u32;
            break;
        }

        case GW_DTYPE_FLOAT32:
        {
            if (item->reg_count != 2U)
            {
                return GW_ERR_CONFIG;
            }
            uint32_t u32 = DataMapping_CombineWords(
                registers[item->reg_offset],
                registers[item->reg_offset + 1U],
                item->byte_order,
                item->word_order
            );
            float fval = 0.0f;
            memcpy(&fval, &u32, sizeof(float));
            if (isnan(fval) || isinf(fval))
            {
                return GW_ERR_FRAME;
            }
            raw_int      = (int32_t)fval;
            raw_as_float = fval;
            break;
        }

        default:
            return GW_ERR_CONFIG;
    }

    float scaled = (raw_as_float * item->scale) + item->offset;
    if (isnan(scaled) || isinf(scaled))
    {
        return GW_ERR_INTERNAL;
    }

    *out_raw    = raw_int;
    *out_scaled = scaled;
    return GW_OK;
}

Gateway_Status_t DataMapping_ProcessRegisters(
    uint8_t slave_id,
    const Modbus_DecoderConfig_t *decoder_cfg,
    const uint16_t *registers,
    uint16_t reg_count,
    uint32_t timestamp_ms,
    DataMapping_Result_t *out_result
)
{
    if (out_result != NULL)
    {
        memset(out_result, 0, sizeof(DataMapping_Result_t));
        out_result->last_error = GW_OK;
    }

    if ((decoder_cfg == NULL) || (registers == NULL) || (reg_count == 0U))
    {
        if (out_result != NULL)
        {
            out_result->last_error = GW_ERR_PARAM;
        }
        return GW_ERR_PARAM;
    }

    if ((decoder_cfg->item_count == 0U) || (decoder_cfg->item_count > CONFIG_MAX_DECODER_ITEMS))
    {
        if (out_result != NULL)
        {
            out_result->last_error = GW_ERR_CONFIG;
        }
        return GW_ERR_CONFIG;
    }

    Gateway_Status_t first_err = GW_OK;
    uint8_t updated_cnt        = 0U;
    uint16_t last_id           = 0U;

    for (uint8_t i = 0U; i < decoder_cfg->item_count; i++)
    {
        const Decoder_ItemConfig_t *item = &decoder_cfg->items[i];
        int32_t raw_val = 0;
        float scaled_val = 0.0f;

        Gateway_Status_t st = DataMapping_DecodeItem(
            item,
            registers,
            reg_count,
            &raw_val,
            &scaled_val
        );

        if (st != GW_OK)
        {
            if (first_err == GW_OK)
            {
                first_err = st;
            }
            continue;
        }

        Storage_DataRecord_t rec;
        memset(&rec, 0, sizeof(rec));
        rec.data_id      = item->data_id;
        rec.slave_id     = slave_id;
        rec.data_type    = item->data_type;
        rec.value        = scaled_val;
        rec.raw_value    = raw_val;
        rec.timestamp_ms = timestamp_ms;
        rec.valid        = true;
        rec.updated      = true;

        st = StorageService_Write(&rec);
        if (st != GW_OK)
        {
            if (first_err == GW_OK)
            {
                first_err = st;
            }
            continue;
        }

        updated_cnt++;
        last_id = item->data_id;
    }

    if (out_result != NULL)
    {
        out_result->decoded_count = updated_cnt;
        out_result->last_data_id  = last_id;
        out_result->last_error    = first_err;
    }

    return first_err;
}
