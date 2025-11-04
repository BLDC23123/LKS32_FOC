// src file: hardware_init.c
#include "hardware_init.h"
#include "lks32mc08x_gpio.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */


void Clock_Init(void)
{
    SYS_InitTypeDef SYS_InitStruct;

    SYS_StructInit (&SYS_InitStruct);
    SYS_InitStruct.PLL_SrcSel = SYS_PLLSRSEL_RCH;
    SYS_InitStruct.Clk_Sel = CLK_SEL_PLL;
    SYS_InitStruct.PLL_DivSel = BIT0|BIT1|BIT2|BIT3|BIT4|BIT5|BIT6|BIT7;
    SYS_InitStruct.Clk_DivSPI = SYS_Clk_SPIDiv1;
    SYS_InitStruct.Clk_DivUART = SYS_Clk_UARTDiv1;
    SYS_InitStruct.Clk_FEN = SYS_Module_I2C;
    SYS_InitStruct.WDT_Ena = DISABLE;
    SYS_InitStruct.PORFilter_Ena = DISABLE;
    /* USER CODE BEGIN Clock_Init */
    
    /* USER CODE END Clock_Init */
    SYS_Init(&SYS_InitStruct);
}

void Common_GPIOInit(void)
{

    /* USER CODE BEGIN Common_GPIOInit */
    
    /* USER CODE END Common_GPIOInit */
}

void HALL_GPIOInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_PODEna = DISABLE;
    GPIO_Init(GPIO2, &GPIO_InitStruct);

    GPIO_PinAFConfig(GPIO2, GPIO_PinSource_4, AF2_HALL);
    GPIO_PinAFConfig(GPIO2, GPIO_PinSource_5, AF2_HALL);
    GPIO_PinAFConfig(GPIO2, GPIO_PinSource_6, AF2_HALL);
    /* USER CODE BEGIN HALL_GPIOInit */
    
    /* USER CODE END HALL_GPIOInit */
}

void UART0_GPIOInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_15;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_PODEna = DISABLE;
    GPIO_Init(GPIO0, &GPIO_InitStruct);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_PODEna = DISABLE;
    GPIO_Init(GPIO1, &GPIO_InitStruct);

    GPIO_PinAFConfig(GPIO0, GPIO_PinSource_15, AF4_UART);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_0, AF4_UART);
    /* USER CODE BEGIN UART0_GPIOInit */
    
    /* USER CODE END UART0_GPIOInit */
}

void TIMER2_GPIOInit(void)
{
    /* USER CODE BEGIN TIMER2_GPIOInit */
    
    /* USER CODE END TIMER2_GPIOInit */
}

void MCPWM_GPIOInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_7 | GPIO_Pin_6 | GPIO_Pin_9 | GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_PODEna = DISABLE;
    GPIO_Init(GPIO1, &GPIO_InitStruct);

    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_5, AF3_MCPWM);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_4, AF3_MCPWM);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_7, AF3_MCPWM);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_6, AF3_MCPWM);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_9, AF3_MCPWM);
    GPIO_PinAFConfig(GPIO1, GPIO_PinSource_8, AF3_MCPWM);
    /* USER CODE BEGIN MCPWM_GPIOInit */
    
    /* USER CODE END MCPWM_GPIOInit */
}
//////////////////////////////////////////////////////////////////////////

void HALL_ModuleInit(void)
{
    HALL_InitTypeDef HALL_InitStruct;

    HALL_StructInit(&HALL_InitStruct);
    HALL_InitStruct.FilterLen = 512;
    HALL_InitStruct.ClockDivision = HALL_CLK_DIV8;
    HALL_InitStruct.Filter75_Ena = ENABLE;
    HALL_InitStruct.HALL_Ena = ENABLE;
    HALL_InitStruct.Capture_IRQ_Ena = ENABLE;
    HALL_InitStruct.OverFlow_IRQ_Ena = ENABLE;
    HALL_InitStruct.CountTH = 16777216-1;
    HALL_InitStruct.softIE = DISABLE;
    /* USER CODE BEGIN HALL_ModuleInit */
    
    /* USER CODE END HALL_ModuleInit */
    HALL_Init(&HALL_InitStruct);
}

