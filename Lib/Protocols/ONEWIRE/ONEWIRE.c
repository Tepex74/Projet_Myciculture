#include <stdint.h>
#include <stm32f446xx.h>
#include "gpio.h"
#include "timer.h"
#include "ONEWIRE.h"

static void    ONEWIRE_Writebit0(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);
static void    ONEWIRE_Writebit1(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);
static uint8_t ONEWIRE_Readbit(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);

uint8_t ONEWIRE_Reset(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){

	uint8_t l_uint8_presence = 3;

	GPIO_ResetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(480);

	GPIO_SetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(70);

	l_uint8_presence = GPIO_ReadPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(410);

	if(l_uint8_presence == 0){
		l_uint8_presence = 1;
	}
	else{
		l_uint8_presence = 0;
	}
	return l_uint8_presence;
}

void ONEWIRE_WriteByte(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout, uint8_t x_uint8_data){

	for (int16_t ibcl = 0; ibcl<8; ibcl++){
		if(x_uint8_data & (1u <<ibcl)){
			ONEWIRE_Writebit1(x_TypeStruct_OneWirePinout);
		}
		else{
			ONEWIRE_Writebit0(x_TypeStruct_OneWirePinout);
		}
	}
}

int8_t ONEWIRE_ReadByte(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){

	int8_t l_int8_byte = 0;

	for(int8_t ibcl = 0; ibcl < 8; ibcl++){
		if(ONEWIRE_Readbit(x_TypeStruct_OneWirePinout)){
			l_int8_byte |= (1 << ibcl);
		}
	}
	return l_int8_byte;
}



////////////////////////////////////////////////////////////////////////////

//-------------------------- Static functions ----------------------------//

////////////////////////////////////////////////////////////////////////////

static void ONEWIRE_Writebit0(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){
	GPIO_ResetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(60);
	GPIO_SetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(10);
}

static void ONEWIRE_Writebit1(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){
	GPIO_ResetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(6);
	GPIO_SetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(64);
}

static uint8_t ONEWIRE_Readbit(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){
	uint8_t l_uint8_state = 0;
	GPIO_ResetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(1);
	GPIO_SetPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(5);
	l_uint8_state = GPIO_ReadPin(x_TypeStruct_OneWirePinout->m_GPIOtypedef_port,x_TypeStruct_OneWirePinout->m_uint16_pin);
	delay_us(55);
	return l_uint8_state;
}
