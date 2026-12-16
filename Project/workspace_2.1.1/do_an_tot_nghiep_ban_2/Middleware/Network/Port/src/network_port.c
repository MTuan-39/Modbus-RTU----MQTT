/*
 * network_port.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * network_port.c
 */
#include "network_port.h"
#include "ethernet_config.h"
#include "ethernetif.h"

#include "FreeRTOS.h"
#include "semphr.h"

#include "lwip/tcpip.h"
#include "lwip/netif.h"
#include "lwip/ip4_addr.h"
#include "lwip/sockets.h"
#include "lwip/inet.h"

#include <string.h>

static struct netif       g_netif;
static bool               g_net_port_ready = false;
static BSP_ETH_PhyInfo_t  g_pending_phy_info;

static void NetworkPort_TcpipInitDone(void *arg)
{
    SemaphoreHandle_t done_sem = (SemaphoreHandle_t)arg;

    ip4_addr_t ipaddr;
    ip4_addr_t netmask;
    ip4_addr_t gw;

    IP4_ADDR(&ipaddr,  ETH_STATIC_IP_ADDR0, ETH_STATIC_IP_ADDR1,
                       ETH_STATIC_IP_ADDR2, ETH_STATIC_IP_ADDR3);
    IP4_ADDR(&netmask, ETH_STATIC_NETMASK0, ETH_STATIC_NETMASK1,
                       ETH_STATIC_NETMASK2, ETH_STATIC_NETMASK3);
    IP4_ADDR(&gw,      ETH_STATIC_GW_ADDR0, ETH_STATIC_GW_ADDR1,
                       ETH_STATIC_GW_ADDR2, ETH_STATIC_GW_ADDR3);

    netif_add(&g_netif, &ipaddr, &netmask, &gw, NULL, ethernetif_init, tcpip_input);
    netif_set_default(&g_netif);
    netif_set_up(&g_netif);

    g_net_port_ready = true;

    if (done_sem != NULL)
    {
        (void)xSemaphoreGive(done_sem);
    }
}

static void NetworkPort_LinkCallback(void *arg)
{
    const BSP_ETH_PhyInfo_t *phy_info = (const BSP_ETH_PhyInfo_t *)arg;
    if (g_net_port_ready && (phy_info != NULL))
    {
        ethernetif_apply_link_state(&g_netif, phy_info);
    }
}

Gateway_Status_t NetworkPort_Init(void)
{
    if (g_net_port_ready)
    {
        return GW_OK;
    }

    SemaphoreHandle_t init_sem = xSemaphoreCreateBinary();
    if (init_sem == NULL)
    {
        return GW_ERR_NO_MEMORY;
    }

    tcpip_init(NetworkPort_TcpipInitDone, init_sem);

    if (xSemaphoreTake(init_sem, pdMS_TO_TICKS(3000U)) != pdTRUE)
    {
        vSemaphoreDelete(init_sem);
        return GW_ERR_TIMEOUT;
    }

    vSemaphoreDelete(init_sem);
    return GW_OK;
}

Gateway_Status_t NetworkPort_ApplyLinkState(const BSP_ETH_PhyInfo_t *phy_info)
{
    if ((!g_net_port_ready) || (phy_info == NULL))
    {
        return GW_ERR_NETWORK;
    }

    g_pending_phy_info = *phy_info;

    if (tcpip_callback(NetworkPort_LinkCallback, &g_pending_phy_info) != ERR_OK)
    {
        return GW_ERR_BUSY;
    }

    return GW_OK;
}

bool NetworkPort_IsReady(void)
{
    if (!g_net_port_ready)
    {
        return false;
    }
    return (netif_is_up(&g_netif) && netif_is_link_up(&g_netif));
}

