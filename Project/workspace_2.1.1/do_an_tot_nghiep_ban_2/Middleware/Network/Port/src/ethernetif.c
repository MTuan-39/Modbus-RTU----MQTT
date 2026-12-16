/*
 * ethernetif.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * ethernetif.c
 *
 * Driver kết nối LwIP <-> STM32F407 ETH MAC (DMA + Interrupt + Zero-copy RX Pool)
 */
#include "ethernetif.h"
#include "ethernet_config.h"
#include "bsp_ethernet.h"

#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "lwip/opt.h"
#include "lwip/timeouts.h"
#include "lwip/memp.h"
#include "lwip/pbuf.h"
#include "netif/ethernet.h"
#include "netif/etharp.h"

#include <stddef.h>
#include <string.h>

/* =========================================================================
 * Cấu hình Task nhận gói tin Ethernet & DMA
 * ========================================================================= */
#define ETH_RX_TASK_NAME                "eth_rx_task"
#define ETH_RX_TASK_STACK_WORDS         512U    /* 2048 bytes */
#define ETH_RX_TASK_PRIORITY            5U      /* Ngang tcpip_thread, cao hơn Modbus (4) */
#define ETH_IRQ_PREEMPT_PRIO            6U      /* Bắt buộc >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5) */
#define ETH_TX_TIMEOUT_MS               20U
#define ETH_RX_POOL_CNT                 8U

#ifndef ETH_RX_BUF_SIZE
#define ETH_RX_BUF_SIZE                 1528U
#endif

/* =========================================================================
 * Bộ đệm Zero-copy RX Pool (quản lý bởi LwIP MEMPOOL)
 * ========================================================================= */
typedef struct
{
    struct pbuf_custom pbuf_custom;
    uint8_t            buff[(ETH_RX_BUF_SIZE + 3U) & ~3U] __attribute__((aligned(4)));
} EthRxBuff_t;

LWIP_MEMPOOL_DECLARE(RX_POOL, ETH_RX_POOL_CNT, sizeof(EthRxBuff_t), "ETH Zero-Copy RX Pool");

/* =========================================================================
 * DMA Descriptors & Biến toàn cục nội bộ
 * ========================================================================= */
static ETH_DMADescTypeDef g_dma_rx_dscr_tab[ETH_RX_DESC_CNT] __attribute__((aligned(4)));
static ETH_DMADescTypeDef g_dma_tx_dscr_tab[ETH_TX_DESC_CNT] __attribute__((aligned(4)));

static ETH_HandleTypeDef  g_heth;
static ETH_TxPacketConfig g_tx_config;

static SemaphoreHandle_t  g_eth_rx_sem      = NULL;
static TaskHandle_t       g_eth_rx_task     = NULL;
static struct netif      *g_netif_ptr       = NULL;
static bool               g_mac_started     = false;

static volatile EthernetIf_Stats_t g_eth_stats = {0};

/* =========================================================================
 * Giải phóng buffer RX sau khi LwIP xử lý xong gói tin
 * ========================================================================= */
static void pbuf_free_custom(struct pbuf *p)
{
    struct pbuf_custom *custom_pbuf = (struct pbuf_custom *)p;
    LWIP_MEMPOOL_FREE(RX_POOL, custom_pbuf);
}

/* =========================================================================
 * HAL ETH Callbacks (DMA RX cấp phát / nối chuỗi / báo ngắt)
 * ========================================================================= */
void HAL_ETH_MspInit(ETH_HandleTypeDef *heth)
{
    if (heth->Instance == ETH)
    {
        /* GPIO RMII và clock ETH đã được BSP_ETH_InitPhy() bật từ trước.
         * Cấu hình NVIC cho ETH_IRQn ở mức 6 (>= 5 để gọi được FreeRTOS FromISR). */
        HAL_NVIC_SetPriority(ETH_IRQn, ETH_IRQ_PREEMPT_PRIO, 0U);
        HAL_NVIC_EnableIRQ(ETH_IRQn);
    }
}

void HAL_ETH_RxAllocateCallback(uint8_t **buff)
{
    struct pbuf_custom *p = (struct pbuf_custom *)LWIP_MEMPOOL_ALLOC(RX_POOL);
    if (p != NULL)
    {
        *buff = (uint8_t *)p + offsetof(EthRxBuff_t, buff);
        p->custom_free_function = pbuf_free_custom;
    }
    else
    {
        g_eth_stats.rx_alloc_fail_count++;
        *buff = NULL;
    }
}

