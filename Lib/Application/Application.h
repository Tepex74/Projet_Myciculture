#ifndef APPLICATION_H_          // garde d'inclusion : évite la double inclusion
#define APPLICATION_H_

#include <stdint.h>
#include "ONEWIRE.h"

/* Renvoyee par App_Temperature si le capteur ne repond pas */
#define APP_TEMPERATURE_ERREUR	(-2048.0f)

void     	App_Init		(ONEWIRE_PINOUT* x_TypeStruct_capteur);
float    	App_Temperature	(ONEWIRE_PINOUT* x_TypeStruct_capteur);
uint16_t 	App_Luminosite	(float x_float_temperature, int16_t x_int16_t_min, int16_t x_int16_t_max);
void     	App_Blinking_Led(void);
uint8_t 	App_InitLora	(void);
uint8_t 	App_SendLora	(uint8_t *x_uint8_data, uint8_t x_uint8_len);
int16_t 	App_ReceiveLora	(uint8_t *x_uint8_buffer, uint8_t x_uint8_maxLen);

#endif
