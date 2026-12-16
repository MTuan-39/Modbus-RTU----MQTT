/*
 * uart2_config.h
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

#ifndef USART2_CONFIG_H_
#define USART2_CONFIG_H_

// cấu hình thông số của USART2
#define USART2_BAUDRATE  9600U
#define USART2_WORD_LENGTH UART_WORDLENGTH_8B
#define USART2_STOP_BITS UART_STOPBITS_1
#define USART2_PARITY UART_PARITY_NONE
#define USART2_OVERSAMPLING UART_OVERSAMPLING_16

// Cấu hình thông số kết nối RS485
#define USART2_GPIO_PORT      GPIOD
#define USART2_TX_PIN         GPIO_PIN_5
#define USART2_RX_PIN         GPIO_PIN_6
#define USART2_DERE_PIN       GPIO_PIN_4
#define USART2_GPIO_AF        GPIO_AF7_USART2

#endif /* USART2_CONFIG_H_ */
