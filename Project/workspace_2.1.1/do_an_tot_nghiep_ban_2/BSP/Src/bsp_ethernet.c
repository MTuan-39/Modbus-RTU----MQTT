/*
 * ETHERNET.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * bsp_ethernet.c
 */
#include "bsp_ethernet.h"
#include "ethernet_config.h"
#include <string.h>

static BSP_ETH_PhyInfo_t g_phy_info = {0};

static void BSP_ETH_GPIO_RMII_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    gpio.Mode      = GPIO_MODE_AF_PP;
    gpio.Pull      = GPIO_NOPULL;
    gpio.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.Alternate = GPIO_AF11_ETH;

    /* PA1: REF_CLK, PA2: MDIO, PA7: CRS_DV */
    gpio.Pin = GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_7;
    HAL_GPIO_Init(GPIOA, &gpio);

    /* PB11: TX_EN, PB12: TXD0, PB13: TXD1 */
    gpio.Pin = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    HAL_GPIO_Init(GPIOB, &gpio);

    /* PC1: MDC, PC4: RXD0, PC5: RXD1 */
    gpio.Pin = GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5;
    HAL_GPIO_Init(GPIOC, &gpio);

#if (ETH_USE_HW_RESET_PIN == 1U)
    __HAL_RCC_GPIOD_CLK_ENABLE();
    gpio.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio.Pull      = GPIO_NOPULL;
    gpio.Speed     = GPIO_SPEED_FREQ_LOW;
    gpio.Alternate = 0U;
    gpio.Pin       = ETH_PHY_RST_GPIO_PIN;
    HAL_GPIO_Init(ETH_PHY_RST_GPIO_PORT, &gpio);

    HAL_GPIO_WritePin(ETH_PHY_RST_GPIO_PORT, ETH_PHY_RST_GPIO_PIN, GPIO_PIN_RESET);
    HAL_Delay(20U);
    HAL_GPIO_WritePin(ETH_PHY_RST_GPIO_PORT, ETH_PHY_RST_GPIO_PIN, GPIO_PIN_SET);
    HAL_Delay(50U);
#endif
}

static void BSP_ETH_MAC_ClockRMII_Init(void)
{
    /* Chọn chế độ RMII trong SYSCFG trước khi reset/bật Ethernet MAC */
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    SYSCFG->PMC |= SYSCFG_PMC_MII_RMII_SEL;

    __HAL_RCC_ETH_CLK_ENABLE();

    /* Force reset để MAC chốt chế độ RMII sạch sẽ */
    __HAL_RCC_ETHMAC_FORCE_RESET();
    for (volatile uint32_t i = 0U; i < 1000U; i++) { __NOP(); }
    __HAL_RCC_ETHMAC_RELEASE_RESET();
}

HAL_StatusTypeDef BSP_ETH_ReadPHY(uint8_t phy_addr, uint8_t reg_addr, uint16_t *out_val)
{
    if (out_val == NULL)
    {
        return HAL_ERROR;
    }

    uint32_t start = HAL_GetTick();
    while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U)
    {
        if ((HAL_GetTick() - start) > ETH_SMI_TIMEOUT_MS)
        {
            return HAL_TIMEOUT;
        }
    }

    /* HCLK = 168 MHz -> chọn bộ chia CR_Div102 (~1.65 MHz, chuẩn IEEE <= 2.5 MHz) */
    uint32_t reg_cfg = (((uint32_t)(phy_addr & 0x1FU)) << 11U) |
                       (((uint32_t)(reg_addr & 0x1FU)) << 6U)  |
                       ETH_MACMIIAR_CR_Div102 |
                       ETH_MACMIIAR_MB;

    ETH->MACMIIAR = reg_cfg;

    start = HAL_GetTick();
    while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U)
    {
        if ((HAL_GetTick() - start) > ETH_SMI_TIMEOUT_MS)
        {
            return HAL_TIMEOUT;
        }
    }

    *out_val = (uint16_t)(ETH->MACMIIDR & 0xFFFFU);
    return HAL_OK;
}

HAL_StatusTypeDef BSP_ETH_WritePHY(uint8_t phy_addr, uint8_t reg_addr, uint16_t val)
{
    uint32_t start = HAL_GetTick();
    while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U)
    {
        if ((HAL_GetTick() - start) > ETH_SMI_TIMEOUT_MS)
        {
            return HAL_TIMEOUT;
        }
    }

    ETH->MACMIIDR = (uint32_t)val;

    uint32_t reg_cfg = (((uint32_t)(phy_addr & 0x1FU)) << 11U) |
                       (((uint32_t)(reg_addr & 0x1FU)) << 6U)  |
                       ETH_MACMIIAR_CR_Div102 |
                       ETH_MACMIIAR_MW |
                       ETH_MACMIIAR_MB;

    ETH->MACMIIAR = reg_cfg;

    start = HAL_GetTick();
    while ((ETH->MACMIIAR & ETH_MACMIIAR_MB) != 0U)
    {
        if ((HAL_GetTick() - start) > ETH_SMI_TIMEOUT_MS)
        {
            return HAL_TIMEOUT;
        }
    }

    return HAL_OK;
}

