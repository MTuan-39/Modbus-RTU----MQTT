/*
 * crc32.c
 *
 *  Created on: Oct 8, 2026
 *      Author: Admin
 */
/*
 * crc32.c
 */
#include "crc32.h"

#define CRC32_POLY_REVERSED     0xEDB88320UL
#define CRC32_INIT_VALUE        0xFFFFFFFFUL

uint32_t CRC32_Update(uint32_t current_crc, const uint8_t *data, size_t len)
{
    if ((data == NULL) || (len == 0U))
    {
        return current_crc;
    }

    uint32_t crc = current_crc;
    for (size_t i = 0U; i < len; i++)
    {
        crc ^= (uint32_t)data[i];
        for (uint8_t bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 1UL) != 0UL)
            {
                crc = (crc >> 1U) ^ CRC32_POLY_REVERSED;
            }
            else
            {
                crc >>= 1U;
            }
        }
    }

    return crc;
}

uint32_t CRC32_Compute(const uint8_t *data, size_t len)
{
    uint32_t crc = CRC32_Update(CRC32_INIT_VALUE, data, len);
    return (crc ^ CRC32_INIT_VALUE);
}

