# Projet_Myciculture

STM32F446RE : le DS18B20 mesure la température, règle la luminosité d'une LED (PWM) et la valeur est envoyée en LoRa (SX1272, 867 MHz).

| Fonction | Broche STM32 | Broche Arduino |
|---|---|---|
| DS18B20 (OneWire) | PA8 | D7 |
| LED PWM (TIM5_CH2) | PA1 | A1 |
| LED d'activité | PA4 | A2 |
| SPI SCK / MISO / MOSI | PA5 / PA6 / PA7 | D13 / D12 / D11 |
| SX1272 NSS | PB6 | D10 |
| Console série 115200 | PA2 / PA3 | USB ST-Link |