void HAL_ETH_RxLinkCallback(void **pStart, void **pEnd, uint8_t *buff, uint16_t Length)
{
    struct pbuf **ppStart = (struct pbuf **)pStart;
    struct pbuf **ppEnd   = (struct pbuf **)pEnd;

    struct pbuf_custom *p_custom = (struct pbuf_custom *)(buff - offsetof(EthRxBuff_t, buff));
    struct pbuf *p = pbuf_alloced_custom(
        PBUF_RAW,
        Length,
        PBUF_REF,
        p_custom,
        buff,
        ETH_RX_BUF_SIZE
    );

    if (p == NULL)
    {
        return;
    }

    if (*ppStart == NULL)
    {
        *ppStart = p;
    }
    else
    {
        (*ppEnd)->next = p;
    }
    *ppEnd = p;

    /* Cập nhật tổng độ dài tot_len cho chuỗi pbuf nếu frame lớn hơn 1 buffer */
    for (struct pbuf *q = *ppStart; q != NULL; q = q->next)
    {
        if (q != p)
        {
            q->tot_len = (u16_t)(q->tot_len + Length);
        }
    }
}

void HAL_ETH_RxCpltCallback(ETH_HandleTypeDef *heth)
{
    (void)heth;
    g_eth_stats.rx_irq_count++;

    if (g_eth_rx_sem != NULL)
    {
        BaseType_t higher_prio_woken = pdFALSE;
        (void)xSemaphoreGiveFromISR(g_eth_rx_sem, &higher_prio_woken);
        portYIELD_FROM_ISR(higher_prio_woken);
    }
}

/* Vector ngắt Ethernet MAC toàn cục (khớp startup_stm32f407vetx.s) */
void ETH_IRQHandler(void)
{
    HAL_ETH_IRQHandler(&g_heth);
}

/* =========================================================================
 * Task nhận gói tin từ DMA và đẩy lên LwIP tcpip_input()
 * ========================================================================= */
static void ethernetif_input_task(void *argument)
{
    struct netif *netif = (struct netif *)argument;
    struct pbuf  *p     = NULL;

    for (;;)
    {
        if (xSemaphoreTake(g_eth_rx_sem, portMAX_DELAY) == pdTRUE)
        {
            while (HAL_ETH_ReadData(&g_heth, (void **)&p) == HAL_OK)
            {
                if (p != NULL)
                {
                    g_eth_stats.rx_packet_count++;
                    if (netif->input(p, netif) != ERR_OK)
                    {
                        pbuf_free(p);
                    }
                    p = NULL;
                }
            }
        }
    }
}

/* =========================================================================
 * Khởi tạo phần cứng ETH MAC + DMA cho LwIP
 * ========================================================================= */
static void low_level_init(struct netif *netif)
{
    static uint8_t mac_addr[6] = {
        ETH_MAC_ADDR0, ETH_MAC_ADDR1, ETH_MAC_ADDR2,
        ETH_MAC_ADDR3, ETH_MAC_ADDR4, ETH_MAC_ADDR5
    };

    /* Khởi tạo pool bộ đệm Zero-copy trước khi khởi tạo DMA */
    LWIP_MEMPOOL_INIT(RX_POOL);

    memset(&g_heth, 0, sizeof(g_heth));
    g_heth.Instance            = ETH;
    g_heth.Init.MACAddr        = mac_addr;
    g_heth.Init.MediaInterface = HAL_ETH_RMII_MODE;
    g_heth.Init.RxDesc         = g_dma_rx_dscr_tab;
    g_heth.Init.TxDesc         = g_dma_tx_dscr_tab;
    g_heth.Init.RxBuffLen      = ETH_RX_BUF_SIZE;

    (void)HAL_ETH_Init(&g_heth);

    /* Thiết lập địa chỉ MAC và thông số netif cho LwIP */
    netif->hwaddr_len = ETH_HWADDR_LEN;
    memcpy(netif->hwaddr, mac_addr, ETH_HWADDR_LEN);
    netif->mtu   = 1500U;
    netif->flags = NETIF_FLAG_BROADCAST | NETIF_FLAG_ETHARP;

    /* Cấu hình gói truyền TX (phần cứng tự chèn CRC + IP/TCP/ICMP checksum) */
    memset(&g_tx_config, 0, sizeof(g_tx_config));
    g_tx_config.Attributes   = ETH_TX_PACKETS_FEATURES_CSUM | ETH_TX_PACKETS_FEATURES_CRCPAD;
    g_tx_config.ChecksumCtrl = ETH_CHECKSUM_IPHDR_PAYLOAD_INSERT_PHDR_CALC;
    g_tx_config.CRCPadCtrl   = ETH_CRC_PAD_INSERT;

    /* Tạo Binary Semaphore và Task nhận gói tin */
    if (g_eth_rx_sem == NULL)
    {
        g_eth_rx_sem = xSemaphoreCreateBinary();
    }

    if (g_eth_rx_task == NULL)
    {
        (void)xTaskCreate(
            ethernetif_input_task,
            ETH_RX_TASK_NAME,
            ETH_RX_TASK_STACK_WORDS,
            netif,
            ETH_RX_TASK_PRIORITY,
            &g_eth_rx_task
        );
    }

    /* Nếu cáp mạng đang cắm sẵn lúc boot -> bật MAC luôn */
    BSP_ETH_PhyInfo_t phy_now;
    if (BSP_ETH_UpdateLinkStatus(&phy_now) == HAL_OK)
    {
        ethernetif_apply_link_state(netif, &phy_now);
    }
}

