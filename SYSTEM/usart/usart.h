#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "stm32f4xx_conf.h"
#include "sys.h" 
#include "string.h"
#include "stdarg.h"
//////////////////////////////////////////////////////////////////////////////////	 
 
//´®¿Ú1³õÊ¼»¯		   
//STM32F4¹¤³Ì-¿âº¯Êý°æ±¾
//ÌÔ±¦µêÆÌ£ºhttp://mcudev.taobao.com		
//********************************************************************************
 
////////////////////////////////////////////////////////////////////////////////// 	
#define USART_REC_LEN  			256  	//¶¨Òå×î´ó½ÓÊÕ×Ö½ÚÊý 256
#define EN_USART1_RX 			1		//Ê¹ÄÜ£¨1£©/½ûÖ¹£¨0£©´®¿Ú1½ÓÊÕ
	  	
extern u8 USART_RX_BUF[USART_REC_LEN]; //?óê??o3?,×?'óUSART_REC_LEN??×??ú.??×??ú?a??DD·? 
extern u8 USART_TX_BUF[USART_REC_LEN];


extern u8 USART_TX_WR ;
extern u8 USART_TX_RD ;
extern u8 USART_RX_WR ;
extern u8 USART_RX_RD ;
extern u8 USART_RX_STA;

//Èç¹ûÏë´®¿ÚÖÐ¶Ï½ÓÊÕ£¬Çë²»Òª×¢ÊÍÒÔÏÂºê¶¨Òå
void uart_init(u32 bound);
void myprintf(char *fmt, ...);
int myscanf (char *c, char *format, ...);
#endif
