/*
 * connection_manager.h
 *
 * Module Network Service: quản lý vòng đời Ethernet/LwIP, Link Up/Down và báo lỗi Diagnostics
 */
#ifndef INCLUDE_CONNECTION_MANAGER_H_
#define INCLUDE_CONNECTION_MANAGER_H_

#include "gateway_types.h"
#include "bsp_ethernet.h"
#include "network_port.h"

typedef struct
{
    Module_State_t      module_state;
    BSP_ETH_PhyInfo_t   phy_info;
    Net_InterfaceInfo_t net_info;
    EthernetIf_Stats_t  eth_stats;
    uint32_t            link_up_count;
    uint32_t            link_down_count;
} ConnectionManager_Status_t;

/* Khởi tạo tầng Network (LwIP + netif IP tĩnh). GỌI TRONG TASK FREERTOS */
Gateway_Status_t ConnectionManager_Init(void);

/* Vòng giám sát Link Up/Down định kỳ (non-blocking, gọi theo tick ms) */
void ConnectionManager_Process(uint32_t now_ms);

/* Kiểm tra Network đã sẵn sàng cho TCP / MQTT chưa */
bool ConnectionManager_IsNetworkReady(void);
Module_State_t ConnectionManager_GetState(void);
void ConnectionManager_GetStatus(ConnectionManager_Status_t *out_status);

#endif /* INCLUDE_CONNECTION_MANAGER_H_ */
