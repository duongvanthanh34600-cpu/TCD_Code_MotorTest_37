#include "adc.h"
#include "delay.h"
//////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK NANO STM32F4开发板
//ADC 驱动代码
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2019/4/2
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2019-2029
//All rights reserved
//////////////////////////////////////////////////////////////////////////////////

//初始化ADC
//这里我们仅以规则通道为例
//我们默认仅开启ADC1_CH5
void Adc_Init(void)
{
    //先初始化IO口
    RCC->APB2ENR|=1<<8;        //使能ADC1时钟
    RCC->AHB1ENR|=1<<1;        //使能PORTB时钟
    GPIO_Set(GPIOC,PIN0,GPIO_MODE_AIN,0,0,GPIO_PUPD_PD);    //PB1,模拟输入,下拉

    RCC->APB2RSTR|=1<<8;       //ADCs复位
    RCC->APB2RSTR&=~(1<<8);    //复位结束
    ADC->CCR=1<<16;            //ADCCLK=PCLK2/4=96/4=24Mhz,ADC时钟最好不要超过36Mhz

    ADC1->CR1=0;               //CR1设置清零
    ADC1->CR2=0;               //CR2设置清零
    ADC1->CR1|=0<<24;          //12位模式
    ADC1->CR1|=0<<8;        //非扫描模式

    ADC1->CR2&=1<<1;        //转换模式
    ADC1->CR2&=~(1<<11);       //右对齐
    ADC1->CR2|=0<<28;        //软件触发

    ADC1->SQR1&=~(0XF<<20);
    ADC1->SQR1|=0<<20;         //1个转换在规则序列中 也就是只转换规则序列1

    //ADC1->SMPR1=
    //设置通道10的采样时间
    ADC1->SMPR1&=~(6<<(3*0));//通道9采样时间清空
    ADC1->SMPR1|=6<<(3*0);     //通道9  480个周期,提高采样时间可以提高精确度
    ADC1->CR2|=1<<0;           //开启AD转换器
}

//获得ADC值
//ch:通道值 0~16
//返回值:转换结果
u16 Get_Adc(u8 ch)
{
    //设置转换序列
    ADC1->SQR3&=0XFFFFFFE0;//规则序列1 通道ch
    ADC1->SQR3|=ch;
    ADC1->CR2|=1<<30;       //启动规则转换通道
    while(!(ADC1->SR&1<<1));//等待转换结束
    return ADC1->DR;        //返回adc值
}
//获取通道ch的转换值，取times次,然后平均
//ch:通道编号
//times:获取次数
//返回值:通道ch的times次转换结果平均值
u16 Get_Adc_Average(u8 ch,u8 times)
{
    u32 temp_val=0;
    u8 t;
    for(t=0;t<times;t++)
    {
        temp_val+=Get_Adc(ch);
    }
    return temp_val/times;
}



