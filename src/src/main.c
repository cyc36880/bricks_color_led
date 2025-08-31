/**
******************************************************************************
* @file    Project/main.c 
* @author  Mr.li
* @version V0.3
* @最后更新时间    2021-05-13
* @brief   Main program body
******************************************************************************
* @attention
* 本程序给触摸彩色led，PD4，1个灯。PD3接触摸按键。
******************************************************************************
*/ 


/********************************* 版本 V0.3 **********************************/


/* Includes ------------------------------------------------------------------*/
#include "stm8s.h"
#include "stm8s_delay.h"
#include "stm8s_uart1.h"
#include "stm8s_adc1.h"
#include "stm8s_tim1.h"
#include "stm8s_it.h"
#include "math.h"
#include "WS2812B.h"
#include "stdlib.h"
#include "I2c_slave_interrupt.h"
#include "usart.h"
#include <stdio.h>
#include "WS2812B_IMG.h"




u8 adc_flag=0; //定义中断进入标志
int c_value=20;//用来控制亮度的初始设置值
int cr=20,cg=20,cb=20;  //初始rgb的值都为20
extern u8 Test_Write[6];
extern u8 Test_w_num;   // 主机发送数据个数
extern u8 b;   // 
extern volatile u8 key_val;
int old_q1=0,old_q3=0,old_q4=0,old_q5=0;//保证有数据变化时刷新用
int new_q1=0,new_q3=0,new_q4=0,new_q5=0;

int flag=0;
int on_flag=0;
int touch_flag = 0;

/* 私有函数声明  ---------------------------------------------------------*/

BitStatus bit_status;

void main(void)

{                                                                                                            

    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1); //时钟配置
    UART_Init();// 初始化uart
  
    Init_I2C(); /* 初始化I2C通信 */
    /* 中断使能 */
    enableInterrupts();
    //unsigned char i = 0;     
    WS2812B_init();
    
    // 触摸引脚，设置D3为浮动输入无中断引脚
    GPIO_Init(GPIOD, GPIO_PIN_3, GPIO_MODE_IN_FL_NO_IT);
   //GPIO_Init(GPIOD, GPIO_PIN_3, GPIO_MODE_IN_PU_NO_IT);

  while (1)
  {
    key_val = GPIO_ReadInputPin(GPIOD, GPIO_PIN_3);
      // 彩色LED模块接收6个字节数据：开关，数值1（亮度），数值2（是否进行颜色控制）R，G，B
       
     //首先判断是否进行RGB控制，如果非rgb控制则就远程控制开关，亮度，就地控制颜色切换
    if(Test_Write[2]==1){//为1说明远程进行颜色控制
        //这里保证有数据变化时进行led刷新
         new_q3=Test_Write[3];
         new_q4=Test_Write[4];
         new_q5=Test_Write[5];
         
        if((new_q3==old_q3)&&(new_q4==old_q4)&&(new_q5==old_q5)){//如果数据没有刷新，则不进行任何处理
         
        }
        else{
        WS2812B_reset();
        delay_ms(5);
        WS2812B_set_colour_on_channel(0, Test_Write[3], Test_Write[4], Test_Write[5]);
        delay_ms(5);
        old_q3=new_q3;
        old_q4=new_q4;
        old_q5=new_q5;
        }
      
      
      
    }
    else{//否则为远程控制开关，亮度，就地控制颜色切换
    
      if(Test_Write[0]==0) //Test_Write[0]==0代表开启显示      接收到0或者该变量未被赋值，此时可以就地触摸控制图形切换
        
      {
        
        //开启显示之后，接收亮度，RGB的值
        //首先实现可以就地进行颜色切换
        
        bit_status = GPIO_ReadInputPin(GPIOD, GPIO_PIN_3);
        if (bit_status == '\b'){  //如果为'\b'则加1
            while(GPIO_ReadInputPin(GPIOD, GPIO_PIN_3)== '\b'){}//消抖
            touch_flag++;
            WS2812B_reset();
            delay_ms(20);//消抖
            flag=1;
            }
        else{  //否则,编码器关灯之后再开灯会进入到这里，所以这里让灯亮一下
           
          if(on_flag==0){
          
           on_flag=1;
          }
           
          }
         
        switch(touch_flag%7){ //暂时存放了7个颜色
            case 0:{ cr=c_value+Test_Write[1];cg=0;cb=0;break;}//R
            case 1:{ cr=0;cg=c_value+Test_Write[1];cb=0;break;}//G
            case 2:{ cr=0;cg=0;cb=c_value+Test_Write[1];break;}//B
            case 3:{ cr=c_value+Test_Write[1];cg=c_value+Test_Write[1];cb=0;break;} //黄r+g
            case 4:{ cr=c_value+Test_Write[1];cg=0;cb=c_value+Test_Write[1];break;} //紫r+b
            case 5:{ cr=0;cg=c_value+Test_Write[1];cb=c_value+Test_Write[1];break;} //青g+b
            case 6:{ cr=c_value+Test_Write[1];cg=c_value+Test_Write[1];cb=c_value+Test_Write[1];break;}//白

        } //switch颜色切换结构到这里
/*
         //防止数据溢出，范围在0-255
        if(cr>255){cr=255;}
        if(cg>255){cg=255;}
        if(cb>255){cb=255;}
        if(cr<0){cr=0;}
        if(cg<0){cg=0;}
        if(cb<0){cb=0;}  
          */
        //这里判断一下旋转值是不是有数据的变化，有变化的话就刷新显示
        new_q1=Test_Write[1];
        if(new_q1==old_q1){//如果数据没有刷新，则不进行任何处理
         
        }
        else{

        delay_ms(5);
        WS2812B_set_colour_on_channel(0, cr, cg, cb);
        delay_ms(5);
        old_q1=new_q1;
        }
        
        if(flag==1){
         delay_ms(5);
         WS2812B_set_colour_on_channel(0, cr, cg, cb);
         delay_ms(5);
         flag=0;
        }
        
        
        

      }// if(Test_Write[0]==0)到这里
      
      
      
      
      //如果 Test_Write[0]不为0则说明关闭显示
      else{
        if(flag==0){
         WS2812B_reset();
         delay_ms(5);
         WS2812B_reset();//一次有时时序错乱导致关不彻底灯，这里关两次，暂时未发现问题
         delay_ms(5);
         WS2812B_reset();
         
         
         flag=1;
         on_flag=0;
        }
        else{  }
	


      }
      
    
    }
    
    
    


 
    }
  
}


/**********   私有函数定义  *********/

//外部晶振配置
static void CLK_Init(void)
{
  CLK_HSECmd(ENABLE);                                   //外部时钟开  
  CLK_LSICmd(ENABLE);                                   //内部低频RC开  
  CLK_HSICmd(ENABLE);                                   //内部高频RC开 
  while(SET != CLK_GetFlagStatus(CLK_FLAG_HSERDY));    //等待外部晶振起振  
  CLK_ClockSwitchCmd(ENABLE);                           //切换使能  
  CLK_ClockSwitchConfig(CLK_SWITCHMODE_MANUAL,CLK_SOURCE_HSE,DISABLE,CLK_CURRENTCLOCKSTATE_DISABLE);//切换到外部晶振 
  CLK_SYSCLKConfig(CLK_PRESCALER_CPUDIV1);              //1分频  

}




// * 断言函数  *//
#ifdef USE_FULL_ASSERT

void assert_failed(u8* file, u32 line)
{ 

  while (1)
  {
    
    
    
  }
}
#endif

