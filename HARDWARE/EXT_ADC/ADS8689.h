#include <stdio.h>
#include <string.h>

#ifndef __ADS8689_H__
#define __ADS8689_H__

#define SOFT_ADC

#define ADS8689_CS      PD0
#define ADS8689_SCLK    PD1
#define ADS8689_SDO     PD2
#define ADS8689_SDIN    PD3
#define ADS8689_RST     PD4

// Configuration Regsiter Mapping
#define ADS8689_DEVICE_ID_REG       0x00
#define ADS8689_RST_PWRCTL_REG      0x04
#define ADS8689_SDI_CTL_REG         0x08
#define ADS8689_SDO_CTL_REG         0x0C
#define ADS8689_DATAOUT_CTL_REG     0x10
#define ADS8689_RANGE_SEL_REG       0x14
#define ADS8689_ALARM_REG           0x20
#define ADS8689_ALARM_H_TH_REG      0x24
#define ADS8689_ALARM_L_TH_REG      0x28
// SPI commands
#define ADS8689_NOP             0x00
#define ADS8689_CLEAR_HWORD     (0xC0 >> 1)
#define ADS8689_READ_HWORD      (0xC8 >> 1)
#define ADS8689_READ            (0x48 >> 1)
#define ADS8689_WRITE_FULL      (0xD0 >> 1)
#define ADS8689_WRITE_MS        (0xD2 >> 1)
#define ADS8689_WRITE_LS        (0xD4 >> 1)
#define ADS8689_SET_HWORD       (0xD8 >> 1)


void ADS8689_Init(void);
unsigned short ADS8689_ReadWrite(unsigned char command, unsigned char address, unsigned short data);
unsigned short ADS8689_Analog_Read(void);

#endif
