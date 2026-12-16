/*
 * bsp_w25qxx.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */


#include "bsp_w25qxx.h"
#include "w25qxx_config.h"
#include "spi_hw.h"

#include <stddef.h>

/* Private function prototypes */
static void W25QXX_CS_Low(void);
static void W25QXX_CS_High(void);

static HAL_StatusTypeDef W25QXX_SendAddress(
    uint32_t address
);

static uint8_t W25QXX_IsRangeValid(
    uint32_t address,
    uint32_t size
);

/* Select Flash */
static void W25QXX_CS_Low(void)
{
    HAL_GPIO_WritePin(
        W25QXX_CS_GPIO_PORT,
        W25QXX_CS_PIN,
        GPIO_PIN_RESET
    );
}

/* Deselect Flash */
static void W25QXX_CS_High(void)
{
    HAL_GPIO_WritePin(
        W25QXX_CS_GPIO_PORT,
        W25QXX_CS_PIN,
        GPIO_PIN_SET
    );
}

/* Validate address range */
static uint8_t W25QXX_IsRangeValid(
    uint32_t address,
    uint32_t size
)
{
    if (address >= W25QXX_FLASH_SIZE)
    {
        return 0U;
    }

    if (size > (W25QXX_FLASH_SIZE - address))
    {
        return 0U;
    }

    return 1U;
}

/* Send 24-bit Flash address */
static HAL_StatusTypeDef W25QXX_SendAddress(
    uint32_t address
)
{
    uint8_t address_buffer[3];

    address_buffer[0] =
        (uint8_t)((address >> 16) & 0xFFU);

    address_buffer[1] =
        (uint8_t)((address >> 8) & 0xFFU);

    address_buffer[2] =
        (uint8_t)(address & 0xFFU);

    return SPI_HW_Transmit(
        address_buffer,
        3U,
        W25QXX_SPI_TIMEOUT_MS
    );
}

/* Initialize SPI and Flash CS */
HAL_StatusTypeDef BSP_W25QXX_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	    /* Bat clock cho cong GPIO chua chan CS:
	     * - Mach PCB that (CS = PA4): can GPIOA
	     * - Mini kit (CS = PB0): can GPIOB -> nho bat GPIOB truoc khi ghi/cau hinh PB0
	     */
	    __HAL_RCC_GPIOA_CLK_ENABLE();
	    __HAL_RCC_GPIOB_CLK_ENABLE(); /* [MINI KIT] Them dong nay do doi CS sang PB0 */

	    /* Set CS high before enabling output */
	    W25QXX_CS_High();

	    GPIO_InitStruct.Pin = W25QXX_CS_PIN;
	    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	    HAL_GPIO_Init(
	        W25QXX_CS_GPIO_PORT,
	        &GPIO_InitStruct
	    );

	    if (SPI_HW_Init() != HAL_OK)
	    {
	        return HAL_ERROR;
	    }

	    return HAL_OK;
}

