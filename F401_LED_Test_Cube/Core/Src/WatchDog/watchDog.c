/*
 * watchDog.c
 *
 *  Created on: Feb 7, 2026
 *      Author: Dell
 */

#define WATCHDOG_FILE
#include "watchDog.h"

/* ================= Global variables ================= */
//IWDG_HandleTypeDef hwdg;

/* ================= Function definitions ================= */

void Watchdog_Init(void)
{
    /* Enable LSI clock (required for IWDG) */
    __HAL_RCC_LSI_ENABLE();

    /* Wait till LSI is ready */
    while (__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY) == RESET)
    {
        /* wait */
    }

    /* Configure watchdog */
    hwdg.Instance = IWDG;
    hwdg.Init.Prescaler = WATCHDOG_PRESCALER;
    hwdg.Init.Reload    = WATCHDOG_RELOAD_VAL;

    if (HAL_IWDG_Init(&hwdg) != HAL_OK)
    {
        /* Initialization Error */
        while (1);
    }
}

void Watchdog_Refresh(void)
{
    HAL_IWDG_Refresh(&hwdg);
}

