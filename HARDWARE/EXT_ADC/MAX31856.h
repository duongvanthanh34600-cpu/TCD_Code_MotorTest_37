/***************************************************************************//**
 *   @file   MAX31856.h
 *   @brief  Header file of MAX31856 Driver.
 *   @author Arnold
********************************************************************************

*******************************************************************************/
#ifndef __MAX31856_H
#define __MAX31856_H


/* MAX31856 Command Map */

#define MAX31856_RREG  0x00    // Read Reg
#define MAX31856_WREG  0x80    // Write Reg



/* MAX31856 Register Map 0*/
#define MAX31856_CR0    0x00

#define MAX31856_CMODE_MAP        0x07
#define MAX31856_CMODE_MASK       0x01
#define MAX31856_1SHOT_MAP        0x06
#define MAX31856_1SHOT_MASK       0x01
#define MAX31856_OCFAULT_MAP      0x04
#define MAX31856_OCFAULT_MASK     0x03
#define MAX31856_CJ_MAP           0x03
#define MAX31856_CJ_MASK          0x01
#define MAX31856_FAULT_MAP        0x02
#define MAX31856_FAULT_MASK       0x01
#define MAX31856_FAULTCLR_MAP     0x01
#define MAX31856_FAULTCLR_MASK    0x01
#define MAX31856_LINE_MAP         0x00
#define MAX31856_LINE_MASK        0x01

#define MAX31856_CMODE_NORM 0x00
#define MAX31856_CMODE_AUTO 0x01
#define MAX31856_1SHOT_NO   0x00
#define MAX31856_1SHOT      0x01
#define MAX31856_LINE_50 0x01
#define MAX31856_LINE_60 0x00

/* MAX31856 Register Map 1*/
#define MAX31856_CR1    0x01

//////////////////

#define MAX31856_AVGSEL_MAP     0x04
#define MAX31856_AVGSEL_MASK    0x07
#define MAX31856_TC_TYPE_MAP    0x00
#define MAX31856_TC_TYPE_MASK   0x0F

//////////////////

#define MAX31856_AVGSEL_1  0x00
#define MAX31856_AVGSEL_2  0x01
#define MAX31856_AVGSEL_3  0x02
#define MAX31856_AVGSEL_8  0x03
#define MAX31856_AVGSEL_16  0x4

#define MAX31856_TC_TYPE_B     0x00
#define MAX31856_TC_TYPE_E     0x01
#define MAX31856_TC_TYPE_J     0x02
#define MAX31856_TC_TYPE_K     0x03 //default
#define MAX31856_TC_TYPE_N     0x04
#define MAX31856_TC_TYPE_R     0x05
#define MAX31856_TC_TYPE_S     0x06
#define MAX31856_TC_TYPE_T     0x07
#define MAX31856_TC_TYPE_VM8   0x08
#define MAX31856_TC_TYPE_VM32  0x0C


/* MAX31856 Register Map 2*/
#define MAX31856_MASK    0x02

//////////////////

#define MAX31856_CJ_FAULT_MAP     0x04
#define MAX31856_CJ_FAULT_MASK    0x03
#define MAX31856_TC_FAULT_MAP     0x02
#define MAX31856_TC_FAULT_MASK    0x03
#define MAX31856_OVUV_MAP         0x01
#define MAX31856_OVUV_MASK        0x01
#define MAX31856_OPEN_MAP         0x00
#define MAX31856_OPEN_MASK        0x01


/* MAX31856 Register Map 3*/
#define MAX31856_CJHF    0x03

/* MAX31856 Register Map 4*/
#define MAX31856_CJLF    0x04

/* MAX31856 Register Map 5*/
#define MAX31856_LTHFTH    0x05

/* MAX31856 Register Map 6*/
#define MAX31856_LTHFTL    0x06

/* MAX31856 Register Map 7*/
#define MAX31856_LTLFTH    0x07

/* MAX31856 Register Map 8*/
#define MAX31856_LTLFTL    0x08

/* MAX31856 Register Map 9*/
#define MAX31856_CJTO    0x09

/* MAX31856 Register Map 10*/
#define MAX31856_CJTH    0x0A

/* MAX31856 Register Map 11*/
#define MAX31856_CJTL    0x0B

/* MAX31856 Register Map 12*/
#define MAX31856_LTCBH    0x0C

/* MAX31856 Register Map 13*/
#define MAX31856_LTCBM    0x0D

/* MAX31856 Register Map 14*/
#define MAX31856_LTCBL    0x0E


/* MAX31856 Register Map 15*/
#define MAX31856_SR    0x0F

//////////////////

#define MAX31856_CJR_MAP       0x07
#define MAX31856_CJR_MASK      0x01
#define MAX31856_TC_MAP        0x06
#define MAX31856_TC_MASK       0x01
#define MAX31856_CJHIGH_MAP    0x05
#define MAX31856_CJHIGH_MASK   0x01
#define MAX31856_CJLOW_MAP     0x04
#define MAX31856_CJLOW_MASK    0x01
#define MAX31856_TCHIGH_MAP    0x03
#define MAX31856_TCHIGH_MASK   0x01
#define MAX31856_TCLOW_MAP     0x02
#define MAX31856_TCLOW_MASK    0x01
#define MAX31856_OVUV_MAP      0x01
#define MAX31856_OVUV_MASK     0x01
#define MAX31856_OPEN_MAP      0x00
#define MAX31856_OPEN_MASK     0x01


void MAX31856_init(void);
void MAX31856_wrcold(short cold_temp);
int MAX31856_rdtemp(unsigned char temp_ch);

#endif
