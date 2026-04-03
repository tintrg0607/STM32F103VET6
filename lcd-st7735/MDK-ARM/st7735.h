#ifndef _ST7735_H_
#define _ST7735_H_

#include "main.h"
//
#define ST7735_CS_PIN 		GPIO_PIN_0
#define ST7735_RESET_PIN	GPIO_PIN_1
#define ST7735_DC_PIN 		GPIO_PIN_2
#define ST7735_LED_PIN 		GPIO_PIN_4
/*#define ST7735_CLK_PIN 		GPIO_PIN_5
#define ST7735_MISO_PIN 	GPIO_PIN_6 //Chan nay thuong khong su dung
#define ST7735_MOSI_PIN 	GPIO_PIN_7*/
//Memory Data Access Control: Dieu khien du leu pixel (huong hien thi, thu tu quet pixel, dinh dang mau)
#define ST7735_MADCTL_MY  0x80 //Lat theo truc doc Y
#define ST7735_MADCTL_MX  0x40 //Lat theo truc ngang X
#define ST7735_MADCTL_MV  0x20 //Xoay hoac hoan doi truc X,Y
#define ST7735_MADCTL_ML  0x10 //Quet dong theo chieu doc (tren - duoi)
#define ST7735_MADCTL_RGB 0x00 //Dinh dang sap xep mau RGB
#define ST7735_MADCTL_BGR 0x08 //Dinh dang sap xep mau BGR
#define ST7735_MADCTL_MH  0x04 //Quet pixel theo chieu ngang (trai - phai)
//Loai man hinh, cach hien thi
#define ST7735_WIDTH  128
#define ST7735_HEIGHT 160
#define ST7735_XSTART 0 //Toa do pixel dau tien
#define ST7735_YSTART 0
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MY | ST7735_MADCTL_BGR)
//Ma lenh
#define ST7735_NOP     0x00 //Khong lam gi
#define ST7735_SWRESET 0x01 //Software Reset
#define ST7735_RDDID   0x04 //Doc ID lcd
#define ST7735_RDDST   0x09 //Doc trang thai tb lcd

#define ST7735_SLPIN   0x10 //Sleep in
#define ST7735_SLPOUT  0x11 //Sleep out
#define ST7735_PTLON   0x12 //Cho do hien thi mot phan cua man hinh
#define ST7735_NORON   0x13 //Che do hien thi binh thuong

#define ST7735_INVOFF  0x20 //Tat dao nguoc mau
#define ST7735_INVON   0x21 //Bat dao nguoc mau
#define ST7735_DISPOFF 0x28 //Display on
#define ST7735_DISPON  0x29 //Display off
#define ST7735_CASET   0x2A //Dat vung cot hien thi
#define ST7735_RASET   0x2B //Dat vung hang hien thi
#define ST7735_RAMWR   0x2C //Ghi du lieu
#define ST7735_RAMRD   0x2E //Doc du lieu

#define ST7735_PTLAR   0x30 //???
#define ST7735_COLMOD  0x3A //Dat che do mau
#define ST7735_MADCTL  0x36 //Dieu khien huong hien thi

#define ST7735_FRMCTR1 0xB1 //FRMCTR1/2/3: Dat tan so lam moi
#define ST7735_FRMCTR2 0xB2
#define ST7735_FRMCTR3 0xB3
#define ST7735_INVCTR  0xB4 //Thiet lap tham so cho che do dao nguoc mau
#define ST7735_DISSET5 0xB6 //Thiet lap cac tham so bo sung cho hien thi

#define ST7735_PWCTR1  0xC0 //PWCTR1/2/3/4/5: Dieu khien nguon
#define ST7735_PWCTR2  0xC1
#define ST7735_PWCTR3  0xC2
#define ST7735_PWCTR4  0xC3
#define ST7735_PWCTR5  0xC4
#define ST7735_VMCTR1  0xC5 //Dieu khien dien ap

#define ST7735_RDID1   0xDA //RDID1/2/3/4: Doc ID de nhan dang lcd loai nao
#define ST7735_RDID2   0xDB
#define ST7735_RDID3   0xDC
#define ST7735_RDID4   0xDD

#define ST7735_PWCTR6  0xFC //Thiet lap cac tham so dieu khien nguon bo sung

#define ST7735_GMCTRP1 0xE0 //Thiet lap gamma duong
#define ST7735_GMCTRN1 0xE1 //Thiet lap gamma am
//Color
#define	ST7735_BLACK   0x0000
#define	ST7735_BLUE    0x001F
#define	ST7735_RED     0xF800
#define	ST7735_GREEN   0x07E0
#define ST7735_CYAN    0x07FF //Mau luc lam
#define ST7735_MAGENTA 0xF81F //Mau do tia
#define ST7735_YELLOW  0xFFE0
#define ST7735_WHITE   0xFFFF
#define ST7735_COLOR565(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3)) //Tao mau tuy y hay chuyen RGB888 -> RGB565
//
void ST7735_Init(void); //Khoi tao LCD
void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color); //Ve pixel
void ST7735_FillRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color); //Ve hinh chu nhat
void ST7735_FillScreen(uint16_t color); //Hien thi mau toan man hinh

#endif
