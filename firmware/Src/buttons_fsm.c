#include "buttons_fsm.h"
#include "stm32g030xx.h"
#include <stdbool.h>
#include <stdint.h>

#define BUTTON_AMOUNT 3U

typedef struct {
    GPIO_TypeDef* PORT;
    uint32_t MASK;
} buttons_cfg_t;

const static buttons_cfg_t buttons_cfg[BUTTON_AMOUNT] = {
    [0] = {
        .PORT = GPIOA,
        .MASK = GPIO_IDR_ID15_Msk
    },
    [1] = {
        .PORT = GPIOB,
        .MASK = GPIO_IDR_ID5_Msk
    },
    [2] = {
        .PORT = GPIOB,
        .MASK = GPIO_IDR_ID6_Msk
    }
};

typedef enum {
    BTN_CRNT_STATE_IDLE = 0,
    BTN_CRNT_STATE_PRESSED,
    BTN_CRNT_STATE_LONG_PRESSED,
} button_crnt_state_t;

typedef struct {
    uint8_t history;
    bool is_pressed;
    button_crnt_state_t state;
    uint16_t hold_ticks;
    button_event_t pending_event;
} buttons_data_t;

static buttons_data_t buttons_data[3] = {0};

void Buttons_Init(void) {
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN | RCC_IOPENR_GPIOBEN;
    (void)RCC->IOPENR;

    GPIOA->MODER &= ~(GPIO_MODER_MODE15_Msk);
    GPIOB->MODER &= ~(GPIO_MODER_MODE5_Msk | GPIO_MODER_MODE6_Msk);

    GPIOA->PUPDR = (GPIOA->PUPDR & ~GPIO_PUPDR_PUPD15_Msk) | GPIO_PUPDR_PUPD15_0;
    GPIOB->PUPDR = (GPIOB->PUPDR & ~(GPIO_PUPDR_PUPD5_Msk | GPIO_PUPDR_PUPD6_Msk))
    | GPIO_PUPDR_PUPD5_0 | GPIO_PUPDR_PUPD6_0;

}

void Buttons_Update(void) {
    for (uint8_t i = 0U; i < BUTTON_AMOUNT; i++) {
        uint32_t raw_val = buttons_cfg[i].PORT->IDR & buttons_cfg[i].MASK;
        
        uint8_t btn_val = (raw_val == 0) ? 1U : 0U;
        
        buttons_data[i].history = (buttons_data[i].history << 1U) | btn_val;

        if ((buttons_data[i].history & 0x07U) == 0x07U) {
            buttons_data[i].is_pressed = true;
        }

        if ((buttons_data[i].history & 0x07U) == 0x00U) {
            buttons_data[i].is_pressed = false;
        }

        switch (buttons_data[i].state) {
            case BTN_CRNT_STATE_IDLE:
                
                if (buttons_data[i].is_pressed == true) {
                    buttons_data[i].hold_ticks = 0U;
                    buttons_data[i].state = BTN_CRNT_STATE_PRESSED;
                }

                break;

            case BTN_CRNT_STATE_PRESSED:
                
                if (buttons_data[i].is_pressed == false) {
                        buttons_data[i].pending_event = BTN_EVT_SHORT_CLICK;
                        buttons_data[i].state = BTN_CRNT_STATE_IDLE;
                } else {
                    buttons_data[i].hold_ticks++;

                    if (buttons_data[i].hold_ticks >= 150U) {
                        buttons_data[i].hold_ticks = 0U;
                        buttons_data[i].pending_event = BTN_EVT_LONG_PRESS;
                        buttons_data[i].state = BTN_CRNT_STATE_LONG_PRESSED;
                    }
                }

                break;

            case BTN_CRNT_STATE_LONG_PRESSED:
                if (buttons_data[i].is_pressed == false) {
                    buttons_data[i].state = BTN_CRNT_STATE_IDLE;
                } else {
                    buttons_data[i].hold_ticks++;
                    if (buttons_data[i].hold_ticks >= 15U) {
                        buttons_data[i].pending_event = BTN_EVT_AUTO_REPEAT;
                        buttons_data[i].hold_ticks = 0U;
                    }
                }

                break;
            
            default:
                buttons_data[i].hold_ticks = 0U;
                buttons_data[i].pending_event = BTN_EVT_NONE;
                buttons_data[i].state = BTN_CRNT_STATE_IDLE;
                break;
        }

    }
}

button_event_t Button_GetEvent(button_id_t btn_id) {
    if (btn_id >= BUTTON_AMOUNT) {
        return BTN_EVT_NONE;
    }

    button_event_t temp = buttons_data[btn_id].pending_event;

    buttons_data[btn_id].pending_event = BTN_EVT_NONE;

    return temp;
}