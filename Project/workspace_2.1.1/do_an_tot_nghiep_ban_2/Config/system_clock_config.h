/*
 * clock_config.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef SYSTEM_CLOCK_CONFIG_H_
#define SYSTEM_CLOCK_CONFIG_H_

// Nhớ đổi lại khi chuyển từ module sang mạch PCB (8 --> 25)

/* External active oscillator frequency */
#define HSE_CLOCK_HZ       8000000U

/* Target system clock frequency */
#define SYSCLK_CLOCK_HZ    168000000U

/* PLL parameters */
#define PLL_M              8U
#define PLL_N              336U
#define PLL_P              RCC_PLLP_DIV2
#define PLL_Q              7U

#endif /* SYSTEM_CLOCK_CONFIG_H_ */
