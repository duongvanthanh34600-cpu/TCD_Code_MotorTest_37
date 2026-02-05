#include "timer.h"
#include "led.h"
#include "gpio.h"
#include "sys.h"
#include "misc.h"
//////////////////////////////////////////////////////////////////////////////////

//定时器 驱动代码
//STM32F4工程-库函数版本
//淘宝店铺：http://mcudev.taobao.com
//////////////////////////////////////////////////////////////////////////////////
extern vu8 timer3_counter;
extern vu8 timer3_counter_1;


/*
//通用定时器3中断初始化
//arr：自动重装值。
//psc：时钟预分频数
//定时器溢出时间计算方法:Tout=((arr+1)*(psc+1))/Ft us.
//Ft=定时器工作频率,单位:Mhz
//这里使用的是定时器3!
void TIM3_Int_Init(u16 arr,u16 psc)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);  ///使能TIM3时钟

    TIM_TimeBaseInitStructure.TIM_Period = arr;     //自动重装载值
    TIM_TimeBaseInitStructure.TIM_Prescaler=psc;  //定时器分频
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;

    TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);//初始化TIM3

    TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE); //允许定时器3更新中断
    TIM_Cmd(TIM3,ENABLE); //使能定时器3

    NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn; //定时器3中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //抢占优先级1
    NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x01; //子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
    NVIC_Init(&NVIC_InitStructure);

}*/


//通用定时器3中断初始化
//arr：自动重装值。
//psc：时钟预分频数
//定时器溢出时间计算方法:Tout=((arr+1)*(psc+1))/Ft us.
//Ft=定时器工作频率,单位:Mhz
//这里使用的是定时器3!
void TIM3_Int_Init(u16 arr,u16 psc)
{
//    u32 tim2cnt;
//    NVIC_InitTypeDef NVIC_InitStructure;
    
    
    RCC->APB1ENR|=1<<1;    //TIM3时钟使能
//    RCC->AHB1ENR|=1<<1; //使能PORTC时钟

    TIM3->ARR  = arr-1;            //设定计数器自动重装值
    TIM3->CCR1 = arr/2;
    TIM3->PSC  = psc;            //预分频器不分频
    TIM3->CCMR1|=6<<4;      //CH1 PWM1模式
    TIM3->CCMR1|=1<<3;         //CH1预装载使能

    TIM3->CCER|=1<<0;       //OC1 输出使能
    TIM3->CCER|=1<<1;       //OC1 低电平有效
    
    TIM3->CR1|=1<<7;           //ARPE使能
    GPIO_AF_Set(GPIOB,4,2);    //PC6,AF2
    GPIO_Set(GPIOB,PIN4,GPIO_MODE_AF,GPIO_OTYPE_PP,GPIO_SPEED_100M,GPIO_PUPD_PU);//复用功能,上拉输出

    //TIM3->CR1|=1<<0;        //使能定时器3
    TIM3->DIER=1<<1;        // CCIF Interrupt

    MY_NVIC_Init(1,0,TIM3_IRQn,2);
    //NVIC_EnableIRQ(TIM3_IRQn);
}


//定时器2通道1输入外部计数配置
//
//
void TIM2_Cont_Init(void)
{
    RCC->APB1ENR|=1<<0;    //TIM2时钟使能
    RCC->AHB1ENR|=1<<1; //使能PORTA时钟

    GPIO_Set(GPIOB,PIN3,GPIO_MODE_AF,GPIO_OTYPE_PP,GPIO_SPEED_100M,GPIO_PUPD_PD);//复用功能,下拉
    GPIO_AF_Set(GPIOB,3,1);    //PB0,AF1

//    TIM2->ARR=arr;          //设定计数器自动重装值
//    TIM2->PSC=psc;          //预分频器
    TIM2->CCMR1|=1<<8;        //CC2S=1
    TIM2->CCMR1|=0<<12;       //IC2F=0000 配置输入滤波器 以Fck_int采样，2个事件后有效

    TIM2->CCER|=0<<5;         //CC2P=0    上升沿捕获
    TIM2->CCER|=0<<7;         //CC2NP=0

    TIM2->SMCR|= TIM_SMCR_SMS_2 | TIM_SMCR_SMS_1 | TIM_SMCR_SMS_0;
    TIM2->SMCR|= 6<<4;
    
    TIM2->CNT = 0;

//    TIM2->CCER|=1<<4;         //CC2E=1     允许捕获计数器的值到捕获寄存器中

//    TIM2->CCMR1|=2<<0;        //CC1S=10     选择输入端 IC1映射到TI1上

//    TIM2->CCMR1|=0<<10;       //IC2PS=00     配置输入分频,不分频

//    TIM2->EGR=1<<0;            //软件控制产生更新事件,使写入PSC的值立即生效,否则将会要等到定时器溢出才会生效!
//    TIM2->DIER|=1<<1;       //允许捕获中断
//    TIM2->DIER|=1<<0;       //允许更新中断

    TIM2->CR1|=0x01;        //使能定时器2
//    MY_NVIC_Init(2,0,TIM2_IRQn,2);//抢占2，子优先级0，组2
}

//捕获状态
//[7]:0,没有成功的捕获;1,成功捕获到一次.
//[6]:0,还没捕获到高电平;1,已经捕获到高电平了.
//[5:0]:捕获高电平后溢出的次数
u8  TIM2CH1_CAPTURE_STA=0;    //输入捕获状态
u32    TIM2CH1_CAPTURE_VAL;    //输入捕获值
//定时器2中断服务程序
void TIM2_IRQHandler(void)
{
    u16 tsr;
    tsr=TIM2->SR;
    if((TIM2CH1_CAPTURE_STA&0X80)==0)//还未成功捕获
    {
        if(tsr&0X01)//溢出
        {
            if(TIM2CH1_CAPTURE_STA&0X40)//已经捕获到高电平了
            {
                if((TIM2CH1_CAPTURE_STA&0X3F)==0X3F)//高电平太长了
                {
                    TIM2CH1_CAPTURE_STA|=0X80;//标记成功捕获了一次
                    TIM2CH1_CAPTURE_VAL=0XFFFFFFFF;
                }
                else
                    TIM2CH1_CAPTURE_STA++;
            }
        }
        if(tsr&0x02)//捕获1发生捕获事件
        {
            if(TIM2CH1_CAPTURE_STA&0X40)        //捕获到一个下降沿
            {
                TIM2CH1_CAPTURE_STA|=0X80;        //标记成功捕获到一次高电平脉宽
                TIM2CH1_CAPTURE_VAL=TIM2->CCR1;    //获取当前的捕获值.
                 TIM2->CCER&=~(1<<1);            //CC1P=0 设置为上升沿捕获
            }
            else                                  //还未开始,第一次捕获上升沿
            {
                TIM2CH1_CAPTURE_VAL=0;
                TIM2CH1_CAPTURE_STA=0X40;        //标记捕获到了上升沿
                TIM2->CR1&=~(1<<0)        ;        //使能定时器2
                TIM2->CNT=0;                    //计数器清空
                TIM2->CCER|=1<<1;                 //CC1P=1 设置为下降沿捕获
                TIM2->CR1|=0x01;                //使能定时器2
            }
        }
    }
    TIM2->SR=0;//清除中断标志位
}

