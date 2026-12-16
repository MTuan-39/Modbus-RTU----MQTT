/*
 * mqtt_client.c
 */
#include "mqtt_client.h"
#include "mqtt_packet.h"
#include "network_config.h"
#include <string.h>

/* Gửi toàn bộ bộ đệm qua TCP (xử lý trường hợp TCP chỉ chấp nhận từng phần) */
static Gateway_Status_t MQTT_TcpSendAll(
    Net_TcpSocket_t *tcp,
    const uint8_t *data,
    size_t len,
    uint32_t timeout_ms
)
{
    size_t total_sent = 0U;

    while (total_sent < len)
    {
        uint16_t chunk = (uint16_t)(len - total_sent);
        uint16_t sent  = 0U;

        Gateway_Status_t st = NetworkPort_TcpSend(
            tcp,
            &data[total_sent],
            chunk,
            &sent,
            timeout_ms
        );

        if ((st != GW_OK) || (sent == 0U))
        {
            return (st != GW_OK) ? st : GW_ERR_NETWORK;
        }

        total_sent += sent;
    }

    return GW_OK;
}

static uint16_t MQTT_AllocPacketId(MQTT_Client_t *client)
{
    uint16_t pid = client->next_packet_id;
    if (pid == 0U)
    {
        pid = 1U;
    }

    client->next_packet_id = (uint16_t)(pid + 1U);
    if (client->next_packet_id == 0U)
    {
        client->next_packet_id = 1U;
    }

    return pid;
}

static void MQTT_ResetSession(MQTT_Client_t *client, Gateway_Status_t err)
{
    NetworkPort_TcpClose(&client->tcp);
    client->state              = MQTT_STATE_IDLE;
    client->rx_len             = 0U;
    client->inflight_packet_id = 0U;
    client->ping_outstanding   = false;
    client->last_error         = err;
}

Gateway_Status_t MQTT_Client_Init(
    MQTT_Client_t *client,
    const char *broker_ip,
    uint16_t broker_port,
    const MQTT_ConnectOptions_t *opts
)
{
    if ((client == NULL) || (broker_ip == NULL) || (broker_port == 0U) ||
        (opts == NULL) || (opts->client_id == NULL))
    {
        return GW_ERR_PARAM;
    }

    memset(client, 0, sizeof(*client));
    NetworkPort_TcpInit(&client->tcp);

    size_t ip_len = strlen(broker_ip);
    if ((ip_len == 0U) || (ip_len >= sizeof(client->broker_ip)))
    {
        return GW_ERR_PARAM;
    }
    memcpy(client->broker_ip, broker_ip, ip_len + 1U);

    client->broker_port    = broker_port;
    client->conn_opts      = *opts;
    client->state          = MQTT_STATE_IDLE;
    client->next_packet_id = 1U;
    client->last_error     = GW_OK;

    return GW_OK;
}

Gateway_Status_t MQTT_Client_Connect(MQTT_Client_t *client, uint32_t now_ms)
{
    if (client == NULL)
    {
        return GW_ERR_PARAM;
    }

    MQTT_ResetSession(client, GW_OK);
    client->state = MQTT_STATE_TCP_CONNECTING;

    Gateway_Status_t st = NetworkPort_TcpConnect(
        &client->tcp,
        client->broker_ip,
        client->broker_port,
        MQTT_CONNECT_TIMEOUT_MS
    );

    if (st != GW_OK)
    {
        MQTT_ResetSession(client, st);
        return st;
    }

    size_t pkt_len = 0U;
    st = MQTT_Packet_EncodeConnect(
        &client->conn_opts,
        client->tx_buf,
        sizeof(client->tx_buf),
        &pkt_len
    );
    if (st != GW_OK)
    {
        MQTT_ResetSession(client, st);
        return st;
    }

    st = MQTT_TcpSendAll(&client->tcp, client->tx_buf, pkt_len, NET_TCP_SEND_TIMEOUT_MS);
    if (st != GW_OK)
    {
        MQTT_ResetSession(client, st);
        return st;
    }

    client->state          = MQTT_STATE_WAIT_CONNACK;
    client->state_enter_ms = now_ms;
    client->last_tx_ms     = now_ms;
    client->last_rx_ms     = now_ms;
    client->last_error     = GW_OK;

    return GW_OK;
}

