#include <stdio.h>
#include "WS2812B.h"
#include "I2c_slave_interrupt.h"
#define MAX_BUFFER 32

typedef unsigned char u8;

u8 u8_My_Buffer[MAX_BUFFER];
u8 *u8_MyBuffp;
u8 MessageBegin;
u8 Test_read[];

u8 Test_r_num = 3; // 从主机读取的字节个数
u8 Test_r_pos = 0; // 读取数组暂存位置标记

u8 Test_Write[6] = {0};
u8 Test_w_num = 0; // 主机发送数据个数

volatile u8 key_val = 0x55;   // ? 主机要读的全局变量

// ********************** 数据链接功能函数 ****************************
void I2C_transaction_begin(void)
{
    MessageBegin = TRUE;
}
void I2C_transaction_end(void)
{
    // 未使用
}

//**  从主机接收数据，每次只能操作8个位  **//
u8 I2C_byte_received(u8 u8_RxData)
{
    if (MessageBegin == TRUE)
    {
        MessageBegin = FALSE;
    }
    return u8_RxData;
}

//**  从机给主机发送数据，每次只能写8个位  **//
u8 I2C_byte_write(void)
{
    // 返回当前 key_val
    return key_val;
}

// ********************** 数据链路中断处理程序 *******************
void I2C_Slave_check_event(void)
{
    static u8 sr1;
    static u8 sr2;
    static u8 sr3;
    sr3 = sr3;

    // 保存I2C寄存器配置
    sr1 = I2C->SR1;
    sr2 = I2C->SR2;
    sr3 = I2C->SR3;

    //* 如果通信错误 *//
    if (sr2 & (I2C_SR2_WUFH | I2C_SR2_OVR | I2C_SR2_ARLO | I2C_SR2_BERR))
    {
        I2C->CR2 |= I2C_CR2_STOP; // 停止通信 - 释放所有线路
        I2C->SR2 = 0;             // 清除所有错误标志位
    }

    //* 字节接收 *//
    if (sr1 & I2C_SR1_RXNE)
    {
        // 主机写数据到从机
        Test_Write[Test_w_num++] = I2C->DR;
    }

    //* NAK反馈，等价于从机发送传输完毕 *//
    if (sr2 & I2C_SR2_AF)
    {
        I2C->SR2 &= ~I2C_SR2_AF; // 清除 AF
        I2C_transaction_end();
    }

    //* 主机传来stop信号，等价从机接收通信完毕 *//
    if (sr1 & I2C_SR1_STOPF)
    {
        I2C->CR2 |= I2C_CR2_ACK; // CR2写入以清除STOPF
        I2C_transaction_end();
    }

    //* 从机地址匹配(=启动通信) *//
    if (sr1 & I2C_SR1_ADDR)
    {
        I2C_transaction_begin();
        Test_w_num = 0; // 清除接收数组标记位

        // 如果是主机读（TRA=1），提前写第一个字节
        if (sr3 & I2C_SR3_TRA)
        {
            I2C->DR = I2C_byte_write();
        }
    }

    //* 主机继续读数据（TXE 置位） *//
    if (sr1 & I2C_SR1_TXE)
    {
        I2C->DR = I2C_byte_write();
    }
}

// ************************* I2C init Function  *************************
void Init_I2C(void)
{
    u8 SLAVE_ADDRESS = 0x40; // 从机地址

    I2C->CR1 |= 0x01;                 // Enable I2C peripheral
    I2C->CR2 = 0x04;                  // Enable I2C acknowledgement
    I2C->FREQR = 16;                  // Set I2C Freq value (16MHz)
    I2C->OARL = (SLAVE_ADDRESS << 1); // set slave address
    I2C->OARH = 0x40;                 // Set 7bit address mode
    I2C->ITR = 0x07;                  // all I2C interrupt enable
}