void UART0_ModuleInit(void)
{
    UART_InitTypeDef UART_InitStruct;

    UART_StructInit(&UART_InitStruct);
    UART_InitStruct.BaudRate = 115200;
    UART_InitStruct.WordLength = UART_WORDLENGTH_8b;
    UART_InitStruct.StopBits = UART_STOPBITS_1b;
    UART_InitStruct.FirstSend = UART_FIRSTSEND_LSB;
    UART_InitStruct.ParityMode = UART_Parity_NO;
    UART_InitStruct.MultiDropEna = DISABLE;
    UART_InitStruct.Bit9Value = 0;
    UART_InitStruct.Match485Addr = 0;
    UART_InitStruct.IRQEna = 0;
    UART_InitStruct.RXD_INV = DISABLE;
    UART_InitStruct.TXD_INV = DISABLE;
    /* USER CODE BEGIN UART0_ModuleInit */
    
    /* USER CODE END UART0_ModuleInit */
    UART_Init(UART0, &UART_InitStruct);
}

void TIMER2_ModuleInit(void)
{
    TIM_TimerInitTypeDef TIMER_InitStruct;

    TIM_TimerStrutInit(&TIMER_InitStruct);
    TIMER_InitStruct.Timer_CH0_WorkMode = TIMER_OPMode_CMP;
    TIMER_InitStruct.Timer_CH0_CapMode = TIMER_CapMode_None;
    TIMER_InitStruct.Timer_CH0Output = 0;
    TIMER_InitStruct.Timer_CH1_WorkMode = TIMER_OPMode_CMP;
    TIMER_InitStruct.Timer_CH1_CapMode = TIMER_CapMode_None;
    TIMER_InitStruct.Timer_CH1Output = 0;
    TIMER_InitStruct.Timer_TH = 96000-1;
    TIMER_InitStruct.Timer_CMP0 = 0;
    TIMER_InitStruct.Timer_CMP1 = 0;
    TIMER_InitStruct.Timer_Filter0 = 0;
    TIMER_InitStruct.Timer_Filter1 = 0;
    TIMER_InitStruct.Timer_ClockDiv = TIM_Clk_Div1;
    TIMER_InitStruct.Timer_IRQEna = Timer_IRQEna_Zero;
    /* USER CODE BEGIN TIMER2_ModuleInit */
    
    /* USER CODE END TIMER2_ModuleInit */
    TIM_TimerInit(TIMER2, &TIMER_InitStruct);
    TIM_TimerCmd(TIMER2, ENABLE);
}

