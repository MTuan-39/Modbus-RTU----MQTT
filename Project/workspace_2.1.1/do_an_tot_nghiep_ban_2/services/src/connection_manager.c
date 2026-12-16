/*
 * connection_manager.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * connection_manager.c
 */
#include "connection_manager.h"
#include "network_config.h"
#include "diagnostics.h"
#include "log.h"
#include <string.h>

#define NET_MGR_LOG_TAG     "NET_MGR"

static Module_State_t    g_net_state        = MODULE_STATE_UNINIT;
static BSP_ETH_PhyInfo_t g_last_phy         = {0};
static uint32_t          g_last_poll_ms     = 0UL;
static uint32_t          g_link_up_cnt      = 0UL;
static uint32_t          g_link_down_cnt    = 0UL;

Gateway_Status_t ConnectionManager_Init(void)
{
    if (g_net_state == MODULE_STATE_RUNNING)
    {
        return GW_OK;
    }

    if (BSP_ETH_InitPhy(&g_last_phy) != HAL_OK)
    {
        g_net_state = MODULE_STATE_FAULT;
        LOG_E(NET_MGR_LOG_TAG, "LAN8720A PHY init FAILED!");

        Diag_ReportInput_t err = {
            .source_module  = DIAG_SRC_NETWORK,
            .error_code     = (uint16_t)GW_ERR_NETWORK,
            .severity       = DIAG_SEV_CRITICAL,
            .context_param1 = 1UL,
            .context_param2 = 0UL,
            .context_msg    = "ETH PHY LAN8720A init fail"
        };
        (void)Diagnostics_ReportError(&err, NULL);
        return GW_ERR_NETWORK;
    }

    if (NetworkPort_Init() != GW_OK)
    {
        g_net_state = MODULE_STATE_FAULT;
        LOG_E(NET_MGR_LOG_TAG, "LwIP NetworkPort_Init FAILED!");
        return GW_ERR_NETWORK;
    }

    (void)NetworkPort_ApplyLinkState(&g_last_phy);

    if (g_last_phy.link_up)
    {
        g_link_up_cnt++;
        g_net_state = MODULE_STATE_RUNNING;
    }
    else
    {
        g_net_state = MODULE_STATE_DEGRADED;
    }

    Net_InterfaceInfo_t info;
    NetworkPort_GetInterfaceInfo(&info);

    LOG_I(NET_MGR_LOG_TAG,
          "Init OK | PHY addr=%u ID=0x%04X:0x%04X | IP=%u.%u.%u.%u | Link=%s",
          (unsigned int)g_last_phy.phy_addr,
          (unsigned int)g_last_phy.phy_id1,
          (unsigned int)g_last_phy.phy_id2,
          (unsigned int)info.ip[0], (unsigned int)info.ip[1],
          (unsigned int)info.ip[2], (unsigned int)info.ip[3],
          g_last_phy.link_up ? "UP" : "DOWN");

    return GW_OK;
}

void ConnectionManager_Process(uint32_t now_ms)
{
    if ((g_net_state == MODULE_STATE_UNINIT) || (g_net_state == MODULE_STATE_FAULT))
    {
        return;
    }

    if ((uint32_t)(now_ms - g_last_poll_ms) < NET_LINK_POLL_PERIOD_MS)
    {
        return;
    }
    g_last_poll_ms = now_ms;

    BSP_ETH_PhyInfo_t phy_now;
    if (BSP_ETH_UpdateLinkStatus(&phy_now) != HAL_OK)
    {
        return;
    }

    bool link_changed = (phy_now.link_up != g_last_phy.link_up) ||
                        (phy_now.speed_mbps != g_last_phy.speed_mbps) ||
                        (phy_now.full_duplex != g_last_phy.full_duplex);

    if (link_changed)
    {
        g_last_phy = phy_now;
        (void)NetworkPort_ApplyLinkState(&phy_now);

        if (phy_now.link_up)
        {
            g_link_up_cnt++;
            g_net_state = MODULE_STATE_RUNNING;
            LOG_I(NET_MGR_LOG_TAG, "Ethernet LINK UP (%u Mbps %s)",
                  (unsigned int)phy_now.speed_mbps,
                  phy_now.full_duplex ? "FULL" : "HALF");
        }
        else
        {
            g_link_down_cnt++;
            g_net_state = MODULE_STATE_DEGRADED;
            LOG_W(NET_MGR_LOG_TAG, "Ethernet LINK DOWN!");

            Diag_ReportInput_t err = {
                .source_module  = DIAG_SRC_NETWORK,
                .error_code     = (uint16_t)GW_ERR_NETWORK,
                .severity       = DIAG_SEV_WARNING,
                .context_param1 = 2UL,
                .context_param2 = g_link_down_cnt,
                .context_msg    = "Ethernet Link Down"
            };
            (void)Diagnostics_ReportError(&err, NULL);
        }
    }
}

bool ConnectionManager_IsNetworkReady(void)
{
    return (g_net_state == MODULE_STATE_RUNNING) && NetworkPort_IsReady();
}

Module_State_t ConnectionManager_GetState(void)
{
    return g_net_state;
}

void ConnectionManager_GetStatus(ConnectionManager_Status_t *out_status)
{
    if (out_status == NULL)
    {
        return;
    }

    memset(out_status, 0, sizeof(*out_status));
    out_status->module_state    = g_net_state;
    out_status->phy_info        = g_last_phy;
    out_status->link_up_count   = g_link_up_cnt;
    out_status->link_down_count = g_link_down_cnt;

    NetworkPort_GetInterfaceInfo(&out_status->net_info);
    NetworkPort_GetEthStats(&out_status->eth_stats);
}

