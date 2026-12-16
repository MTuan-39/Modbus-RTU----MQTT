/*
 * uart_hw.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#include "uart_hw.h"

/* Dùng thông số trong cấu trúc huart để cấu hình phần cứng UART. */
HAL_StatusTypeDef UART_HW_Init(UART_HandleTypeDef *huart)
{
    if (huart == NULL) // hỏi xem huart có tồn tại ko
    {
        return HAL_ERROR;
    }

    return HAL_UART_Init(huart);
}

/* Truyền dữ liệu qua UART ở chế độ blocking */
HAL_StatusTypeDef UART_HW_Transmit(
    UART_HandleTypeDef *huart,
    const uint8_t *data,
    uint16_t size,
    uint32_t timeout
)
{
	if ((huart == NULL) ||
	        (data == NULL) ||
	        (size == 0U))
	    {
	        return HAL_ERROR;
	    }

	    return HAL_UART_Transmit(
	        huart,
	        (uint8_t *)data,
	        size,
	        timeout
	    );
}

/* Nhận dữ liệu qua UART ở chế độ Blocking */
HAL_StatusTypeDef UART_HW_Receive (
		UART_HandleTypeDef *huart,
		uint8_t *data,
		uint16_t size,
		uint32_t timeout
)
{
	if ((huart == NULL) ||
	        (data == NULL) ||
	        (size == 0U))
	    {
	        return HAL_ERROR;
	    }

	    return HAL_UART_Receive(
	        huart,
	        data,
	        size,
	        timeout
	    );
}
