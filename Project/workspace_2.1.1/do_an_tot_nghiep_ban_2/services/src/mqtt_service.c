/*
 * mqtt_service.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * mqtt_service.c
 */
#include "mqtt_service.h"
#include "mqtt_client.h"
#include "mqtt_config.h"
#include "connection_manager.h"
#include "storage_service.h"
#include "diagnostics.h"
#include "json_encoder.h"
#include "log.h"
#include <string.h>

#define MQTT_SVC_LOG_TAG            "MQTT_SVC"
#define MQTT_SVC_RECV_POLL_MS       20U
#define MQTT_SVC_BATCH_MAX_ITEMS    8U

typedef enum
{
    MQTT_INFLIGHT_NONE = 0,
    MQTT_INFLIGHT_DIAG,
    MQTT_INFLIGHT_TELEMETRY
} MQTT_InflightKind_t;

/* Vùng đệm tĩnh nội bộ (không đặt lên Stack của mqtt_task) */
static MQTT_Client_t        g_mqtt_client;
static char                 g_json_buf[MQTT_JSON_BUF_SIZE];
static Storage_DataRecord_t g_batch_records[MQTT_SVC_BATCH_MAX_ITEMS];

/* Trạng thái điều phối */
static Module_State_t       g_svc_state             = MODULE_STATE_UNINIT;
static bool                 g_svc_started           = false;
static bool                 g_in_reconnect_wait     = false;
static uint32_t             g_reconnect_start_ms    = 0UL;
static uint32_t             g_reconnect_delay_ms    = MQTT_RECONNECT_BASE_DELAY_MS;
static uint32_t             g_last_telemetry_ms     = 0UL;

static uint8_t              g_consecutive_fails     = 0U;
static bool                 g_fail_reported_to_diag = false;

/* Theo dõi gói QoS 1 đang chờ PUBACK */
static MQTT_InflightKind_t  g_inflight_kind         = MQTT_INFLIGHT_NONE;
static uint16_t             g_inflight_pid          = 0U;
static uint32_t             g_inflight_diag_ev_id   = 0UL;
static uint16_t             g_inflight_data_ids[MQTT_SVC_BATCH_MAX_ITEMS];
static uint16_t             g_inflight_data_cnt     = 0U;

/* Bộ đếm thống kê */
static MQTT_Service_Stats_t g_svc_stats             = {0};

static void MQTT_Service_AbortInflight(void)
{
    if (g_inflight_kind == MQTT_INFLIGHT_DIAG)
    {
        (void)Diagnostics_AbortPublish(g_inflight_diag_ev_id);
        g_svc_stats.pub_fail_count++;
    }
    else if (g_inflight_kind == MQTT_INFLIGHT_TELEMETRY)
    {
        g_svc_stats.pub_fail_count++;
    }

    g_inflight_kind       = MQTT_INFLIGHT_NONE;
    g_inflight_pid        = 0U;
    g_inflight_diag_ev_id = 0UL;
    g_inflight_data_cnt   = 0U;
}

static void MQTT_Service_ScheduleReconnect(uint32_t now_ms, Gateway_Status_t err, const char *reason)
{
    MQTT_Service_AbortInflight();

    g_svc_stats.last_error = (uint8_t)err;
    g_svc_state            = MODULE_STATE_DEGRADED;
    g_in_reconnect_wait    = true;
    g_reconnect_start_ms   = now_ms;

    if (g_consecutive_fails < 255U)
    {
        g_consecutive_fails++;
    }
    g_svc_stats.consecutive_fail_count = g_consecutive_fails;

    LOG_W(MQTT_SVC_LOG_TAG,
          "Reconnect scheduled in %lu ms (fails=%u, err=%u, reason=%s)",
          (unsigned long)g_reconnect_delay_ms,
          (unsigned int)g_consecutive_fails,
          (unsigned int)err,
          (reason != NULL) ? reason : "N/A");

    /* Khi lỗi liên tiếp đạt ngưỡng -> ghi 1 bản ghi lỗi MQTT bền vững xuống Flash W25Q32 */
    if ((g_consecutive_fails >= MQTT_FAIL_REPORT_THRESHOLD) && (!g_fail_reported_to_diag))
    {
        Diag_ReportInput_t rep = {
            .source_module  = DIAG_SRC_MQTT_CLIENT,
            .error_code     = (uint16_t)err,
            .severity       = DIAG_SEV_ERROR,
            .context_param1 = (uint32_t)MQTT_BROKER_PORT,
            .context_param2 = (uint32_t)g_consecutive_fails,
            .context_msg    = (reason != NULL) ? reason : "MQTT reconnect failed"
        };

        uint32_t ev_id = 0UL;
        if (Diagnostics_ReportError(&rep, &ev_id) != DIAG_REC_FAILED)
        {
            g_fail_reported_to_diag = true;
            LOG_E(MQTT_SVC_LOG_TAG, "Reported MQTT error to Flash Diagnostics (EventID=%lu)",
                  (unsigned long)ev_id);
        }
    }

    /* Tăng dần thời gian chờ theo cấp số nhân (1s -> 2s -> 4s -> 8s -> 10s) */
    uint32_t next_delay = g_reconnect_delay_ms * 2U;
    if (next_delay > MQTT_RECONNECT_MAX_DELAY_MS)
    {
        next_delay = MQTT_RECONNECT_MAX_DELAY_MS;
    }
    g_reconnect_delay_ms = next_delay;
}

