#ifndef __ADS8689_C__
#define __ADS8689_C__


#include <stdio.h>
#include <string.h>
#include "ADS8689.h"
#include "delay.h"
#include "gpio.h"
#include "spi.h"

void ADS8689_Init(void)
{
    unsigned short tempreg;
    //    GPIO_SetMode(PD, BIT0 | BIT1 | BIT3 | BIT4, GPIO_PMD_OUTPUT);
    //    GPIO_SetMode(PD, BIT2, GPIO_PMD_INPUT);
    ADC3_CSN = 1;
    
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0040);    // 外部双极性24.576
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0041);    // 双极性20.48
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0042);    // 双极性12.889
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0043);    // 双极性10.24
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0044);    // 双极性5.12
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0048);    // 单极性12.889
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0049);    // 单极性10.24
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x004A);    // 单极性6.144
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x004B);    // 单极性5.12

    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0000);    // 内部双极性24.576
    ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x000B);    // 双极性20.48
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0002);    // 双极性12.889
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0003);    // 双极性10.24
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0004);    // 双极性5.12
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0008);    // 单极性12.889
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x0009);    // 单极性10.24
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x000A);    // 单极性6.144
    // ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_RANGE_SEL_REG, 0x000B);    // 单极性5.12ADS8689_SDI_CTL_REG
     ADS8689_ReadWrite(ADS8689_WRITE_FULL, ADS8689_SDI_CTL_REG, 0x0001);
    tempreg =SPI3->CR1;
    SPI2->CR1=tempreg|0x01;
}

unsigned short ADS8689_ReadWrite(unsigned char command, unsigned char address, unsigned short data)
{
    unsigned char buff[4] = {0};
		unsigned char receive[4] = {0};
    unsigned char i;
		unsigned short temp;
    buff[0] = (command << 1);
    buff[1] = address;
    buff[2] = ((data >> 8) & 0xff);
    buff[3] = (data & 0xff);
    ADC3_CSN = 0;
    for (i = 0; i < 4; i++)
    {
        receive[i] = SPI2_ReadWriteByte(buff[i]);
    }
    ADC3_CSN = 1;
		temp = receive[0]*0x100 + receive[1];
    return temp;
}


unsigned short ADS8689_Analog_Read(void)
{
    unsigned short temp;
    ADS8689_ReadWrite(ADS8689_NOP, 0x00, 0x0000);
    temp = ADS8689_ReadWrite(ADS8689_NOP, 0x00, 0x0000);
    return temp;
}

#endif
