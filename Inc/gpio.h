#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>
#include <stm32f446xx.h>

/* LED d'activite : PA4 (A2). PA5 (LD2) est pris par l'horloge SPI */
#define LED_PORT	GPIOA
#define LED_PIN		4

void GPIO_Init(void);

void 		GPIO_SetPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
void 		GPIO_ResetPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
void 		GPIO_TogglePin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
uint16_t 	GPIO_ReadPin(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
void 		GPIO_Pullup(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
void 		GPIO_Pulldown(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);
void 		GPIO_Nopull(GPIO_TypeDef* x_Typedef_GPIO, uint16_t x_uint16_pin);

#endif