static bool MQTT_Service_TryPublishDiag(uint32_t now_ms)
{
    Diag_ErrorRecord_t err_rec;
    if (Diagnostics_GetNextPending(&err_rec) != GW_OK)
    {
        return false;
    }

    size_t json_len = 0U;
    Gateway_Status_t st = JsonEncoder_EncodeDiagError(
        &err_rec,
        g_json_buf,
        sizeof(g_json_buf),
        &json_len
    );
    if (st != GW_OK)
    {
        (void)Diagnostics_AbortPublish(err_rec.event_id);
        g_svc_stats.pub_fail_count++;
        g_svc_stats.last_error = (uint8_t)st;
        LOG_E(MQTT_SVC_LOG_TAG, "Encode Diag JSON fail (err=%u)", (unsigned int)st);
        return true;
    }

    uint16_t pid = 0U;
    st = MQTT_Client_PublishQoS1(
        &g_mqtt_client,
        MQTT_TOPIC_DIAGNOSTICS,
        (const uint8_t *)g_json_buf,
        json_len,
        false,
        now_ms,
        &pid
    );

    if (st != GW_OK)
    {
        (void)Diagnostics_AbortPublish(err_rec.event_id);
        MQTT_Service_ScheduleReconnect(now_ms, st, "MQTT pub diag fail");
        return true;
    }

    g_inflight_kind       = MQTT_INFLIGHT_DIAG;
    g_inflight_pid        = pid;
    g_inflight_diag_ev_id = err_rec.event_id;

    LOG_I(MQTT_SVC_LOG_TAG, "PUB [DIAG] pid=%u ev_id=%lu store=%s (%u bytes)",
          (unsigned int)pid,
          (unsigned long)err_rec.event_id,
          (err_rec.storage_type == DIAG_STORE_FLASH) ? "FLASH" : "RAM",
          (unsigned int)json_len);
    return true;
}

static void MQTT_Service_TryPublishTelemetry(uint32_t now_ms)
{
    if ((uint32_t)(now_ms - g_last_telemetry_ms) < MQTT_TELEMETRY_PERIOD_MS)
    {
        return;
    }
    g_last_telemetry_ms = now_ms;

    uint16_t total_entries = StorageService_GetEntryCount();
    uint16_t valid_cnt     = 0U;

    for (uint16_t i = 0U; (i < total_entries) && (valid_cnt < MQTT_SVC_BATCH_MAX_ITEMS); i++)
    {
        Storage_DataRecord_t rec;
        if ((StorageService_ReadByIndex(i, &rec) == GW_OK) && rec.valid)
        {
            g_batch_records[valid_cnt]     = rec;
            g_inflight_data_ids[valid_cnt] = rec.data_id;
            valid_cnt++;
        }
    }

    if (valid_cnt == 0U)
    {
        return;
    }

    size_t json_len = 0U;
    Gateway_Status_t st = JsonEncoder_EncodeTelemetryBatch(
        g_batch_records,
        valid_cnt,
        now_ms,
        g_json_buf,
        sizeof(g_json_buf),
        &json_len
    );
    if (st != GW_OK)
    {
        g_svc_stats.pub_fail_count++;
        g_svc_stats.last_error = (uint8_t)st;
        LOG_E(MQTT_SVC_LOG_TAG, "Encode Telemetry JSON fail (err=%u)", (unsigned int)st);
        return;
    }

    uint16_t pid = 0U;
    st = MQTT_Client_PublishQoS1(
        &g_mqtt_client,
        MQTT_TOPIC_TELEMETRY,
        (const uint8_t *)g_json_buf,
        json_len,
        false,
        now_ms,
        &pid
    );

    if (st != GW_OK)
    {
        MQTT_Service_ScheduleReconnect(now_ms, st, "MQTT pub data fail");
        return;
    }

    g_inflight_kind     = MQTT_INFLIGHT_TELEMETRY;
    g_inflight_pid      = pid;
    g_inflight_data_cnt = valid_cnt;

    LOG_I(MQTT_SVC_LOG_TAG, "PUB [DATA] pid=%u items=%u (%u bytes)",
          (unsigned int)pid,
          (unsigned int)valid_cnt,
          (unsigned int)json_len);
}

