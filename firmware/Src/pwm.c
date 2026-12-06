#include "pwm.h"
#include "stm32g030xx.h"

// Values for 20Hz freq

#define PSC_VAL 3199U
#define ARR_VAL 999U

void PWM_Init() {
    //1. Clock for GPIOB & TIM3
    
    RCC->IOPENR |= RCC_IOPENR_GPIOBEN;
    RCC->APBENR1 |= RCC_APBENR1_TIM3EN;


    //2. TIM3 PSC & ARR

    TIM3->PSC = PSC_VAL;
    TIM3->ARR = ARR_VAL;
    TIM3->CCR4 = 0U;

    //3. Clear OC4M & CC4S fields, set Channel 4 as output
    TIM3->CCMR2 &= ~(TIM_CCMR2_OC4M_Msk | TIM_CCMR2_CC4S_Msk);
    
    //4. Set PWM mode 1 - 0110 & Enable preload 
    TIM3->CCMR2 |= (6U << TIM_CCMR2_OC4M_Pos) | TIM_CCMR2_OC4PE;

    //5. Set active high polarity & Enable
    TIM3->CCER &= ~TIM_CCER_CC4P;
    TIM3->CCER |= TIM_CCER_CC4E;

    //6. Generate Update event to update psc value
    TIM3->EGR |= TIM_EGR_UG;

    //7. Enable
    TIM3->CR1 |= TIM_CR1_CEN | TIM_CR1_ARPE;

    //8. Set AF1 pin PB1
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL1_Msk);
    GPIOB->AFR[0] |= (1U << GPIO_AFRL_AFSEL1_Pos);

    //9. Set PB1 mode to AF
    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED1_Msk);  
    GPIOB->PUPDR = (GPIOB->PUPDR & ~GPIO_PUPDR_PUPD1_Msk) | GPIO_PUPDR_PUPD1_1; 
    GPIOB->MODER = (GPIOB->MODER & ~GPIO_MODER_MODE1_Msk) | GPIO_MODER_MODE1_1;
}

uint8_t PWM_SetDuty(uint8_t percent) {
    if (percent > 100U) {
        return 1U;
    }

    if (percent == 100U) {
        TIM3->CCR4 = ARR_VAL+1U;
        return 0U;
    }
    if (percent == 0U) {
        TIM3->CCR4 = 0U;
        return 0U;
    }

    TIM3->CCR4 = ((percent * (ARR_VAL + 1U)) / 100U);

    return 0U;
}