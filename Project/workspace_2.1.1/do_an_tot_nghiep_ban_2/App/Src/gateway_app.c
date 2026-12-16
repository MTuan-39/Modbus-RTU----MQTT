/*
 * rtu_to_mqtt.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * gateway_app.c
 */
#include "gateway_app.h"

#include "stm32f4xx_hal.h"
#include "system_clock_hw.h"
#include "gpio_hw.h"
#include "bsp_led.h"
#include "bsp_button.h"

#include "log.h"
#include "config_service.h"
#include "storage_service.h"
#include "modbus_master.h"
#include "modbus_service.h"

#include "freertos_hooks.h"
#include "modbus_task.h"
#include "mqtt_task.h"
#include "system_task.h"

#include <string.h>

#define GW_APP_LOG_TAG              "SYS_CTRL"
#define GW_SNAPSHOT_PERIOD_MS       1000U
#define GW_LED_SLOW_BLINK_MS        500U
#define GW_LED_FAST_BLINK_MS        125U

#define GW_SHT20_DATA_ID_TEMP       0x0101U
#define GW_SHT20_DATA_ID_HUMI       0x0102U

/* Biến ảnh chụp toàn cục để soi 1 chỗ duy nhất trên Live Expressions */
Gateway_AppSnapshot_t g_gateway_snapshot;

static Gateway_SystemState_t g_sys_state            = GW_SYS_BOOT;
static bool                  g_boot_from_wdg        = false;
static uint32_t              g_last_snapshot_ms     = 0UL;
static uint32_t              g_last_slow_toggle_ms  = 0UL;
static uint32_t              g_last_fast_toggle_ms  = 0UL;
static bool                  g_slow_phase           = false;
static bool                  g_fast_phase           = false;

/* Đánh giá tất cả Slave enabled có đang Online hay không */
static bool GatewayApp_CheckAllSlavesOnline(void)
{
    uint8_t count = ModbusService_GetSlaveCount();
    if (count == 0U)
    {
        return false;
    }

    uint8_t enabled_cnt = 0U;
    for (uint8_t i = 0U; i < count; i++)
    {
        Modbus_SlaveRuntime_t rt;
        if ((ModbusService_GetSlaveRuntimeByIndex(i, &rt) == GW_OK) && rt.enabled)
        {
            enabled_cnt++;
            if (rt.state != MODBUS_SLAVE_ONLINE)
            {
                return false;
            }
        }
    }

    return (enabled_cnt > 0U);
}

/* Tổng hợp trạng thái hệ thống (RUNNING / DEGRADED / FAULT) */
static void GatewayApp_EvaluateState(bool modbus_online, bool net_ready, bool mqtt_conn)
{
    Watchdog_Status_t wdg_st;
    WatchdogService_GetStatus(&wdg_st);

    if ((g_rtos_stack_overflow_cnt > 0UL) ||
        (g_rtos_malloc_failed_cnt > 0UL)  ||
        (!wdg_st.modbus_alive)            ||
        (!wdg_st.mqtt_alive))
    {
        g_sys_state = GW_SYS_FAULT;
        return;
    }

    if (modbus_online && net_ready && mqtt_conn)
    {
        g_sys_state = GW_SYS_RUNNING;
    }
    else
    {
        g_sys_state = GW_SYS_DEGRADED;
    }
}

/* Cập nhật 4 đèn LED trạng thái theo pha thời gian */
static void GatewayApp_UpdateLEDs(
    uint32_t now_ms,
    bool modbus_online,
    bool modbus_paused,
    bool net_ready,
    bool mqtt_conn,
    uint16_t diag_pending
)
{
    if ((uint32_t)(now_ms - g_last_slow_toggle_ms) >= GW_LED_SLOW_BLINK_MS)
    {
        g_last_slow_toggle_ms = now_ms;
        g_slow_phase = !g_slow_phase;
    }

    if ((uint32_t)(now_ms - g_last_fast_toggle_ms) >= GW_LED_FAST_BLINK_MS)
    {
        g_last_fast_toggle_ms = now_ms;
        g_fast_phase = !g_fast_phase;
    }

    /* LED 1 (PE0): System State */
    switch (g_sys_state)
    {
        case GW_SYS_RUNNING:
            BSP_LED_Set(BSP_LED_1, g_slow_phase);
            break;
        case GW_SYS_DEGRADED:
            BSP_LED_Set(BSP_LED_1, g_fast_phase);
            break;
        case GW_SYS_FAULT:
        default:
            BSP_LED_On(BSP_LED_1);
            break;
    }

    /* LED 2 (PE1): Modbus RS-485 */
    if (modbus_paused)
    {
        BSP_LED_Set(BSP_LED_2, g_slow_phase);
    }
    else
    {
        BSP_LED_Set(BSP_LED_2, modbus_online);
    }

    /* LED 3 (PE2): Network & MQTT */
    if (mqtt_conn)
    {
        BSP_LED_On(BSP_LED_3);
    }
    else if (net_ready)
    {
        BSP_LED_Set(BSP_LED_3, g_slow_phase);
    }
    else
    {
        BSP_LED_Off(BSP_LED_3);
    }

    /* LED 4 (PE3): Diagnostics Pending */
    BSP_LED_Set(BSP_LED_4, (diag_pending > 0U));
}

