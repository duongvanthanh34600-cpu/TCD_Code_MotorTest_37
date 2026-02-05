#include "pwm.h"
#include "timer.h"
#include "led.h"
#include "sys.h"
#include "misc.h"

//////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK NANO STM32F4开发板
//PWM 驱动代码
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2019/3/15
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2019-2029
//All rights reserved
//////////////////////////////////////////////////////////////////////////////////

//TIM3 PWM输出初始化
//arr：自动重装值
//psc：时钟预分频数

// for 51.2kHz: arr = 820










void Motor_Start(u16 arr,u16 psc)
{
//    u32 tim2cnt;
//    NVIC_InitTypeDef NVIC_InitStructure;
    
    
    RCC->APB1ENR|=1<<1;    //TIM3时钟使能
//    RCC->AHB1ENR|=1<<1; //使能PORTC时钟

    TIM3->ARR=arr-1;            //设定计数器自动重装值
    PWM_VAL = arr/2;
    TIM3->PSC=psc;            //预分频器不分频
    TIM3->CCMR1|=6<<4;      //CH1 PWM1模式
    TIM3->CCMR1|=1<<3;         //CH1预装载使能

    TIM3->CCER|=1<<0;       //OC1 输出使能
    TIM3->CCER|=1<<1;       //OC1 低电平有效
    
    TIM3->CR1|=1<<7;           //ARPE使能
    GPIO_AF_Set(GPIOB,4,2);    //PC6,AF2
    GPIO_Set(GPIOB,PIN4,GPIO_MODE_AF,GPIO_OTYPE_PP,GPIO_SPEED_100M,GPIO_PUPD_PU);//复用功能,上拉输出

    //TIM3->CR1|=1<<0;        //使能定时器3
    TIM3->DIER=1<<1;        // CCIF Interrupt
    //
    //NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn; //?¨ê±?÷3?D??
    //NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //?à??ó??è??1
    //NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x01; //×óó??è??3
    //NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
    //NVIC_Init(&NVIC_InitStructure);
    
    MY_NVIC_Init(1,3,TIM3_IRQn,2);
    NVIC_EnableIRQ(TIM3_IRQn);
    /*
    tim2cnt=0;
    for (;TIM2->CNT<12798;)
    {
        if (tim2cnt!=TIM2->CNT)
        {
        	  TIM3->ARR=MOTOR_STEP_VAL[tim2cnt]-1;            //设定计数器自动重装值
        	  PWM_VAL = MOTOR_STEP_VAL[tim2cnt]/2;
        	  tim2cnt=TIM2->CNT;
        }
    }
    */
}

