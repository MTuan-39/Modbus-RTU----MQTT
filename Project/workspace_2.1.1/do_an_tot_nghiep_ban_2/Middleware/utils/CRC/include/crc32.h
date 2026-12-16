
#ifndef UTILS_CRC_INCLUDE_CRC32_H_
#define UTILS_CRC_INCLUDE_CRC32_H_

#include <stdint.h>
#include <stddef.h>

/* Tính CRC-32 cho 1 vùng nhớ liền mạch */
uint32_t CRC32_Compute(const uint8_t *data, size_t len);

/* Cập nhật CRC-32 nối tiếp cho nhiều đoạn dữ liệu */
uint32_t CRC32_Update(uint32_t current_crc, const uint8_t *data, size_t len);

#endif /* UTILS_CRC_INCLUDE_CRC32_H_ */
