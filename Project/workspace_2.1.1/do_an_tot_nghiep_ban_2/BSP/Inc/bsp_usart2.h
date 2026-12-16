/*
 * bsp_uart2.h
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_USART2_H_
#define INC_BSP_USART2_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* BSP_USART2_Init () để khởi tạo phần cứng */
/* HAL_StatusTypeDef là biến kiểu struct để kiểm tra trạng thái khởi tạo
 * typedef enum
 * {
 * HAL_OK = 0x00U, đã khởi tạo thành công và trả về 0
 * HAL_ERROR = 0x01U, khởi tạo không thành công và trả về 1
 * HAL_BUSY = 0x02U, đang khởi tạo và trả về 2
 * HAL_TIMEOUT = 0x03U quá thời gian khởi tạo mà chưa khởi tạo xong trả về 3
 * } HAL_StatusTypeDef
 */
HAL_StatusTypeDef BSP_USART2_Init (void);

/* Trạng thái truyền dữ liệu UART qua RS485 */
HAL_StatusTypeDef BSP_USART2_Transmit(
    const uint8_t *data,
    uint16_t size,
    uint32_t timeout
);

/* Trạng thái nhận dữ liệu UART qua RS485 */
HAL_StatusTypeDef BSP_USART2_Receive(
    uint8_t *data,
    uint16_t size,
    uint32_t timeout
);

/* Cung cấp khả năng truy cập handle cho các module tích hợp HAl khi cần.
 * Chú ý: Khi sử dụng lâu dài nên ưu tiên API BSP độc lập HAL hơn là để Middleware sử dụng handle trực tiếp.
 */
UART_HandleTypeDef *BSP_USART2_GetHandle (void);

// Dọn rác các cờ báo
/* Xóa cờ lỗi UART (ORE/FE/NE/PE) và xả byte rác còn sót trong thanh ghi DR */
void BSP_USART2_FlushRx(void);

#endif /* INC_BSP_USART2_H_ */
