/*
 * bsp_ethernet.h
 *
 * BSP tầng phần cứng cho Ethernet RMII + PHY LAN8720A trên STM32F407
 */
#ifndef BSP_INC_BSP_ETHERNET_H_
#define BSP_INC_BSP_ETHERNET_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    bool     initialized;
    uint8_t  phy_addr;       /* Địa chỉ PHY tự dò được (thường là 0 hoặc 1) */
    uint16_t phy_id1;        /* Kỳ vọng: 0x0007 */
    uint16_t phy_id2;        /* Kỳ vọng: 0xC0F1 */
    bool     link_up;        /* true: đã cắm cáp & thông tầng vật lý */
    uint16_t speed_mbps;     /* 10 hoặc 100 (0 nếu Link Down) */
    bool     full_duplex;    /* true: Full Duplex, false: Half Duplex */
} BSP_ETH_PhyInfo_t;

/* Khởi tạo GPIO RMII, clock ETH MAC, tự dò LAN8720A và thực hiện Software Reset */
HAL_StatusTypeDef BSP_ETH_InitPhy(BSP_ETH_PhyInfo_t *out_info);

/* Đọc / Ghi thanh ghi PHY qua giao tiếp SMI (MDIO/MDC) */
HAL_StatusTypeDef BSP_ETH_ReadPHY(uint8_t phy_addr, uint8_t reg_addr, uint16_t *out_val);
HAL_StatusTypeDef BSP_ETH_WritePHY(uint8_t phy_addr, uint8_t reg_addr, uint16_t val);

/* Cập nhật trạng thái Link, tốc độ và Duplex hiện tại */
HAL_StatusTypeDef BSP_ETH_UpdateLinkStatus(BSP_ETH_PhyInfo_t *out_info);

/* Trả về địa chỉ PHY đã dò thành công (0xFF nếu chưa khởi tạo) */
uint8_t BSP_ETH_GetPhyAddress(void);

#endif /* BSP_INC_BSP_ETHERNET_H_ */
