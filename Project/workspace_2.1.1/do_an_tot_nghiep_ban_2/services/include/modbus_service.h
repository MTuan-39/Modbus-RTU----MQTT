/*
 * modbus_service.h
 *
 * Module Modbus Polling: lập lịch truy vấn, Retry và quản lý trạng thái Slave
 */
#ifndef INCLUDE_MODBUS_SERVICE_H_
#define INCLUDE_MODBUS_SERVICE_H_

#include "gateway_types.h"
#include "modbus_types.h"

/* Trạng thái kết nối runtime của từng Slave */
typedef enum
{
    MODBUS_SLAVE_UNKNOWN = 0,
    MODBUS_SLAVE_ONLINE,
    MODBUS_SLAVE_RETRYING,
    MODBUS_SLAVE_OFFLINE
} Modbus_SlaveState_t;

/* Thông tin runtime & thống kê của 1 Slave (phục vụ giám sát/Diagnostics) */
typedef struct
{
    uint8_t             slave_id;
    bool                enabled;
    Modbus_SlaveState_t state;
    Modbus_Status_t     last_modbus_err;
    Gateway_Status_t    last_mapping_err;
    uint8_t             retry_count;        /* Số lần lỗi liên tiếp trong chu kỳ hiện tại */
    uint32_t            next_poll_ms;       /* Thời điểm truy vấn kế tiếp */
    uint32_t            last_ok_ms;         /* Thời điểm đọc thành công gần nhất */
    uint32_t            ok_count;           /* Tổng số lần đọc & lưu RAM thành công */
    uint32_t            fail_count;         /* Tổng số lần giao dịch thất bại */
    uint32_t            retry_total;        /* Tổng số lần đã thực hiện Retry */
    uint32_t            offline_count;      /* Số lần chuyển sang trạng thái Offline */
} Modbus_SlaveRuntime_t;

/* Khởi tạo bảng runtime từ ConfigService */
Gateway_Status_t ModbusService_Init(void);

/* Tín hiệu điều khiển vòng đời từ System Controller */
Gateway_Status_t ModbusService_Start(void);
Gateway_Status_t ModbusService_Stop(void);
Gateway_Status_t ModbusService_Pause(void);
Gateway_Status_t ModbusService_Resume(void);

/* Vòng xử lý lập lịch Polling non-blocking (gọi định kỳ theo tick ms) */
void ModbusService_Process(uint32_t now_ms);

/* Truy xuất trạng thái module và trạng thái từng Slave */
Module_State_t ModbusService_GetState(void);
uint8_t ModbusService_GetSlaveCount(void);
Gateway_Status_t ModbusService_GetSlaveRuntime(
    uint8_t slave_id,
    Modbus_SlaveRuntime_t *out_rt
);
Gateway_Status_t ModbusService_GetSlaveRuntimeByIndex(
    uint8_t index,
    Modbus_SlaveRuntime_t *out_rt
);

#endif /* INCLUDE_MODBUS_SERVICE_H_ */
