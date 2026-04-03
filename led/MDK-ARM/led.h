//file.h dung de khai bao cac ham ma chuong trinh can dung
#ifndef _LED_H_
#define _LED_H_

#include "main.h"
extern const uint16_t LED_Pin[];
void ledst(uint16_t x, unsigned int ms);
void ledtp(uint16_t x, unsigned int ms);
void ledpt(uint16_t x, unsigned int ms);

#endif
