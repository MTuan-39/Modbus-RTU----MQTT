/*
 * spi1_config.h
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#ifndef SPI1_CONFIG_H_
#define SPI1_CONFIG_H_

#include "stm32f4xx_hal.h"

/* SPI peripheral */
#define SPI1_INSTANCE              SPI1

/* SPI GPIO */
#define SPI1_GPIO_PORT             GPIOB

#define SPI1_SCK_PIN               GPIO_PIN_3
#define SPI1_MISO_PIN              GPIO_PIN_4
#define SPI1_MOSI_PIN              GPIO_PIN_5

#define SPI1_GPIO_AF               GPIO_AF5_SPI1

/* SPI parameters */
#define SPI1_BAUDRATE_PRESCALER     SPI_BAUDRATEPRESCALER_16

#define SPI1_CLOCK_POLARITY        SPI_POLARITY_LOW
#define SPI1_CLOCK_PHASE           SPI_PHASE_1EDGE

#define SPI1_DATA_SIZE             SPI_DATASIZE_8BIT

/* Transfer timeout in milliseconds */
#define SPI1_TIMEOUT_MS            100U


#endif /* SPI1_CONFIG_H_ */
