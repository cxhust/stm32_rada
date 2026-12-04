#ifndef __USART1_H
#define	__USART1_H

#include "stm32f10x.h"
#include <stdio.h>
#define RS_485_RX_EN 	GPIO_ResetBits(GPIOB , GPIO_Pin_0)	//接收使能
#define RS_485_TX_EN 	GPIO_SetBits(GPIOB , GPIO_Pin_0)  	//发送使能
#define RS485_REC_BUFF_SIZE				100
#define RS485_END_FLAG1	'#'			//RS485一桢数据结束标志1 
#define RS485_END_FLAG2	'*'			//RS485一桢数据结束标志2 

extern volatile unsigned char RS485_REC_Flag ;
extern volatile unsigned char RS485_buff[RS485_REC_BUFF_SIZE] ;//用于接收数据
extern volatile unsigned int RS485_rec_counter ;//用于RS485接收计数

void RS485_Send_Data(unsigned char *send_buff,unsigned int length);
static void RS485_Delay(uint32_t nCount);
void USART_Configuration(void);

#endif /* __USART1_H */
