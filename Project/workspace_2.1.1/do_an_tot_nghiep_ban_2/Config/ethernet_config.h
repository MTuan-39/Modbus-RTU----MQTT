/*
 * ethernet_config.h
 *
 * Cấu hình chân RMII, thanh ghi LAN8720A và thông số mạng tĩnh cho STM32F407
 */
#ifndef CONFIG_ETHERNET_CONFIG_H_
#define CONFIG_ETHERNET_CONFIG_H_

#include "stm32f4xx_hal.h"

/* =========================================================================
 * 1. Tùy chọn chân Hard Reset PHY (nRST)
 *    - Mini kit / Module không có chân nRST: đặt 0U (dùng Software Reset)
 *    - Mạch PCB thật có nối PD3 -> nRST:     đổi sang 1U
 * ========================================================================= */
#define ETH_USE_HW_RESET_PIN        0U
#define ETH_PHY_RST_GPIO_PORT       GPIOD
#define ETH_PHY_RST_GPIO_PIN        GPIO_PIN_3

/* =========================================================================
 * 2. Địa chỉ MAC & IP tĩnh (phương án cắm thẳng vào Laptop qua USB-Ethernet)
 *    - Laptop (USB-Ethernet): 192.168.10.1 / 255.255.255.0
 *    - STM32F407 Gateway:     192.168.10.100 / 255.255.255.0
 * ========================================================================= */
#define ETH_MAC_ADDR0               0x02U
#define ETH_MAC_ADDR1               0x00U
#define ETH_MAC_ADDR2               0x00U
#define ETH_MAC_ADDR3               0x40U
#define ETH_MAC_ADDR4               0x07U
#define ETH_MAC_ADDR5               0x01U

#define ETH_STATIC_IP_ADDR0         192U
#define ETH_STATIC_IP_ADDR1         168U
#define ETH_STATIC_IP_ADDR2         10U
#define ETH_STATIC_IP_ADDR3         100U

#define ETH_STATIC_NETMASK0         255U
#define ETH_STATIC_NETMASK1         255U
#define ETH_STATIC_NETMASK2         255U
#define ETH_STATIC_NETMASK3         0U

#define ETH_STATIC_GW_ADDR0         192U
#define ETH_STATIC_GW_ADDR1         168U
#define ETH_STATIC_GW_ADDR2         10U
#define ETH_STATIC_GW_ADDR3         1U

/* =========================================================================
 * 3. Định nghĩa thanh ghi chuẩn LAN8720A (SMI / MDIO)
 * ========================================================================= */
#define LAN8720_PHY_ID1_EXPECTED    0x0007U
#define LAN8720_PHY_ID2_MASK        0xFFF0U
#define LAN8720_PHY_ID2_EXPECTED    0xC0F0U   /* LAN8720A thường trả 0xC0F1 */

#define LAN8720_REG_BCR             0x00U     /* Basic Control Register */
#define LAN8720_REG_BSR             0x01U     /* Basic Status Register */
#define LAN8720_REG_ID1             0x02U     /* PHY Identifier 1 */
#define LAN8720_REG_ID2             0x03U     /* PHY Identifier 2 */
#define LAN8720_REG_SCSR            0x1FU     /* Special Control/Status Register */

#define LAN8720_BCR_SOFT_RESET      0x8000U
#define LAN8720_BCR_AUTONEGO_EN     0x1000U

#define LAN8720_BSR_LINK_STATUS     0x0004U
#define LAN8720_BSR_AUTONEGO_DONE   0x0020U

#define LAN8720_SCSR_SPEED_MASK     0x001CU
#define LAN8720_SCSR_10M_HALF       0x0004U
#define LAN8720_SCSR_10M_FULL       0x0014U
#define LAN8720_SCSR_100M_HALF      0x0008U
#define LAN8720_SCSR_100M_FULL      0x0018U

#define ETH_SMI_TIMEOUT_MS          50U
#define ETH_SOFT_RESET_TIMEOUT_MS   500U

/* =========================================================================
 * 4. Macro tương thích ngược cho eth_hw.c và bsp_lan8720a.c có sẵn trong project
 * ========================================================================= */
#define ETH_PHY_ADDRESS             0x01U
#define ETH_PHY_RST_PORT            ETH_PHY_RST_GPIO_PORT
#define ETH_PHY_RST_PIN             ETH_PHY_RST_GPIO_PIN
#define ETH_PHY_RESET_DELAY_MS      20U
#define ETH_PHY_STARTUP_MS          50U

#endif /* CONFIG_ETHERNET_CONFIG_H_ */
