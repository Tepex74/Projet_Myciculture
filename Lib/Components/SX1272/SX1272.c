#include "SPI.h"
#include "SX1272.h"
#include "timer.h"

#define REG_FIFO            0x00
#define REG_OPMODE          0x01
#define REG_FRF_MSB         0x06
#define REG_FRF_MID         0x07
#define REG_FRF_LSB         0x08
#define REG_PA_CONFIG       0x09
#define REG_FIFO_ADDR_PTR   0x0D
#define REG_FIFO_TX_BASE    0x0E
#define REG_IRQ_FLAGS       0x12
#define REG_MODEM_CONFIG1   0x1D
#define REG_MODEM_CONFIG2   0x1E
#define REG_PAYLOAD_LENGTH  0x22
#define REG_VERSION         0x42

#define MODE_LORA           0x80
#define MODE_SLEEP          0x00
#define MODE_STDBY          0x01
#define MODE_TX             0x03

#define IRQ_TX_DONE         0x08
#define REG_FIFO_RX_BASE     0x0F
#define REG_FIFO_RX_CURRENT  0x10
#define REG_RX_NB_BYTES      0x13
#define REG_PKT_SNR          0x19
#define REG_PKT_RSSI         0x1A

#define MODE_RX_CONTINUOUS   0x05

#define TX_TIMEOUT_MS        500

#define IRQ_RX_DONE          0x40
#define IRQ_CRC_ERROR        0x20

void SX1272_StartRx(void){
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_STDBY);			//Place le SX1272 en mode standby
	SX1272_WriteReg(REG_FIFO_RX_BASE, 0x00);						//Debut de la zone de reception dans la FIFO
	SX1272_WriteReg(REG_FIFO_ADDR_PTR, 0x00);						//Pointeur FIFO au debut
	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);							//Efface tous les flag d'interuption
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_RX_CONTINUOUS);	//Reception continue
}

// Renvoie le nombre d'octets reçus, 0 si rien, -1 si erreur CRC
int16_t SX1272_Receive(uint8_t *x_uint8_buf, uint8_t x_uint8_maxLen){
	uint8_t l_uint8_irq = SX1272_ReadReg(REG_IRQ_FLAGS);	//Lecture du registre d'interuption

	if(!(l_uint8_irq & IRQ_RX_DONE)) return 0;              // Si irq et flag de fin de reception = 0, pas encore de paquet

	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);           // effacer les drapeaux

	if(l_uint8_irq & IRQ_CRC_ERROR) return -1;              // Si message reçu et CRC donne 1, paquet corrompu

	uint8_t l_uint8_len = SX1272_ReadReg(REG_RX_NB_BYTES);	// Recuperation de la taille de message reçu
	if(l_uint8_len > x_uint8_maxLen){								// Si la longueur > Max longueur
		l_uint8_len = x_uint8_maxLen;								// on la coupe à la taille de Max longueur
	}

	SX1272_WriteReg(REG_FIFO_ADDR_PTR, SX1272_ReadReg(REG_FIFO_RX_CURRENT)); // Placer le pointeur sur le début du paquet reçu
	for(uint8_t i = 0; i < l_uint8_len; i++){				//
		x_uint8_buf[i] = SX1272_ReadReg(REG_FIFO);			//
	}												//recuperation du message reçu octets par octets
	return l_uint8_len;										// retourne la taille
}

