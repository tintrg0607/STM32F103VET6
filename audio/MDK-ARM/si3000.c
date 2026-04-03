#include "si3000.h"

void SI3000_WriteRegister(uint8_t reg, uint8_t data){
	uint8_t txData[2] = {reg, data};
	HAL_SPI_Transmit(&hspi2, txData, 2, HAL_MAX_DELAY);
}
uint8_t SI3000_ReadRegister(uint8_t reg){
	uint8_t txData = reg | 0x80; //Danh bit MSB =1 de thuc hien doc
	uint8_t rxData = 0; //Gan =0 de doc du lieu ve
	HAL_SPI_TransmitReceive(&hspi2, &txData, &rxData, 1, HAL_MAX_DELAY);
	return rxData;
}
static void SI3000_Reset(){
	HAL_GPIO_WritePin(SI3000_RESET_Port, SI3000_RESET_Pin, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(SI3000_RESET_Port, SI3000_RESET_Pin, GPIO_PIN_SET);
	HAL_Delay(10);
}
void SI3000_Init(void){
	SI3000_Reset();
	SI3000_WriteRegister(CONTROL_1, 0x1C);
	SI3000_WriteRegister(CONTROL_2, 0x08);
	SI3000_WriteRegister(PPL1_DIVIDE_N1, 0x01);
	SI3000_WriteRegister(PPL1_MULTIPLY_M1, 0x05);
	SI3000_WriteRegister(RX_GAIN_CONTROL_1, 0xD8);
	SI3000_WriteRegister(ADC_VOLUME_CONTROL, 0x5F);
	SI3000_WriteRegister(DAC_VOLUME_CONTROL, 0x5F);
	SI3000_WriteRegister(ANALOG_ATTENUATION, 0x0F);
}
void SI3000_PlayTone(void){
	uint16_t sine_wave[] = {0, 1024, 2048, 3072, 4095};
	uint8_t txData[2];
	for (int i = 0; i < 5; i++){
		txData[0] = (uint8_t)(sine_wave[i] >> 8);
		txData[1] = (uint8_t)(sine_wave[i] & 0xFF);
		HAL_SPI_Transmit(&hspi2, txData, 2, HAL_MAX_DELAY);
		HAL_Delay(1);
	}
}
