#ifndef __GPIO_H
#define __GPIO_H
#include "sys.h"


// LEDs
#define LED0              PAout(0)
#define LED1              PAout(1)
#define LED2              PAout(4)

// Keys, External Inturrupt???????????????????
#define XSW1              PCin(1)
#define XSW2              PCin(2)
#define XSW3              PCin(3)

// ADS1220
#define ADC_CS1           PAout(9)
#define ADC_CS0           PAout(10)
#define ADC_CS2           PAout(15)
#define ADC_DRDY          PAin(8)

//MOTO
#define PULSE_CNT         PBout(3)
#define PWM_CNT           PBout(4)
#define PWM_DIR           PDout(7)
#define PWM_EN            PBout(5)
#define LOCAL0            PCin(6)  //External Inturrupt???????????????????
#define LOCAL1            PDin(10) //External Inturrupt???????????????????

// Mass Flow Controller
#define FLOW_OVERDRV_H    PAout(5)
#define FLOW_OVERDRV_L    PAout(6)

#define ADC3_RSTN         PDout(8)
#define ADC3_RVS          PBin(10)
#define ADC3_CSN          PBout(12)

//DACs
#define DAC_MOSI          PDout(12)
#define DAC_SCLK          PDout(13)
#define DAC1_SYNCN        PCout(7)
#define DAC2_SYNCN        PCout(8)
#define DAC0_SYNCN        PCout(9)

// BEEP
#define BUZZ              PCout(13)

// Exicting
#define BRDG_EN           PCout(14)

// Relays
#define RELAY7            PDout(0)
#define RELAY6            PDout(1)
#define RELAY5            PDout(2)
#define RELAY4            PDout(3)
#define RELAY3            PDout(4)
#define RELAY2            PDout(5)
#define RELAY1            PDout(6)

//RS_485_TR
#define RS_485_TR         PCout(15)

//Temperature
#define TMP_ALERT         PDin(9)
#define TEMP0_FTL         PEin(9)
#define TEMP0_CS          PEout(10)
#define TEMP0_DRDY        PEin(11)
#define TEMP1_FTL         PEin(12)
#define TEMP1_CS          PEout(13)
#define TEMP1_DRDY        PEin(14)
#define ADC3_MISO_1       PEin(15)

#define SPI4_NSS_ETH      PEout(9)

#define IIC_SCL    PBout(8) //SCL
#define IIC_SDA    PBout(9) //SDA
#define READ_SDA   PBin(9)  //и║?ии?SDA

u8 Delay_time(u32 nCount);

void EXTIX_Init(void);
void GPIO_Configuration(void);

#endif