uint8_t SX1272_Init(void){
	if(SX1272_ReadReg(REG_VERSION) != 0x22) return 0;

	// Passage en LoRa : uniquement possible en sleep
	SX1272_WriteReg(REG_OPMODE, MODE_SLEEP);
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_SLEEP);
	SYSTICK_Delay(10);

	// Fréquence 867,0 MHz : Frf = 867e6 * 2^19 / 32e6 = 0xD8C000
	SX1272_WriteReg(REG_FRF_MSB, 0xD8);
	SX1272_WriteReg(REG_FRF_MID, 0xC0);
	SX1272_WriteReg(REG_FRF_LSB, 0x00);

	SX1272_WriteReg(REG_PA_CONFIG, 0x0F);       // RFIO, 14 dBm (0x8F si PA_BOOST)
	SX1272_WriteReg(REG_MODEM_CONFIG1, 0x0A);   // BW125, CR4/5, CRC ON
	SX1272_WriteReg(REG_MODEM_CONFIG2, 0x74);   // SF7, AGC auto
	SX1272_WriteReg(REG_FIFO_TX_BASE, 0x00);	//

	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_STDBY);	// SX1272 en mode Standby

	// Vérification : on doit relire 0x81 (LoRa + standby)
	if(SX1272_ReadReg(REG_OPMODE) != (MODE_LORA | MODE_STDBY)) return 0;
	return 1;
}

// Renvoie 1 si le message est parti, 0 si le module ne repond pas
uint8_t SX1272_SendLora(uint8_t *x_uint8_data, uint8_t x_uint8_len){
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_STDBY);		//Change operating mode to Lora

	SX1272_WriteReg(REG_FIFO_ADDR_PTR, 0x00);					//Place le pointer en début du buffer FIFO
	for(uint8_t i = 0; i < x_uint8_len; i++){							//
		SX1272_WriteReg(REG_FIFO, x_uint8_data[i]);						//
	}															//Remplis la FIFO du SX1272
	SX1272_WriteReg(REG_PAYLOAD_LENGTH, x_uint8_len);					//Indique la taille du message

	SX1272_WriteReg(REG_IRQ_FLAGS, 0xFF);						//Efface les précédents flag d'interuption
	SX1272_WriteReg(REG_OPMODE, MODE_LORA | MODE_TX);			//Debut de transmission

	uint32_t l_uint32_debut = SYSTICK_Get();
	while(!(SX1272_ReadReg(REG_IRQ_FLAGS) & IRQ_TX_DONE)){		//Attend la fin de transmission
		if((SYSTICK_Get() - l_uint32_debut) > TX_TIMEOUT_MS) return 0;	//Evite de bloquer tout le programme
	}
	SX1272_WriteReg(REG_IRQ_FLAGS, IRQ_TX_DONE);				//Efface le flag de fin de transmission
	return 1;
}

void SX1272_WriteReg(uint8_t x_uint8_regAddr, uint8_t x_uint8_regData){
	SPI1_ResetSS();
	SPI1_TransmitReceive(x_uint8_regAddr | 0x80);
	SPI1_TransmitReceive(x_uint8_regData);
	SPI1_SetSS();
}

uint8_t SX1272_ReadReg(uint8_t x_uint8_regAddr){
	uint8_t l_uint8_answer = 0;
	SPI1_ResetSS();
	SPI1_TransmitReceive(x_uint8_regAddr & 0x7F);
	l_uint8_answer = SPI1_TransmitReceive(0xAD);
	SPI1_SetSS();
	return l_uint8_answer;
}

void SX1272_Dump(const char *x_char_etape){
	printf("[%s] Version=0x%02X OpMode=0x%02X Frf=0x%02X%02X%02X PaCfg=0x%02X "
	       "Mod1=0x%02X Mod2=0x%02X Irq=0x%02X\r\n",
	       x_char_etape,
	       SX1272_ReadReg(REG_VERSION),
	       SX1272_ReadReg(REG_OPMODE),
	       SX1272_ReadReg(REG_FRF_MSB), SX1272_ReadReg(REG_FRF_MID), SX1272_ReadReg(REG_FRF_LSB),
	       SX1272_ReadReg(REG_PA_CONFIG),
	       SX1272_ReadReg(REG_MODEM_CONFIG1),
	       SX1272_ReadReg(REG_MODEM_CONFIG2),
	       SX1272_ReadReg(REG_IRQ_FLAGS));
}