/* Read JEDEC ID: command 0x9F */
HAL_StatusTypeDef BSP_W25QXX_ReadID(
    W25QXX_JEDEC_ID_t *id
)
{
    uint8_t command = W25QXX_CMD_JEDEC_ID;
    uint8_t rx_buffer[3] = {0};
    HAL_StatusTypeDef result;

    if (id == NULL)
    {
        return HAL_ERROR;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    if (result == HAL_OK)
    {
        result = SPI_HW_Receive(
            rx_buffer,
            3U,
            W25QXX_SPI_TIMEOUT_MS
        );
    }

    W25QXX_CS_High();

    if (result == HAL_OK)
    {
        id->manufacturer_id = rx_buffer[0];
        id->memory_type = rx_buffer[1];
        id->capacity_id = rx_buffer[2];
    }

    return result;
}

/* Read Status Register-1 */
HAL_StatusTypeDef BSP_W25QXX_ReadStatus(
    uint8_t *status
)
{
    uint8_t command = W25QXX_CMD_READ_STATUS1;
    HAL_StatusTypeDef result;

    if (status == NULL)
    {
        return HAL_ERROR;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    if (result == HAL_OK)
    {
        result = SPI_HW_Receive(
            status,
            1U,
            W25QXX_SPI_TIMEOUT_MS
        );
    }

    W25QXX_CS_High();

    return result;
}

/* Wait until BUSY bit becomes zero */
HAL_StatusTypeDef BSP_W25QXX_WaitReady(
    uint32_t timeout
)
{
    uint8_t status = 0U;
    uint32_t start_tick = HAL_GetTick();

    while (1)
    {
        HAL_StatusTypeDef result =
            BSP_W25QXX_ReadStatus(&status);

        if (result != HAL_OK)
        {
            return result;
        }

        if ((status & W25QXX_STATUS_BUSY) == 0U)
        {
            return HAL_OK;
        }

        if ((HAL_GetTick() - start_tick) >= timeout)
        {
            return HAL_TIMEOUT;
        }
    }
}

/* Enable Flash writing */
HAL_StatusTypeDef BSP_W25QXX_WriteEnable(void)
{
    uint8_t command = W25QXX_CMD_WRITE_ENABLE;
    uint8_t status = 0U;
    HAL_StatusTypeDef result;

    result = BSP_W25QXX_WaitReady(
        W25QXX_ERASE_TIMEOUT_MS
    );

    if (result != HAL_OK)
    {
        return result;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    W25QXX_CS_High();

    if (result != HAL_OK)
    {
        return result;
    }

    result = BSP_W25QXX_ReadStatus(&status);

    if (result != HAL_OK)
    {
        return result;
    }

    if ((status & W25QXX_STATUS_WEL) == 0U)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

/* Read Flash data */
HAL_StatusTypeDef BSP_W25QXX_Read(
    uint32_t address,
    uint8_t *data,
    uint32_t size
)
{
    uint8_t command = W25QXX_CMD_READ_DATA;
    HAL_StatusTypeDef result;
    uint32_t remaining = size;
    uint32_t offset = 0U;

    if ((data == NULL) ||
        (size == 0U) ||
        (W25QXX_IsRangeValid(address, size) == 0U))
    {
        return HAL_ERROR;
    }

    result = BSP_W25QXX_WaitReady(
        W25QXX_ERASE_TIMEOUT_MS
    );

    if (result != HAL_OK)
    {
        return result;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    if (result == HAL_OK)
    {
        result = W25QXX_SendAddress(address);
    }

    while ((result == HAL_OK) && (remaining > 0U))
    {
        uint16_t chunk_size =
            (remaining > 256U) ?
            256U : (uint16_t)remaining;

        result = SPI_HW_Receive(
            &data[offset],
            chunk_size,
            W25QXX_SPI_TIMEOUT_MS
        );

        remaining -= chunk_size;
        offset += chunk_size;
    }

    W25QXX_CS_High();

    return result;
}

/* Program one Flash page */
HAL_StatusTypeDef BSP_W25QXX_WritePage(
    uint32_t address,
    const uint8_t *data,
    uint16_t size
)
{
    uint8_t command = W25QXX_CMD_PAGE_PROGRAM;
    HAL_StatusTypeDef result;

    if ((data == NULL) ||
        (size == 0U) ||
        (size > W25QXX_PAGE_SIZE) ||
        (W25QXX_IsRangeValid(address, size) == 0U))
    {
        return HAL_ERROR;
    }

    /* Reject writes crossing a page boundary */
    if (((address % W25QXX_PAGE_SIZE) + size)
        > W25QXX_PAGE_SIZE)
    {
        return HAL_ERROR;
    }

    result = BSP_W25QXX_WriteEnable();

    if (result != HAL_OK)
    {
        return result;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    if (result == HAL_OK)
    {
        result = W25QXX_SendAddress(address);
    }

    if (result == HAL_OK)
    {
        result = SPI_HW_Transmit(
            data,
            size,
            W25QXX_SPI_TIMEOUT_MS
        );
    }

    W25QXX_CS_High();

    if (result != HAL_OK)
    {
        return result;
    }

    return BSP_W25QXX_WaitReady(
        W25QXX_PROGRAM_TIMEOUT_MS
    );
}

/* Write arbitrary length, split by page */
HAL_StatusTypeDef BSP_W25QXX_Write(
    uint32_t address,
    const uint8_t *data,
    uint32_t size
)
{
    uint32_t remaining = size;
    uint32_t offset = 0U;
    HAL_StatusTypeDef result;

    if ((data == NULL) ||
        (size == 0U) ||
        (W25QXX_IsRangeValid(address, size) == 0U))
    {
        return HAL_ERROR;
    }

    while (remaining > 0U)
    {
        uint32_t page_offset =
            address % W25QXX_PAGE_SIZE;

        uint32_t available =
            W25QXX_PAGE_SIZE - page_offset;

        uint16_t chunk_size =
            (remaining > available) ?
            (uint16_t)available :
            (uint16_t)remaining;

        result = BSP_W25QXX_WritePage(
            address,
            &data[offset],
            chunk_size
        );

        if (result != HAL_OK)
        {
            return result;
        }

        address += chunk_size;
        offset += chunk_size;
        remaining -= chunk_size;
    }

    return HAL_OK;
}

/* Erase one 4 KB sector */
HAL_StatusTypeDef BSP_W25QXX_EraseSector(
    uint32_t address
)
{
    uint8_t command = W25QXX_CMD_SECTOR_ERASE;
    HAL_StatusTypeDef result;

    if (address >= W25QXX_FLASH_SIZE)
    {
        return HAL_ERROR;
    }

    /* Align address to 4 KB sector */
    address -= address % W25QXX_SECTOR_SIZE;

    result = BSP_W25QXX_WriteEnable();

    if (result != HAL_OK)
    {
        return result;
    }

    W25QXX_CS_Low();

    result = SPI_HW_Transmit(
        &command,
        1U,
        W25QXX_SPI_TIMEOUT_MS
    );

    if (result == HAL_OK)
    {
        result = W25QXX_SendAddress(address);
    }

    W25QXX_CS_High();

    if (result != HAL_OK)
    {
        return result;
    }

    return BSP_W25QXX_WaitReady(
        W25QXX_ERASE_TIMEOUT_MS
    );
}

