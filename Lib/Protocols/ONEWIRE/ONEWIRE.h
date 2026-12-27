#ifndef _ONEWIRE_H_
#define _ONEWIRE_H_

#include <stdint.h>
#include <stm32f446xx.h>

typedef struct{
	GPIO_TypeDef	*m_GPIOtypedef_port;
	uint16_t		m_uint16_pin;
}ONEWIRE_PINOUT;

uint8_t ONEWIRE_Reset(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);

void ONEWIRE_WriteByte(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout, uint8_t x_uint8_data);

int8_t ONEWIRE_ReadByte(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);

#endif
