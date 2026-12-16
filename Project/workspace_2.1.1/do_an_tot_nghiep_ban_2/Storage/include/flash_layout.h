
/*
 * flash_layout.h
 *
 * Bản đồ phân vùng bộ nhớ Flash ngoài W25Q32 (4 MB)
 */
#ifndef INCLUDE_FLASH_LAYOUT_H_
#define INCLUDE_FLASH_LAYOUT_H_

#include "w25qxx_config.h"

/* Mã JEDEC ID kỳ vọng của Winbond W25Q32 */
#define W25Q32_JEDEC_MFR_ID             0xEFU
#define W25Q32_JEDEC_MEM_TYPE           0x40U
#define W25Q32_JEDEC_CAPACITY_ID        0x16U

/* Phân vùng 1: Cấu hình hệ thống (64 KB: 0x000000 - 0x00FFFF) */
#define FLASH_REGION_CONFIG_ADDR        0x00000000UL
#define FLASH_REGION_CONFIG_SIZE        (64UL * 1024UL)

/* Phân vùng 2: Lưu sự kiện lỗi MQTT cho Diagnostics (8 KB = 2 Sector: 0x010000 - 0x011FFF) */
#define FLASH_REGION_DIAG_ERR_ADDR      0x00010000UL
#define FLASH_REGION_DIAG_ERR_SECTORS   2U
#define FLASH_REGION_DIAG_ERR_SIZE      (FLASH_REGION_DIAG_ERR_SECTORS * W25QXX_SECTOR_SIZE)

/* Kích thước cố định mỗi slot bản ghi lỗi trên Flash (chia hết cho Page 256B) */
#define FLASH_DIAG_SLOT_SIZE            64U
#define FLASH_DIAG_SLOTS_PER_SECTOR     (W25QXX_SECTOR_SIZE / FLASH_DIAG_SLOT_SIZE)
#define FLASH_DIAG_MAX_SLOTS            (FLASH_REGION_DIAG_ERR_SECTORS * FLASH_DIAG_SLOTS_PER_SECTOR)

/* Phân vùng 3: Dự phòng mở rộng / OTA (từ 0x020000 trở đi) */
#define FLASH_REGION_RESERVED_ADDR      0x00020000UL

#endif /* INCLUDE_FLASH_LAYOUT_H_ */

