/*
 * mqtt_types.h
 *
 * Kiểu dữ liệu, hằng số khung và trạng thái cho tầng Middleware MQTT 3.1.1
 */
#ifndef MQTT_INCLUDE_MQTT_TYPES_H_
#define MQTT_INCLUDE_MQTT_TYPES_H_

#include "gateway_types.h"

/* Mã loại gói tin điều khiển (Control Packet Type - 4 bit cao của byte đầu) */
typedef enum
{
    MQTT_PKT_RESERVED    = 0U,
    MQTT_PKT_CONNECT     = 1U,
    MQTT_PKT_CONNACK     = 2U,
    MQTT_PKT_PUBLISH     = 3U,
    MQTT_PKT_PUBACK      = 4U,
    MQTT_PKT_PINGREQ     = 12U,
    MQTT_PKT_PINGRESP    = 13U,
    MQTT_PKT_DISCONNECT  = 14U
} MQTT_PacketType_t;

/* Mức chất lượng dịch vụ QoS */
typedef enum
{
    MQTT_QOS_0 = 0U,
    MQTT_QOS_1 = 1U
} MQTT_QoS_t;

/* Mã phản hồi kết nối trong gói CONNACK (MQTT 3.1.1 Section 3.2.2.3) */
typedef enum
{
    MQTT_CONNACK_ACCEPTED          = 0U,
    MQTT_CONNACK_REFUSED_PROTO     = 1U,
    MQTT_CONNACK_REFUSED_ID        = 2U,
    MQTT_CONNACK_REFUSED_UNAVAIL   = 3U,
    MQTT_CONNACK_REFUSED_AUTH      = 4U,
    MQTT_CONNACK_REFUSED_NOT_AUTH  = 5U
} MQTT_ConnAckCode_t;

/* Kết quả quét độ dài gói tin trên luồng byte TCP */
typedef enum
{
    MQTT_STREAM_OK = 0,         /* Đã nhận đủ 1 gói MQTT hoàn chỉnh */
    MQTT_STREAM_INCOMPLETE,     /* Chưa đủ byte, cần đọc tiếp từ TCP */
    MQTT_STREAM_INVALID         /* Khung lỗi (Remaining Length > 4 byte hoặc header sai) */
} MQTT_StreamStatus_t;

/* Trạng thái máy trạng thái MQTT Client (dùng chung cho mqtt_client và mqtt_service) */
typedef enum
{
    MQTT_STATE_IDLE = 0,
    MQTT_STATE_TCP_CONNECTING,
    MQTT_STATE_WAIT_CONNACK,
    MQTT_STATE_CONNECTED,
    MQTT_STATE_WAIT_PUBACK,
    MQTT_STATE_RECONNECT_WAIT,
    MQTT_STATE_STOPPED
} MQTT_ClientState_t;

/* Tham số tạo gói CONNECT */
typedef struct
{
    const char *client_id;
    const char *username;       /* NULL nếu không dùng xác thực */
    const char *password;       /* NULL nếu không dùng mật khẩu */
    uint16_t    keep_alive_sec;
    bool        clean_session;
} MQTT_ConnectOptions_t;

#endif /* MQTT_INCLUDE_MQTT_TYPES_H_ */
