#include <stdint.h>
#include <stdio.h>
#include "timer.h"
#include "ONEWIRE.h"
#include "DS18B20.h"
#include "gpio.h"

float DS18B20_GetTemperature(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout){

	uint8_t l_uint8_component = 0;
	uint8_t l_uint8_temperature_MSB = 0;
	uint8_t l_uint8_temperature_LSB = 0;
	int16_t l_int16_temperature = DS18B20_ABSENT;

	l_uint8_component = ONEWIRE_Reset(x_TypeStruct_OneWirePinout);

	if(l_uint8_component == 1){

		printf("Component detected on the bus!\n\r");
		printf("Temperature conversion begin!\n\r");

		ONEWIRE_WriteByte(x_TypeStruct_OneWirePinout,0xCC);
		ONEWIRE_WriteByte(x_TypeStruct_OneWirePinout,0x44);
		delay_us(750000);		// conversion 12 bits (reglage par defaut) : 750 ms max

		ONEWIRE_Reset(x_TypeStruct_OneWirePinout);

		ONEWIRE_WriteByte(x_TypeStruct_OneWirePinout,0xCC);
		ONEWIRE_WriteByte(x_TypeStruct_OneWirePinout,0xBE);

		//LSB send
		l_uint8_temperature_LSB = ONEWIRE_ReadByte(x_TypeStruct_OneWirePinout);
		l_uint8_temperature_MSB = ONEWIRE_ReadByte(x_TypeStruct_OneWirePinout);
		l_int16_temperature = (int16_t)((l_uint8_temperature_MSB<<8) | l_uint8_temperature_LSB);

		//MSB send
		//temperature |= (ONEWIRE_ReadByte()<<8);

		printf("Conversion done!\n\r");
	}
	else{
		printf("Component not detected\n\r");
	}
	return (float)l_int16_temperature;
}
