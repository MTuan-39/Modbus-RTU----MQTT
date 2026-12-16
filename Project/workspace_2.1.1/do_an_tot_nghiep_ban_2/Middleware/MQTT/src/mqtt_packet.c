/*
 * mqtt_packet.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * mqtt_packet.c
 */
#include "mqtt_packet.h"
#include <string.h>

#define MQTT_PROTO_LEVEL_3_1_1          0x04U
#define MQTT_CONNECT_FLAG_CLEAN_SESSION 0x02U
#define MQTT_CONNECT_FLAG_PASSWORD      0x40U
#define MQTT_CONNECT_FLAG_USERNAME      0x80U
#define MQTT_MAX_REMAINING_LEN          268435455UL /* 128^4 - 1 */

/* Tính số byte cần thiết để mã hóa Remaining Length (1..4 byte) */
static size_t MQTT_CalcRemLenBytes(size_t rem_len)
{
    if (rem_len < 128U)
    {
        return 1U;
    }
    if (rem_len < 16384U)
    {
        return 2U;
    }
    if (rem_len < 2097152U)
    {
        return 3U;
    }
    return 4U;
}

/* Ghi trường Remaining Length theo chuẩn MQTT 3.1.1 */
static size_t MQTT_WriteRemLen(uint8_t *dst, size_t rem_len)
{
    size_t idx = 0U;
    do
    {
        uint8_t encoded = (uint8_t)(rem_len % 128U);
        rem_len /= 128U;
        if (rem_len > 0U)
        {
            encoded |= 0x80U;
        }
        dst[idx++] = encoded;
    } while (rem_len > 0U);

    return idx;
}

/* Ghi 2 byte Big-Endian */
static void MQTT_WriteU16BE(uint8_t *dst, uint16_t val)
{
    dst[0] = (uint8_t)((val >> 8U) & 0xFFU);
    dst[1] = (uint8_t)(val & 0xFFU);
}

/* Đọc 2 byte Big-Endian */
static uint16_t MQTT_ReadU16BE(const uint8_t *src)
{
    return (uint16_t)(((uint16_t)src[0] << 8U) | (uint16_t)src[1]);
}

/* Ghi chuỗi UTF-8 kèm 2 byte độ dài Big-Endian */
static size_t MQTT_WriteString(uint8_t *dst, const char *str, size_t str_len)
{
    MQTT_WriteU16BE(dst, (uint16_t)str_len);
    if (str_len > 0U)
    {
        memcpy(&dst[2], str, str_len);
    }
    return (2U + str_len);
}

