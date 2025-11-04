/*
 * vofa.c
 *
 *  Created on: Nov 28, 2024
 *      Author: WML
 * vofa.c
 *
 *  Created on: Nov 28, 2024
 *      Author: WML
 */
#include "VOFA.h"
#include "lks32mc08x_uart.h"

#define MAX_CHANNEL 10

#define BYTE0(dwTemp) (*(char *)(dwTemp))
#define BYTE1(dwTemp) (*((char *)(dwTemp) + 1))
#define BYTE2(dwTemp) (*((char *)(dwTemp) + 2))
#define BYTE3(dwTemp) (*((char *)(dwTemp) + 3))

float *UserData[MAX_CHANNEL] = {0}; // only transmit float
unsigned char Data_Number = 0;

void Upper_Computer_Init(float *addr)
{
    if (Data_Number < MAX_CHANNEL)
        UserData[Data_Number++] = addr;
}

unsigned char data_to_send[4 * MAX_CHANNEL + 4] = {0}; // 使用DMA发送数据时，由于指向的是地址，需要是全局地址，否则真正发送数据时数据已经没了!!!!!!!!!!
void Upper_Computer_Show_Wave(void)
{
    unsigned char cnt = 0;

    for (int i = 0; i < Data_Number; i++)
    {
        data_to_send[cnt++] = BYTE0(UserData[i]);
        data_to_send[cnt++] = BYTE1(UserData[i]);
        data_to_send[cnt++] = BYTE2(UserData[i]);
        data_to_send[cnt++] = BYTE3(UserData[i]);
    }

    data_to_send[cnt++] = 0x00;
    data_to_send[cnt++] = 0x00;
    data_to_send[cnt++] = 0x80;
    data_to_send[cnt++] = 0x7F;

    for (unsigned char idx = 0; idx < cnt; idx++)
    {
        while (!(UART0->STT & BIT0))
        {
        }
        UART_SendData(UART0, data_to_send[idx]);
    }
}
