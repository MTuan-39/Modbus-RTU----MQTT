/*
 * bsp_w25qxx.h
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_W25QXX_H_
#define INC_BSP_W25QXX_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* JEDEC identification */
typedef struct
{
    uint8_t manufacturer_id;
    uint8_t memory_type;
    uint8_t capacity_id;
} W25QXX_JEDEC_ID_t;

/* Initialize W25Q32 */
HAL_StatusTypeDef BSP_W25QXX_Init(void);

/* Read JEDEC ID */
HAL_StatusTypeDef BSP_W25QXX_ReadID(
    W25QXX_JEDEC_ID_t *id
);

/* Read Status Register-1 */
HAL_StatusTypeDef BSP_W25QXX_ReadStatus(
    uint8_t *status
);

/* Enable write operations */
HAL_StatusTypeDef BSP_W25QXX_WriteEnable(void);

/* Wait until Flash is ready */
HAL_StatusTypeDef BSP_W25QXX_WaitReady(
    uint32_t timeout
);

/* Read arbitrary-length data */
HAL_StatusTypeDef BSP_W25QXX_Read(
    uint32_t address,
    uint8_t *data,
    uint32_t size
);

/* Program data within one page */
HAL_StatusTypeDef BSP_W25QXX_WritePage(
    uint32_t address,
    const uint8_t *data,
    uint16_t size
);

/* Write across multiple pages */
HAL_StatusTypeDef BSP_W25QXX_Write(
    uint32_t address,
    const uint8_t *data,
    uint32_t size
);

/* Erase a 4 KB sector */
HAL_StatusTypeDef BSP_W25QXX_EraseSector(
    uint32_t address
);

#endif /* INC_BSP_W25QXX_H_ */
