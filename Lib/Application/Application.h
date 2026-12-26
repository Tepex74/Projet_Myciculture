#ifndef APPLICATION_H_          // garde d'inclusion : évite la double inclusion
#define APPLICATION_H_

#include <stdint.h>
#include "ONEWIRE.h"

/* Renvoyee par App_Temperature si le capteur ne repond pas */
#define APP_TEMPERATURE_ERREUR	(-2048.0f)

void     	App_Init		(ONEWIRE_PINOUT* capteur);
float    	App_Temperature	(ONEWIRE_PINOUT* capteur);
uint16_t 	App_Luminosite	(float temperature, int16_t t_min, int16_t t_max);
void     	App_Blinking_Led(void);
uint8_t 	App_InitLora	(void);
uint8_t 	App_SendLora	(uint8_t *data, uint8_t len);
int16_t 	App_ReceiveLora	(uint8_t *buffer, uint8_t maxLen);

#endif
