/*
 * uart_hw.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef MCU_INC_UART_HW_H_
#define MCU_INC_UART_HW_H_

#include "stm32f4xx_hal.h"

/* Kiểm tra kết quả khởi tạo ngoại vi từ GPIO thành UART  */
HAL_StatusTypeDef UART_HW_Init( UART_HandleTypeDef *huart );

/* Kiểm tra trạng thái của UART khi truyền (đã truyền thành công, thất bại, đang truyền, quá thời gian truyền) */
HAL_StatusTypeDef UART_HW_Transmit(
    UART_HandleTypeDef *huart,
    const uint8_t *data,
    uint16_t size,
    uint32_t timeout
);

/* Kiểm tra trạng thái nhận của UART khi nhận (đã nhận thành công, thất bại, đang nhận, quá thời gian nhận) */
HAL_StatusTypeDef UART_HW_Receive(
    UART_HandleTypeDef *huart,
    uint8_t *data,
    uint16_t size,
    uint32_t timeout
);

#endif /* MCU_INC_UART_HW_H_ */
