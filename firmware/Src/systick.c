#include "systick.h"
#include "stm32g030xx.h"

static volatile uint32_t uptime_ms = 0UL;

void SysTick_Handler(void) {
    uptime_ms++;
}

systick_status_t SysTick_Init(uint32_t hclk_freq_hz, uint32_t tick_rate_hz) {
    if (tick_rate_hz == 0U || hclk_freq_hz == 0U) {
        return SYSTICK_STATUS_ERROR_PARAM;
    }

    uint32_t load_val = (hclk_freq_hz) / (tick_rate_hz);

    if (load_val == 0U) {
        return SYSTICK_STATUS_ERROR_RELOAD_OUT_OF_RANGE;
    }

    if (load_val - 1U > SysTick_LOAD_RELOAD_Msk) {
        return SYSTICK_STATUS_ERROR_RELOAD_OUT_OF_RANGE;
    }

    SysTick->LOAD = load_val - 1U;
    SysTick->VAL = 0U;
    
    NVIC_SetPriority(SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;

    return SYSTICK_STATUS_OK;
}

uint32_t SysTick_GetTick(void) {
    return uptime_ms;
}

bool SysTick_IsTimeout(uint32_t start_time, uint32_t delay_ms) {
    return ((SysTick_GetTick() - start_time) >= delay_ms);
}

void SysTick_DelayMs(uint32_t delay_ms) {
    if (delay_ms == 0U) {
        return;
    }

    const uint32_t start_time = SysTick_GetTick();

    while (!SysTick_IsTimeout(start_time, delay_ms));
}