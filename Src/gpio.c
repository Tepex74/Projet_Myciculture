#include <stdint.h>
#include <stm32f446xx.h>
#include "main.h"
#include "gpio.h"

void GPIO_Init(void){
	/* Clock Init */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;

	/* GPIO Init */
	LED_PORT->MODER &= ~(3U << (LED_PIN*2));
	LED_PORT->MODER |= OUTPUT_MODE << (LED_PIN*2);	// PA4 Output LED
	GPIOC->MODER |= INPUT_MODE	<< 26;		// PC13 Input Push-Button

	/* PA8 : bus OneWire, sortie open-drain + pull-up */
	GPIOA->MODER &= ~(3U <<(8*2));
	GPIOA->MODER |= (1U <<(8*2));

	GPIOA->OTYPER |= (1U << 8);

	GPIO_Pullup(GPIOA,8);
}


void GPIO_SetPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->ODR |= 1 << x_uint16_pin ;
}

void GPIO_ResetPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->ODR &= ~(1 << x_uint16_pin) ;
}

void GPIO_TogglePin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->ODR ^= 1 << x_uint16_pin ;
}

uint16_t GPIO_ReadPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	if((x_Typedef_GPIO->IDR & (1 << x_uint16_pin)) !=0)	return 1;
	else 								return 0;
}

void GPIO_Pullup(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->PUPDR &= ~(3U << (x_uint16_pin*2));
	x_Typedef_GPIO->PUPDR |=  (1U << (x_uint16_pin*2));
}

void GPIO_Pulldown(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->PUPDR &= ~(3U << (x_uint16_pin*2));
	x_Typedef_GPIO->PUPDR |=  (2U << (x_uint16_pin*2));
}

void GPIO_Nopull(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin){
	x_Typedef_GPIO->PUPDR &= ~(3U << (x_uint16_pin*2));
}
