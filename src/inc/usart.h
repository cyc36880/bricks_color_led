
#include "stm8s_uart1.h"
#include <stdio.h>

#ifndef _usart_h
#define _usart_h

//typedef struct __FILE FILE;
/******************************************************************************
                               外部调用功能函数
******************************************************************************/

void UART_Init(void);
void UART_Send_Byte(u8 byte);

#endif
