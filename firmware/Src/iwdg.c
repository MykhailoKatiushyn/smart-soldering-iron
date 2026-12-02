#include "iwdg.h"
#include "stm32g030xx.h"

#define FLSI_HIGHEST   38000UL
#define TIMEOUT_MS_MAX 27594UL
#define TIMEOUT_VAL    50000UL

#define IWDG_KEY_ENABLE        (0x0000CCCCUL)
#define IWDG_KEY_ENABLE_ACCESS (0x00005555UL)
#define IWDG_KEY_REFRESH       (0x0000AAAAUL)

iwdg_status_t IWDG_Init(uint32_t timeout_ms) {
    uint32_t timeout = TIMEOUT_VAL;

    if ((timeout_ms == 0U) || (timeout_ms > TIMEOUT_MS_MAX)) {
        return IWDG_STATUS_ERROR_PARAM;
    }

    uint32_t RLR_val = 0UL;
    uint8_t PR_val = 0U;

    for (PR_val = 0U; PR_val < 7U; PR_val++) {
        
        RLR_val = ((timeout_ms * FLSI_HIGHEST) / (1000U * (4U << PR_val))) - 1U;
        
        if (RLR_val <= IWDG_RLR_RL_Msk) {
            break;
        }
    }

    if (RLR_val > IWDG_RLR_RL_Msk) {
        return IWDG_STATUS_ERROR_PARAM;
    }

    //Disable clocking IWDG when debugging

    RCC->APBENR1 |= RCC_APBENR1_DBGEN;
    (void)RCC->APBENR1;
    DBG->APBFZ1 |= DBG_APB_FZ1_DBG_IWDG_STOP;

    // Enable watchdog
    IWDG->KR = IWDG_KEY_ENABLE;
    
    // Enable registers acces
    IWDG->KR = IWDG_KEY_ENABLE_ACCESS;
    
    // Write prescaler value
    IWDG->PR = (IWDG->PR & ~IWDG_PR_PR_Msk) | (PR_val << IWDG_PR_PR_Pos);

    // Wait for PVU flag to be 0

    while (((IWDG->SR & IWDG_SR_PVU_Msk) != 0U) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return IWDG_STATUS_ERROR_TIMEOUT_PVU;
    }

    // Write reload value

    IWDG->RLR = (IWDG->RLR & ~IWDG_RLR_RL_Msk) | (RLR_val << IWDG_RLR_RL_Pos);

    // Wait for RVU flag to be 0

    while (((IWDG->SR & IWDG_SR_RVU_Msk) != 0U) && (timeout > 0U)) {
        timeout--;
    }
    if (timeout == 0U) {
        return IWDG_STATUS_ERROR_TIMEOUT_RVU;
    }

    timeout = TIMEOUT_VAL;

    // Feed the dog

    IWDG->KR = IWDG_KEY_REFRESH;



    return IWDG_STATUS_OK;
}

void IWDG_Refresh(void) {
    IWDG->KR = IWDG_KEY_REFRESH;
}

bool IWDG_IsResetDetected(void) {
    return ((RCC->CSR & RCC_CSR_IWDGRSTF_Msk) != 0U);
}

void IWDG_ClearResetFlags(void) {
    RCC->CSR |= RCC_CSR_RMVF;
}