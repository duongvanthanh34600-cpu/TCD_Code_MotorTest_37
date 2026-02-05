#ifndef __TMP117_H__
#define __TMP117_H__

#include "..\HARDWARE\IIC\myiic.h"


/***************************************************************************//**
 *   @file   TMP117.h
 *   @brief  Header file of TMP117 Driver.
 *   @author Arnold
********************************************************************************/




/* TMP117 Temp_Result*/
#define TMP117_TEMP    0x00


/* TMP117 Configuration*/
#define TMP117_CFG    0x01

/////////////////////////
#define TMP117_ALTH_MAP   0x0F
#define TMP117_ALTH_MASK  0x01
#define TMP117_ALTL_MAP   0x0E
#define TMP117_ALTL_MASK  0x01
#define TMP117_DRDY_MAP   0x0D
#define TMP117_DRDY_MASK  0x01
#define TMP117_MOD_MAP    0x0B
#define TMP117_MOD_MASK   0x03
#define TMP117_CONV_MAP   0x07
#define TMP117_CONV_MASK  0x03
#define TMP117_AVG_MAP    0x05
#define TMP117_AVG_MASK   0x03
#define TMP117_RESET_MAP  0x01
#define TMP117_RESET_MASK 0x01


/////////////////////////

#define TMP117_MOD_CC    0x00
#define TMP117_MOD_SC    0x01
#define TMP117_MOD_CCC   0x02
#define TMP117_MOD_OS    0x03

#define TMP117_CONV_15     0x00
#define TMP117_CONV_125    0x01
#define TMP117_CONV_250    0x02
#define TMP117_CONV_500    0x03
#define TMP117_CONV_1s     0x04
#define TMP117_CONV_4s     0x05
#define TMP117_CONV_8s     0x06
#define TMP117_CONV_16s    0x07

#define TMP117_AVG_0      0x00
#define TMP117_AVG_8      0x01
#define TMP117_AVG_32     0x02
#define TMP117_AVG_64     0x03



/* TMP117 THigh_Limit*/
#define TMP117_LIMH    0x02


/* TMP117 TLow_Limit*/
#define TMP117_LIML    0x03


/* TMP117 TLow_Limit*/
#define TMP117_ID    0x0F

void TMP117_init(unsigned char i2c_sla);
short TMP117_Read(unsigned char channel);

#endif /* __TMP117_H__ */
