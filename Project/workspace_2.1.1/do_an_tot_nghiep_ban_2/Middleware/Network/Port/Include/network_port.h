/*
 * network_port.h
 *
 * Giao diện tầng Port Network: quản lý LwIP netif (IP tĩnh) và luồng byte TCP
 */
#ifndef NETWORK_PORT_INCLUDE_NETWORK_PORT_H_
#define NETWORK_PORT_INCLUDE_NETWORK_PORT_H_

#include "gateway_types.h"
#include "bsp_ethernet.h"
#include "ethernetif.h"

/* Handle kết nối TCP đơn giản cho tầng trên (Test TCP & MQTT Client) */
typedef struct
{
    int  sock_fd;
    bool connected;
} Net_TcpSocket_t;

/* Thông tin tổng hợp của giao diện mạng LwIP */
typedef struct
{
    bool     initialized;
    bool     link_up;
    bool     netif_up;
    uint8_t  ip[4];
    uint8_t  netmask[4];
    uint8_t  gateway[4];
} Net_InterfaceInfo_t;

/* Khởi tạo LwIP tcpip_thread + netif IP tĩnh (GỌI SAU KHI FREERTOS SCHEDULER ĐÃ CHẠY) */
Gateway_Status_t NetworkPort_Init(void);

/* Đẩy trạng thái Link PHY mới vào tcpip_thread để cập nhật MAC & LwIP netif */
Gateway_Status_t NetworkPort_ApplyLinkState(const BSP_ETH_PhyInfo_t *phy_info);

/* Kiểm tra giao diện mạng đã sẵn sàng gửi/nhận IP chưa */
bool NetworkPort_IsReady(void);
void NetworkPort_GetInterfaceInfo(Net_InterfaceInfo_t *out_info);
void NetworkPort_GetEthStats(EthernetIf_Stats_t *out_stats);

/* =========================================================================
 * API TCP Client (Byte-stream thuần, không phân tích giao thức ứng dụng)
 * ========================================================================= */
void             NetworkPort_TcpInit(Net_TcpSocket_t *tcp);
Gateway_Status_t NetworkPort_TcpConnect(Net_TcpSocket_t *tcp, const char *ip_str,
                                        uint16_t port, uint32_t timeout_ms);
Gateway_Status_t NetworkPort_TcpSend(Net_TcpSocket_t *tcp, const uint8_t *data,
                                     uint16_t len, uint16_t *out_sent, uint32_t timeout_ms);
Gateway_Status_t NetworkPort_TcpRecv(Net_TcpSocket_t *tcp, uint8_t *buf,
                                     uint16_t max_len, uint16_t *out_recv, uint32_t timeout_ms);
void             NetworkPort_TcpClose(Net_TcpSocket_t *tcp);
bool             NetworkPort_TcpIsConnected(const Net_TcpSocket_t *tcp);

#endif /* NETWORK_PORT_INCLUDE_NETWORK_PORT_H_ */
