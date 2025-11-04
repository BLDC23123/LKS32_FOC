#ifndef INTERRUPT_H_
#define INTERRUPT_H_

#include "lks32mc08x.h"
#include "interrupt.h"
#include "lks32mc08x_tim.h"
#include "lks32mc08x_hall.h"
#include "Global.h"

void SleepTimer_IRQHandler(void)
{
    while (1);
}

void GPIO_IRQHandler(void)
{
    while (1);
}

void VC3_IRQHandler(void)
{
    while (1);
}

void CSX_IRQHandler(void)
{
    while (1);
}

void NSX_IRQHandler(void)
{
    while (1);
}

void I2C0_IRQHandler(void)
{
    while (1);
}

void SPI0_IRQHandler(void)
{
    while (1);
}

volatile uint64_t Hall_Count = 0;
volatile float Hall_Speed = 0.0f;
uint16_t Hall_OverCount = 0;
uint16_t Hall_Over_Flag = 0;
uint32_t wid = 0;
void HALL_IRQHandler(void)
{
    if (HALL_GetIRQFlag(HALL_CAPTURE_EVENT)) {
        HALL_ClearIRQFlag(HALL_CAPTURE_EVENT);
        Hall_Count++;
        wid=HALL_WIDCount();
    }
    if (HALL_GetIRQFlag(HALL_OVERFLOW_EVENT)) {
        HALL_ClearIRQFlag(HALL_OVERFLOW_EVENT);
    }
}

void UTIMER0_IRQHandler(void)
{
    while (1);
}

void UTIMER1_IRQHandler(void)
{
    while (1);
}
volatile uint64_t Systick_ms = 0;
void UTIMER2_IRQHandler(void)
{
    if (TIM_GetIRQFlag(TIMER2, TIMER_IF_ZERO)) {
        TIM_ClearIRQFlag(TIMER2, TIMER_IF_ZERO);
        Systick_ms++;
    }
}

void UTIMER3_IRQHandler(void)
{
    while (1);
}

void ENCODER0_IRQHandler(void)
{
    while (1);
}

void ENCODER1_IRQHandler(void)
{
    while (1);
}

void ADC1_IRQHandler(void)
{
    while (1);
}

void ADC0_IRQHandler(void)
{
    while (1);
}

void MCPWM_IRQHandler(void)
{
    while (1);
}

void CMP_IRQHandler(void)
{
    while (1);
}

void UART1_IRQHandler(void)
{
    while (1);
}

void UART0_IRQHandler(void)
{
    while (1);
}

void SysTick_Handler(void)
{
    while (1);
}

#endif
