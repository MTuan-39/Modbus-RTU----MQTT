/*
 * eth_hw.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */


#include "eth_hw.h"
#include "ethernet_config.h"

void ETH_HW_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clocks */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();

    /* Select RMII interface */
    SYSCFG->PMC |= SYSCFG_PMC_MII_RMII_SEL;

    /* PA1: REF_CLK
       PA2: MDIO
       PA7: CRS_DV */
    GPIO_InitStruct.Pin =
        GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_7;

    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF11_ETH;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PB11: TX_EN
       PB12: TXD0
       PB13: TXD1 */
    GPIO_InitStruct.Pin =
        GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* PC1: MDC
       PC4: RXD0
       PC5: RXD1 */
    GPIO_InitStruct.Pin =
        GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5;

    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* PD3: LAN8720A Reset */
    HAL_GPIO_WritePin(
        ETH_PHY_RST_PORT,
        ETH_PHY_RST_PIN,
        GPIO_PIN_RESET
    );

    GPIO_InitStruct.Pin = ETH_PHY_RST_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(ETH_PHY_RST_PORT, &GPIO_InitStruct);
}

void ETH_HW_PHY_Reset(void)
{
    HAL_GPIO_WritePin(
        ETH_PHY_RST_PORT,
        ETH_PHY_RST_PIN,
        GPIO_PIN_RESET
    );

    HAL_Delay(ETH_PHY_RESET_DELAY_MS);

    HAL_GPIO_WritePin(
        ETH_PHY_RST_PORT,
        ETH_PHY_RST_PIN,
        GPIO_PIN_SET
    );

    HAL_Delay(ETH_PHY_STARTUP_MS);
}

