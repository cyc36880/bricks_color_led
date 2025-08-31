
#include "usart.h"
#include "stm8s_uart1.h"
#include "stm8s.h"
#include <stdio.h>
//#include "math.h"

/**
  *****************************************************************************
  * @Name   : 串口初始化
  *****************************************************************************
**/


void UART_Init(void)

{
  
  UART1_Init(115200, UART1_WORDLENGTH_8D, UART1_STOPBITS_1, UART1_PARITY_NO, UART1_SYNCMODE_CLOCK_DISABLE, UART1_MODE_TXRX_ENABLE);//初始化uart1
  UART1_ITConfig(UART1_IT_RXNE_OR, ENABLE);//中断配置，接收数据寄存器非空或溢出错误中断
  UART1_Cmd(ENABLE);//使能uart1
  
}

//使用串口1发送一个8位数
void UART_Send_Byte(u8 byte)
{

  UART1_SendData8(byte);
  while(UART1_GetFlagStatus(UART1_FLAG_TXE)==RESET);//等待发送完成

  
}




//重定义printf函数，使可以输出到串口

#ifdef __GNUC__
    #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
    #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

PUTCHAR_PROTOTYPE //发送一个字符协议
{
/* 将Printf内容发往串口 */
  UART1_SendData8((unsigned char) ch);
  while (!(UART1->SR & UART1_FLAG_TXE));//如果发送未完成， //标志位未置位，则循环等待
  return (ch);
}




