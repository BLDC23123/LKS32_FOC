// src file: main.c
#include "basic.h"
#include "hardware_init.h"
#include "hardware_config.h"
#include "lks32mc08x.h"
#include "rtt_debug.h"
#include "delay.h"

/* USER CODE BEGIN Includes */
#include "MultiTimer.h"
#include "Global.h"
#include "VOFA.h"
#include "BLDC.h"

/* USER CODE END Includes */

/* USER CODE BEGIN Defines */
static const BLDC_CommutationConfig kComConfig = {
    .table       = BLDC_Table,
    .step_count  = 6,
    .apply_phase = ApplyPhase,
};

static BLDC_CommutationHandle gComHandle;
/* USER CODE END Defines */

int main()
{
    __disable_irq();
    Clock_Init();
    /* USER CODE BEGIN Main */
    /* USER CODE END Main */

    Common_GPIOInit();
    HALL_GPIOInit();
    UART0_GPIOInit();
    TIMER2_GPIOInit();
    MCPWM_GPIOInit();

    HALL_ModuleInit();
    UART0_ModuleInit();
    TIMER2_ModuleInit();
    MCPWM_ModuleInit();
    delay_init(MAIN_CLOCK);

    NVIC_EnableIRQ(HALL_IRQn);
    NVIC_EnableIRQ(UART0_IRQn);
    NVIC_EnableIRQ(TIMER2_IRQn);
    NVIC_EnableIRQ(MCPWM_IRQn);
    __enable_irq();

    BLDC_Commutation_Init(&gComHandle, &kComConfig);
    // Upper_Computer_Init(&Hall_1);
    BLDC_Commutation_SetDirection(&gComHandle, MOTOR_DIRECTION_CCW);
    while (1) {
        /* USER CODE BEGIN MainWhile */
        BLDC_Commutation_Step(&gComHandle);  // 依据当前方向推进或回退一步
        BLDC_Commutation_Apply(&gComHandle); // 根据当前步执行实际三相输出
        Upper_Computer_Show_Wave();
        /* USER CODE END MainWhile */
        delay_ms(10);
    }
}

/*************** (C) COPYRIGHT LINKO SEMICONDUCTOR *****END OF FILE**************/