/* Xử lý 2 nút nhấn vật lý */
static void GatewayApp_HandleButtons(void)
{
    BSP_Button_Update();

    /* BUTTON 1 (PE4): Tạm dừng / Tiếp tục Modbus Polling */
    if (BSP_Button_TakePressed(BSP_BUTTON_1))
    {
        if (ModbusService_GetState() == MODULE_STATE_PAUSED)
        {
            (void)ModbusService_Resume();
            LOG_I(GW_APP_LOG_TAG, "[BTN1] Modbus Polling RESUMED");
        }
        else
        {
            (void)ModbusService_Pause();
            LOG_W(GW_APP_LOG_TAG, "[BTN1] Modbus Polling PAUSED");
        }
    }

    /* BUTTON 2 (PE5): Xóa toàn bộ bản ghi lỗi RAM & Flash */
    if (BSP_Button_TakePressed(BSP_BUTTON_2))
    {
        (void)Diagnostics_ClearAll(true);
        LOG_W(GW_APP_LOG_TAG, "[BTN2] Cleared ALL RAM & Flash diagnostics");
    }
}

/* Cập nhật ảnh chụp toàn hệ thống định kỳ mỗi 1 giây */
static void GatewayApp_UpdateSnapshot(uint32_t now_ms, bool modbus_online, bool modbus_paused)
{
    g_gateway_snapshot.sys_state         = g_sys_state;
    g_gateway_snapshot.modbus_all_online = modbus_online;
    g_gateway_snapshot.modbus_paused     = modbus_paused;
    g_gateway_snapshot.uptime_sec        = now_ms / 1000UL;
    g_gateway_snapshot.system_hb         = SystemTask_GetHeartbeat();
    g_gateway_snapshot.mqtt_hb           = MqttTask_GetHeartbeat();

    Storage_DataRecord_t rec_t;
    Storage_DataRecord_t rec_h;
    if ((StorageService_ReadById(GW_SHT20_DATA_ID_TEMP, &rec_t) == GW_OK) &&
        (StorageService_ReadById(GW_SHT20_DATA_ID_HUMI, &rec_h) == GW_OK))
    {
        g_gateway_snapshot.temp_c     = rec_t.value;
        g_gateway_snapshot.humi_rh    = rec_h.value;
        g_gateway_snapshot.data_valid = (rec_t.valid && rec_h.valid);
    }
    else
    {
        g_gateway_snapshot.data_valid = false;
    }

    ConnectionManager_GetStatus(&g_gateway_snapshot.net_status);
    MQTT_Service_GetStats(&g_gateway_snapshot.mqtt_stats);
    Diagnostics_GetStats(&g_gateway_snapshot.diag_stats);
    TaskManager_GetStats(&g_gateway_snapshot.tm_stats);
    WatchdogService_GetStatus(&g_gateway_snapshot.wdg_status);
}

