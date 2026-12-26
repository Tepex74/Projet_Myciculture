#include <stdio.h>
#include "Application.h"
#include "ONEWIRE.h"
#include "DS18B20.h"
#include "SPI.h"
#include "SX1272.h"
#include "gpio.h"
#include "timer.h"

/* Wrapper d'initialisation : toute la config matérielle de l'appli */
void App_Init(ONEWIRE_PINOUT* capteur){
	PWM_Init();
	ONEWIRE_Reset(capteur);
}

/* Wrapper du capteur : renvoie directement des °C
   (APP_TEMPERATURE_ERREUR si le capteur ne répond pas) */
float App_Temperature(ONEWIRE_PINOUT* capteur){
	int16_t brute = DS18B20_GetTemperature(capteur);   // valeur brute (°C × 16)
	return brute / 16.0f;
}

/* Wrapper du PWM : convertit une température en luminosité */
uint16_t App_Luminosite(float temperature, int16_t t_min, int16_t t_max){
	int32_t rapport;

	if (t_max <= t_min)              rapport = 0;
	else if (temperature <= t_min)   rapport = 0;
	else if (temperature >= t_max)   rapport = 1000;
	else rapport = (int32_t)((temperature - t_min) * 1000.0f / (t_max - t_min));

	PWM_SetDuty((uint16_t)rapport);
	return (uint16_t)rapport;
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
uint8_t App_SendLora(uint8_t *data, uint8_t len){
	uint8_t ok = SX1272_SendLora(data, len);
	SX1272_StartRx();
	return ok;
}

/* Nombre d'octets reçus, 0 si rien, -1 si erreur CRC */
int16_t App_ReceiveLora(uint8_t *buffer, uint8_t maxLen){
	return SX1272_Receive(buffer, maxLen);
}

