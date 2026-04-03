#include "led7.h"
extern const uint16_t LED_Pin[];
uint8_t segA[]={0xC0,0xF9,0xA4,0xB0,0x99,0x92,0x82,0x8F,0x80,0x90,0x80}; //0-9,dp
//uint8_t segC[]={0x3F,0x06,0x5B,0x40,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x7F};
bool Anode=true;
void led7_display(uint8_t x)
{
	if(x>9) x=0;
	uint8_t segments=segA[x];
	for(int i=0;i<8;i++)
	{
		if(Anode)
		{
			HAL_GPIO_WritePin(GPIOC, LED_Pin[i], (segments & (1<<i)) ? GPIO_PIN_SET:GPIO_PIN_RESET);
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC, LED_Pin[i], (segments & (1<<i)) ? GPIO_PIN_RESET:GPIO_PIN_SET);
		}
	}
}
