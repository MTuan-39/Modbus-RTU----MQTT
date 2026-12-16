/*
 * spi_hw.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */


#include "spi_hw.h"
#include "spi1_config.h"

/* Private SPI1 handle */
static SPI_HandleTypeDef hspi1;

/* Private function prototypes */
static void SPI_HW_Clock_Init(void);
static void SPI_HW_GPIO_Init(void);

/* Enable peripheral clocks */
static void SPI_HW_Clock_Init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_SPI1_CLK_ENABLE();
}

/* Configure PB3, PB4, PB5 */
static void SPI_HW_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin =
        SPI1_SCK_PIN |
        SPI1_MISO_PIN |
        SPI1_MOSI_PIN;

    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = SPI1_GPIO_AF;

    HAL_GPIO_Init(SPI1_GPIO_PORT, &GPIO_InitStruct);
}

/* Initialize SPI1 */
HAL_StatusTypeDef SPI_HW_Init(void)
{
    SPI_HW_Clock_Init();
    SPI_HW_GPIO_Init();

    hspi1.Instance = SPI1_INSTANCE;

    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI1_DATA_SIZE;

    hspi1.Init.CLKPolarity = SPI1_CLOCK_POLARITY;
    hspi1.Init.CLKPhase = SPI1_CLOCK_PHASE;

    hspi1.Init.NSS = SPI_NSS_SOFT;

    hspi1.Init.BaudRatePrescaler =
        SPI1_BAUDRATE_PRESCALER;

    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial = 7U;

    return HAL_SPI_Init(&hspi1);
}

/* Transmit SPI data */
HAL_StatusTypeDef SPI_HW_Transmit(
    const uint8_t *tx_data,
    uint16_t size,
    uint32_t timeout
)
{
    if ((tx_data == NULL) || (size == 0U))
    {
        return HAL_ERROR;
    }

    return HAL_SPI_Transmit(
        &hspi1,
        (uint8_t *)tx_data,
        size,
        timeout
    );
}

/* Receive SPI data */
HAL_StatusTypeDef SPI_HW_Receive(
    uint8_t *rx_data,
    uint16_t size,
    uint32_t timeout
)
{
    if ((rx_data == NULL) || (size == 0U))
    {
        return HAL_ERROR;
    }

    return HAL_SPI_Receive(
        &hspi1,
        rx_data,
        size,
        timeout
    );
}

/* Transmit and receive simultaneously */
HAL_StatusTypeDef SPI_HW_TransmitReceive(
    const uint8_t *tx_data,
    uint8_t *rx_data,
    uint16_t size,
    uint32_t timeout
)
{
    if ((tx_data == NULL) ||
        (rx_data == NULL) ||
        (size == 0U))
    {
        return HAL_ERROR;
    }

    return HAL_SPI_TransmitReceive(
        &hspi1,
        (uint8_t *)tx_data,
        rx_data,
        size,
        timeout
    );
}

