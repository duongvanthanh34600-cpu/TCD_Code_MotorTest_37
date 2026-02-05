/***************************************************************************//**
 *   @file   MAX31856.c
 *   @brief  functions MAX31856 Driver.
 *   @author Arnold
********************************************************************************

*******************************************************************************/
#ifndef __MAX31856_C
#define __MAX31856_C

#include "MAX31856.h"
#include "gpio.h"
#include "spi.h"

void MAX31856_init(void)
{
    TEMP0_CS = 0;
    TEMP1_CS = 0;
    //delay_ust(3);
    SPI2_ReadWriteByte(MAX31856_WREG|MAX31856_CR0);
    SPI2_ReadWriteByte((MAX31856_CMODE_AUTO&MAX31856_CMODE_MASK)<<MAX31856_CMODE_MAP | (MAX31856_1SHOT&MAX31856_1SHOT_MASK)<<MAX31856_1SHOT_MAP | (MAX31856_LINE_50&MAX31856_LINE_MASK)<<MAX31856_LINE_MAP);
    SPI2_ReadWriteByte((MAX31856_AVGSEL_3&MAX31856_AVGSEL_MASK)<<MAX31856_AVGSEL_MAP | (MAX31856_TC_TYPE_K&MAX31856_TC_TYPE_MASK)<<MAX31856_TC_TYPE_MAP);
    //delay_ust(3);
    TEMP0_CS = 1;
    TEMP1_CS = 1;
}
// 


void MAX31856_wrcold(short cold_temp)
{
    unsigned char cold_tempH, cold_tempL;
    cold_tempL = cold_temp & 0xff;
    cold_tempH = cold_temp / 256;
    
    TEMP0_CS = 0;
    TEMP1_CS = 0;
    //delay_ust(3);
    SPI2_ReadWriteByte(MAX31856_WREG|MAX31856_CJTH);
    SPI2_ReadWriteByte(cold_tempH);
    SPI2_ReadWriteByte(cold_tempL);
    //delay_ust(3);
    TEMP0_CS = 1;
    TEMP1_CS = 1;
}



int MAX31856_rdtemp(unsigned char temp_ch)
{
    unsigned char ctempH, ctempM, ctempL;
    int read_temp;
//    unsigned short tempreg;
    //*
    if (temp_ch==0)
        TEMP0_CS = 0;
    else
        TEMP1_CS = 0;
    //delay_ust(3);

    SPI2_ReadWriteByte(MAX31856_RREG|MAX31856_LTCBH);
    ctempH = SPI2_ReadWriteByte(0);
    ctempM = SPI2_ReadWriteByte(0);
    ctempL = SPI2_ReadWriteByte(0);
    //delay_ust(3);
    if (temp_ch==0)
        TEMP0_CS = 1;
    else
        TEMP1_CS = 1;
    
    ////////////////////////////////////
    /*
    if (temp_ch==0)
        TEMP0_CS = 0;
    else
        TEMP1_CS = 0;
    
    //delay_ust(3);
    
    SPI2_ReadWriteByte(MAX31856_RREG|MAX31856_LTCBH);
    ctempH = SPI2_ReadWriteByte(0);
    //delay_ust(3);
    if (temp_ch==0)
        TEMP0_CS = 1;
    else
        TEMP1_CS = 1;
    
    //delay_ust(3);
    
    if (temp_ch==0)
        TEMP0_CS = 0;
    else
        TEMP1_CS = 0;
    //delay_ust(3);
    SPI2_ReadWriteByte(MAX31856_RREG|MAX31856_LTCBM);
    ctempM = SPI2_ReadWriteByte(0);
    //delay_ust(3);
    if (temp_ch==0)
        TEMP0_CS = 1;
    else
        TEMP1_CS = 1;
    
    //delay_ust(3);
    
    if (temp_ch==0)
        TEMP0_CS = 0;
    else
        TEMP1_CS = 0;
    //delay_ust(3);
    SPI2_ReadWriteByte(MAX31856_RREG|MAX31856_LTCBL);
    ctempL = SPI2_ReadWriteByte(0);
    //delay_ust(3);
    if (temp_ch==0)
        TEMP0_CS = 1;
    else
        TEMP1_CS = 1;
    //*/
    ////////////////////////////////////
    
    //tempreg =SPI3->CR1;
    //SPI2->CR1=tempreg&0xFFFE;
    
    if (ctempH>0x80)
        read_temp = 0xFF000000;
    else
        read_temp = 0;
    read_temp += ctempH*0x10000 + ctempM*0x100 + ctempL;
    return (read_temp);
}

#endif
