/*
 * w25qxx_config.h
 *
 *  Created on: Oct 12, 2026
 *      Author: Admin
 */

#ifndef W25QXX_CONFIG_H_
#define W25QXX_CONFIG_H_

#include "stm32f4xx_hal.h"

/* Chip Select */
// Nhớ đổi sang khi chuyển từ test sang PCB thật là PA4
#define W25QXX_CS_GPIO_PORT         GPIOB
#define W25QXX_CS_PIN               GPIO_PIN_0

/* W25Q32 memory geometry */
#define W25QXX_FLASH_SIZE           (4UL * 1024UL * 1024UL)
#define W25QXX_PAGE_SIZE            256U
#define W25QXX_SECTOR_SIZE          4096U

/* Standard SPI commands */
#define W25QXX_CMD_WRITE_ENABLE     0x06U
#define W25QXX_CMD_WRITE_DISABLE    0x04U
#define W25QXX_CMD_READ_STATUS1     0x05U
#define W25QXX_CMD_READ_DATA        0x03U
#define W25QXX_CMD_PAGE_PROGRAM     0x02U
#define W25QXX_CMD_SECTOR_ERASE     0x20U
#define W25QXX_CMD_JEDEC_ID         0x9FU

/* Status Register-1 bits */
#define W25QXX_STATUS_BUSY          0x01U
#define W25QXX_STATUS_WEL           0x02U

/* Timeouts in milliseconds */
#define W25QXX_SPI_TIMEOUT_MS       100U
#define W25QXX_PROGRAM_TIMEOUT_MS   10U
#define W25QXX_ERASE_TIMEOUT_MS     1000U


#endif /* W25QXX_CONFIG_H_ */