void NetworkPort_GetInterfaceInfo(Net_InterfaceInfo_t *out_info)
{
    if (out_info == NULL)
    {
        return;
    }

    memset(out_info, 0, sizeof(*out_info));
    out_info->initialized = g_net_port_ready;

    if (g_net_port_ready)
    {
        out_info->netif_up = (netif_is_up(&g_netif) != 0U);
        out_info->link_up  = (netif_is_link_up(&g_netif) != 0U);

        uint32_t ip = ip4_addr_get_u32(netif_ip4_addr(&g_netif));
        uint32_t nm = ip4_addr_get_u32(netif_ip4_netmask(&g_netif));
        uint32_t gw = ip4_addr_get_u32(netif_ip4_gw(&g_netif));

        out_info->ip[0]      = (uint8_t)(ip & 0xFFU);
        out_info->ip[1]      = (uint8_t)((ip >> 8U) & 0xFFU);
        out_info->ip[2]      = (uint8_t)((ip >> 16U) & 0xFFU);
        out_info->ip[3]      = (uint8_t)((ip >> 24U) & 0xFFU);

        out_info->netmask[0] = (uint8_t)(nm & 0xFFU);
        out_info->netmask[1] = (uint8_t)((nm >> 8U) & 0xFFU);
        out_info->netmask[2] = (uint8_t)((nm >> 16U) & 0xFFU);
        out_info->netmask[3] = (uint8_t)((nm >> 24U) & 0xFFU);

        out_info->gateway[0] = (uint8_t)(gw & 0xFFU);
        out_info->gateway[1] = (uint8_t)((gw >> 8U) & 0xFFU);
        out_info->gateway[2] = (uint8_t)((gw >> 16U) & 0xFFU);
        out_info->gateway[3] = (uint8_t)((gw >> 24U) & 0xFFU);
    }
}

void NetworkPort_GetEthStats(EthernetIf_Stats_t *out_stats)
{
    ethernetif_get_stats(out_stats);
}

/* =========================================================================
 * API TCP Client (LwIP Socket)
 * ========================================================================= */
void NetworkPort_TcpInit(Net_TcpSocket_t *tcp)
{
    if (tcp != NULL)
    {
        tcp->sock_fd   = -1;
        tcp->connected = false;
    }
}

Gateway_Status_t NetworkPort_TcpConnect(Net_TcpSocket_t *tcp, const char *ip_str,
                                        uint16_t port, uint32_t timeout_ms)
{
    if ((tcp == NULL) || (ip_str == NULL) || (port == 0U))
    {
        return GW_ERR_PARAM;
    }

    if (!NetworkPort_IsReady())
    {
        return GW_ERR_NETWORK;
    }

    NetworkPort_TcpClose(tcp);

    int sock = lwip_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        return GW_ERR_NO_MEMORY;
    }

    /* Tắt Nagle để gửi gói nhỏ (MQTT / Test TCP) đi ngay */
    int nodelay = 1;
    (void)lwip_setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, &nodelay, sizeof(nodelay));

    /* Chuyển non-blocking để kiểm soát connect timeout bằng lwip_select() */
    int flags = lwip_fcntl(sock, F_GETFL, 0);
    (void)lwip_fcntl(sock, F_SETFL, flags | O_NONBLOCK);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
    if (inet_aton(ip_str, &addr.sin_addr) == 0)
    {
        (void)lwip_close(sock);
        return GW_ERR_PARAM;
    }

    int ret = lwip_connect(sock, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0)
    {
        fd_set wfds;
        struct timeval tv;
        FD_ZERO(&wfds);
        FD_SET(sock, &wfds);
        tv.tv_sec  = (long)(timeout_ms / 1000U);
        tv.tv_usec = (long)((timeout_ms % 1000U) * 1000U);

        int sel = lwip_select(sock + 1, NULL, &wfds, NULL, &tv);
        if (sel <= 0)
        {
            (void)lwip_close(sock);
            return (sel == 0) ? GW_ERR_TIMEOUT : GW_ERR_NETWORK;
        }

        int so_err = 0;
        socklen_t err_len = sizeof(so_err);
        if ((lwip_getsockopt(sock, SOL_SOCKET, SO_ERROR, &so_err, &err_len) < 0) || (so_err != 0))
        {
            (void)lwip_close(sock);
            return GW_ERR_NETWORK;
        }
    }

    /* Đưa socket về blocking bình thường cho send/recv */
    (void)lwip_fcntl(sock, F_SETFL, flags & (~O_NONBLOCK));

    tcp->sock_fd   = sock;
    tcp->connected = true;
    return GW_OK;
}

