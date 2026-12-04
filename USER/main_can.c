/******************** 鑫盛电子工作室 ********************
 * 文件名  ：main.c
 * 描述    ：基于MINI STM32开发板 STM32F103C8T6	芯片的 CAN通讯实验	        
 
 * 库版本  ：ST3.0.0   																										  
 * 淘宝店：http://shop66177872.taobao.com
*********************************************************/
#include "stm32f10x.h"
#include "can.h"
#include "led.h"

#include "sys_lamp.h"



void Delay(vu32 nCount)
{
  for(; nCount != 0; nCount--);
}
/*按键管脚初始化*/
void KeyInit(void)
{
        GPIO_InitTypeDef GPIO_InitStructure;

        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);//使能外设时钟
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);//使能外设时钟

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 ;//| GPIO_Pin_1 |GPIO_Pin_5 ;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; //最高输出速率10MHz
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
        GPIO_Init(GPIOB, &GPIO_InitStructure);

        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 ;//|GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 |GPIO_Pin_7;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz; //最高输出速率10MHz
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //上拉输入
        GPIO_Init(GPIOA, &GPIO_InitStructure);
}
/*检测是否有按键按下*/

unsigned char   SYS_ID=0;

extern SYS_DATA_TYPE  sys_data;

void  GetKey(void)
{
        int i;
	       
	      ////////////////////////read SYS_ID/////////////////////////////////
	      SYS_ID=0;
	      if(Bit_SET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1))
        {
					SYS_ID|=(1<<0);
				}
	      if(Bit_SET == GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4))
        {
					SYS_ID|=(1<<1);
				} 
				if(Bit_SET == GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_5))
        {
					SYS_ID|=(1<<2);
				} 
				
				if(Bit_SET == GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7))
        {
					SYS_ID|=(1<<3);
				} 
				
				if(Bit_SET == GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6))
        {
					SYS_ID|=(1<<4);
				} 
				   
				if(Bit_SET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_5))
        {
					SYS_ID|=(1<<5);
				}
				i++;
				
				sys_data.id=SYS_ID;
				
        ////////////////////////read SYS_ID/////////////////////////////////
        if(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13))
        {
                Delay(1000000);//去抖动//去抖动
                if(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13))
                {
                        while(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13)){ ; }//等待按键释放                        
                        //can_tx(0X11,0Xaa); 
												//can_tx3(15,0,0);
												//can_tx3(15,0,0);
												can_tx3(sys_data.group_id,sys_data.sensor_id,0);
												//LED1(1);LED2(1);
                }
        }

        if(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12))
        {
                 Delay(1000000);//去抖动//去抖动
                if(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12))
                {
                        while(Bit_RESET == GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12)){ ; }//等待按键释放                        
                        //can_tx(0X22,0Xbb); 	
												//can_tx3(15,0,0x20);
												can_tx3(sys_data.group_id,sys_data.sensor_id,0x20);
												//LED1(1);LED2(1);
                }
        }       

      
}



void main_can(void)
{   
	//SystemInit(); //设置系统时钟为72M
	KeyInit();	  //按键管脚初始化
	//LED_GPIO_Config();//LED管脚初始化
	CAN_GPIO_Config();//CAN管脚初始化
	CAN_NVIC_Configuration(); //CAN中断初始化   
	CAN_INIT();//CA初始化N模块	
//  	while(1)
//     {
// 	 GetKey();	//检测是否有按键按下
// 	   
//   	}
}




