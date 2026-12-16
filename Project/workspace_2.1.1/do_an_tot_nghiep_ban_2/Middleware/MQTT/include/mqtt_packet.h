/*
 * mqtt_packet.h
 *
 * Bộ đóng gói (Encoder) và giải mã (Decoder) gói tin chuẩn MQTT 3.1.1
 */
#ifndef MQTT_INCLUDE_MQTT_PACKET_H_
#define MQTT_INCLUDE_MQTT_PACKET_H_

#include "mqtt_types.h"

/* --- Đóng gói (Encoder) --- */

Gateway_Status_t MQTT_Packet_EncodeConnect(
    const MQTT_ConnectOptions_t *opts,
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
);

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
);

Gateway_Status_t MQTT_Packet_EncodePubAck(
    uint16_t packet_id,
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
);

Gateway_Status_t MQTT_Packet_EncodePingReq(
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
);

Gateway_Status_t MQTT_Packet_EncodeDisconnect(
    uint8_t *out_buf,
    size_t buf_size,
    size_t *out_len
);

/* --- Tách khung & Giải mã (Decoder) --- */

/* Kiểm tra xem vùng đệm TCP RX đã chứa trọn 1 gói MQTT đầu tiên hay chưa */
MQTT_StreamStatus_t MQTT_Packet_InspectStream(
    const uint8_t *buf,
    size_t len,
    MQTT_PacketType_t *out_type,
    size_t *out_total_len
);

Gateway_Status_t MQTT_Packet_DecodeConnAck(
    const uint8_t *pkt,
    size_t pkt_len,
    bool *out_session_present,
    MQTT_ConnAckCode_t *out_return_code
);

Gateway_Status_t MQTT_Packet_DecodePubAck(
    const uint8_t *pkt,
    size_t pkt_len,
    uint16_t *out_packet_id
);

Gateway_Status_t MQTT_Packet_DecodePingResp(
    const uint8_t *pkt,
    size_t pkt_len
);

#endif /* MQTT_INCLUDE_MQTT_PACKET_H_ */
