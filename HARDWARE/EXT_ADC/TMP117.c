#ifndef __ATMP117_C__
#define __ATMP117_C__


#include "TMP117.h"
#include "myiic.h"
#include "gpio.h"

///***************************************************************************
//    @file   TMP117.C
//    @brief  Header file of TMP117 Driver.
//    @author Arnold
//********************************************************************************


/* TMP117 Temp_Result*/
#define TMP117_TEMP    0x00

void TMP117_init(unsigned char i2c_sla)
{
    unsigned short temp=0;
    unsigned char temp1, temp2;
    i2c_sla<<=1;
    temp = (TMP117_CONV_16s&TMP117_CONV_MASK)<<TMP117_CONV_MAP;
    temp2 = temp&0xff;
    temp1 = temp/0x100;
    IIC_Start();
    IIC_Send_Byte(i2c_sla);       //·¢ËÍÐ´ÃüÁî
    IIC_Wait_Ack();
    IIC_Send_Byte(TMP117_CFG);
    IIC_Wait_Ack();
    IIC_Send_Byte(temp2);
    IIC_Wait_Ack();
    IIC_Send_Byte(temp1);
    IIC_Stop();
}

short TMP117_Read(unsigned char i2c_sla)
{
    unsigned char  temp1, temp2;
    i2c_sla<<=1;
    IIC_Start();
    IIC_Send_Byte(i2c_sla);       //·¢ËÍÐ´ÃüÁî
    IIC_Wait_Ack();
    IIC_Send_Byte(TMP117_TEMP);
    IIC_Wait_Ack();
    IIC_Start();
    IIC_Send_Byte(i2c_sla+1);
    IIC_Wait_Ack();
    temp1 = IIC_Read_Byte(1);
    IIC_Ack();
    temp2 = IIC_Read_Byte(0);
    IIC_Stop();
    return (temp1*0x100 + temp2);
}

#endif
