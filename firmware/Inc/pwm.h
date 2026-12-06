#ifndef PWM_H
#define PWM_H

#include <stdint.h>

typedef enum {
    PWM_STATUS_OK = 0,
    PWM_STATUS_ERROR_PARAM
} pwm_status_t;

void PWM_Init(void);
pwm_status_t PWM_SetDuty(uint8_t percent);

#endif