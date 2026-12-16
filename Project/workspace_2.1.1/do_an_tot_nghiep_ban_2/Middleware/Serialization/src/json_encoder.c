/*
 * json_encoder.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * json_encoder.c
 */
#include "json_encoder.h"
#include "mqtt_config.h"
#include <stdio.h>
#include <string.h>

/* Định dạng số thực 2 chữ số thập phân an toàn, không phụ thuộc printf %f của newlib-nano */
static void Json_FormatFloat2(float val, char *buf, size_t buf_size)
{
    if ((buf == NULL) || (buf_size == 0U))
    {
        return;
    }

    /* Kiểm tra NaN hoặc vượt biên */
    if (!(val == val) || (val > 1000000.0f) || (val < -1000000.0f))
    {
        (void)snprintf(buf, buf_size, "0.00");
        return;
    }

    bool neg = (val < 0.0f);
    float abs_val = neg ? -val : val;

    uint32_t scaled = (uint32_t)(abs_val * 100.0f + 0.5f);
    uint32_t whole  = scaled / 100U;
    uint32_t frac   = scaled % 100U;

    if (neg && ((whole > 0U) || (frac > 0U)))
    {
        (void)snprintf(buf, buf_size, "-%lu.%02lu",
                       (unsigned long)whole,
                       (unsigned long)frac);
    }
    else
    {
        (void)snprintf(buf, buf_size, "%lu.%02lu",
                       (unsigned long)whole,
                       (unsigned long)frac);
    }
}

/* Chuyển mức độ nghiêm trọng sang chuỗi JSON */
static const char *Json_SeverityToStr(Diag_Severity_t sev)
{
    switch (sev)
    {
        case DIAG_SEV_INFO:     return "INFO";
        case DIAG_SEV_WARNING:  return "WARN";
        case DIAG_SEV_ERROR:    return "ERROR";
        case DIAG_SEV_CRITICAL: return "CRITICAL";
        default:                return "UNKNOWN";
    }
}

/* Ghi chuỗi có escape ký tự đặc biệt JSON vào vùng đệm tại vị trí *pos */
static Gateway_Status_t Json_AppendEscapedStr(
    char *dst,
    size_t dst_size,
    size_t *pos,
    const char *src
)
{
    if ((dst == NULL) || (pos == NULL) || (src == NULL))
    {
        return GW_ERR_PARAM;
    }

    for (size_t i = 0U; src[i] != '\0'; i++)
    {
        char ch = src[i];
        const char *esc = NULL;

        switch (ch)
        {
            case '"':  esc = "\\\""; break;
            case '\\': esc = "\\\\"; break;
            case '\n': esc = "\\n";  break;
            case '\r': esc = "\\r";  break;
            case '\t': esc = "\\t";  break;
            default:
                if ((uint8_t)ch < 0x20U)
                {
                    continue; /* Bỏ qua ký tự điều khiển không hợp lệ trong JSON */
                }
                break;
        }

        if (esc != NULL)
        {
            size_t elen = strlen(esc);
            if ((*pos + elen + 1U) > dst_size)
            {
                return GW_ERR_BUFFER_OVERFLOW;
            }
            memcpy(&dst[*pos], esc, elen);
            *pos += elen;
        }
        else
        {
            if ((*pos + 2U) > dst_size)
            {
                return GW_ERR_BUFFER_OVERFLOW;
            }
            dst[*pos] = ch;
            (*pos)++;
        }
    }

    dst[*pos] = '\0';
    return GW_OK;
}

Gateway_Status_t JsonEncoder_EncodeTelemetrySingle(
    const Storage_DataRecord_t *record,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((record == NULL) || (out_buf == NULL) || (buf_size == 0U))
    {
        return GW_ERR_PARAM;
    }

    char val_str[24];
    Json_FormatFloat2(record->value, val_str, sizeof(val_str));

    int written = snprintf(
        out_buf,
        buf_size,
        "{\"gw\":\"%s\",\"id\":%u,\"sid\":%u,\"val\":%s,\"raw\":%ld,\"ts\":%lu}",
        MQTT_GATEWAY_ID,
        (unsigned int)record->data_id,
        (unsigned int)record->slave_id,
        val_str,
        (long)record->raw_value,
        (unsigned long)record->timestamp_ms
    );

    if ((written < 0) || ((size_t)written >= buf_size))
    {
        out_buf[0] = '\0';
        return GW_ERR_BUFFER_OVERFLOW;
    }

    if (out_len != NULL)
    {
        *out_len = (size_t)written;
    }

    return GW_OK;
}