/* =========================================================================
 * Gửi khung Ethernet từ LwIP xuống ETH DMA TX
 * ========================================================================= */
static err_t low_level_output(struct netif *netif, struct pbuf *p)
{
    (void)netif;

    if (!g_mac_started)
    {
        g_eth_stats.tx_error_count++;
        return ERR_IF;
    }

    ETH_BufferTypeDef tx_buf[ETH_TX_DESC_CNT * 2U];
    uint32_t i = 0U;

    memset(tx_buf, 0, sizeof(tx_buf));

    for (struct pbuf *q = p; q != NULL; q = q->next)
    {
        if (i >= (ETH_TX_DESC_CNT * 2U))
        {
            g_eth_stats.tx_error_count++;
            return ERR_MEM;
        }

        tx_buf[i].buffer = q->payload;
        tx_buf[i].len    = q->len;

        if (i > 0U)
        {
            tx_buf[i - 1U].next = &tx_buf[i];
        }
        i++;
    }

    g_tx_config.Length   = p->tot_len;
    g_tx_config.TxBuffer = tx_buf;
    g_tx_config.pData    = p;

    if (HAL_ETH_Transmit(&g_heth, &g_tx_config, ETH_TX_TIMEOUT_MS) != HAL_OK)
    {
        g_eth_stats.tx_error_count++;
        return ERR_IF;
    }

    g_eth_stats.tx_packet_count++;
    return ERR_OK;
}

/* =========================================================================
 * API công khai
 * ========================================================================= */
err_t ethernetif_init(struct netif *netif)
{
    if (netif == NULL)
    {
        return ERR_ARG;
    }

    g_netif_ptr = netif;

    netif->name[0]    = 's';
    netif->name[1]    = 't';
    netif->output     = etharp_output;
    netif->linkoutput = low_level_output;

    low_level_init(netif);
    return ERR_OK;
}

void ethernetif_apply_link_state(struct netif *netif, const BSP_ETH_PhyInfo_t *phy_info)
{
    if ((netif == NULL) || (phy_info == NULL))
    {
        return;
    }

    if (phy_info->link_up)
    {
        if (!g_mac_started)
        {
            ETH_MACConfigTypeDef mac_conf;
            if (HAL_ETH_GetMACConfig(&g_heth, &mac_conf) == HAL_OK)
            {
                mac_conf.DuplexMode = phy_info->full_duplex ? ETH_FULLDUPLEX_MODE : ETH_HALFDUPLEX_MODE;
                mac_conf.Speed      = (phy_info->speed_mbps == 100U) ? ETH_SPEED_100M : ETH_SPEED_10M;
                (void)HAL_ETH_SetMACConfig(&g_heth, &mac_conf);
            }

            if (HAL_ETH_Start_IT(&g_heth) == HAL_OK)
            {
                g_mac_started = true;
            }
        }

        if (!netif_is_link_up(netif))
        {
            netif_set_link_up(netif);
        }
    }
    else
    {
        if (netif_is_link_up(netif))
        {
            netif_set_link_down(netif);
        }

        if (g_mac_started)
        {
            (void)HAL_ETH_Stop_IT(&g_heth);
            g_mac_started = false;
        }
    }
}

void ethernetif_get_stats(EthernetIf_Stats_t *out_stats)
{
    if (out_stats != NULL)
    {
        *out_stats = g_eth_stats;
    }
}

