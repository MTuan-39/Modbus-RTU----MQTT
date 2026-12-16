/*
 * modbus_master.h
 *
 * Thực hiện giao dịch Modbus RTU đơn lẻ qua BSP USART2 (RS-485)
 */
#ifndef MODBUS_MODBUS_MASTER_H_
#define MODBUS_MODBUS_MASTER_H_

#include "modbus_types.h"
#include "config_service.h"

/* Khởi tạo tầng Modbus Master (gọi BSP_USART2_Init) */
Gateway_Status_t ModbusMaster_Init(void);

/* Kiểm tra bus Modbus Master có đang bận giao dịch không */
bool ModbusMaster_IsBusy(void);

/* Thực hiện 1 giao dịch đọc thanh ghi theo Transaction Config */
Modbus_Status_t ModbusMaster_ExecuteRead(
    const Modbus_TransactionConfig_t *tx_cfg,
    Modbus_TransactionResult_t *out_result
);

#endif /* MODBUS_MODBUS_MASTER_H_ */

