#ifndef _LED7_74595_H_
#define _LED7_74595_H_

#include "main.h"

#define DATA_PIN GPIO_PIN_9 //chan du lieu
#define OE_PIN GPIO_PIN_8 //chan kich hoat ic
#define LATCH_PIN GPIO_PIN_1 //chan chot du lieu
#define CLOCK_PIN GPIO_PIN_0 //chan tao xung

void led7_display(uint8_t num);
void display_num(uint32_t number);

#endif
