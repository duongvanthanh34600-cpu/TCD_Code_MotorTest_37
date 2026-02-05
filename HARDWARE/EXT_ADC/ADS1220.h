#ifndef __ADS1220_H__
#define __ADS1220_H__

/***************************************************************************//**
 *   @file   ADS1220.h
 *   @brief  Header file of ADS1220 Driver.
 *   @author Arnold
********************************************************************************/

//#define ADS1220_CH_SEL(0)  if(ADS1220_ch==0)\
//                            ADC_CS0=0;\
//	                      else\
//	                          ADC_CS1=0;
//
//#define ADS1220_CH_SEL(1)  if(ADS1220_ch==0)\
//                            ADC_CS0=1;\
//	                      else\
//	                          ADC_CS1=1;
	                          




/* ADS1220 Command Map */
#define	ADS1220_RESET 0x07    /* Reset */
#define	ADS1220_SYNC  0x08    /* Start/Restart Conversion */
#define	ADS1220_PD    0x003   /* Power Down */
#define ADS1220_RDATA 0x1F    /* Read Conversion Data */
#define ADS1220_RREG  0x20    /* Read Register + Addr*/
#define ADS1220_WREG  0x40    /* Write Register + Addr */



/* ADS1220 Register Map 0*/
#define ADS1220_CFG0    0x00<<2

//////////////////
#define ADS1220_MUX_MAP      0x04
#define ADS1220_MUX_MASK     0x0F
#define ADS1220_GAIN_MAP     0x01
#define ADS1220_GAIN_MASK    0x07
#define ADS1220_BYPASS_MAP   0x00
#define ADS1220_BYPASS_MASK  0x01

//////////////////
#define ADS1220_MUX_0P1N 0x00
#define ADS1220_MUX_0P2N 0x01
#define ADS1220_MUX_0P3N 0x02
#define ADS1220_MUX_1P2N 0x03
#define ADS1220_MUX_1P3N 0x04
#define ADS1220_MUX_2P3N 0x05
#define ADS1220_MUX_1P0N 0x06
#define ADS1220_MUX_3P2N 0x07
#define ADS1220_MUX_0PSE 0x08
#define ADS1220_MUX_1PSE 0x09
#define ADS1220_MUX_2PSE 0x0A
#define ADS1220_MUX_3PSE 0x0B
#define ADS1220_MUX_VREF_DIV4 0x0C
#define ADS1220_MUX_AVDD_DIV4 0x0D
#define ADS1220_MUX_COMM 0x0E

#define ADS1220_GAIN_1   0x00
#define ADS1220_GAIN_2   0x01
#define ADS1220_GAIN_4   0x02
#define ADS1220_GAIN_16  0x04
#define ADS1220_GAIN_32  0x05
#define ADS1220_GAIN_64  0x06
#define ADS1220_GAIN_128 0x07

/* ADS1220 Register Map 1*/
#define ADS1220_CFG1    0x01<<2

//////////////////
#define ADS1220_DR_MAP       0x05
#define ADS1220_DR_MASK      0x07
#define ADS1220_MODE_MAP     0x03
#define ADS1220_MODE_MASK    0x03
#define ADS1220_CM_MAP       0x02
#define ADS1220_CM_MASK      0x01
#define ADS1220_TS_MAP       0x01
#define ADS1220_TS_MASK      0x01
#define ADS1220_BCS_MAP      0x00
#define ADS1220_BCS_MASK     0x01

//////////////////
#define ADS1220_DR_20   0x00
#define ADS1220_DR_45   0x01
#define ADS1220_DR_90   0x02
#define ADS1220_DR_175  0x03
#define ADS1220_DR_330  0x04
#define ADS1220_DR_600  0x05
#define ADS1220_DR_1K   0x06

#define ADS1220_MODE_NORM  0x00
#define ADS1220_MODE_DUTY  0x01
#define ADS1220_MODE_TURBO 0x02

#define ADS1220_CM_SINGLE 0x00
#define ADS1220_CM_CONTINUE 0x01

#define ADS1220_TS    0x01

/* ADS1220 Register Map 2*/
#define ADS1220_CFG2    0x02<<2

//////////////////
#define ADS1220_VREF_MAP     0x06
#define ADS1220_VREF_MASK    0x03
#define ADS1220_LINE_MAP     0x04
#define ADS1220_LINE_MASK    0x03
#define ADS1220_PSW_MAP      0x03
#define ADS1220_PSW_MASK     0x01
#define ADS1220_IDAC_MAP     0x00
#define ADS1220_IDAC_MASK    0x07

//////////////////
#define ADS1220_VREF_2V      0x00
#define ADS1220_VREF_REF0    0x01
#define ADS1220_VREF_REF1    0x02
#define ADS1220_VREF_AVDD    0x03

#define ADS1220_LINE_NONE    0x00
#define ADS1220_LINE_BOTH    0x01
#define ADS1220_LINE_50      0x02
#define ADS1220_LINE_60      0x03

#define ADS1220_IDAC_00      0x00
#define ADS1220_IDAC_10      0x01
#define ADS1220_IDAC_50      0x02
#define ADS1220_IDAC_100     0x03
#define ADS1220_IDAC_250     0x04
#define ADS1220_IDAC_500     0x05
#define ADS1220_IDAC_1K      0x06
#define ADS1220_IDAC_1K5     0x07

/* ADS1220 Register Map 3*/
#define ADS1220_CFG3    0x03<<2

//////////////////
#define ADS1220_I1MUX_MAP    0x05
#define ADS1220_I1MUX_MASK   0x07
#define ADS1220_I2MUX_MAP    0x02
#define ADS1220_I2MUX_MASK   0x07
#define ADS1220_DRDYM_MAP    0x01
#define ADS1220_DRDYM_MASK   0x01

//////////////////
#define ADS1220_I1MUX_OFF    0x00
#define ADS1220_I1MUX_AIN0   0x01
#define ADS1220_I1MUX_AIN1   0x02
#define ADS1220_I1MUX_AIN2   0x03
#define ADS1220_I1MUX_AIN3   0x04
#define ADS1220_I1MUX_REFP0  0x05
#define ADS1220_I1MUX_REFN0  0x06
                             
#define ADS1220_I2MUX_OFF    0x00
#define ADS1220_I2MUX_AIN0   0x01
#define ADS1220_I2MUX_AIN1   0x02
#define ADS1220_I2MUX_AIN2   0x03
#define ADS1220_I2MUX_AIN3   0x04
#define ADS1220_I2MUX_REFP0  0x05
#define ADS1220_I2MUX_REFN0  0x06

void ADS1220_reset_all(void);
void ADS1220_init(unsigned char ADS1220_ch);
void ADS1220_init_all(unsigned char ADS1220_dr);
void ADS1220_powerdown_all(void);
void ADS1220_read(unsigned char ADS1220_ch, unsigned char *ads1220_val);
void ADS1220_read_and_cfg(unsigned char ADS1220_ch, unsigned char ADS1220_dr);
void ADS1220_read_regs(unsigned char ADS1220_ch, unsigned char *ads1220_val);
void ADS1220_sync_all(void);
void ADS1220_read_and_cfg_all(unsigned char ADS1220_dr);

#endif /* __ADS1220_H__ */
