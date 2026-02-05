#include "sys.h"
#include "usart.h"
#include "gpio.h"

//////////////////////////////////////////////////////////////////////////////////
//如果使用ucos,则包括下面的头文件即可.
#if SYSTEM_SUPPORT_UCOS
#include "includes.h"					//ucos 使用
#endif
//////////////////////////////////////////////////////////////////////////////////

//串口1初始化
//STM32F4工程-库函数版本
//淘宝店铺：http://mcudev.taobao.com
//********************************************************************************

//////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////
//加入以下代码,支持printf函数,而不需要选择use MicroLIB
#if 1
#pragma import(__use_no_semihosting)
//标准库需要的支持函数
struct __FILE
{
	int handle;
};

FILE __stdout;
//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
	x = x;
}
//重定义fputc函数
int fputc(int ch, FILE *f)
{
	while((USART1->SR&0X40)==0);//循环发送,直到发送完毕
	USART1->DR = (u8) ch;
	return ch;
}
#endif

#if EN_USART1_RX   //如果使能了接收
//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误



u8 USART_RX_BUF[USART_REC_LEN]={0}; //?箨??o3?,?'骍SART_REC_LEN??????????a??DD?
u8 USART_TX_BUF[USART_REC_LEN]={0};

u8 USART_TX_WR = 0;
u8 USART_TX_RD = 0;
u8 USART_RX_WR = 0;
u8 USART_RX_RD = 0;
u8 USART_RX_STA = 0;


//初始化IO 串口1
//bound:波特率
void uart_init(u32 bound){
   //GPIO端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); //使能GPIOB时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);//使能USART1时钟

	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource6,GPIO_AF_USART1); //GPIOB6复用为USART1
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource7,GPIO_AF_USART1); //GPIOB7复用为USART1

	//USART1端口配置
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7; //GPIOB6与GPIOB7
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化GPIOB6与GPIOB7

   //USART1 初始化设置
	USART_InitStructure.USART_BaudRate = bound;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
  USART_Init(USART1, &USART_InitStructure); //初始化串口1

  USART_Cmd(USART1, ENABLE);  //使能串口1

	//USART_ClearFlag(USART1, USART_FLAG_TC);

	USART_ITConfig(USART1, USART_IT_TC, ENABLE);

#if EN_USART1_RX
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启相关中断

	//Usart1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、

#endif

}


void USART1_IRQHandler(void)                	//串口1中断服务程序
{
	u8 Res;

#ifdef OS_TICKS_PER_SEC	 	//如果时钟节拍数定义了,说明要使用ucosII了.
	OSIntEnter();
#endif
//	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
	//{
//////////////		Res =USART_ReceiveData(USART1);//(USART1->DR);	//读取接收到的数据
//////////////
//////////////		if((USART_RX_STA&0x8000)==0)//接收未完成
//////////////		{
//////////////			if(USART_RX_STA&0x4000)//接收到了0x0d
//////////////			{
//////////////				if(Res!=0x0a)
//////////////					USART_RX_STA=0;//接收错误,重新开始
//////////////				else USART_RX_STA|=0x8000;	//接收完成了
//////////////			}
//////////////			else //还没收到0X0D
//////////////			{
//////////////				if(Res==0x0d)
//////////////					USART_RX_STA|=0x4000;
//////////////				else
//////////////				{
//////////////					USART_RX_BUF[USART_RX_STA&0X3FFF]=Res ;
//////////////					USART_RX_STA++;
//////////////					if(USART_RX_STA>(USART_REC_LEN-1))USART_RX_STA=0;//接收数据错误,重新开始接收
//////////////				}
//////////////			}
//////////////		}
		//USART_RX_STA = 0;
		//for(i=0;i<8;i++)
    //*
		//if(USART1->SR&(1<<6))
		LED1=1;
		if (USART_GetITStatus(USART1, USART_IT_TC) != RESET)
		{
		    //USART1->SR&= ~(1<<6);
		    USART_ClearITPendingBit(USART1, USART_IT_TC);
		    
		    //USART_ClearFlag(USART1, USART_FLAG_TC);

        if (USART_TX_RD != USART_TX_WR)
		    {
		        USART1->DR = USART_TX_BUF[USART_TX_RD];
		        USART_TX_RD++;
		        //USART_ITConfig(USART1, USART_IT_TC, ENABLE);
		    }
		    else
		    {
		        //USART_ITConfig(USART1, USART_IT_TC, DISABLE);
		    }
		    
		}//*/

		if(USART1->SR&(1<<5))
		{
			 //Res =USART_ReceiveData(USART1);//(USART1->DR);	//读取接收到的数据
			 USART_ClearITPendingBit(USART1, USART_IT_RXNE);
			 USART_RX_BUF[USART_RX_WR]=USART_ReceiveData(USART1);
			 if (USART_RX_BUF[USART_RX_WR]== 0x0A)
			 {
			     USART_RX_STA = 1;
			 }
			 USART_RX_WR++;
		}

  LED1=0;
#ifdef OS_TICKS_PER_SEC	 	//如果时钟节拍数定义了,说明要使用ucosII了.
	OSIntExit();
#endif
}

//*
void myprintf(char *fmt, ...)
{
   u8 i=0,length;
    char buffer[128];
    
    va_list arg_ptr;
    va_start(arg_ptr, fmt);
    vsnprintf(buffer, 128, fmt, arg_ptr);
		for (i=0; i<strlen(buffer);i++)
		{
				USART_TX_BUF[USART_TX_WR]=buffer[i];
				USART_TX_WR++;
		}
    va_end(arg_ptr);
    
    if (USART_GetITStatus(USART1, USART_IT_TC) == RESET)
    {
	      USART1->DR = USART_TX_BUF[USART_TX_RD];
	      USART_TX_RD++;
	      //USART_ITConfig(USART1, USART_IT_TC, ENABLE);
    }
    
}//*/


int myscanf (char *c, char *format, ...)
{
  va_list arg;
  int done;

  va_start (arg, format);
  done = vsscanf (c, format, arg);
  va_end (arg);

  return done;
}
#endif





