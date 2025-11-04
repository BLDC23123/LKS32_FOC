// header file: hardware_init.h
#ifndef _HARDWAREINIT_H
#define _HARDWAREINIT_H

#include "basic.h"
#include "lks32mc08x_lib.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

void Common_GPIOInit(void);
void HALL_GPIOInit(void);
void UART0_GPIOInit(void);
void TIMER2_GPIOInit(void);
void MCPWM_GPIOInit(void);
/* USER CODE BEGIN GPIOs */

/* USER CODE END GPIOs */
//////////////////////////////////////////////////////////////////////////

void Clock_Init(void);
void HALL_ModuleInit(void);
void UART0_ModuleInit(void);
void TIMER2_ModuleInit(void);
void MCPWM_ModuleInit(void);
/* USER CODE BEGIN Periphs */

/* USER CODE END Periphs */
void SoftDelay(u32 cnt);

#endif

/*************** (C) COPYRIGHT LINKO SEMICONDUCTOR *****END OF FILE**************/