Gateway_Status_t NetworkPort_TcpSend(Net_TcpSocket_t *tcp, const uint8_t *data,
                                     uint16_t len, uint16_t *out_sent, uint32_t timeout_ms)
{
    if (out_sent != NULL)
    {
        *out_sent = 0U;
    }

    if ((tcp == NULL) || (data == NULL) || (len == 0U))
    {
        return GW_ERR_PARAM;
    }

    if ((!tcp->connected) || (tcp->sock_fd < 0))
    {
        return GW_ERR_NETWORK;
    }

    fd_set wfds;
    struct timeval tv;
    FD_ZERO(&wfds);
    FD_SET(tcp->sock_fd, &wfds);
    tv.tv_sec  = (long)(timeout_ms / 1000U);
    tv.tv_usec = (long)((timeout_ms % 1000U) * 1000U);

    int sel = lwip_select(tcp->sock_fd + 1, NULL, &wfds, NULL, &tv);
    if (sel == 0)
    {
        return GW_ERR_TIMEOUT;
    }
    if (sel < 0)
    {
        NetworkPort_TcpClose(tcp);
        return GW_ERR_NETWORK;
    }

    int sent = lwip_send(tcp->sock_fd, data, len, 0);
    if (sent <= 0)
    {
        NetworkPort_TcpClose(tcp);
        return GW_ERR_NETWORK;
    }

    if (out_sent != NULL)
    {
        *out_sent = (uint16_t)sent;
    }
    return GW_OK;
}

Gateway_Status_t NetworkPort_TcpRecv(Net_TcpSocket_t *tcp, uint8_t *buf,
                                     uint16_t max_len, uint16_t *out_recv, uint32_t timeout_ms)
{
    if (out_recv != NULL)
    {
        *out_recv = 0U;
    }

    if ((tcp == NULL) || (buf == NULL) || (max_len == 0U))
    {
        return GW_ERR_PARAM;
    }

    if ((!tcp->connected) || (tcp->sock_fd < 0))
    {
        return GW_ERR_NETWORK;
    }

    fd_set rfds;
    struct timeval tv;
    FD_ZERO(&rfds);
    FD_SET(tcp->sock_fd, &rfds);
    tv.tv_sec  = (long)(timeout_ms / 1000U);
    tv.tv_usec = (long)((timeout_ms % 1000U) * 1000U);

    int sel = lwip_select(tcp->sock_fd + 1, &rfds, NULL, NULL, &tv);
    if (sel == 0)
    {
        return GW_ERR_TIMEOUT;
    }
    if (sel < 0)
    {
        NetworkPort_TcpClose(tcp);
        return GW_ERR_NETWORK;
    }

    int r = lwip_recv(tcp->sock_fd, buf, max_len, 0);
    if (r <= 0)
    {
        /* r == 0: Peer đóng kết nối TCP; r < 0: Lỗi socket */
        NetworkPort_TcpClose(tcp);
        return GW_ERR_NETWORK;
    }

    if (out_recv != NULL)
    {
        *out_recv = (uint16_t)r;
    }
    return GW_OK;
}

void NetworkPort_TcpClose(Net_TcpSocket_t *tcp)
{
    if (tcp != NULL)
    {
        if (tcp->sock_fd >= 0)
        {
            (void)lwip_close(tcp->sock_fd);
            tcp->sock_fd = -1;
        }
        tcp->connected = false;
    }
}

bool NetworkPort_TcpIsConnected(const Net_TcpSocket_t *tcp)
{
    if (tcp == NULL)
    {
        return false;
    }
    return (tcp->connected && (tcp->sock_fd >= 0));
}

