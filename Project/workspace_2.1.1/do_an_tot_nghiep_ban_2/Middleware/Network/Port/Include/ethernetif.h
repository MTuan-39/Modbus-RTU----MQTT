/*
 * ethernetif.h
 *
 * Giao diện kết nối LwIP netif <-> STM32F407 ETH MAC DMA + LAN8720A
 */
#ifndef NETWORK_PORT_INCLUDE_ETHERNETIF_H_
#define NETWORK_PORT_INCLUDE_ETHERNETIF_H_

#include "lwip/err.h"
#include "lwip/netif.h"
#include "bsp_ethernet.h"
#include <stdint.h>

/* Callback khởi tạo netif truyền vào netif_add() */
err_t ethernetif_init(struct netif *netif);

/* Đồng bộ tốc độ / Duplex của ETH MAC và trạng thái Link với LwIP (gọi trong ngữ cảnh tcpip hoặc đã khóa) */
void ethernetif_apply_link_state(struct netif *netif, const BSP_ETH_PhyInfo_t *phy_info);

/* Thống kê bộ đếm gói tin & ngắt để soi trên Live Expressions */
typedef struct
{
    uint32_t rx_irq_count;
    uint32_t rx_packet_count;
    uint32_t tx_packet_count;
    uint32_t tx_error_count;
    uint32_t rx_alloc_fail_count;
} EthernetIf_Stats_t;

void ethernetif_get_stats(EthernetIf_Stats_t *out_stats);

#endif /* NETWORK_PORT_INCLUDE_ETHERNETIF_H_ */
