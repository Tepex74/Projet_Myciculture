#include <stdio.h>
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "Application.h"

#define PERIODE_MESURE_MS	2000	// une mesure prend environ 800 ms
#define PERIODE_LORA_MS		10000	// 867 MHz : temps d'emission limite a 1 %

#define T_MIN	23					// LED eteinte en dessous
#define T_MAX	25					// LED a 100 % au dessus

int main(void){

	ONEWIRE_PINOUT capteur = { .port = GPIOA, .pin = 8 };
	float    temperature;
	uint16_t rapport;
	uint8_t  lora;
	int16_t  recu;
	uint8_t  message[33];			// 32 octets + fin de chaine
	uint32_t derniere_mesure = 0;
	uint32_t dernier_envoi = 0;

	FPU_Init();
	GPIO_Init();
	TIM2_Init();
	USART2_Init();
	SYSTICK_Init();
	App_Init(&capteur);

	lora = App_InitLora();
	printf("SX1272 : %s\n\r", lora ? "OK" : "absent");

	while(1){

		/* 1. Message LoRa recu ? */
		if(lora){
			recu = App_ReceiveLora(message, sizeof(message) - 1);
			if(recu > 0){
				message[recu] = '\0';
				printf("LoRa recu : %s\n\r", (char*)message);
			}
			else if(recu < 0){
				printf("LoRa : erreur CRC\n\r");
			}
		}

		/* 2. Mesure et reglage de la LED */
		if((SYSTICK_Get() - derniere_mesure) >= PERIODE_MESURE_MS){
			derniere_mesure = SYSTICK_Get();
			App_Blinking_Led();

			temperature = App_Temperature(&capteur);
			if(temperature == APP_TEMPERATURE_ERREUR) continue;

			rapport = App_Luminosite(temperature, T_MIN, T_MAX);
			printf("Temperature : %.2f C\n\r", temperature);
			printf("Rapport cyclique : %d.%d %%\n\r", rapport / 10, rapport % 10);

			/* 3. Envoi LoRa */
			if(lora && (SYSTICK_Get() - dernier_envoi) >= PERIODE_LORA_MS){
				dernier_envoi = SYSTICK_Get();
				int len = snprintf((char*)message, sizeof(message), "T=%.2f", temperature);
				printf("LoRa envoi : %s\n\r", App_SendLora(message, (uint8_t)len) ? "OK" : "echec");
			}
		}
	}
}
