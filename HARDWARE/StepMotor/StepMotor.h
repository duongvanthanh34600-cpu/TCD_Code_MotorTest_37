#ifndef STEPMOTOR_H
#define STEPMOTOR_H

#include "sys.h"
#include "timer.h"
#include "misc.h"
#include "gpio.h"

#define Stop_Motor() Motor.RunType=MOTOR_STOPPING

//#define MOTOR_MAX_SPEED   10000-1
//#define MOTOR_MAX_SPEED   1000-1
//#define MOTOR_MAX_SPEED   5000-1
#define MOTOR_STOP_STEPS    400-1
#define PWM_FREQ    65535//820

#define MOTOR_STOP      0
#define MOTOR_START     1
#define MOTOR_RUN       2
#define MOTOR_SLOW      3
#define MOTOR_FAST      4
#define MOTOR_STOPPING  5


#define MOTOR_PUSH  1  // ÍÆ½ø
#define MOTOR_PULL  0  //
#define MOTOR_RESET 2  // ¹éÁã



typedef struct  Motor_struct
{
    volatile u8 Reset;
    volatile u8 RunType;
    volatile u8 Dir;
    volatile u32 SlewRate;
    volatile u16 StopStep;
    volatile u16 StartStep;
    volatile u16 SlowStep;
    volatile u16 FastStep;
    volatile u32 SpeedNow;
    volatile u32 StepCnt;
    volatile u32 RunStep;
    volatile u32 T2Counter;
		volatile u32 TotalLength;
		volatile u8 Top;
		volatile u32 CurrentLocation;
		u16 Weighing;
		u16 WeighnNum;
		u16 WeighnBase;
	  u8 Weighnflag;
		int WeighData;
		volatile u16 MOTOR_MAX_SPEED;
		//u8 Yuya;
};

extern struct Motor_struct Motor;


//void TIM3_IRQHandler(void);
void Start_Motor(u16 start_steps, u32 run_steps, u16 stop_steps);
void Fast_Motor(u16 fast_speed, u16 fast_step);
void Slow_Motor(u16 slow_speed, u16 slow_step);
void Set_Motor_Dir(u8 direction);


extern const u16 MOTOR_STEP_VAL[12803];

#endif
