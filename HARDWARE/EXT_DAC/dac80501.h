#ifndef __DAC80501_H__
#define __DAC80501_H__

/***************************************************************************//**
 *   @file   ADS1220.h
 *   @brief  Header file of ADS1220 Driver.
 *   @author Arnold
********************************************************************************/


void DAC80501_SPI_Write(unsigned int code);
void DAC80501_INIT(void);
void DAC80501_Reset(unsigned short dac_resetdata);
void DAC80501_WR(unsigned char dac_ch, unsigned short dac_data);


#endif /* __DAC80501_H__ */