Gateway_Status_t MQTT_Service_Init(void)
{
    memset(&g_svc_stats, 0, sizeof(g_svc_stats));

    MQTT_ConnectOptions_t opts = {
        .client_id      = MQTT_CLIENT_ID,
        .username       = MQTT_USERNAME,
        .password       = MQTT_PASSWORD,
        .keep_alive_sec = MQTT_KEEP_ALIVE_SEC,
        .clean_session  = true
    };

    Gateway_Status_t st = MQTT_Client_Init(
        &g_mqtt_client,
        MQTT_BROKER_IP,
        MQTT_BROKER_PORT,
        &opts
    );

    if (st != GW_OK)
    {
        g_svc_state = MODULE_STATE_FAULT;
        return st;
    }

    g_svc_state             = MODULE_STATE_READY;
    g_svc_started           = false;
    g_in_reconnect_wait     = false;
    g_reconnect_delay_ms    = MQTT_RECONNECT_BASE_DELAY_MS;
    g_consecutive_fails     = 0U;
    g_fail_reported_to_diag = false;
    g_inflight_kind         = MQTT_INFLIGHT_NONE;
    g_inflight_pid          = 0U;

    LOG_I(MQTT_SVC_LOG_TAG, "Init OK | Broker=%s:%u | ClientID=%s",
          MQTT_BROKER_IP, (unsigned int)MQTT_BROKER_PORT, MQTT_CLIENT_ID);

    return GW_OK;
}

Gateway_Status_t MQTT_Service_Start(void)
{
    if (g_svc_state == MODULE_STATE_UNINIT)
    {
        return GW_ERR_INTERNAL;
    }

    g_svc_started        = true;
    g_in_reconnect_wait  = false;
    g_reconnect_delay_ms = MQTT_RECONNECT_BASE_DELAY_MS;
    g_svc_state          = MODULE_STATE_DEGRADED;
    return GW_OK;
}

void MQTT_Service_Stop(void)
{
    g_svc_started = false;
    MQTT_Service_AbortInflight();
    MQTT_Client_Disconnect(&g_mqtt_client);
    g_svc_state = MODULE_STATE_STOPPED;
}