Gateway_Status_t JsonEncoder_EncodeTelemetryBatch(
    const Storage_DataRecord_t *records,
    uint16_t count,
    uint32_t gateway_ts_ms,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((records == NULL) || (count == 0U) || (out_buf == NULL) || (buf_size == 0U))
    {
        return GW_ERR_PARAM;
    }

    size_t pos = 0U;
    int n = snprintf(
        out_buf,
        buf_size,
        "{\"gw\":\"%s\",\"ts\":%lu,\"data\":[",
        MQTT_GATEWAY_ID,
        (unsigned long)gateway_ts_ms
    );

    if ((n < 0) || ((size_t)n >= buf_size))
    {
        out_buf[0] = '\0';
        return GW_ERR_BUFFER_OVERFLOW;
    }
    pos = (size_t)n;

    char val_str[24];
    for (uint16_t i = 0U; i < count; i++)
    {
        Json_FormatFloat2(records[i].value, val_str, sizeof(val_str));

        n = snprintf(
            &out_buf[pos],
            buf_size - pos,
            "%s{\"id\":%u,\"sid\":%u,\"val\":%s,\"raw\":%ld,\"ts\":%lu}",
            (i > 0U) ? "," : "",
            (unsigned int)records[i].data_id,
            (unsigned int)records[i].slave_id,
            val_str,
            (long)records[i].raw_value,
            (unsigned long)records[i].timestamp_ms
        );

        if ((n < 0) || ((size_t)n >= (buf_size - pos)))
        {
            out_buf[0] = '\0';
            return GW_ERR_BUFFER_OVERFLOW;
        }
        pos += (size_t)n;
    }

    if ((pos + 3U) > buf_size)
    {
        out_buf[0] = '\0';
        return GW_ERR_BUFFER_OVERFLOW;
    }

    out_buf[pos++] = ']';
    out_buf[pos++] = '}';
    out_buf[pos]   = '\0';

    if (out_len != NULL)
    {
        *out_len = pos;
    }

    return GW_OK;
}

Gateway_Status_t JsonEncoder_EncodeDiagError(
    const Diag_ErrorRecord_t *err_record,
    char *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((err_record == NULL) || (out_buf == NULL) || (buf_size == 0U))
    {
        return GW_ERR_PARAM;
    }

    const char *src_str   = Diagnostics_SourceToStr(err_record->source_module);
    const char *sev_str   = Json_SeverityToStr(err_record->severity);
    const char *store_str = (err_record->storage_type == DIAG_STORE_FLASH) ? "FLASH" : "RAM";

    int n = snprintf(
        out_buf,
        buf_size,
        "{\"gw\":\"%s\",\"event_id\":%lu,\"ts\":%lu,\"src\":\"%s\","
        "\"sev\":\"%s\",\"store\":\"%s\",\"code\":%u,"
        "\"p1\":%lu,\"p2\":%lu,\"cnt\":%u,\"msg\":\"",
        MQTT_GATEWAY_ID,
        (unsigned long)err_record->event_id,
        (unsigned long)err_record->timestamp_ms,
        (src_str != NULL) ? src_str : "UNKNOWN",
        sev_str,
        store_str,
        (unsigned int)err_record->error_code,
        (unsigned long)err_record->context_param1,
        (unsigned long)err_record->context_param2,
        (unsigned int)err_record->occurrence_count
    );

    if ((n < 0) || ((size_t)n >= buf_size))
    {
        out_buf[0] = '\0';
        return GW_ERR_BUFFER_OVERFLOW;
    }

    size_t pos = (size_t)n;
    Gateway_Status_t st = Json_AppendEscapedStr(
        out_buf,
        buf_size,
        &pos,
        err_record->context_msg
    );
    if (st != GW_OK)
    {
        out_buf[0] = '\0';
        return st;
    }

    if ((pos + 3U) > buf_size)
    {
        out_buf[0] = '\0';
        return GW_ERR_BUFFER_OVERFLOW;
    }

    out_buf[pos++] = '"';
    out_buf[pos++] = '}';
    out_buf[pos]   = '\0';

    if (out_len != NULL)
    {
        *out_len = pos;
    }

    return GW_OK;
}

