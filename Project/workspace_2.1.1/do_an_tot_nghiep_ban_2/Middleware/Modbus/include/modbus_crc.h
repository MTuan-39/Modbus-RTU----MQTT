/*
 * modbus_crc.h
 *
 * Tính và kiểm tra CRC-16 chuẩn Modbus RTU (poly 0xA001, init 0xFFFF)
 */
#ifndef MODBUS_INCLUDE_MODBUS_CRC_H_
#define MODBUS_INCLUDE_MODBUS_CRC_H_

#include <stdint.h>
#include <stdbool.h>

/* Tính CRC-16 cho mảng byte độ dài len */
uint16_t Modbus_CRC16_Compute(const uint8_t *buf, uint16_t len);

/* Kiểm tra 2 byte CRC (Low trước, High sau) ở cuối frame độ dài total_len */
bool Modbus_CRC16_Verify(const uint8_t *frame, uint16_t total_len);

#endif /* MODBUS_INCLUDE_MODBUS_CRC_H_ */
