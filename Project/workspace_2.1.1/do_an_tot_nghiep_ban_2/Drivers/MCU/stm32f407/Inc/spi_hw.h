/*
 * spi_hw.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef MCU_INC_SPI_HW_H_
#define MCU_INC_SPI_HW_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Initialize SPI1 and GPIO */
HAL_StatusTypeDef SPI_HW_Init(void);

/* Transmit data */
HAL_StatusTypeDef SPI_HW_Transmit(
    const uint8_t *tx_data,
    uint16_t size,
    uint32_t timeout
);

/* Receive data */
HAL_StatusTypeDef SPI_HW_Receive(
    uint8_t *rx_data,
    uint16_t size,
    uint32_t timeout
);

/* Full-duplex transfer */
HAL_StatusTypeDef SPI_HW_TransmitReceive(
    const uint8_t *tx_data,
    uint8_t *rx_data,
    uint16_t size,
    uint32_t timeout
);

#endif /* MCU_INC_SPI_HW_H_ */
