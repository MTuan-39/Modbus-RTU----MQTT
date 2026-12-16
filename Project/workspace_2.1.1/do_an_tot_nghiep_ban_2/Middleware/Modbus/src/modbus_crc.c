/*
 * modbus_crc.c
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
/*
 * modbus_crc.c
 */
#include "modbus_crc.h"
#include <stddef.h>

uint16_t Modbus_CRC16_Compute(const uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFFU;

    if ((buf == NULL) || (len == 0U))
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < len; i++)
    {
        crc ^= (uint16_t)buf[i];
        for (uint8_t bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 0x0001U) != 0U)
            {
                crc = (crc >> 1U) ^ 0xA001U;
            }
            else
            {
                crc >>= 1U;
            }
        }
    }

    return crc;
}

bool Modbus_CRC16_Verify(const uint8_t *frame, uint16_t total_len)
{
    if ((frame == NULL) || (total_len < 4U))
    {
        return false;
    }

    uint16_t calc_crc = Modbus_CRC16_Compute(frame, (uint16_t)(total_len - 2U));
    uint16_t recv_crc = (uint16_t)frame[total_len - 2U] |
                        ((uint16_t)frame[total_len - 1U] << 8U);

    return (calc_crc == recv_crc);
}

