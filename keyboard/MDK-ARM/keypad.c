#include "keypad.h"
const int keypad[4][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12},
    {13, 14, 15, 16}
};
GPIO_TypeDef* col_ports[4] = {COL_PORT_1, COL_PORT_2, COL_PORT_1, COL_PORT_3};
uint16_t col_pins[4] = {COL1_PIN, COL2_PIN, COL3_PIN, COL4_PIN};

GPIO_TypeDef* row_ports[4] = {ROW_PORT_1, ROW_PORT_1, ROW_PORT_1, ROW_PORT_1};
uint16_t row_pins[4] = {ROW1_PIN, ROW2_PIN, ROW3_PIN, ROW4_PIN};

char keypad_4x4(void){
	for (int col = 0; col < 4; col++){
    HAL_GPIO_WritePin(col_ports[col], col_pins[col], GPIO_PIN_SET);
	}
	for(int col=0;col<4;col++){
		HAL_GPIO_WritePin(col_ports[col], col_pins[col], GPIO_PIN_RESET); //cho tung cot =0
		//Quet tung hang de kiem tra nut nao duoc nhan
		for(int row=0;row<4;row++){
			if(HAL_GPIO_ReadPin(row_ports[row], row_pins[row])==GPIO_PIN_RESET){
				HAL_Delay(20);
				if(HAL_GPIO_ReadPin(row_ports[row], row_pins[row])==GPIO_PIN_RESET){
					return keypad[row][col];
				}
			}
		}
		HAL_GPIO_WritePin(col_ports[col], col_pins[col], GPIO_PIN_SET); //tra tung cot ve 1
	}
	return 0;
}
