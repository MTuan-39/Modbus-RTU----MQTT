/*
 * LAN8720A.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */


#include "bsp_lan8720a.h"
#include "ethernet_config.h"

HAL_StatusTypeDef BSP_LAN8720_ReadID(
    ETH_HandleTypeDef *heth,
    LAN8720_InfoTypeDef *info
)
{
    uint32_t value = 0U;

    if ((heth == NULL) || (info == NULL))
    {
        return HAL_ERROR;
    }

    if (HAL_ETH_ReadPHYRegister(
            heth,
            ETH_PHY_ADDRESS,
            LAN8720_PHYID1_REG,
            &value) != HAL_OK)
    {
        return HAL_ERROR;
    }

    info->phy_id1 = (uint16_t)value;

    if (HAL_ETH_ReadPHYRegister(
            heth,
            ETH_PHY_ADDRESS,
            LAN8720_PHYID2_REG,
            &value) != HAL_OK)
    {
        return HAL_ERROR;
    }

    info->phy_id2 = (uint16_t)value;

    return HAL_OK;
}

HAL_StatusTypeDef BSP_LAN8720_GetLink(
    ETH_HandleTypeDef *heth,
    uint8_t *link_up
)
{
    uint32_t status = 0U;

    if ((heth == NULL) || (link_up == NULL))
    {
        return HAL_ERROR;
    }

    *link_up = 0U;

    /* First read clears latched-low link state */
    if (HAL_ETH_ReadPHYRegister(
            heth,
            ETH_PHY_ADDRESS,
            LAN8720_BMSR_REG,
            &status) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* Second read obtains current link state */
    if (HAL_ETH_ReadPHYRegister(
            heth,
            ETH_PHY_ADDRESS,
            LAN8720_BMSR_REG,
            &status) != HAL_OK)
    {
        return HAL_ERROR;
    }

    *link_up =
        ((status & LAN8720_LINK_STATUS) != 0U)
        ? 1U : 0U;

    return HAL_OK;
}

