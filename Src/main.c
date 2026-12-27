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

	ONEWIRE_PINOUT l_TypeStruct_capteur = {.m_GPIOtypedef_port = GPIOA, .m_uint16_pin = 8};

	FPU_Init();
	GPIO_Init();
	TIM2_Init();
	USART2_Init();
	SYSTICK_Init();
	App_Init(&l_TypeStruct_capteur);

	//l_uint8_lora = App_InitLora();
	//printf("SX1272 : %s\n\r", l_uint8_lora ? "OK" : "absent");

	while(1){}
}
