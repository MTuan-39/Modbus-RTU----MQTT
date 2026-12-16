/*
 * cc.h - Cấu hình trình biên dịch ARM GCC cho LwIP trên STM32F407
 */
#ifndef ARCH_CC_H_
#define ARCH_CC_H_

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/time.h>

#define LWIP_NO_STDINT_H                0
#define LWIP_NO_INTTYPES_H              0

/* Macro đóng gói struct của GCC */
#define PACK_STRUCT_FIELD(x)            x
#define PACK_STRUCT_STRUCT              __attribute__((packed))
#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_END

#define LWIP_PLATFORM_DIAG(x)           do { } while (0)
#define LWIP_PLATFORM_ASSERT(x)         do { } while (0)

#define LWIP_RAND()                     ((u32_t)rand())

#endif /* ARCH_CC_H_ */