void MCPWM_ModuleInit(void)
{
    MCPWM_InitTypeDef MCPWM_InitStruct;

    MCPWM_StructInit(&MCPWM_InitStruct);
    MCPWM_InitStruct.MCPWM_PERIOD = 3000;
    MCPWM_InitStruct.CLK_DIV = 0;
    MCPWM_InitStruct.MCLK_EN = ENABLE;
    MCPWM_InitStruct.MCPWM_Cnt_EN = ENABLE;
    MCPWM_InitStruct.GPIO_BKIN_Filter = 0;
    MCPWM_InitStruct.CMP_BKIN_Filter = 0;
    MCPWM_InitStruct.MCPWM_WorkModeCH0 = CENTRAL_PWM_MODE;
    MCPWM_InitStruct.MCPWM_WorkModeCH1 = CENTRAL_PWM_MODE;
    MCPWM_InitStruct.MCPWM_WorkModeCH2 = CENTRAL_PWM_MODE;
    MCPWM_InitStruct.MCPWM_WorkModeCH3 = CENTRAL_PWM_MODE;
    MCPWM_InitStruct.TriggerPoint0 = 0;
    MCPWM_InitStruct.TriggerPoint1 = 0;
    MCPWM_InitStruct.TriggerPoint2 = 0;
    MCPWM_InitStruct.TriggerPoint3 = 0;
    MCPWM_InitStruct.DeadTimeCH0N = 10;
    MCPWM_InitStruct.DeadTimeCH0P = 10;
    MCPWM_InitStruct.DeadTimeCH1N = 10;
    MCPWM_InitStruct.DeadTimeCH1P = 10;
    MCPWM_InitStruct.DeadTimeCH2N = 10;
    MCPWM_InitStruct.DeadTimeCH2P = 10;
    MCPWM_InitStruct.DeadTimeCH3N = 0;
    MCPWM_InitStruct.DeadTimeCH3P = 0;
    MCPWM_InitStruct.CH0N_Polarity_INV = ENABLE;
    MCPWM_InitStruct.CH0P_Polarity_INV = DISABLE;
    MCPWM_InitStruct.CH1N_Polarity_INV = ENABLE;
    MCPWM_InitStruct.CH1P_Polarity_INV = DISABLE;
    MCPWM_InitStruct.CH2N_Polarity_INV = ENABLE;
    MCPWM_InitStruct.CH2P_Polarity_INV = DISABLE;
    MCPWM_InitStruct.CH3N_Polarity_INV = ENABLE;
    MCPWM_InitStruct.CH3P_Polarity_INV = DISABLE;
    MCPWM_InitStruct.Switch_CH0N_CH0P = DISABLE;
    MCPWM_InitStruct.Switch_CH1N_CH1P = DISABLE;
    MCPWM_InitStruct.Switch_CH2N_CH2P = DISABLE;
    MCPWM_InitStruct.Switch_CH3N_CH3P = DISABLE;
    MCPWM_InitStruct.MCPWM_UpdateInterval = 0;
    MCPWM_InitStruct.MCPWM_T0_UpdateEN = ENABLE;
    MCPWM_InitStruct.MCPWM_T1_UpdateEN = ENABLE;
    MCPWM_InitStruct.MCPWM_Auto_ERR_EN = ENABLE;
    MCPWM_InitStruct.FAIL0_INPUT_EN = DISABLE;
    MCPWM_InitStruct.FAIL1_INPUT_EN = DISABLE;
    MCPWM_InitStruct.FAIL0_Signal_Sel = FAIL_SEL_CMP;
    MCPWM_InitStruct.FAIL1_Signal_Sel = FAIL_SEL_CMP;
    MCPWM_InitStruct.FAIL0_Polarity = HIGH_LEVEL_ACTIVE;
    MCPWM_InitStruct.FAIL1_Polarity = HIGH_LEVEL_ACTIVE;
    MCPWM_InitStruct.DebugMode_PWM_out = ENABLE;
    MCPWM_InitStruct.CH0P_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH0N_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH1P_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH1N_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH2P_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH2N_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH3P_default_output = LOW_LEVEL;
    MCPWM_InitStruct.CH3N_default_output = LOW_LEVEL;
    MCPWM_InitStruct.T0_Update_INT_EN = DISABLE;
    MCPWM_InitStruct.T1_Update_INT_EN = DISABLE;
    MCPWM_InitStruct.TMR0_Match_INT_EN = DISABLE;
    MCPWM_InitStruct.TMR1_Match_INT_EN = DISABLE;
    MCPWM_InitStruct.FAIL0_INT_EN = DISABLE;
    MCPWM_InitStruct.FAIL1_INT_EN = DISABLE;
    /* USER CODE BEGIN MCPWM_ModuleInit */
    
    /* USER CODE END MCPWM_ModuleInit */
    MCPWM_Init(&MCPWM_InitStruct);
    PWMOutputs(ENABLE);
}

void SystemInit(void)
{
    Clock_Init();
}

void SoftDelay(u32 cnt)
{
    for(u32 i = 0; i < cnt; i++)
    {
    }
}


/*************** (C) COPYRIGHT LINKO SEMICONDUCTOR *****END OF FILE**************/

