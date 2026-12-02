#ifndef BUTTONS_FSM_H
#define BUTTONS_FSM_H

typedef enum {
    BTN_EVT_NONE = 0,
    BTN_EVT_SHORT_CLICK,
    BTN_EVT_LONG_PRESS,
    BTN_EVT_AUTO_REPEAT,
} button_event_t;

typedef enum {
    BTN_ID_0 = 0,
    BTN_ID_1,
    BTN_ID_2,
} button_id_t;

void Buttons_Init(void);
void Buttons_Update(void);
button_event_t Button_GetEvent(button_id_t btn_id);

#endif