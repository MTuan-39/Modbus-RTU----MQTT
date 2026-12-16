/*
 * eth_hw.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef MCU_INC_ETH_HW_H_
#define MCU_INC_ETH_HW_H_

#include "stm32f4xx_hal.h"

/* Configure STM32F407 Ethernet RMII GPIO */
void ETH_HW_GPIO_Init(void);

/* Hardware reset LAN8720A through PD3 */
void ETH_HW_PHY_Reset(void);

#endif /* MCU_INC_ETH_HW_H_ */