Gateway_Status_t GatewayApp_Init(void)
{
    memset(&g_gateway_snapshot, 0, sizeof(g_gateway_snapshot));
    g_sys_state = GW_SYS_BOOT;

    /* Tầng 1 & 2: Drivers/MCU & BSP */
    HAL_Init();
    if (System_Clock_HW_Init() != HAL_OK)
    {
        g_sys_state = GW_SYS_FAULT;
        return GW_ERR_INTERNAL;
    }

    (void)GPIO_HW_Init();
    BSP_LED_Init();
    BSP_Button_Init();

    /* Đọc & xóa cờ nguyên nhân Reset IWDG ngay lúc boot */
    g_boot_from_wdg = WatchdogService_WasResetByWatchdog();

    /* Khởi tạo Log USART1 */
    (void)Log_Init(LOG_LEVEL_DEBUG);
    Log_WriteRaw("\r\n================================================\r\n");
    LOG_I(GW_APP_LOG_TAG, "STM32F407 Gateway RTU -> MQTT | Booting 6 Layers");
    if (g_boot_from_wdg)
    {
        LOG_W(GW_APP_LOG_TAG, "Previous reset was triggered by IWDG Watchdog!");
    }

    /* Tầng 3 & 4: Diagnostics, Config, Storage, Modbus, MQTT Service */
    (void)Diagnostics_Init();

    if (g_boot_from_wdg)
    {
        Diag_ReportInput_t rep = {
            .source_module  = DIAG_SRC_SYSTEM_CTRL,
            .error_code     = (uint16_t)GW_ERR_INTERNAL,
            .severity       = DIAG_SEV_CRITICAL,
            .context_param1 = 1UL,
            .context_param2 = 0UL,
            .context_msg    = "Recovered from IWDG watchdog reset"
        };
        (void)Diagnostics_ReportError(&rep, NULL);
    }

    if ((ConfigService_Init()  != GW_OK) ||
        (StorageService_Init() != GW_OK) ||
        (ModbusMaster_Init()   != GW_OK) ||
        (ModbusService_Init()  != GW_OK) ||
        (ModbusService_Start() != GW_OK) ||
        (MQTT_Service_Init()   != GW_OK))
    {
        g_sys_state = GW_SYS_FAULT;
        BSP_LED_On(BSP_LED_1);
        BSP_LED_On(BSP_LED_4);
        LOG_E(GW_APP_LOG_TAG, "Core services init FAILED!");
        return GW_ERR_INTERNAL;
    }

    /* Tầng 6: FreeRTOS Mutex + ModbusTask + MqttTask + SystemTask */
    if ((TaskManager_Init()  != GW_OK) ||
        (MqttTask_Create()   != GW_OK) ||
        (SystemTask_Create() != GW_OK))
    {
        g_sys_state = GW_SYS_FAULT;
        BSP_LED_On(BSP_LED_1);
        BSP_LED_On(BSP_LED_4);
        LOG_E(GW_APP_LOG_TAG, "FreeRTOS tasks creation FAILED!");
        return GW_ERR_NO_MEMORY;
    }

    LOG_I(GW_APP_LOG_TAG, "All 6 layers initialized OK. Ready to start Scheduler.");
    return GW_OK;
}

void GatewayApp_Run(void)
{
    TaskManager_StartScheduler();

    /* Không bao giờ tới đây nếu Scheduler chạy thành công */
    g_sys_state = GW_SYS_FAULT;
    BSP_LED_On(BSP_LED_1);
    BSP_LED_On(BSP_LED_4);
    for (;;) { }
}

void GatewayApp_OnSchedulerStarted(void)
{
    /* Khởi tạo Ethernet LAN8720A + LwIP sau khi FreeRTOS Scheduler đã chạy */
    if (ConnectionManager_Init() != GW_OK)
    {
        LOG_E(GW_APP_LOG_TAG, "ConnectionManager_Init FAILED!");
    }

    uint32_t now_ms = HAL_GetTick();
    g_last_snapshot_ms    = now_ms;
    g_last_slow_toggle_ms = now_ms;
    g_last_fast_toggle_ms = now_ms;

    /* Kích hoạt IWDG Watchdog (6s) theo dõi Heartbeat của ModbusTask & MqttTask */
    (void)WatchdogService_Start(
        now_ms,
        ModbusTask_GetHeartbeat(),
        MqttTask_GetHeartbeat()
    );
}

void GatewayApp_Process(uint32_t now_ms)
{
    /* 1. Theo dõi Ethernet Link Up/Down */
    ConnectionManager_Process(now_ms);

    /* 2. Xử lý nút nhấn vật lý */
    GatewayApp_HandleButtons();

    /* 3. Giám sát Heartbeat & nạp lại Watchdog nếu các Task cốt lõi còn sống */
    WatchdogService_Process(
        now_ms,
        ModbusTask_GetHeartbeat(),
        MqttTask_GetHeartbeat()
    );

    /* 4. Đánh giá trạng thái toàn hệ thống & điều khiển 4 đèn LED */
    bool modbus_online = GatewayApp_CheckAllSlavesOnline();
    bool modbus_paused = (ModbusService_GetState() == MODULE_STATE_PAUSED);
    bool net_ready     = ConnectionManager_IsNetworkReady();
    bool mqtt_conn     = MQTT_Service_IsConnected();

    Diag_Stats_t diag_now;
    Diagnostics_GetStats(&diag_now);

    GatewayApp_EvaluateState(modbus_online, net_ready, mqtt_conn);
    GatewayApp_UpdateLEDs(
        now_ms,
        modbus_online,
        modbus_paused,
        net_ready,
        mqtt_conn,
        diag_now.total_pending_count
    );

    /* 5. Cập nhật Snapshot định kỳ mỗi 1 giây cho Live Expressions */
    if ((uint32_t)(now_ms - g_last_snapshot_ms) >= GW_SNAPSHOT_PERIOD_MS)
    {
        g_last_snapshot_ms = now_ms;
        GatewayApp_UpdateSnapshot(now_ms, modbus_online, modbus_paused);
    }
}

Gateway_SystemState_t GatewayApp_GetState(void)
{
    return g_sys_state;
}

void GatewayApp_GetSnapshot(Gateway_AppSnapshot_t *out_snapshot)
{
    if (out_snapshot == NULL)
    {
        return;
    }
    *out_snapshot = g_gateway_snapshot;
}

