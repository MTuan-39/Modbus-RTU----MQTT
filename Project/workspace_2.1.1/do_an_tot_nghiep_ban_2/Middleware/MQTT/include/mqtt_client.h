/*
 * mqtt_client.h
 *
 * Máy trạng thái MQTT 3.1.1 Client (QoS 1, PUBACK, Keep-Alive) chạy trên TCP byte-stream
 */
#ifndef MQTT_INCLUDE_MQTT_CLIENT_H_
#define MQTT_INCLUDE_MQTT_CLIENT_H_

#include "mqtt_types.h"
#include "mqtt_config.h"
#include "network_port.h"

/* Sự kiện phát sinh từ vòng xử lý MQTT_Client_Process() */
typedef enum
{
    MQTT_EVT_NONE = 0,
    MQTT_EVT_CONNECTED,
    MQTT_EVT_PUBACK_OK,
    MQTT_EVT_PUBACK_TIMEOUT,
    MQTT_EVT_DISCONNECTED
} MQTT_ClientEvent_t;

/* Ngữ cảnh 1 phiên MQTT Client (cấp phát tĩnh, không dùng malloc) */
typedef struct
{
    Net_TcpSocket_t       tcp;
    MQTT_ClientState_t    state;
    char                  broker_ip[32];
    uint16_t              broker_port;
    MQTT_ConnectOptions_t conn_opts;

    uint8_t               tx_buf[MQTT_TX_BUF_SIZE];
    uint8_t               rx_buf[MQTT_RX_BUF_SIZE];
    size_t                rx_len;

    uint16_t              next_packet_id;
    uint16_t              inflight_packet_id;

    uint32_t              state_enter_ms;
    uint32_t              last_tx_ms;
    uint32_t              last_rx_ms;
    bool                  ping_outstanding;
    uint32_t              ping_sent_ms;

    MQTT_ConnAckCode_t    last_connack_code;
    Gateway_Status_t      last_error;
} MQTT_Client_t;

/* Khởi tạo cấu trúc MQTT Client */
Gateway_Status_t MQTT_Client_Init(
    MQTT_Client_t *client,
    const char *broker_ip,
    uint16_t broker_port,
    const MQTT_ConnectOptions_t *opts
);

/* Mở TCP và gửi gói MQTT CONNECT (chuyển sang WAIT_CONNACK) */
Gateway_Status_t MQTT_Client_Connect(MQTT_Client_t *client, uint32_t now_ms);

/* Gửi 1 gói PUBLISH QoS 1 (chỉ cho phép khi đang CONNECTED và không có gói in-flight) */
Gateway_Status_t MQTT_Client_PublishQoS1(
    MQTT_Client_t *client,
    const char *topic,
    const uint8_t *payload,
    size_t payload_len,
    bool retain,
    uint32_t now_ms,
    uint16_t *out_packet_id
);

/* Vòng xử lý nhận luồng byte TCP, tách khung CONNACK/PUBACK/PINGRESP và kiểm tra timeout */
void MQTT_Client_Process(
    MQTT_Client_t *client,
    uint32_t now_ms,
    uint32_t recv_timeout_ms,
    MQTT_ClientEvent_t *out_event,
    uint16_t *out_packet_id
);

/* Ngắt kết nối gọn gàng (gửi DISCONNECT nếu đang nối, đóng TCP) */
void MQTT_Client_Disconnect(MQTT_Client_t *client);

/* Truy vấn trạng thái hiện tại */
MQTT_ClientState_t MQTT_Client_GetState(const MQTT_Client_t *client);
bool MQTT_Client_IsConnected(const MQTT_Client_t *client);

#endif /* MQTT_INCLUDE_MQTT_CLIENT_H_ */
