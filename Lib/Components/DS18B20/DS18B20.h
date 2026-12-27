#ifndef _DS18B20_H_
#define _DS18B20_H_

#include <ONEWIRE.h>

/* Valeur brute renvoyee si le capteur ne repond pas */
#define DS18B20_ABSENT	(-32768)

/* Renvoie la valeur brute : degres C x 16 */
float DS18B20_GetTemperature(ONEWIRE_PINOUT* x_TypeStruct_OneWirePinout);

#endif