Gateway_Status_t MQTT_Client_PublishQoS1(
    MQTT_Client_t *client,
    const char *topic,
    const uint8_t *payload,
    size_t payload_len,
    bool retain,
    uint32_t now_ms,
    uint16_t *out_packet_id
)
{
    if ((client == NULL) || (topic == NULL))
    {
        return GW_ERR_PARAM;
    }

    if (client->state != MQTT_STATE_CONNECTED)
    {
        return GW_ERR_BUSY;
    }

    uint16_t pid = MQTT_AllocPacketId(client);
    size_t pkt_len = 0U;

    Gateway_Status_t st = MQTT_Packet_EncodePublish(
        topic,
        payload,
        payload_len,
        MQTT_QOS_1,
        false,
        retain,
        pid,
        client->tx_buf,
        sizeof(client->tx_buf),
        &pkt_len
    );

    if (st != GW_OK)
    {
        client->last_error = st;
        return st;
    }

    st = MQTT_TcpSendAll(&client->tcp, client->tx_buf, pkt_len, NET_TCP_SEND_TIMEOUT_MS);
    if (st != GW_OK)
    {
        MQTT_ResetSession(client, st);
        return st;
    }

    client->inflight_packet_id = pid;
    client->state              = MQTT_STATE_WAIT_PUBACK;
    client->state_enter_ms     = now_ms;
    client->last_tx_ms         = now_ms;

    if (out_packet_id != NULL)
    {
        *out_packet_id = pid;
    }

    return GW_OK;
}

