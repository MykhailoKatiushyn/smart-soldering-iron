#include "rcc.h"
#include "systick.h"
#include "iwdg.h"
#include "pwm.h"
#include "buttons_fsm.h"


#define FCPU 64000000U
#define FTICK 1000U

#define BUTTON_UPDATE_TIME 10U
#define PWM_DUTY_STEP      10U

int main(void) {
    RCC_Init();
    SysTick_Init(FCPU, FTICK);
    IWDG_Init(120U);
    Buttons_Init();
    
    PWM_Init();
    PWM_SetDuty(0U);
    
    uint32_t time = SysTick_GetTick();
    uint8_t duty = 0U;

    while (1) {
        if (SysTick_IsTimeout(time, BUTTON_UPDATE_TIME)) {
            time += BUTTON_UPDATE_TIME;
            Buttons_Update();
            button_event_t event = Button_GetEvent(BTN_ID_0);
            
            switch (event) {
                case BTN_EVT_SHORT_CLICK:
                    if (duty >= 100U) {
                        duty = 0U;
                    } else {
                        duty += PWM_DUTY_STEP;
                    }
                    
                    PWM_SetDuty(duty);
                    break;
                    
                case BTN_EVT_LONG_PRESS:
                    duty = 0U;
                    PWM_SetDuty(duty);
                    break;
                default:
                    break;
            }
        }

        IWDG_Refresh();
    }
}