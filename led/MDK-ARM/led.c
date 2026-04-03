//file.c dung de dinh nghia cac ham da khai bao trong file.h
#include "led.h"
const uint16_t LED_Pin[] = {GPIO_PIN_6, GPIO_PIN_7, GPIO_PIN_8, GPIO_PIN_9,
					GPIO_PIN_10, GPIO_PIN_11, GPIO_PIN_12, GPIO_PIN_13};
void ledst(uint16_t x, unsigned int ms)
{
	if(x>8) x=8;
	for(int i=0;i<x;i++)
	{
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_RESET);
	}
	HAL_Delay(ms);
	for(int i=0;i<x;i++)
	{
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_SET);
	}
	HAL_Delay(ms);
}
void ledtp(uint16_t x, unsigned int ms)
{
	if(x>8) x=8;
	for(int i=0;i<x;i++)
	{
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_RESET);
		HAL_Delay(ms);
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_SET);
	}
}
void ledpt(uint16_t x, unsigned int ms)
{
	if(x>8) x=8;
	for(int i=x-1;i>=0;i--)
	{
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_RESET);
		HAL_Delay(ms);
		HAL_GPIO_WritePin(GPIOC, LED_Pin[i], GPIO_PIN_SET);
	}
}