void MQTT_Client_Process(
    MQTT_Client_t *client,
    uint32_t now_ms,
    uint32_t recv_timeout_ms,
    MQTT_ClientEvent_t *out_event,
    uint16_t *out_packet_id
)
{
    if (out_event != NULL)
    {
        *out_event = MQTT_EVT_NONE;
    }
    if (out_packet_id != NULL)
    {
        *out_packet_id = 0U;
    }

    if (client == NULL)
    {
        return;
    }

    if ((client->state != MQTT_STATE_WAIT_CONNACK) &&
        (client->state != MQTT_STATE_CONNECTED) &&
        (client->state != MQTT_STATE_WAIT_PUBACK))
    {
        return;
    }

    /* 1. Đọc thêm byte từ luồng TCP nếu bộ đệm RX còn chỗ */
    if (client->rx_len < sizeof(client->rx_buf))
    {
        uint16_t max_read = (uint16_t)(sizeof(client->rx_buf) - client->rx_len);
        uint16_t r_len    = 0U;

        Gateway_Status_t st = NetworkPort_TcpRecv(
            &client->tcp,
            &client->rx_buf[client->rx_len],
            max_read,
            &r_len,
            recv_timeout_ms
        );

        if ((st == GW_OK) && (r_len > 0U))
        {
            client->rx_len    += r_len;
            client->last_rx_ms = now_ms;
        }
        else if (st != GW_ERR_TIMEOUT)
        {
            MQTT_ResetSession(client, st);
            if (out_event != NULL)
            {
                *out_event = MQTT_EVT_DISCONNECTED;
            }
            return;
        }
    }

    /* 2. Tách và giải mã từng gói MQTT hoàn chỉnh có trong rx_buf */
    while (client->rx_len > 0U)
    {
        MQTT_PacketType_t pkt_type = MQTT_PKT_RESERVED;
        size_t pkt_len = 0U;

        MQTT_StreamStatus_t stream_st = MQTT_Packet_InspectStream(
            client->rx_buf,
            client->rx_len,
            &pkt_type,
            &pkt_len
        );

        if (stream_st == MQTT_STREAM_INCOMPLETE)
        {
            /* Phòng ngừa gói lớn bất thường làm đầy cứng rx_buf */
            if (client->rx_len >= sizeof(client->rx_buf))
            {
                MQTT_ResetSession(client, GW_ERR_BUFFER_OVERFLOW);
                if (out_event != NULL)
                {
                    *out_event = MQTT_EVT_DISCONNECTED;
                }
                return;
            }
            break;
        }

        if (stream_st == MQTT_STREAM_INVALID)
        {
            MQTT_ResetSession(client, GW_ERR_FRAME);
            if (out_event != NULL)
            {
                *out_event = MQTT_EVT_DISCONNECTED;
            }
            return;
        }

        /* Xử lý gói hoàn chỉnh */
        MQTT_ClientEvent_t evt = MQTT_EVT_NONE;
        uint16_t evt_pid       = 0U;
        bool fatal_err         = false;

        switch (pkt_type)
        {
            case MQTT_PKT_CONNACK:
                if (client->state == MQTT_STATE_WAIT_CONNACK)
                {
                    bool sess_present = false;
                    MQTT_ConnAckCode_t rc = MQTT_CONNACK_REFUSED_UNAVAIL;
                    if (MQTT_Packet_DecodeConnAck(client->rx_buf, pkt_len,
                                                  &sess_present, &rc) == GW_OK)
                    {
                        (void)sess_present;
                        client->last_connack_code = rc;
                        if (rc == MQTT_CONNACK_ACCEPTED)
                        {
                            client->state          = MQTT_STATE_CONNECTED;
                            client->state_enter_ms = now_ms;
                            evt                    = MQTT_EVT_CONNECTED;
                        }
                        else
                        {
                            fatal_err = true;
                        }
                    }
                    else
                    {
                        fatal_err = true;
                    }
                }
                break;

            case MQTT_PKT_PUBACK:
                if (client->state == MQTT_STATE_WAIT_PUBACK)
                {
                    uint16_t ack_pid = 0U;
                    if (MQTT_Packet_DecodePubAck(client->rx_buf, pkt_len, &ack_pid) == GW_OK)
                    {
                        if (ack_pid == client->inflight_packet_id)
                        {
                            client->inflight_packet_id = 0U;
                            client->state              = MQTT_STATE_CONNECTED;
                            client->state_enter_ms     = now_ms;
                            evt                        = MQTT_EVT_PUBACK_OK;
                            evt_pid                    = ack_pid;
                        }
                    }
                    else
                    {
                        fatal_err = true;
                    }
                }
                break;

            case MQTT_PKT_PINGRESP:
                if (MQTT_Packet_DecodePingResp(client->rx_buf, pkt_len) == GW_OK)
                {
                    client->ping_outstanding = false;
                }
                break;

            default:
                /* Bỏ qua các gói không đăng ký (Gateway V1 chỉ Publish) */
                break;
        }

        /* Dịch chuyển phần byte còn dư về đầu bộ đệm */
        if (client->rx_len > pkt_len)
        {
            memmove(client->rx_buf, &client->rx_buf[pkt_len], client->rx_len - pkt_len);
        }
        client->rx_len -= pkt_len;

        if (fatal_err)
        {
            MQTT_ResetSession(client, GW_ERR_MQTT);
            if (out_event != NULL)
            {
                *out_event = MQTT_EVT_DISCONNECTED;
            }
            return;
        }

        if (evt != MQTT_EVT_NONE)
        {
            if (out_event != NULL)
            {
                *out_event = evt;
            }
            if (out_packet_id != NULL)
            {
                *out_packet_id = evt_pid;
            }
            return;
        }
    }

    /* 3. Kiểm tra Timeout CONNACK / PUBACK và Keep-Alive PINGREQ */
    if (client->state == MQTT_STATE_WAIT_CONNACK)
    {
        if ((uint32_t)(now_ms - client->state_enter_ms) >= MQTT_CONNECT_TIMEOUT_MS)
        {
            MQTT_ResetSession(client, GW_ERR_TIMEOUT);
            if (out_event != NULL)
            {
                *out_event = MQTT_EVT_DISCONNECTED;
            }
            return;
        }
    }
    else if (client->state == MQTT_STATE_WAIT_PUBACK)
    {
        if ((uint32_t)(now_ms - client->state_enter_ms) >= MQTT_PUBACK_TIMEOUT_MS)
        {
            uint16_t timeout_pid = client->inflight_packet_id;
            MQTT_ResetSession(client, GW_ERR_TIMEOUT);
            if (out_event != NULL)
            {
                *out_event = MQTT_EVT_PUBACK_TIMEOUT;
            }
            if (out_packet_id != NULL)
            {
                *out_packet_id = timeout_pid;
            }
            return;
        }
    }
    else if (client->state == MQTT_STATE_CONNECTED)
    {
        if (client->ping_outstanding)
        {
            if ((uint32_t)(now_ms - client->ping_sent_ms) >= MQTT_CONNECT_TIMEOUT_MS)
            {
                MQTT_ResetSession(client, GW_ERR_TIMEOUT);
                if (out_event != NULL)
                {
                    *out_event = MQTT_EVT_DISCONNECTED;
                }
                return;
            }
        }
        else if ((uint32_t)(now_ms - client->last_tx_ms) >= MQTT_PING_INTERVAL_MS)
        {
            size_t ping_len = 0U;
            if ((MQTT_Packet_EncodePingReq(client->tx_buf, sizeof(client->tx_buf), &ping_len) == GW_OK) &&
                (MQTT_TcpSendAll(&client->tcp, client->tx_buf, ping_len, NET_TCP_SEND_TIMEOUT_MS) == GW_OK))
            {
                client->ping_outstanding = true;
                client->ping_sent_ms     = now_ms;
                client->last_tx_ms       = now_ms;
            }
            else
            {
                MQTT_ResetSession(client, GW_ERR_NETWORK);
                if (out_event != NULL)
                {
                    *out_event = MQTT_EVT_DISCONNECTED;
                }
                return;
            }
        }
    }
}

void MQTT_Client_Disconnect(MQTT_Client_t *client)
{
    if (client == NULL)
    {
        return;
    }

    if ((client->state == MQTT_STATE_CONNECTED) ||
        (client->state == MQTT_STATE_WAIT_PUBACK))
    {
        size_t len = 0U;
        if (MQTT_Packet_EncodeDisconnect(client->tx_buf, sizeof(client->tx_buf), &len) == GW_OK)
        {
            (void)MQTT_TcpSendAll(&client->tcp, client->tx_buf, len, 200U);
        }
    }

    MQTT_ResetSession(client, GW_OK);
}

MQTT_ClientState_t MQTT_Client_GetState(const MQTT_Client_t *client)
{
    if (client == NULL)
    {
        return MQTT_STATE_IDLE;
    }
    return client->state;
}

bool MQTT_Client_IsConnected(const MQTT_Client_t *client)
{
    if (client == NULL)
    {
        return false;
    }
    return ((client->state == MQTT_STATE_CONNECTED) ||
            (client->state == MQTT_STATE_WAIT_PUBACK));
}
