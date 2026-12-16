/*
 * sys_arch.c - Triển khai OS Layer của LwIP trên FreeRTOS thuần (không dùng CMSIS-RTOS)
 */
#include "lwip/opt.h"
#include "lwip/sys.h"
#include "lwip/err.h"
#include "arch/sys_arch.h"

void sys_init(void)
{
    /* Không cần khởi tạo thêm */
}

u32_t sys_now(void)
{
    return (u32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

u32_t sys_jiffies(void)
{
    return sys_now();
}

sys_prot_t sys_arch_protect(void)
{
    taskENTER_CRITICAL();
    return 0U;
}

void sys_arch_unprotect(sys_prot_t pval)
{
    (void)pval;
    taskEXIT_CRITICAL();
}

/* ==================== Semaphore ==================== */
err_t sys_sem_new(sys_sem_t *sem, u8_t count)
{
    *sem = xSemaphoreCreateCounting(1U, count);
    if (*sem == NULL)
    {
        return ERR_MEM;
    }
    return ERR_OK;
}

void sys_sem_free(sys_sem_t *sem)
{
    if (sys_sem_valid(sem))
    {
        vSemaphoreDelete(*sem);
        sys_sem_set_invalid(sem);
    }
}

void sys_sem_signal(sys_sem_t *sem)
{
    if (sys_sem_valid(sem))
    {
        (void)xSemaphoreGive(*sem);
    }
}

u32_t sys_arch_sem_wait(sys_sem_t *sem, u32_t timeout)
{
    TickType_t start_tick = xTaskGetTickCount();
    TickType_t wait_ticks = (timeout == 0U) ? portMAX_DELAY : pdMS_TO_TICKS(timeout);

    if (xSemaphoreTake(*sem, wait_ticks) == pdTRUE)
    {
        return (u32_t)((xTaskGetTickCount() - start_tick) * portTICK_PERIOD_MS);
    }
    return SYS_ARCH_TIMEOUT;
}

/* ==================== Mutex ==================== */
err_t sys_mutex_new(sys_mutex_t *mutex)
{
    *mutex = xSemaphoreCreateMutex();
    if (*mutex == NULL)
    {
        return ERR_MEM;
    }
    return ERR_OK;
}

void sys_mutex_free(sys_mutex_t *mutex)
{
    if (sys_mutex_valid(mutex))
    {
        vSemaphoreDelete(*mutex);
        sys_mutex_set_invalid(mutex);
    }
}

void sys_mutex_lock(sys_mutex_t *mutex)
{
    if (sys_mutex_valid(mutex))
    {
        (void)xSemaphoreTake(*mutex, portMAX_DELAY);
    }
}

void sys_mutex_unlock(sys_mutex_t *mutex)
{
    if (sys_mutex_valid(mutex))
    {
        (void)xSemaphoreGive(*mutex);
    }
}

/* ==================== Mailbox ==================== */
err_t sys_mbox_new(sys_mbox_t *mbox, int size)
{
    if (size <= 0)
    {
        size = 8;
    }
    *mbox = xQueueCreate((UBaseType_t)size, sizeof(void *));
    if (*mbox == NULL)
    {
        return ERR_MEM;
    }
    return ERR_OK;
}

void sys_mbox_free(sys_mbox_t *mbox)
{
    if (sys_mbox_valid(mbox))
    {
        vQueueDelete(*mbox);
        sys_mbox_set_invalid(mbox);
    }
}

void sys_mbox_post(sys_mbox_t *mbox, void *msg)
{
    while (xQueueSendToBack(*mbox, &msg, portMAX_DELAY) != pdTRUE)
    {
    }
}

err_t sys_mbox_trypost(sys_mbox_t *mbox, void *msg)
{
    if (xQueueSendToBack(*mbox, &msg, 0U) == pdTRUE)
    {
        return ERR_OK;
    }
    return ERR_MEM;
}

err_t sys_mbox_trypost_fromisr(sys_mbox_t *mbox, void *msg)
{
    BaseType_t higher_prio_woken = pdFALSE;
    if (xQueueSendToBackFromISR(*mbox, &msg, &higher_prio_woken) == pdTRUE)
    {
        portYIELD_FROM_ISR(higher_prio_woken);
        return ERR_OK;
    }
    return ERR_MEM;
}

u32_t sys_arch_mbox_fetch(sys_mbox_t *mbox, void **msg, u32_t timeout)
{
    void *dummy = NULL;
    TickType_t start_tick = xTaskGetTickCount();
    TickType_t wait_ticks = (timeout == 0U) ? portMAX_DELAY : pdMS_TO_TICKS(timeout);

    if (msg == NULL)
    {
        msg = &dummy;
    }

    if (xQueueReceive(*mbox, msg, wait_ticks) == pdTRUE)
    {
        return (u32_t)((xTaskGetTickCount() - start_tick) * portTICK_PERIOD_MS);
    }

    *msg = NULL;
    return SYS_ARCH_TIMEOUT;
}

u32_t sys_arch_mbox_tryfetch(sys_mbox_t *mbox, void **msg)
{
    void *dummy = NULL;
    if (msg == NULL)
    {
        msg = &dummy;
    }

    if (xQueueReceive(*mbox, msg, 0U) == pdTRUE)
    {
        return 0U;
    }

    *msg = NULL;
    return SYS_MBOX_EMPTY;
}

/* ==================== Thread ==================== */
sys_thread_t sys_thread_new(const char *name, lwip_thread_fn thread,
                            void *arg, int stacksize, int prio)
{
    TaskHandle_t handle = NULL;
    BaseType_t ret = xTaskCreate(
        thread,
        name,
        (configSTACK_DEPTH_TYPE)stacksize,
        arg,
        (UBaseType_t)prio,
        &handle
    );

    if (ret != pdPASS)
    {
        return NULL;
    }
    return handle;
}
