#ifndef _KEYPAD_H_
#define _KEYPAD_H_

#include "main.h"
//Rows
#define ROW1_PIN GPIO_PIN_11 //PE11
#define ROW2_PIN GPIO_PIN_12 //PE12
#define ROW3_PIN GPIO_PIN_13 //PE13
#define ROW4_PIN GPIO_PIN_14 //PE14
#define ROW_PORT_1 GPIOE // ROW1, ROW2, ROW3, ROW4 nam tren GPIOE
//Colums
#define COL1_PIN GPIO_PIN_0 //PD0
#define COL2_PIN GPIO_PIN_8 //PA8
#define COL3_PIN GPIO_PIN_15 //PD15
#define COL4_PIN GPIO_PIN_15 //PE15
#define COL_PORT_1 GPIOD // COL1, COL3 nam tren GPIOD
#define COL_PORT_2 GPIOA // COL2 nam tren GPIOA
#define COL_PORT_3 GPIOE // COL4 nam tren GPIOE

char keypad_4x4(void);

#endif
