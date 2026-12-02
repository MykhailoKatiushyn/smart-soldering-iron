#ifndef  IWDG_H
#define  IWDG_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    IWDG_STATUS_OK = 0,
    IWDG_STATUS_ERROR_PARAM,
    IWDG_STATUS_ERROR_TIMEOUT_PVU,
    IWDG_STATUS_ERROR_TIMEOUT_RVU
} iwdg_status_t;

iwdg_status_t IWDG_Init(uint32_t timeout_ms);

void IWDG_Refresh(void);

bool IWDG_IsResetDetected(void);
void IWDG_ClearResetFlags(void);

#endif