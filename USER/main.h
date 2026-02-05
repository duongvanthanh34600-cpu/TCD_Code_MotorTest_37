#ifndef __MAIN_H
#define __MAIN_H

#include "sys.h"


//////////////////////////////////////////////////////////////////////////////////	 

#define SCB_AIRCR                     (*(volatite unsigned long *)0xE000ED0C)      //Reset control Address Register

#define SCB_RESET_VALUE       0x05FA0004                                                   //reset value ,write to SCB_AIRCR  can reset cpu



#define ADC_CH10 10

#define temp_CMAX 0.000244140625
#define temp_CTI  0.0078125
#define ADS8689_CF 0.000078125

#define DAC_TCD_CURRENT  0
#define DAC_MASS_FLOW    1
#define DAC_TCD_BAL      2


#define UART_BUF_LEN_INT 256



/*

struct MCU_to_X86
{
    u8  FRAME_HEAD;     // 'S'
    u8  MotorRunTpye;   // 打印为大写十六进制，电机每转一圈推杆运行5mm，对应51200步,打印时会在后面加逗号','
    u32 MotorStep;      // 打印为大写十六进制，系数待定,打印时会在后面加逗号','
    u16 Pin;            // 打印为大写十六进制，系数待定,打印时会在后面加逗号','
    u16 Pout;           // 打印为大写十六进制，系数待定,打印时会在后面加逗号','
    u16 MotorPress;     // 打印为大写十六进制，系数待定,打印时会在后面加逗号','
    u16 Temp;           // 打印为大写十六进制，,打印时会在后面加回车换行'\r\n'，乘以系数：0.0078125
} MCU_to_X86;
/*
实例，MCU内部数据为：
{
    'S';
    0x01;
    0x00ABCDEF;
    0x1234;
    0x4567;
    0x7890;
    0x3456
};



X86收到的ASCII为：

S1,ABCDEF,1234,4567,7890,3456\r\n

*/

struct st_cmd_only
{
    //u16 cmd;
    u16 frame_end;
} cmd_only;

struct st_cmd_1Byte
{
    //u16 cmd;
    u8 value_1;
    u16 frame_end;
} st_cmd_1Byte;


struct st_cmd_2Byte
{
    //u16 cmd;
    u16 value_1;
    u16 frame_end;
} cmd_2Byte;

struct st_cmd_3Byte
{
    //u16 cmd;
    u16 value_1;
    u8  value_2;
    u16 frame_end;
} cmd_3Byte;

struct st_cmd_move
{
    //u16 cmd;
    u16 value_1;
    u32 value_2;
    u16 value_3;
    u16 frame_end;
} cmd_move;


/*
const u8 ASCII_TRANSFER[256] = 
{

};*/

void mcu_init(void);
void scan_rxbuf(u8 *rx_buff);
u8 hex2bin(u8 hex_in);

#endif
