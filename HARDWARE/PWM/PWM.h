#ifndef __PWM_H
#define __PWM_H
#include "sys.h"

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

//通过改变TIM3->CCR1的值来改变占空比，从而控制LED6的亮度
#define PWM_VAL TIM3->CCR1 


//#define MOTOR_STEP  3.95187
//#define MOTOR_CONSTANT  1133740
//#define MOTOR_BASE  640.87891966124971389333943694209


void Motor_Start(u16 arr,u16 psc);


#endif
