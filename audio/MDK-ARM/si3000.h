#ifndef _SI3000_H_
#define _SI3000_H_

#include "main.h"
//Thanh ghi
#define CONTROL_1 					0x01
#define CONTROL_2 					0x02
#define PPL1_DIVIDE_N1 			0x03
#define PPL1_MULTIPLY_M1 		0x04
#define RX_GAIN_CONTROL_1 	0x05
#define ADC_VOLUME_CONTROL 	0x06
#define DAC_VOLUME_CONTROL 	0x07
#define STATUS_REPORT				0x08
#define ANALOG_ATTENUATION 	0x09
//
//#define CONFIG_00	0x1C
//#define CONFIG_01	0x08
//#define CONFIG_02	0x01
//#define CONFIG_03	0x05
//#define CONFIG_04	0xD8
//#define CONFIG_05	0x5F
//#define CONFIG_06	0x5F
//#define CONFIG_07	0x0F
//
#define SI3000_SPI_PORT hspi2
extern SPI_HandleTypeDef SI3000_SPI_PORT;
#define SI3000_RESET_Pin 		GPIO_PIN_2
#define SI3000_RESET_Port 	GPIOC
#define SI3000_FSYNC_Pin		GPIO_PIN_12
#define SI3000_FSYNC_Port		GPIOB
//
void SI3000_Init(void);
void SI3000_PlayTone(void);
#endif
