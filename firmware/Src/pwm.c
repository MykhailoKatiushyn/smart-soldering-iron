#include "pwm.h"
#include "stm32g030xx.h"

// Values for 20Hz freq

#define PWM_TIM3_PSC 3199U
#define PWM_TIM3_ARR 999U

void PWM_Init(void) {
    //1. Clock for GPIOB & TIM3
    
    RCC->IOPENR |= RCC_IOPENR_GPIOBEN;
    (void)RCC->IOPENR;

    RCC->APBENR1 |= RCC_APBENR1_TIM3EN;
    (void)RCC->APBENR1;

    //2. Set AF1 pin PB1
    GPIOB->AFR[0] &= ~(GPIO_AFRL_AFSEL1_Msk);
    GPIOB->AFR[0] |= (1U << GPIO_AFRL_AFSEL1_Pos);

    //3. Set PB1 mode to AF & Very Low Speed & Pull-Down
    GPIOB->OSPEEDR &= ~(GPIO_OSPEEDR_OSPEED1_Msk);  
    GPIOB->PUPDR = (GPIOB->PUPDR & ~GPIO_PUPDR_PUPD1_Msk) | GPIO_PUPDR_PUPD1_1; 
    GPIOB->MODER = (GPIOB->MODER & ~GPIO_MODER_MODE1_Msk) | GPIO_MODER_MODE1_1;
    
    //2. TIM3 PSC & ARR

    TIM3->PSC = PWM_TIM3_PSC;
    TIM3->ARR = PWM_TIM3_ARR;
    TIM3->CCR4 = 0U;

    //3. Clear OC4M & CC4S fields & Set Channel 4 as output
    TIM3->CCMR2 &= ~(TIM_CCMR2_OC4M_Msk | TIM_CCMR2_CC4S_Msk);
    
    //4. Set PWM mode 1 & Enable preload 
    TIM3->CCMR2 |= TIM_CCMR2_OC4M_1 | TIM_CCMR2_OC4M_2 | TIM_CCMR2_OC4PE;

    //5. Set active high polarity & Enable
    TIM3->CCER &= ~TIM_CCER_CC4P;
    TIM3->CCER |= TIM_CCER_CC4E;

    //6. Generate Update event to update prescaler value
    TIM3->EGR |= TIM_EGR_UG;

    //7. Enable timer & enable preload
    TIM3->CR1 |= TIM_CR1_CEN | TIM_CR1_ARPE;

}

pwm_status_t PWM_SetDuty(uint8_t percent) {
    if (percent > 100U) {
        return PWM_STATUS_ERROR_PARAM;
    }

    if (percent == 100U) {
        TIM3->CCR4 = PWM_TIM3_ARR+1U;
        return PWM_STATUS_OK;
    }
    if (percent == 0U) {
        TIM3->CCR4 = 0U;
        return PWM_STATUS_OK;
    }

    TIM3->CCR4 = ((percent * (PWM_TIM3_ARR + 1U)) / 100U);

    return PWM_STATUS_OK;
}