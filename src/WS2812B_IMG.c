#include "WS2812B.h"
#include "stm8s_delay.h"

//u8 cg=10;//测试时控制灯的亮度

extern int cr,cg,cb;


void img1(void){//9，10，14，17，19，24
WS2812B_set_colour_on_channel(8, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(9, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(13, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(16, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(18, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(23, cr, cg, cb);delay_ms(1);

}

void img2(void){//13，18，20，23，27，28
WS2812B_set_colour_on_channel(12, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(17, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(19, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(22, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb);delay_ms(1);

}

void img3(void){//2，5，7-24，26，27，28，29，33，34


WS2812B_set_colour_on_channel(1, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(4, cr, cg, cb);delay_ms(1);
for(int m=6;m<24;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_ms(1);}
WS2812B_set_colour_on_channel(25, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(28, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(32, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(33, cr, cg, cb);delay_ms(1);



}

void img4(void){//1-7，12，13，18，19，24，25，30，36
for(int m=0;m<7;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_ms(1);}
WS2812B_set_colour_on_channel(11, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(12, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(17, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(18, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(23, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(24, cr, cg, cb);delay_ms(1);
for(int m=29;m<36;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_ms(1);}
  
  
}

void img5(void){//8，9，10，11，14，17，20，23，26，27，28，29
WS2812B_set_colour_on_channel(7, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(8, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(9, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(10, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(13, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(16, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(19, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(22, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(25, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(28, cr, cg, cb); delay_ms(1);  
  
  

}

void img6(void){//3，4，8，11，13，18，19，24，26，29，33，34
WS2812B_set_colour_on_channel(2, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(3, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(7, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(10, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(12, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(17, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(18, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(23, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(25, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(28, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(32, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(33, cr, cg, cb); delay_ms(1);  

}

void img7(void){//8，11，20，23，27，28
WS2812B_set_colour_on_channel(7, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(10, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(19, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(22, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb); delay_ms(1);

}

void img8(void){//7，17，21，23，27
WS2812B_set_colour_on_channel(6, cr ,cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(16, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(20, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(22, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
 

}

void img9(void){//1，6，8，11，15，16，21，22，26，29，31，36
WS2812B_set_colour_on_channel(0, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(5, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(7, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(10, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(14, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(15, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(20, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(21, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(25, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(28, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(30, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(35, cr, cg, cb); delay_ms(1);  


}

void img10(void){//7，8，11，12，26，27，28，29
WS2812B_set_colour_on_channel(6, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(7, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(10, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(11, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(25, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(28, cr, cg, cb); delay_ms(1);
}

void img11(void){//3，9，17，20，28，34
WS2812B_set_colour_on_channel(2, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(8, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(16, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(19, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(27, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(33, cr, cg, cb); delay_ms(1);

}

void img12(void){//4，10，14，23，27，33
WS2812B_set_colour_on_channel(3, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(9, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(13, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(22, cr, cg, cb);delay_ms(1);
WS2812B_set_colour_on_channel(26, cr, cg, cb); delay_ms(1);
WS2812B_set_colour_on_channel(32, cr, cg, cb); delay_ms(1);

}
//指示距离用的图案,全亮
void line_3(void){//4，10，14，23，27，33
for(int m=0;m<36;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_us(100);}//

}
//指示距离用，2个横线
void line_2(void){//4，10，14，23，27，33
for(int m=0;m<24;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_us(100);}//
}
//指示距离用，1个横线
void line_1(void){//4，10，14，23，27，33
for(int m=0;m<12;m++){ WS2812B_set_colour_on_channel(m, cr, cg, cb);delay_us(100);}//
}

void reset_all_leds(void){//4，10，14，23，27，33
for(int m=0;m<36;m++){ WS2812B_set_colour_on_channel(m, 0, 0, 0);delay_ms(1);}

}








