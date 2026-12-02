#include "stm32g030xx.h"

#include "rcc.h"
#include "systick.h"
#include "iwdg.h"
#include <stdbool.h>

#define FCPU 64000000U
#define FTICK 1000U

int main(void) {
    RCC_Init();
    SysTick_Init(FCPU, FTICK);
    IWDG_Init(1000U);



    RCC->IOPENR |= RCC_IOPENR_GPIOBEN;
    GPIOB->MODER &= ~GPIO_MODER_MODE2_Msk;
    GPIOB->MODER |= GPIO_MODER_MODE2_0;
    GPIOB->BSRR = GPIO_BSRR_BS2;
    
    bool flag = false;

    if (IWDG_IsResetDetected()) {
        flag = true;
        IWDG_ClearResetFlags();
    }

    uint8_t cnt = 0;

    while (1) {
        if (!flag) {
            GPIOB->ODR ^= GPIO_ODR_OD2;
            SysTick_DelayMs(250U);

            if (cnt < 60) {
                IWDG_Refresh();
            }
            cnt++;

        } else {
            GPIOB->ODR ^= GPIO_ODR_OD2;
            SysTick_DelayMs(10U);
            IWDG_Refresh();
        }
    }
}