void MQTT_Service_Process(uint32_t now_ms)
{
    if (!g_svc_started)
    {
        return;
    }

    /* 1. Nếu mất Ethernet Link / LwIP chưa sẵn sàng -> ngắt sạch phiên hiện tại */
    if (!ConnectionManager_IsNetworkReady())
    {
        if (MQTT_Client_GetState(&g_mqtt_client) != MQTT_STATE_IDLE)
        {
            MQTT_Service_AbortInflight();
            MQTT_Client_Disconnect(&g_mqtt_client);
            LOG_W(MQTT_SVC_LOG_TAG, "Network DOWN -> MQTT session closed");
        }
        g_svc_state = MODULE_STATE_DEGRADED;
        return;
    }

    /* 2. Xử lý chờ Reconnect Backoff */
    if (g_in_reconnect_wait)
    {
        if ((uint32_t)(now_ms - g_reconnect_start_ms) < g_reconnect_delay_ms)
        {
            return;
        }
        g_in_reconnect_wait = false;
        g_svc_stats.reconnect_count++;
    }

    /* 3. Nếu đang IDLE -> chủ động kết nối tới Broker */
    if (MQTT_Client_GetState(&g_mqtt_client) == MQTT_STATE_IDLE)
    {
        LOG_I(MQTT_SVC_LOG_TAG, "Connecting to Broker %s:%u ...",
              MQTT_BROKER_IP, (unsigned int)MQTT_BROKER_PORT);

        Gateway_Status_t st = MQTT_Client_Connect(&g_mqtt_client, now_ms);
        if (st != GW_OK)
        {
            g_svc_stats.connect_fail_count++;
            MQTT_Service_ScheduleReconnect(now_ms, st, "MQTT TCP connect fail");
        }
        return;
    }

    /* 4. Chạy máy trạng thái nhận gói tin & xử lý sự kiện MQTT */
    MQTT_ClientEvent_t evt = MQTT_EVT_NONE;
    uint16_t evt_pid       = 0U;

    MQTT_Client_Process(&g_mqtt_client, now_ms, MQTT_SVC_RECV_POLL_MS, &evt, &evt_pid);

    switch (evt)
    {
        case MQTT_EVT_CONNECTED:
            g_svc_stats.connect_ok_count++;
            g_svc_stats.last_error             = (uint8_t)GW_OK;
            g_svc_state                        = MODULE_STATE_RUNNING;
            g_consecutive_fails                = 0U;
            g_svc_stats.consecutive_fail_count = 0U;
            g_fail_reported_to_diag            = false;
            g_reconnect_delay_ms               = MQTT_RECONNECT_BASE_DELAY_MS;
            g_last_telemetry_ms                = now_ms - MQTT_TELEMETRY_PERIOD_MS;
            LOG_I(MQTT_SVC_LOG_TAG, "MQTT CONNECTED (CONNACK OK)");
            break;

        case MQTT_EVT_PUBACK_OK:
            g_svc_stats.last_puback_packet_id = evt_pid;
            g_svc_stats.last_error            = (uint8_t)GW_OK;

            if ((g_inflight_kind == MQTT_INFLIGHT_DIAG) && (evt_pid == g_inflight_pid))
            {
                (void)Diagnostics_ConfirmPublished(g_inflight_diag_ev_id);
                (void)Diagnostics_ReclaimFlash();
                g_svc_stats.diag_pub_ok_count++;
                LOG_I(MQTT_SVC_LOG_TAG, "PUBACK [DIAG] OK pid=%u ev_id=%lu",
                      (unsigned int)evt_pid, (unsigned long)g_inflight_diag_ev_id);
            }
            else if ((g_inflight_kind == MQTT_INFLIGHT_TELEMETRY) && (evt_pid == g_inflight_pid))
            {
                for (uint16_t i = 0U; i < g_inflight_data_cnt; i++)
                {
                    (void)StorageService_ClearUpdatedFlag(g_inflight_data_ids[i]);
                }
                g_svc_stats.telemetry_pub_ok_count++;
                LOG_I(MQTT_SVC_LOG_TAG, "PUBACK [DATA] OK pid=%u", (unsigned int)evt_pid);
            }

            g_inflight_kind       = MQTT_INFLIGHT_NONE;
            g_inflight_pid        = 0U;
            g_inflight_diag_ev_id = 0UL;
            g_inflight_data_cnt   = 0U;
            break;

        case MQTT_EVT_PUBACK_TIMEOUT:
            g_svc_stats.connect_fail_count++;
            MQTT_Service_ScheduleReconnect(now_ms, GW_ERR_TIMEOUT, "MQTT PUBACK timeout");
            return;

        case MQTT_EVT_DISCONNECTED:
            g_svc_stats.connect_fail_count++;
            MQTT_Service_ScheduleReconnect(now_ms, g_mqtt_client.last_error, "MQTT disconnected");
            return;

        case MQTT_EVT_NONE:
        default:
            break;
    }

    /* 5. Khi đang CONNECTED và không có gói chờ PUBACK -> Ưu tiên đẩy lỗi Diagnostics trước Telemetry */
    if (MQTT_Client_GetState(&g_mqtt_client) == MQTT_STATE_CONNECTED)
    {
        if (!MQTT_Service_TryPublishDiag(now_ms))
        {
            MQTT_Service_TryPublishTelemetry(now_ms);
        }
    }
}

Module_State_t MQTT_Service_GetState(void)
{
    return g_svc_state;
}

bool MQTT_Service_IsConnected(void)
{
    return MQTT_Client_IsConnected(&g_mqtt_client);
}

void MQTT_Service_GetStats(MQTT_Service_Stats_t *out_stats)
{
    if (out_stats == NULL)
    {
        return;
    }

    *out_stats = g_svc_stats;
    out_stats->module_state = g_svc_state;
    out_stats->client_state = g_in_reconnect_wait ?
                              MQTT_STATE_RECONNECT_WAIT :
                              MQTT_Client_GetState(&g_mqtt_client);
}

