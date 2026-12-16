/*
 * LAN8720A.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef INC_BSP_LAN8720A_H_
#define INC_BSP_LAN8720A_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Standard IEEE PHY registers */
#define LAN8720_BMCR_REG       0x00U
#define LAN8720_BMSR_REG       0x01U
#define LAN8720_PHYID1_REG     0x02U
#define LAN8720_PHYID2_REG     0x03U

/* Basic Status Register bit */
#define LAN8720_LINK_STATUS    (1U << 2)

/* PHY identification structure */
typedef struct
{
    uint16_t phy_id1;
    uint16_t phy_id2;
} LAN8720_InfoTypeDef;

HAL_StatusTypeDef BSP_LAN8720_ReadID(
    ETH_HandleTypeDef *heth,
    LAN8720_InfoTypeDef *info
);

HAL_StatusTypeDef BSP_LAN8720_GetLink(
    ETH_HandleTypeDef *heth,
    uint8_t *link_up
);

#endif /* INC_BSP_LAN8720A_H_ */
