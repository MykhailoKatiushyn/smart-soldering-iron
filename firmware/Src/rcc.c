#include "rcc.h"
#include <stdint.h>
#include "stm32g030xx.h"

#define TIMEOUT             100000UL

#define PLL_M               2U
#define PLL_N               16U
#define PLL_R               2U


Rcc_status RCC_Init(void) {
    uint32_t timeout = TIMEOUT;

    while (((RCC->CR & RCC_CR_HSIRDY) == 0U) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return RCC_STATUS_TIMEOUT_HSI;
    }

    timeout = TIMEOUT;

    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY_Msk) | FLASH_ACR_LATENCY_1 | FLASH_ACR_PRFTEN;

    __DSB();

    while (((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != FLASH_ACR_LATENCY_1) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return RCC_STATUS_FLASH_ERROR;
    }

    timeout = TIMEOUT;

    RCC->CR &= ~RCC_CR_PLLON;
    
    while (((RCC->CR & RCC_CR_PLLRDY) != 0U) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return RCC_STATUS_TIMEOUT_PLL;
    }

    timeout = TIMEOUT;

    RCC->PLLCFGR = RCC_PLLCFGR_PLLSRC_HSI
                | (((PLL_M - 1U) << RCC_PLLCFGR_PLLM_Pos) & RCC_PLLCFGR_PLLM_Msk)
                | ((PLL_N << RCC_PLLCFGR_PLLN_Pos) & RCC_PLLCFGR_PLLN_Msk)
                | (((PLL_R - 1U) << RCC_PLLCFGR_PLLR_Pos) & RCC_PLLCFGR_PLLR_Msk)
                | RCC_PLLCFGR_PLLREN;

    RCC->CR |= RCC_CR_PLLON;
    
    while (((RCC->CR & RCC_CR_PLLRDY) == 0U) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return RCC_STATUS_TIMEOUT_PLL;
    }

    timeout = TIMEOUT;

    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | RCC_CFGR_SW_1;
    
    while (((RCC->CFGR & RCC_CFGR_SWS_Msk) != RCC_CFGR_SWS_PLLRCLK) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return RCC_STATUS_TIMEOUT_SW;
    }

    __DSB();
    __ISB();

    return RCC_STATUS_OK;
}