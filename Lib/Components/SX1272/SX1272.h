#ifndef SX1272_H
#define SX1272_H

#include <stdint.h>
#include <stdio.h>

uint8_t SX1272_Init(void);
uint8_t SX1272_SendLora(uint8_t *x_uint8_data, uint8_t x_uint8_len);
void    SX1272_StartRx(void);
int16_t SX1272_Receive(uint8_t *x_uint8_buf, uint8_t x_uint8_maxLen);
void    SX1272_WriteReg(uint8_t x_uint8_regAddr, uint8_t x_uint8_regData);
uint8_t SX1272_ReadReg(uint8_t x_uint8_regAddr);
void    SX1272_Dump(const char *x_char_etape);

#endif