Gateway_Status_t MQTT_Packet_EncodeConnect(
    const MQTT_ConnectOptions_t *opts,
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((opts == NULL) || (opts->client_id == NULL) ||
        (out_buf == NULL) || (out_len == NULL))
    {
        return GW_ERR_PARAM;
    }

    size_t client_id_len = strlen(opts->client_id);
    if ((client_id_len == 0U) || (client_id_len > 65535U))
    {
        return GW_ERR_PARAM;
    }

    bool has_user = (opts->username != NULL) && (opts->username[0] != '\0');
    bool has_pass = has_user && (opts->password != NULL);

    size_t user_len = has_user ? strlen(opts->username) : 0U;
    size_t pass_len = has_pass ? strlen(opts->password) : 0U;
    if ((user_len > 65535U) || (pass_len > 65535U))
    {
        return GW_ERR_PARAM;
    }

    /* Variable Header = 10 bytes: Protocol Name(6) + Level(1) + Flags(1) + KeepAlive(2) */
    size_t rem_len = 10U + (2U + client_id_len);
    if (has_user)
    {
        rem_len += (2U + user_len);
    }
    if (has_pass)
    {
        rem_len += (2U + pass_len);
    }

    if (rem_len > MQTT_MAX_REMAINING_LEN)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    size_t rem_bytes = MQTT_CalcRemLenBytes(rem_len);
    size_t total_len = 1U + rem_bytes + rem_len;
    if (total_len > buf_size)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    size_t pos = 0U;

    /* Fixed Header */
    out_buf[pos++] = (uint8_t)((uint8_t)MQTT_PKT_CONNECT << 4U);
    pos += MQTT_WriteRemLen(&out_buf[pos], rem_len);

    /* Variable Header: "MQTT", version 4 */
    out_buf[pos++] = 0x00U;
    out_buf[pos++] = 0x04U;
    out_buf[pos++] = (uint8_t)'M';
    out_buf[pos++] = (uint8_t)'Q';
    out_buf[pos++] = (uint8_t)'T';
    out_buf[pos++] = (uint8_t)'T';
    out_buf[pos++] = MQTT_PROTO_LEVEL_3_1_1;

    uint8_t flags = 0U;
    if (opts->clean_session)
    {
        flags |= MQTT_CONNECT_FLAG_CLEAN_SESSION;
    }
    if (has_user)
    {
        flags |= MQTT_CONNECT_FLAG_USERNAME;
    }
    if (has_pass)
    {
        flags |= MQTT_CONNECT_FLAG_PASSWORD;
    }
    out_buf[pos++] = flags;

    MQTT_WriteU16BE(&out_buf[pos], opts->keep_alive_sec);
    pos += 2U;

    /* Payload */
    pos += MQTT_WriteString(&out_buf[pos], opts->client_id, client_id_len);
    if (has_user)
    {
        pos += MQTT_WriteString(&out_buf[pos], opts->username, user_len);
    }
    if (has_pass)
    {
        pos += MQTT_WriteString(&out_buf[pos], opts->password, pass_len);
    }

    *out_len = pos;
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_EncodePublish(
    const char *topic,
    const uint8_t *payload,
    size_t payload_len,
    MQTT_QoS_t qos,
    bool dup,
    bool retain,
    uint16_t packet_id,
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((topic == NULL) || (out_buf == NULL) || (out_len == NULL))
    {
        return GW_ERR_PARAM;
    }

    if ((payload_len > 0U) && (payload == NULL))
    {
        return GW_ERR_PARAM;
    }

    if ((qos != MQTT_QOS_0) && (qos != MQTT_QOS_1))
    {
        return GW_ERR_PARAM;
    }

    if ((qos == MQTT_QOS_1) && (packet_id == 0U))
    {
        return GW_ERR_PARAM;
    }

    size_t topic_len = strlen(topic);
    if ((topic_len == 0U) || (topic_len > 65535U))
    {
        return GW_ERR_PARAM;
    }

    size_t pkt_id_bytes = (qos == MQTT_QOS_1) ? 2U : 0U;
    size_t rem_len = (2U + topic_len) + pkt_id_bytes + payload_len;
    if (rem_len > MQTT_MAX_REMAINING_LEN)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    size_t rem_bytes = MQTT_CalcRemLenBytes(rem_len);
    size_t total_len = 1U + rem_bytes + rem_len;
    if (total_len > buf_size)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    size_t pos = 0U;

    /* Fixed Header: DUP chỉ hợp lệ khi QoS > 0 */
    uint8_t header = (uint8_t)((uint8_t)MQTT_PKT_PUBLISH << 4U);
    if ((qos == MQTT_QOS_1) && dup)
    {
        header |= 0x08U;
    }
    header |= (uint8_t)(((uint8_t)qos & 0x03U) << 1U);
    if (retain)
    {
        header |= 0x01U;
    }

    out_buf[pos++] = header;
    pos += MQTT_WriteRemLen(&out_buf[pos], rem_len);

    /* Variable Header: Topic + Packet Identifier (nếu QoS 1) */
    pos += MQTT_WriteString(&out_buf[pos], topic, topic_len);
    if (qos == MQTT_QOS_1)
    {
        MQTT_WriteU16BE(&out_buf[pos], packet_id);
        pos += 2U;
    }

    /* Payload */
    if (payload_len > 0U)
    {
        memcpy(&out_buf[pos], payload, payload_len);
        pos += payload_len;
    }

    *out_len = pos;
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_EncodePubAck(
    uint16_t packet_id,
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((packet_id == 0U) || (out_buf == NULL) || (out_len == NULL))
    {
        return GW_ERR_PARAM;
    }

    if (buf_size < 4U)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    out_buf[0] = (uint8_t)((uint8_t)MQTT_PKT_PUBACK << 4U);
    out_buf[1] = 0x02U;
    MQTT_WriteU16BE(&out_buf[2], packet_id);

    *out_len = 4U;
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_EncodePingReq(
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((out_buf == NULL) || (out_len == NULL))
    {
        return GW_ERR_PARAM;
    }

    if (buf_size < 2U)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    out_buf[0] = (uint8_t)((uint8_t)MQTT_PKT_PINGREQ << 4U);
    out_buf[1] = 0x00U;

    *out_len = 2U;
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_EncodeDisconnect(
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
)
{
    if ((out_buf == NULL) || (out_len == NULL))
    {
        return GW_ERR_PARAM;
    }

    if (buf_size < 2U)
    {
        return GW_ERR_BUFFER_OVERFLOW;
    }

    out_buf[0] = (uint8_t)((uint8_t)MQTT_PKT_DISCONNECT << 4U);
    out_buf[1] = 0x00U;

    *out_len = 2U;
    return GW_OK;
}

MQTT_StreamStatus_t MQTT_Packet_InspectStream(
    const uint8_t *buf,
    size_t len,
    MQTT_PacketType_t *out_type,
    size_t *out_total_len
)
{
    if ((buf == NULL) || (out_type == NULL) || (out_total_len == NULL))
    {
        return MQTT_STREAM_INVALID;
    }

    if (len < 2U)
    {
        return MQTT_STREAM_INCOMPLETE;
    }

    uint8_t pkt_type = (uint8_t)(buf[0] >> 4U);
    if ((pkt_type == 0U) || (pkt_type > 14U))
    {
        return MQTT_STREAM_INVALID;
    }

    /* Giải mã Remaining Length (tối đa 4 byte) */
    uint32_t multiplier = 1UL;
    uint32_t rem_len = 0UL;
    size_t   rem_bytes = 0U;
    bool     finished = false;

    for (size_t i = 1U; (i < len) && (rem_bytes < 4U); i++)
    {
        uint8_t b = buf[i];
        rem_len += (uint32_t)(b & 0x7FU) * multiplier;
        rem_bytes++;

        if ((b & 0x80U) == 0U)
        {
            finished = true;
            break;
        }

        if (rem_bytes >= 4U)
        {
            /* Quá 4 byte theo chuẩn MQTT 3.1.1 */
            return MQTT_STREAM_INVALID;
        }

        multiplier *= 128UL;
    }

    if (!finished)
    {
        return MQTT_STREAM_INCOMPLETE;
    }

    size_t total_len = 1U + rem_bytes + (size_t)rem_len;
    if (len < total_len)
    {
        return MQTT_STREAM_INCOMPLETE;
    }

    *out_type = (MQTT_PacketType_t)pkt_type;
    *out_total_len = total_len;
    return MQTT_STREAM_OK;
}

Gateway_Status_t MQTT_Packet_DecodeConnAck(
    const uint8_t *pkt,
    size_t pkt_len,
    bool *out_session_present,
    MQTT_ConnAckCode_t *out_return_code
)
{
    if ((pkt == NULL) || (out_session_present == NULL) || (out_return_code == NULL))
    {
        return GW_ERR_PARAM;
    }

    if ((pkt_len != 4U) || (pkt[0] != 0x20U) || (pkt[1] != 0x02U))
    {
        return GW_ERR_FRAME;
    }

    /* Theo MQTT 3.1.1, bit 7..1 của Connect Acknowledge Flags phải bằng 0 */
    if ((pkt[2] & 0xFEU) != 0U)
    {
        return GW_ERR_FRAME;
    }

    if (pkt[3] > (uint8_t)MQTT_CONNACK_REFUSED_NOT_AUTH)
    {
        return GW_ERR_FRAME;
    }

    *out_session_present = ((pkt[2] & 0x01U) != 0U);
    *out_return_code     = (MQTT_ConnAckCode_t)pkt[3];
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_DecodePubAck(
    const uint8_t *pkt,
    size_t pkt_len,
    uint16_t *out_packet_id
)
{
    if ((pkt == NULL) || (out_packet_id == NULL))
    {
        return GW_ERR_PARAM;
    }

    if ((pkt_len != 4U) || (pkt[0] != 0x40U) || (pkt[1] != 0x02U))
    {
        return GW_ERR_FRAME;
    }

    uint16_t pid = MQTT_ReadU16BE(&pkt[2]);
    if (pid == 0U)
    {
        return GW_ERR_FRAME;
    }

    *out_packet_id = pid;
    return GW_OK;
}

Gateway_Status_t MQTT_Packet_DecodePingResp(
    const uint8_t *pkt,
    size_t pkt_len
)
{
    if (pkt == NULL)
    {
        return GW_ERR_PARAM;
    }

    if ((pkt_len != 2U) || (pkt[0] != 0xD0U) || (pkt[1] != 0x00U))
    {
        return GW_ERR_FRAME;
    }

    return GW_OK;
}

