#ifndef RCC_H
#define RCC_H

typedef enum {
    RCC_STATUS_OK = 0,
    RCC_STATUS_TIMEOUT_HSI,
    RCC_STATUS_TIMEOUT_PLL,
    RCC_STATUS_TIMEOUT_SW,
    RCC_STATUS_FLASH_ERROR
} Rcc_status;

Rcc_status RCC_Init(void);

#endif