#ifndef __ADS1220_C__
#define __ADS1220_C__

#include "ADS1220.h"
#include "gpio.h"
#include "spi.h"
#include "delay.h"

/***************************************************************************//**
 *   @file   ADS1220.c
 *   @brief  fuctions for ADS1220 Driver.
 *   @author Arnold
********************************************************************************/

//
//    setup one ADS1220
//    ADS1220_ch    ADC channel
//

void ADS1220_init(unsigned char ADS1220_ch)
{
    if(ADS1220_ch==0)
        ADC_CS0=0;
    else
        ADC_CS1=0;
    SPI3_ReadWriteByte((ADS1220_WREG|ADS1220_CFG0)+0x03);//write ADS1220_CFG0
    SPI3_ReadWriteByte(((ADS1220_MUX_1P2N &ADS1220_MUX_MASK)<<ADS1220_MUX_MAP) | ((ADS1220_GAIN_128&ADS1220_GAIN_MASK)<<ADS1220_GAIN_MAP));
    //ADS1220_CH_SEL(1);
    //
    //ADS1220_CH_SEL(0);
    //temp = SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);//write ADS1220_CFG1
    SPI3_ReadWriteByte(((ADS1220_DR_90&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    //ADS1220_CH_SEL(1);
    //
    //ADS1220_CH_SEL(0);
    //temp = SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG2);//write ADS1220_CFG2
    SPI3_ReadWriteByte(((ADS1220_VREF_REF0&ADS1220_VREF_MASK)<<ADS1220_VREF_MAP) | ((ADS1220_LINE_50&ADS1220_LINE_MASK)<<ADS1220_LINE_MAP));
    //ADS1220_CH_SEL(1);
    //
    //ADS1220_CH_SEL(0);
    //temp = SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG3);//write ADS1220_CFG3
    SPI3_ReadWriteByte(0x00);
    if(ADS1220_ch==0)
        ADC_CS0=1;
    else
        ADC_CS1=1;
}

//
//    setup all ADS1220
//    ADS1220_Regs  ADC configurations
//
/*
void ADS1220_init_all(void)
{
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_RESET);//RESET ADS1220
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG0);//write ADS1220_CFG0
    SPI3_ReadWriteByte(((ADS1220_MUX_1P2N&ADS1220_MUX_MASK)<<ADS1220_MUX_MAP) | ((ADS1220_GAIN_128&ADS1220_GAIN_MASK)<<ADS1220_GAIN_MAP));
    ADC_CS0=1;    //
    ADC_CS1=1;    //
    ADC_CS2=1;
    
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);//write ADS1220_CFG1
    SPI3_ReadWriteByte(((ADS1220_DR_20&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    //SPI3_ReadWriteByte((ADS1220_DR_20&ADS1220_DR_MASK)<<ADS1220_DR_MAP | (ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP | (ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP | (ADS1220_TS&ADS1220_TS_MASK)<<ADS1220_TS_MAP);
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG2);//write ADS1220_CFG2
    SPI3_ReadWriteByte(((ADS1220_VREF_REF0&ADS1220_VREF_MASK)<<ADS1220_VREF_MAP) | ((ADS1220_LINE_50&ADS1220_LINE_MASK)<<ADS1220_LINE_MAP));
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG3);//write ADS1220_CFG3
    SPI3_ReadWriteByte(0x00);
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
        
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_SYNC);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}
*/

void ADS1220_powerdown_all(void)
{
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_PD);//RESET ADS1220
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    delay_ust(4);
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_SYNC);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}

void ADS1220_reset_all(void)
{
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_PD);//RESET ADS1220
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    delay_ust(4);
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_RESET);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}

void ADS1220_sync_all(void)
{
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_SYNC);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}


