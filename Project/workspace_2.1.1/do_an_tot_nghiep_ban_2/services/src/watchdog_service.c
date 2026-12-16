/*
 * watchdog_service.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * watchdog_service.c
 */
#include "watchdog_service.h"
#include "watchdog_hw.h"
#include "log.h"

#define WDG_SVC_LOG_TAG     "WDG_SVC"

static bool     g_wdg_flag_checked   = false;
static bool     g_last_reset_by_wdg  = false;
static bool     g_wdg_enabled        = false;

static uint32_t g_last_modbus_hb     = 0UL;
static uint32_t g_last_modbus_ok_ms  = 0UL;
static uint32_t g_last_mqtt_hb       = 0UL;
static uint32_t g_last_mqtt_ok_ms    = 0UL;

static bool     g_modbus_alive       = true;
static bool     g_mqtt_alive         = true;
static bool     g_stall_logged       = false;
static uint32_t g_kick_count         = 0UL;

bool WatchdogService_WasResetByWatchdog(void)
{
    if (!g_wdg_flag_checked)
    {
        g_last_reset_by_wdg = Watchdog_HW_CheckAndClearResetFlag();
        g_wdg_flag_checked  = true;
    }
    return g_last_reset_by_wdg;
}

Gateway_Status_t WatchdogService_Start(uint32_t now_ms, uint32_t modbus_hb, uint32_t mqtt_hb)
{
    (void)WatchdogService_WasResetByWatchdog();

    g_last_modbus_hb    = modbus_hb;
    g_last_modbus_ok_ms = now_ms;
    g_last_mqtt_hb      = mqtt_hb;
    g_last_mqtt_ok_ms   = now_ms;
    g_modbus_alive      = true;
    g_mqtt_alive        = true;
    g_stall_logged      = false;
    g_kick_count        = 0UL;

    Watchdog_HW_Init(WDG_SVC_HW_TIMEOUT_MS);
    g_wdg_enabled = true;

    LOG_I(WDG_SVC_LOG_TAG, "IWDG started (hw_timeout=%u ms, task_stall=%u ms)",
          (unsigned int)WDG_SVC_HW_TIMEOUT_MS,
          (unsigned int)WDG_SVC_TASK_STALL_MS);

    return GW_OK;
}

void WatchdogService_Process(uint32_t now_ms, uint32_t modbus_hb, uint32_t mqtt_hb)
{
    if (!g_wdg_enabled)
    {
        return;
    }

    /* Cập nhật thời điểm cuối cùng từng Task còn tăng Heartbeat */
    if (modbus_hb != g_last_modbus_hb)
    {
        g_last_modbus_hb    = modbus_hb;
        g_last_modbus_ok_ms = now_ms;
    }

    if (mqtt_hb != g_last_mqtt_hb)
    {
        g_last_mqtt_hb    = mqtt_hb;
        g_last_mqtt_ok_ms = now_ms;
    }

    g_modbus_alive = ((uint32_t)(now_ms - g_last_modbus_ok_ms) < WDG_SVC_TASK_STALL_MS);
    g_mqtt_alive   = ((uint32_t)(now_ms - g_last_mqtt_ok_ms)   < WDG_SVC_TASK_STALL_MS);

    if (g_modbus_alive && g_mqtt_alive)
    {
        Watchdog_HW_Refresh();
        g_kick_count++;
    }
    else if (!g_stall_logged)
    {
        g_stall_logged = true;
        LOG_E(WDG_SVC_LOG_TAG,
              "Task STALL detected (MB=%u, MQTT=%u) -> Stop kicking IWDG!",
              (unsigned int)g_modbus_alive,
              (unsigned int)g_mqtt_alive);
    }
}

void WatchdogService_GetStatus(Watchdog_Status_t *out_status)
{
    if (out_status == NULL)
    {
        return;
    }

    out_status->enabled           = g_wdg_enabled;
    out_status->last_reset_by_wdg = g_last_reset_by_wdg;
    out_status->modbus_alive      = g_modbus_alive;
    out_status->mqtt_alive        = g_mqtt_alive;
    out_status->kick_count        = g_kick_count;
}

