#ifndef PWM_H
#define PWM_H

#include <stdint.h>


void PWM_Init();
uint8_t PWM_SetDuty(uint8_t percent);

#endif