void ADS1220_init_all(unsigned char ADS1220_dr)
{
    u8 turbo;
    
    if (ADS1220_dr == ADS1220_DR_20)
    {
        turbo = ADS1220_MODE_NORM;
    }
    else
    {
        turbo = ADS1220_MODE_TURBO;
    }
    
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_RESET);//RESET ADS1220
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    delay_ust(4);
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG0 | 0x03);//write ADS1220_CFG0
    //SPI3_ReadWriteByte(temp);
    SPI3_ReadWriteByte(((ADS1220_MUX_1P2N&ADS1220_MUX_MASK)<<ADS1220_MUX_MAP) | ((ADS1220_GAIN_128&ADS1220_GAIN_MASK)<<ADS1220_GAIN_MAP));
    
    //SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);//write ADS1220_CFG1
    SPI3_ReadWriteByte(((ADS1220_dr&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((turbo&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    //SPI3_ReadWriteByte((ADS1220_DR_20&ADS1220_DR_MASK)<<ADS1220_DR_MAP | (ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP | (ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP | (ADS1220_TS&ADS1220_TS_MASK)<<ADS1220_TS_MAP);
    
    //SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG2);//write ADS1220_CFG2
    SPI3_ReadWriteByte(((ADS1220_VREF_REF0&ADS1220_VREF_MASK)<<ADS1220_VREF_MAP) | ((ADS1220_LINE_50&ADS1220_LINE_MASK)<<ADS1220_LINE_MAP));
    
    //SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG3);//write ADS1220_CFG3
    SPI3_ReadWriteByte(0x00);
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
    delay_ust(4);
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_SYNC);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}



void ADS1220_read(unsigned char ADS1220_ch, unsigned char *ads1220_val)
{
//    int rtemp;
//    unsigned char temp1, temp2, temp3;
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=0;
            break;
        case 1:
            ADC_CS1=0;
            break;
        case 2:
            ADC_CS2=0;
            break;
        default:
            ADC_CS0=0;
            break;
    }

    *ads1220_val = SPI3_ReadWriteByte(0); //ADS1220_RDATA
    ads1220_val++;
    *ads1220_val = SPI3_ReadWriteByte(0);
    ads1220_val++;
    *ads1220_val = SPI3_ReadWriteByte(0);
    
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=1;
            break;
        case 1:
            ADC_CS1=1;
            break;
        case 2:
            ADC_CS2=1;
            break;
        default:
            ADC_CS0=1;
            break;
    }
}

void ADS1220_read_and_cfg(unsigned char ADS1220_ch, unsigned char ADS1220_dr)
{
//    int rtemp;
//    unsigned char temp1, temp2, temp3;
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=0;
            break;
        case 1:
            ADC_CS1=0;
            break;
        case 2:
            ADC_CS2=0;
            break;
        default:
            ADC_CS0=0;
            break;
    }
    
    SPI3_ReadWriteByte(0); //ADS1220_RDATA
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);
    SPI3_ReadWriteByte(((ADS1220_dr&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=1;
            break;
        case 1:
            ADC_CS1=1;
            break;
        case 2:
            ADC_CS2=1;
            break;
        default:
            ADC_CS0=1;
            break;
    }
}


void ADS1220_read_and_cfg_all(unsigned char ADS1220_dr)
{
    ADC_CS0=0;
    SPI3_ReadWriteByte(0); //ADS1220_RDATA
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);
    SPI3_ReadWriteByte(((ADS1220_dr&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    ADC_CS0=1;
    
    ADC_CS1=0;
    SPI3_ReadWriteByte(0); //ADS1220_RDATA
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);
    SPI3_ReadWriteByte(((ADS1220_dr&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    ADC_CS1=1;
    
    ADC_CS2=0;
    SPI3_ReadWriteByte(0); //ADS1220_RDATA
    SPI3_ReadWriteByte(ADS1220_WREG | ADS1220_CFG1);
    SPI3_ReadWriteByte(((ADS1220_dr&ADS1220_DR_MASK)<<ADS1220_DR_MAP) | ((ADS1220_MODE_TURBO&ADS1220_MODE_MASK)<<ADS1220_MODE_MAP) | ((ADS1220_CM_CONTINUE&ADS1220_CM_MASK)<<ADS1220_CM_MAP));
    ADC_CS2=1;
    
    delay_ust(4);
    ADC_CS0=0;
    ADC_CS1=0;
    ADC_CS2=0;
    SPI3_ReadWriteByte(ADS1220_SYNC);//write ADS1220_SYNC
    ADC_CS0=1;
    ADC_CS1=1;
    ADC_CS2=1;
}




void ADS1220_read_regs(unsigned char ADS1220_ch, unsigned char *ads1220_val)
{
//    int rtemp;
//    unsigned char temp1, temp2, temp3;
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=0;
            break;
        case 1:
            ADC_CS1=0;
            break;
        case 2:
            ADC_CS2=0;
            break;
        default:
            ADC_CS0=0;
            break;
    }
    
    SPI3_ReadWriteByte(ADS1220_RREG+2);
    *ads1220_val = SPI3_ReadWriteByte(ADS1220_CFG0); //ADS1220_RDATA
    ads1220_val++;
    *ads1220_val = SPI3_ReadWriteByte(ADS1220_CFG1);
    ads1220_val++;
    *ads1220_val = SPI3_ReadWriteByte(ADS1220_CFG2);
    
    switch(ADS1220_ch)
    {
        case 0:
            ADC_CS0=1;
            break;
        case 1:
            ADC_CS1=1;
            break;
        case 2:
            ADC_CS2=1;
            break;
        default:
            ADC_CS0=1;
            break;
    }

//    rtemp |= temp1*65536+temp2*256+temp3;
//    return(rtemp);
}

#endif /* __ADS1220_C__ */