HAL_StatusTypeDef BSP_ETH_InitPhy(BSP_ETH_PhyInfo_t *out_info)
{
    memset(&g_phy_info, 0, sizeof(g_phy_info));
    g_phy_info.phy_addr = 0xFFU;

    BSP_ETH_GPIO_RMII_Init();
    BSP_ETH_MAC_ClockRMII_Init();

    /* Quét địa chỉ PHY 0..31 để tìm LAN8720A (module thực tế thường là 0 hoặc 1) */
    uint8_t found_addr = 0xFFU;
    uint16_t id1 = 0U;
    uint16_t id2 = 0U;

    for (uint8_t addr = 0U; addr < 32U; addr++)
    {
        if ((BSP_ETH_ReadPHY(addr, LAN8720_REG_ID1, &id1) == HAL_OK) &&
            (BSP_ETH_ReadPHY(addr, LAN8720_REG_ID2, &id2) == HAL_OK))
        {
            if ((id1 == LAN8720_PHY_ID1_EXPECTED) &&
                ((id2 & LAN8720_PHY_ID2_MASK) == LAN8720_PHY_ID2_EXPECTED))
            {
                found_addr = addr;
                break;
            }
        }
    }

    if (found_addr == 0xFFU)
    {
        return HAL_ERROR;
    }

    /* Software Reset vì module không có chân nRST */
    if (BSP_ETH_WritePHY(found_addr, LAN8720_REG_BCR, LAN8720_BCR_SOFT_RESET) != HAL_OK)
    {
        return HAL_ERROR;
    }

    uint32_t start = HAL_GetTick();
    uint16_t bcr = LAN8720_BCR_SOFT_RESET;
    while ((bcr & LAN8720_BCR_SOFT_RESET) != 0U)
    {
        if (BSP_ETH_ReadPHY(found_addr, LAN8720_REG_BCR, &bcr) != HAL_OK)
        {
            return HAL_ERROR;
        }
        if ((HAL_GetTick() - start) > ETH_SOFT_RESET_TIMEOUT_MS)
        {
            return HAL_TIMEOUT;
        }
    }

    /* Đảm bảo bật Auto-Negotiation */
    (void)BSP_ETH_WritePHY(found_addr, LAN8720_REG_BCR, LAN8720_BCR_AUTONEGO_EN);

    g_phy_info.initialized = true;
    g_phy_info.phy_addr    = found_addr;
    g_phy_info.phy_id1     = id1;
    g_phy_info.phy_id2     = id2;

    (void)BSP_ETH_UpdateLinkStatus(NULL);

    if (out_info != NULL)
    {
        *out_info = g_phy_info;
    }

    return HAL_OK;
}

HAL_StatusTypeDef BSP_ETH_UpdateLinkStatus(BSP_ETH_PhyInfo_t *out_info)
{
    if (!g_phy_info.initialized)
    {
        return HAL_ERROR;
    }

    uint16_t bsr  = 0U;
    uint16_t scsr = 0U;

    /* Bit Link Status của BSR là Latch-Low -> đọc 2 lần để lấy trạng thái thực tế */
    if (BSP_ETH_ReadPHY(g_phy_info.phy_addr, LAN8720_REG_BSR, &bsr) != HAL_OK)
    {
        return HAL_ERROR;
    }
    if (BSP_ETH_ReadPHY(g_phy_info.phy_addr, LAN8720_REG_BSR, &bsr) != HAL_OK)
    {
        return HAL_ERROR;
    }

    g_phy_info.link_up = ((bsr & LAN8720_BSR_LINK_STATUS) != 0U);

    if (g_phy_info.link_up)
    {
        if (BSP_ETH_ReadPHY(g_phy_info.phy_addr, LAN8720_REG_SCSR, &scsr) == HAL_OK)
        {
            switch (scsr & LAN8720_SCSR_SPEED_MASK)
            {
                case LAN8720_SCSR_100M_FULL:
                    g_phy_info.speed_mbps  = 100U;
                    g_phy_info.full_duplex = true;
                    break;
                case LAN8720_SCSR_100M_HALF:
                    g_phy_info.speed_mbps  = 100U;
                    g_phy_info.full_duplex = false;
                    break;
                case LAN8720_SCSR_10M_FULL:
                    g_phy_info.speed_mbps  = 10U;
                    g_phy_info.full_duplex = true;
                    break;
                case LAN8720_SCSR_10M_HALF:
                    g_phy_info.speed_mbps  = 10U;
                    g_phy_info.full_duplex = false;
                    break;
                default:
                    g_phy_info.speed_mbps  = 0U;
                    g_phy_info.full_duplex = false;
                    break;
            }
        }
    }
    else
    {
        g_phy_info.speed_mbps  = 0U;
        g_phy_info.full_duplex = false;
    }

    if (out_info != NULL)
    {
        *out_info = g_phy_info;
    }

    return HAL_OK;
}

uint8_t BSP_ETH_GetPhyAddress(void)
{
    return g_phy_info.phy_addr;
}

