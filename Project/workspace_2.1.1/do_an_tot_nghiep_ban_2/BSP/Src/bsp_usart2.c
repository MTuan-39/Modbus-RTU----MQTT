/*
 * bsp_uart2.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */

#include "bsp_usart2.h"
#include "usart2_config.h"
#include "uart_hw.h"

/* khai báo biến struct định nghĩa kiểu xử lý dữ liệu UART_handleTyoeDef */
static UART_HandleTypeDef huart2;

/* khai báo hàm khởi tạo clock hệ thống và khối chân GPIO_D */
static void BSP_USART2_Clock_Init (void);

/* khởi tạo PD4 thành đường output điều khiển DE/RE của RS485 */
static void BSP_USART2_GPIO_DERE_Init (void);

/* khởi tạo PD5 và PD6 thành đường TX và RX cho RS485 */
static void BSP_USART2_GPIO_TXRX_Init (void);

/* hàm cài đặt chế độ truỳen dữ liệu */
static void BSP_USART2_SetTransmitMode(void);

/* hàm cài đặt chế độ nhận dữ liệu */
static void BSP_USART2_SetReceiveMode(void);

/* Khởi tạo xung clock */
static void BSP_USART2_Clock_Init (void)
{
	__HAL_RCC_GPIOD_CLK_ENABLE ();
	__HAL_RCC_USART2_CLK_ENABLE ();
}

/* Cấu hình chân PD4 kết nối tới RS485 */
static void BSP_USART2_GPIO_DERE_Init (void)
{
	// xoá dữ liệu rác trong ô nhớ RAM dùng để khởi tạo GPIO
	GPIO_InitTypeDef gpio = {0};

	// Kết nối PD4 tới RE/DE của RS485, câu lệnh bên dưới là đưa chân PD4 = 0
	HAL_GPIO_WritePin (GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);

	gpio.Pin = USART2_DERE_PIN;
	gpio.Mode = GPIO_MODE_OUTPUT_PP;
	gpio.Pull = GPIO_NOPULL;
	gpio.Speed = GPIO_SPEED_FREQ_LOW;

	// đẩy khởi tạo xuống phần cứng
	HAL_GPIO_Init (USART2_GPIO_PORT, &gpio);
}

/* Cấu hình chân PD5 và PD6 thành TX và RX */
static void BSP_USART2_GPIO_TXRX_Init (void)
{
	// Xoá dữ liệu rác trong RAM dùng để khởi tạo PD5 và PD6
	GPIO_InitTypeDef gpio = {0};

	// Khởi tạo chân, ko cần RESET chân trước khi khởi tạo bởi vì TX và RX còn chịu sự quản lí bởi RE/DE
	gpio.Pin = USART2_TX_PIN | USART2_RX_PIN;
	gpio.Mode = GPIO_MODE_AF_PP;
	gpio.Pull = GPIO_PULLUP;
	gpio.Speed = GPIO_SPEED_FREQ_HIGH;
	gpio.Alternate = USART2_GPIO_AF;

	// Đẩy khởi tạo xuống phần cứng
	HAL_GPIO_Init (USART2_GPIO_PORT, &gpio);
}

static void BSP_USART2_SetTransmitMode(void)
{
    HAL_GPIO_WritePin(
        USART2_GPIO_PORT,
        USART2_DERE_PIN,
        GPIO_PIN_SET
    );
}

static void BSP_USART2_SetReceiveMode(void)
{
    HAL_GPIO_WritePin(
        USART2_GPIO_PORT,
        USART2_DERE_PIN,
        GPIO_PIN_RESET
    );
}

/* Khởi tao thông số USART2
 * Lưu ý: main sẽ gọi hàm này đầu tiên, sau đó từ hàm ày mới nhảy sang các hàm khởi tạo clock, khởi tạo PD4, PD5 và PD6
 */
HAL_StatusTypeDef BSP_USART2_Init(void)
{
    BSP_USART2_Clock_Init ();
    BSP_USART2_GPIO_DERE_Init ();
    BSP_USART2_GPIO_TXRX_Init ();

    huart2.Instance = USART2;

    huart2.Init.BaudRate = USART2_BAUDRATE;
    huart2.Init.WordLength = USART2_WORD_LENGTH;
    huart2.Init.StopBits = USART2_STOP_BITS;
    huart2.Init.Parity = USART2_PARITY;

    huart2.Init.Mode = UART_MODE_TX_RX;

    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;

    huart2.Init.OverSampling = USART2_OVERSAMPLING;

    return UART_HW_Init(&huart2);
}

HAL_StatusTypeDef BSP_USART2_Transmit(
    const uint8_t *data,
    uint16_t size,
    uint32_t timeout)
{
    HAL_StatusTypeDef status;

    if ((data == NULL) || (size == 0U))
    {
        return HAL_ERROR;
    }

    BSP_USART2_SetTransmitMode();

    status = UART_HW_Transmit(
        &huart2,
        data,
        size,
        timeout
    );

    /*
     * HAL_UART_Transmit waits for TC
     * before returning HAL_OK.
     */
    BSP_USART2_SetReceiveMode();

    return status;
}

HAL_StatusTypeDef BSP_USART2_Receive(
    uint8_t *data,
    uint16_t size,
    uint32_t timeout
)
{
    if ((data == NULL) || (size == 0U))
    {
        return HAL_ERROR;
    }

    BSP_USART2_SetReceiveMode();

    return UART_HW_Receive(
        &huart2,
        data,
        size,
        timeout
    );
}

/* Hàm này để khi truyền dữ liệu, nó sẽ nhảy đến đây để lấy cấu hình UART2 được lưu trong huart2 */
UART_HandleTypeDef *BSP_USART2_GetHandle(void)
{
    return &huart2;
}

void BSP_USART2_FlushRx(void)
{
    __HAL_UART_CLEAR_OREFLAG(&huart2);
    __HAL_UART_CLEAR_FEFLAG(&huart2);
    __HAL_UART_CLEAR_NEFLAG(&huart2);
    __HAL_UART_CLEAR_PEFLAG(&huart2);

    while (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_RXNE) != RESET)
    {
        volatile uint32_t dummy = huart2.Instance->DR;
        (void)dummy;
    }
}
