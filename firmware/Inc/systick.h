#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    SYSTICK_STATUS_OK = 0,
    SYSTICK_STATUS_ERROR_PARAM,
    SYSTICK_STATUS_ERROR_RELOAD_OUT_OF_RANGE
} systick_status_t;


systick_status_t SysTick_Init(uint32_t hclk_freq_hz, uint32_t tick_rate_hz);
uint32_t SysTick_GetTick(void);
bool SysTick_IsTimeout(uint32_t start_time, uint32_t delay_ms);
void SysTick_DelayMs(uint32_t delay_ms);

#endif