#include "rcc.h"
#include "systick.h"
#include "iwdg.h"
#include "pwm.h"
#include <stdbool.h>
#include "buttons_fsm.h"


#define FCPU 64000000U
#define FTICK 1000U

int main(void) {
    RCC_Init();
    SysTick_Init(FCPU, FTICK);
    IWDG_Init(1000U);
    Buttons_Init();
    
    PWM_Init();
    PWM_SetDuty(0U);
    
    uint32_t time = SysTick_GetTick();
    uint8_t duty = 0U;

    while (1) {
        if (SysTick_IsTimeout(time, 10U)) {
            time += 10U;
            Buttons_Update();
            button_event_t event = Button_GetEvent(0);
            
            switch (event) {
                case BTN_EVT_SHORT_CLICK:
                    if (duty >= 100U) {
                        duty = 0U;
                    } else {
                        duty += 10U;
                    }
                    
                    PWM_SetDuty(duty);
                    break;
                    
                case BTN_EVT_LONG_PRESS:
                    PWM_SetDuty(0U);
                    break;
                default:
                    break;
            }
        }

        IWDG_Refresh();
    }
}