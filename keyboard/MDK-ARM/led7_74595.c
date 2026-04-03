#include "led7_74595.h"
#include "Pluse.h"

uint8_t segA[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x90}; //0-9
void led7_display(uint8_t num){
	if(num>9) num=0;
	uint8_t data=segA[num];
	HAL_GPIO_WritePin(GPIOB, OE_PIN, GPIO_PIN_RESET); //tin hieu cho phep 74595 hoat dong
	for(int i=0;i<8;i++){
		HAL_GPIO_WritePin(GPIOB, DATA_PIN, (data & (1 << (7 - i))) ? GPIO_PIN_SET : GPIO_PIN_RESET); //gui du lieu bit tu MSB truoc
		ClockPluse(GPIOB, CLOCK_PIN);
	}
	ClockPluse(GPIOB, LATCH_PIN);
}
void display_num(uint32_t number){
	uint8_t digitValues[6]; //so led de hien thi chu so
	for(int i=0;i<6;i++){
		digitValues[i]=number%10; //Lay chu so cuoi
		number/=10; //Bo chu so cuoi
	}
	for(int i=0;i<6;i++){
		led7_display(digitValues[i]);
	}
}
