#include "adc.h"
#include "stm32g030xx.h"
#include "systick.h"

#define ADC_VRE_TIME_MS 2U // Roughly 

adc_status_t ADC_Init(uint8_t sample_mode) {
    if (sample_mode > 7U) {
        return ADC_STATUS_ERROR_PARAM;
    }

    //1. Enable clock for GPIOA & ADC
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;
    (void)RCC->IOPENR;
    RCC->APBENR2 |= RCC_APBENR2_ADCEN;
    (void)RCC->APBENR2;

    //2. Disable pull-up/down & Analog mode
    GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD2_Msk;
    GPIOA->MODER |= GPIO_MODER_MODE2_Msk;

    //3. Synchronous clock mode PLCK/2
    ADC1->CFGR2 = (ADC1->CFGR2 & ~ADC_CFGR2_CKMODE_Msk) | ADC_CFGR2_CKMODE_0;

    //4. Enable ADC voltage regulator & wait 20us
    ADC1->CR |= ADC_CR_ADVREGEN_Msk;

    SysTick_DelayMs(ADC_VRE_TIME_MS); // Need Improvment: precise non-blocking delay in us
    //5. Calibration
    ADC1->CR |= ADC_CR_ADCAL;
    
    while ((ADC1->CR & ADC_CR_ADCAL_Msk) != 0U); //Need Improvment: Create timeout
    
    //6. Reset ADRDY flag & Enable ADC
    ADC1->ISR = ADC_ISR_ADRDY;
    ADC1->CR |= ADC_CR_ADEN;

    while ((ADC1->ISR & ADC_ISR_ADRDY_Msk) == 0U); //Need Improvment: Create timeout

    //7. Sample time
    ADC1->SMPR = (ADC1->SMPR & ~ADC_SMPR_SMP1_Msk) | (sample_mode << ADC_SMPR_SMP1_Pos);
    ADC1->SMPR &= ~ADC_SMPR_SMPSEL2_Msk;

    //8. Select channel 2
    ADC1->ISR = ADC_ISR_CCRDY;
    ADC1->CHSELR = ADC_CHSELR_CHSEL2;
    while ((ADC1->ISR & ADC_ISR_CCRDY) == 0U);
    
    return ADC_STATUS_OK;
}

uint16_t ADC_Read(void) {
    ADC1->CR |= ADC_CR_ADSTART;
    while ((ADC1->ISR & ADC_ISR_EOC_Msk) == 0U); //Need improvment: Create timeout
    return ADC1->DR;
}