/*
 * storage_service.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

/*
 * storage_service.c
 */
#include "os_sync.h"
#include "storage_service.h"
#include <string.h>

/* Điểm móc đồng bộ truy cập RAM (Ngày 4 sẽ gắn FreeRTOS Mutex tại đây) (đã thay) */
#define STORAGE_LOCK()          OS_Sync_Lock(OS_MUTEX_STORAGE)
#define STORAGE_UNLOCK()        OS_Sync_Unlock(OS_MUTEX_STORAGE)

static Storage_DataRecord_t g_storage_table[STORAGE_MAX_DATA_ENTRIES];
static uint16_t             g_storage_count = 0U;
static Module_State_t       g_storage_state = MODULE_STATE_UNINIT;

static int32_t Storage_FindIndexById(uint16_t data_id)
{
    for (uint16_t i = 0U; i < g_storage_count; i++)
    {
        if (g_storage_table[i].data_id == data_id)
        {
            return (int32_t)i;
        }
    }
    return -1;
}

Gateway_Status_t StorageService_Init(void)
{
    memset(g_storage_table, 0, sizeof(g_storage_table));
    g_storage_count = 0U;
    g_storage_state = MODULE_STATE_READY;
    return GW_OK;
}

Module_State_t StorageService_GetState(void)
{
    return g_storage_state;
}

Gateway_Status_t StorageService_Write(const Storage_DataRecord_t *record)
{
    if (g_storage_state != MODULE_STATE_READY)
    {
        return GW_ERR_STORAGE;
    }

    if ((record == NULL) || (record->data_id == 0U))
    {
        return GW_ERR_PARAM;
    }

    STORAGE_LOCK();

    int32_t idx = Storage_FindIndexById(record->data_id);
    if (idx >= 0)
    {
        g_storage_table[idx]         = *record;
        g_storage_table[idx].valid   = true;
        g_storage_table[idx].updated = true;
        STORAGE_UNLOCK();
        return GW_OK;
    }

    if (g_storage_count >= STORAGE_MAX_DATA_ENTRIES)
    {
        STORAGE_UNLOCK();
        return GW_ERR_NO_MEMORY;
    }

    g_storage_table[g_storage_count]         = *record;
    g_storage_table[g_storage_count].valid   = true;
    g_storage_table[g_storage_count].updated = true;
    g_storage_count++;

    STORAGE_UNLOCK();
    return GW_OK;
}

Gateway_Status_t StorageService_ReadById(
    uint16_t data_id,
    Storage_DataRecord_t *out_record
)
{
    if (g_storage_state != MODULE_STATE_READY)
    {
        return GW_ERR_STORAGE;
    }

    if ((data_id == 0U) || (out_record == NULL))
    {
        return GW_ERR_PARAM;
    }

    STORAGE_LOCK();

    int32_t idx = Storage_FindIndexById(data_id);
    if (idx < 0)
    {
        STORAGE_UNLOCK();
        return GW_ERR_NOT_FOUND;
    }

    *out_record = g_storage_table[idx];

    STORAGE_UNLOCK();
    return GW_OK;
}

Gateway_Status_t StorageService_ReadByIndex(
    uint16_t index,
    Storage_DataRecord_t *out_record
)
{
    if (g_storage_state != MODULE_STATE_READY)
    {
        return GW_ERR_STORAGE;
    }

    if (out_record == NULL)
    {
        return GW_ERR_PARAM;
    }

    STORAGE_LOCK();

    if (index >= g_storage_count)
    {
        STORAGE_UNLOCK();
        return GW_ERR_NOT_FOUND;
    }

    *out_record = g_storage_table[index];

    STORAGE_UNLOCK();
    return GW_OK;
}

uint16_t StorageService_GetEntryCount(void)
{
    uint16_t count;
    STORAGE_LOCK();
    count = g_storage_count;
    STORAGE_UNLOCK();
    return count;
}

Gateway_Status_t StorageService_ClearUpdatedFlag(uint16_t data_id)
{
    if (g_storage_state != MODULE_STATE_READY)
    {
        return GW_ERR_STORAGE;
    }

    STORAGE_LOCK();

    int32_t idx = Storage_FindIndexById(data_id);
    if (idx < 0)
    {
        STORAGE_UNLOCK();
        return GW_ERR_NOT_FOUND;
    }

    g_storage_table[idx].updated = false;

    STORAGE_UNLOCK();
    return GW_OK;
}

Gateway_Status_t StorageService_InvalidateBySlave(uint8_t slave_id)
{
    if (g_storage_state != MODULE_STATE_READY)
    {
        return GW_ERR_STORAGE;
    }

    STORAGE_LOCK();

    for (uint16_t i = 0U; i < g_storage_count; i++)
    {
        if (g_storage_table[i].slave_id == slave_id)
        {
            g_storage_table[i].valid = false;
        }
    }

    STORAGE_UNLOCK();
    return GW_OK;
}
