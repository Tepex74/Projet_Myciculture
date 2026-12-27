#ifndef USART_H_
#define USART_H_


void USART2_Init(void);
void USART2_TransmitChar(uint8_t x_uint8_data);
uint8_t USART2_ReceiveChar(void);

#endif
