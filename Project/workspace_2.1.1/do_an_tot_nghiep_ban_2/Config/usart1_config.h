/*
 * usart1_config.h
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#ifndef USART1_CONFIG_H_
#define USART1_CONFIG_H_

#include "stm32f4xx_hal.h"

/* USART1 configuration */
#define USART1_BAUDRATE         115200U

#define USART1_WORD_LENGTH      UART_WORDLENGTH_8B
#define USART1_STOP_BITS        UART_STOPBITS_1
#define USART1_PARITY           UART_PARITY_NONE

#define USART1_MODE             UART_MODE_TX_RX
#define USART1_HW_FLOW_CONTROL  UART_HWCONTROL_NONE

#define USART1_OVERSAMPLING     UART_OVERSAMPLING_16

/* GPIO configuration */
#define USART1_GPIO_PORT        GPIOA
#define USART1_TX_PIN           GPIO_PIN_9
#define USART1_RX_PIN           GPIO_PIN_10
#define USART1_GPIO_AF          GPIO_AF7_USART1

#define USART1_TIMEOUT_MS       100U

#endif /* USART1_CONFIG_H_ */
