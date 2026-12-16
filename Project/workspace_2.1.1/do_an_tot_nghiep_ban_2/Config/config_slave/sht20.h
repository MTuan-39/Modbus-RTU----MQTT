/*
 * sht20.h
 *
 * Cấu hình tĩnh (Data-driven) cho Slave cảm biến SHT20 RS-485
 */
#ifndef CONFIG_SLAVE_SHT20_H_
#define CONFIG_SLAVE_SHT20_H_

#include "modbus_config.h"

/* =========================================================
 * 1. Transaction Config (Cấp cho Modbus Master)
 * ========================================================= */
#define SHT20_SLAVE_ID              0x01U
#define SHT20_FUNCTION_CODE         MODBUS_FC_READ_HOLDING_REGS   /* 0x03 */

/* Bản đồ thanh ghi nội bộ của SHT20 (theo datasheet) */
#define SHT20_REG_SLAVE_ID          0x0000U
#define SHT20_REG_TEMPERATURE       0x0001U
#define SHT20_REG_HUMIDITY          0x0002U
#define SHT20_REG_BAUDRATE          0x0003U

/* Khung đọc gộp mặc định: 2 thanh ghi liên tiếp từ 0x0001 */
#define SHT20_READ_START_REG        SHT20_REG_TEMPERATURE
#define SHT20_READ_REG_COUNT        0x0002U
#define SHT20_TX_TIMEOUT_MS         MODBUS_RX_TIMEOUT_MS          /* 150 ms */

/* =========================================================
 * 2. Decoder Config (Cấp cho Data Processing)
 * ========================================================= */
/* Data ID duy nhất định danh dữ liệu trong Storage (RAM) & MQTT */
#define SHT20_DATA_ID_TEMP          0x0101U
#define SHT20_DATA_ID_HUMI          0x0102U

/* Vị trí offset tính từ SHT20_READ_START_REG */
#define SHT20_OFFSET_TEMP           0U      /* Thanh ghi 0x0001 */
#define SHT20_OFFSET_HUMI           1U      /* Thanh ghi 0x0002 */

/* Hệ số chuyển đổi: value = raw * scale + offset */
#define SHT20_TEMP_SCALE            0.01f
#define SHT20_TEMP_OFFSET           0.0f
#define SHT20_HUMI_SCALE            0.01f
#define SHT20_HUMI_OFFSET           0.0f

/* =========================================================
 * 3. Polling Config (Cấp cho Modbus Polling)
 * ========================================================= */
#define SHT20_POLLING_INTERVAL_MS   2000U
#define SHT20_RETRY_LIMIT           MODBUS_MAX_RETRY              /* 3 lần */
#define SHT20_RETRY_DELAY_MS        50U

#endif /* CONFIG_SLAVE_SHT20_H_ */
