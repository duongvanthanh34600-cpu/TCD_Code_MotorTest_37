#ifndef __DAC80501_C__
#define __DAC80501_C__

#include "DAC80501.h"
#include "gpio.h"


void DAC80501_SPI_Write(unsigned int code)
{
    unsigned char i=0;
    unsigned int data = code;
    
    for( i=0; i<24; i++ )
    {
        if((data&0x800000) == 0x800000)
            DAC_MOSI = 1;
        else
            DAC_MOSI = 0;

        DAC_SCLK = 1;
        Delay_time(1);
        DAC_SCLK = 0;
        data=data<<1;
        Delay_time(1);
    }
}



void DAC80501_INIT(void)
{
    //DAC80501_SPI2C = 0;            //SPI2C = 0;     SPI MODE
    DAC0_SYNCN = 1;
    DAC1_SYNCN = 1;
    DAC2_SYNCN = 1;
    //DAC_MOSI = 1;
    DAC_SCLK = 1;
    Delay_time(200);//SYNC½ÅÒ»¸ö¸ßÂö³å
    DAC0_SYNCN = 0;
    DAC1_SYNCN = 0;
    DAC2_SYNCN = 0;
    
    DAC80501_SPI_Write(0x040101);//
    
    DAC0_SYNCN = 1;
    DAC1_SYNCN = 1;
    DAC2_SYNCN = 1;
}




void DAC80501_Reset(unsigned short dac_resetdata)
{
    //DAC80501_INIT();

    DAC0_SYNCN = 0;
    DAC80501_SPI_Write(0x05000a);
    DAC0_SYNCN = 1;
    
    DAC1_SYNCN = 0;
    DAC80501_SPI_Write(0x05000a);
    DAC1_SYNCN = 1;
    
    DAC2_SYNCN = 0;
    DAC80501_SPI_Write(0x05000a);
    DAC2_SYNCN = 1;
    
    Delay_time(10000);
    
    DAC0_SYNCN = 0;
    DAC80501_SPI_Write(0x040001);
    DAC0_SYNCN = 1;

    DAC1_SYNCN = 0;
    DAC80501_SPI_Write(0x040001);
    DAC1_SYNCN = 1;
    
    DAC2_SYNCN = 0;
    DAC80501_SPI_Write(0x030100);
    DAC2_SYNCN = 1;
    
    DAC2_SYNCN = 0;
    DAC80501_SPI_Write(0x040001);
    DAC2_SYNCN = 1;
    
    Delay_time(10000);
    
    DAC2_SYNCN = 0;
    DAC80501_SPI_Write(0x080000 | dac_resetdata);
    DAC2_SYNCN = 1;
    
    DAC0_SYNCN = 0;
    DAC1_SYNCN = 0;
    DAC80501_SPI_Write(0x080000);
    DAC0_SYNCN = 1;
    DAC1_SYNCN = 1;
}


void DAC80501_WR(unsigned char dac_ch, unsigned short dac_data)
{
    switch (dac_ch)
    {
        case 0:
            DAC0_SYNCN = 0;
            break;
        case 1:
            DAC1_SYNCN = 0;
            break;
        case 2:
            DAC2_SYNCN = 0;
            break;
        default:
            DAC0_SYNCN = 0;
            break;
    }

    DAC80501_SPI_Write(0x080000 | dac_data);
    
    switch (dac_ch)
    {
        case 0:
            DAC0_SYNCN = 1;
            break;
        case 1:
            DAC1_SYNCN = 1;
            break;
        case 2:
            DAC2_SYNCN = 1;
            break;
        default:
            DAC0_SYNCN = 1;
            break;
    }
}

#endif
