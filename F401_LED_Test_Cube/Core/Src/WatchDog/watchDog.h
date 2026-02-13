/*
 * watchDog.h
 *
 *  Created on: Feb 7, 2026
 *      Author: Dell
 */

#ifndef SRC_WATCHDOG_WATCHDOG_H_
#define SRC_WATCHDOG_WATCHDOG_H_


#include "stm32f4xx_hal.h"
#include <stdint.h>

/* ================= Watchdog EXTERN handling ================= */
#ifdef WATCHDOG_FILE
#define WATCHDOG_EXTERN
#else
#define WATCHDOG_EXTERN extern
#endif

/* ================= Public macros ================= */

/* Timeout calculation:
 * LSI ≈ 32 kHz
 * Prescaler = 64
 * Reload = 1000
 * Timeout ≈ (1000 + 1) / (32000 / 64) ≈ 2 seconds
 */
#define WATCHDOG_PRESCALER   IWDG_PRESCALER_64
#define WATCHDOG_RELOAD_VAL  1000U

/* ================= Global variables ================= */
WATCHDOG_EXTERN IWDG_HandleTypeDef hwdg;

/* ================= Function declarations ================= */

/**
 * @brief  Initialize and start Independent Watchdog
 * @note   Once started, IWDG cannot be stopped
 */
WATCHDOG_EXTERN void Watchdog_Init(void);

/**
 * @brief  Refresh (feed) the watchdog
 */
WATCHDOG_EXTERN void Watchdog_Refresh(void);

#endif /* SRC_WATCHDOG_WATCHDOG_H_ */
