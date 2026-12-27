#include <stdio.h>
#include "Application.h"
#include "ONEWIRE.h"
#include "DS18B20.h"
#include "SPI.h"
#include "SX1272.h"
#include "gpio.h"
#include "timer.h"

/* Wrapper d'initialisation : toute la config matérielle de l'appli */
void App_Init(ONEWIRE_PINOUT* x_TypeStruct_capteur){
	PWM_Init();
	ONEWIRE_Reset(x_TypeStruct_capteur);
}

/* Wrapper du capteur : renvoie directement des °C
   (APP_TEMPERATURE_ERREUR si le capteur ne répond pas) */
float App_Temperature(ONEWIRE_PINOUT* x_TypeStruct_capteur){
	int16_t l_int16_brute = DS18B20_GetTemperature(x_TypeStruct_capteur);   // valeur brute (°C × 16)
	return l_int16_brute / 16.0f;
}

/* Wrapper du PWM : convertit une température en luminosité */
uint16_t App_Luminosite(float x_float_temperature, int16_t x_int16_t_min, int16_t x_int16_t_max){
	int32_t l_int32_rapport;

	if (x_int16_t_max <= x_int16_t_min)              l_int32_rapport = 0;
	else if (x_float_temperature <= x_int16_t_min)   l_int32_rapport = 0;
	else if (x_float_temperature >= x_int16_t_max)   l_int32_rapport = 1000;
	else l_int32_rapport = (int32_t)((x_float_temperature - x_int16_t_min) * 1000.0f / (x_int16_t_max - x_int16_t_min));

	PWM_SetDuty((uint16_t)l_int32_rapport);
	return (uint16_t)l_int32_rapport;
}

/* Wrapper de la LED d'activité */
void App_Blinking_Led(void){
	GPIO_TogglePin(LED_PORT, LED_PIN);
}

/* Démarre le SPI et le module, puis se met en écoute. Renvoie 1 si OK, 0 si absent */
uint8_t App_InitLora(void){
	SPI1_Init();
	if(!SX1272_Init()) return 0;
	SX1272_StartRx();
	return 1;
}

/* Envoie un message puis repasse en écoute. Renvoie 1 si envoyé, 0 sinon */
uint8_t App_SendLora(uint8_t *x_uint8_data, uint8_t x_uint8_len){
	uint8_t l_uint8_ok = SX1272_SendLora(x_uint8_data, x_uint8_len);
	SX1272_StartRx();
	return l_uint8_ok;
}

/* Nombre d'octets reçus, 0 si rien, -1 si erreur CRC */
int16_t App_ReceiveLora(uint8_t *x_uint8_buffer, uint8_t x_uint8_maxLen){
	return SX1272_Receive(x_uint8_buffer, x_uint8_maxLen);
}

