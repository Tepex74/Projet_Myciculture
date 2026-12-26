#ifndef SX1272_H
#define SX1272_H

#include <stdint.h>
#include <stdio.h>

uint8_t SX1272_Init(void);
uint8_t SX1272_SendLora(uint8_t *data, uint8_t len);
void    SX1272_StartRx(void);
int16_t SX1272_Receive(uint8_t *buf, uint8_t maxLen);
void    SX1272_WriteReg(uint8_t regAddr, uint8_t regData);
uint8_t SX1272_ReadReg(uint8_t regAddr);
void    SX1272_Dump(const char *etape);

#endif
