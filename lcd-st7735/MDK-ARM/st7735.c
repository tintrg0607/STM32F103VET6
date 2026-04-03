#include "st7735.h"

#define ST7735_Select()			HAL_GPIO_WritePin(GPIOA, ST7735_CS_PIN, GPIO_PIN_RESET) //Chon chip
#define ST7735_Unselect()		HAL_GPIO_WritePin(GPIOA, ST7735_CS_PIN, GPIO_PIN_SET) //Huy chon chip
#define ST7735_DC_Command()	HAL_GPIO_WritePin(GPIOA, ST7735_DC_PIN, GPIO_PIN_RESET) //Cho phep gui lenh
#define ST7735_DC_Data()		HAL_GPIO_WritePin(GPIOA, ST7735_DC_PIN, GPIO_PIN_SET) //Cho phep gui du lieu

#define DELAY 0x80 //Flag bao hieu sau no thi delay ms
//Mang gui ma lenh khoi tao
static const uint8_t init_cmds1[] = {
	15,                         // Total number of commands in this list: 15
	
	// Command 1: Software reset
	ST7735_SWRESET, DELAY,      // 0 args, with delay
	150,                        // Delay: 150 ms

	// Command 2: Exit sleep mode
	ST7735_SLPOUT, DELAY,       // 0 args, with delay
	225,                        // Delay: 500 ms

	// Command 3: Frame rate control - Normal mode
	ST7735_FRMCTR1, 3,          // 3 args, no delay
	0x01, 0x2C, 0x2D,           // Rate = fosc / (1x2+40) * (LINE+2C+2D)

	// Command 4: Frame rate control - Idle mode
	ST7735_FRMCTR2, 3,          // 3 args, no delay
	0x01, 0x2C, 0x2D,           // Rate = fosc / (1x2+40) * (LINE+2C+2D)

	// Command 5: Frame rate control - Partial mode
	ST7735_FRMCTR3, 6,          // 6 args, no delay
	0x01, 0x2C, 0x2D,           // Dot inversion mode
	0x01, 0x2C, 0x2D,           // Line inversion mode

	// Command 6: Display inversion control
	ST7735_INVCTR, 1,           // 1 arg, no delay
	0x07,                       // No inversion

	// Command 7: Power control - 1
	ST7735_PWCTR1, 3,           // 3 args, no delay
	0xA2,                       // GVDD = 4.6V
	0x02,                       // VCL = -4.6V
	0x84,                       // AUTO mode

	// Command 8: Power control - 2
	ST7735_PWCTR2, 1,           // 1 arg, no delay
	0xC5,                       // VGH25 = 2.4C, VGSEL = -10V, VGH = 3 * AVDD

	// Command 9: Power control - 3
	ST7735_PWCTR3, 2,           // 2 args, no delay
	0x0A,                       // Opamp current small
	0x00,                       // Boost frequency

	// Command 10: Power control - 4
	ST7735_PWCTR4, 2,           // 2 args, no delay
	0x8A,                       // BCLK/2, Opamp current small & medium low
	0x2A,

	// Command 11: Power control - 5
	ST7735_PWCTR5, 2,           // 2 args, no delay
	0x8A, 0xEE,

	// Command 12: VCOM control
	ST7735_VMCTR1, 1,           // 1 arg, no delay
	0x0E,

	// Command 13: Display inversion off
	ST7735_INVOFF, 0,           // 0 args, no delay

	// Command 14: Memory access control (MADCTL)
	ST7735_MADCTL, 1,           // 1 arg, no delay
	ST7735_ROTATION,            // Row/column addressing, bottom-to-top refresh

	// Command 15: Color mode setting
	ST7735_COLMOD, 1,           // 1 arg, no delay
	0x05                        // 16-bit color
};
//Dinh nghia vung hien thi kich thuoc 128x160
static const uint8_t init_cmds2[] = {
	2,                        // 2 commands in list:
	ST7735_CASET, 4,          // 1: Column addr set, 4 args, no delay:
		0x00, 0x00,             //     XSTART = 0
		0x00, 0x9F,             //     XEND = 159 (160 pixels)
	ST7735_RASET, 4,          // 2: Row addr set, 4 args, no delay:
		0x00, 0x00,             //     YSTART = 0
		0x00, 0x7F              //     YEND = 127 (128 pixels)
};
//Thiet lap cac gamma, bat che do hien thi, bat man hinh
static const uint8_t init_cmds3[] = {
	4,                                // 4 commands in list:
	ST7735_GMCTRP1, 16      ,         // 1: Gamma Adjustments (pos. polarity), 16 args, no delay:
		0x02, 0x1c, 0x07, 0x12,
		0x37, 0x32, 0x29, 0x2d,
		0x29, 0x25, 0x2B, 0x39,
		0x00, 0x01, 0x03, 0x10,
	ST7735_GMCTRN1, 16      ,         // 2: Gamma Adjustments (neg. polarity), 16 args, no delay:
		0x03, 0x1d, 0x07, 0x06,
		0x2E, 0x2C, 0x29, 0x2D,
		0x2E, 0x2E, 0x37, 0x3F,
		0x00, 0x00, 0x02, 0x10,
	ST7735_NORON, DELAY,              // 3: Normal display on, no args, w/delay
		10,                             //    10 ms delay
	ST7735_DISPON, DELAY,             // 4: Main screen turn on, no args w/delay
		100                             //    100 ms delay
};

static void ST7735_Reset(){
	HAL_GPIO_WritePin(GPIOA, ST7735_RESET_PIN, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(GPIOA, ST7735_RESET_PIN, GPIO_PIN_SET);
	HAL_Delay(120);
}
extern SPI_HandleTypeDef hspi1;
static void ST7735_WriteCommand(uint8_t cmd){
	ST7735_DC_Command();
	ST7735_Select();
	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY); //Gui 1byte
	ST7735_Unselect();
}
static void ST7735_WriteData(uint8_t* buff, size_t buff_size){
	ST7735_DC_Data();
	ST7735_Select();
	HAL_SPI_Transmit(&hspi1, buff, buff_size, HAL_MAX_DELAY); //Gui nhieu byte
	ST7735_Unselect();
}
static void ST7735_WriteData8(uint8_t data){
	ST7735_WriteData(&data, 1);
}
static void SendCommads(const uint8_t *cmdList){
	uint8_t numCommands, numArgs;
  uint16_t ms;
	numCommands = *cmdList++;  //Doc so luong lenh
	while (numCommands--){
		ST7735_WriteCommand(*cmdList++); //Gui lenh tai vi tri tro vao cua mang
		numArgs = *cmdList++; //Doc so luong gia tri cua lenh can truyen
		ms = numArgs & DELAY; //Neu ms=0x80 thi thuc hien delay sau no. Con ms=0x00 thi khong co delay
		numArgs &= ~DELAY; //Loai bo bit delay la bit cao nhat cua numArg
		while (numArgs--){
			ST7735_WriteData8(*cmdList++);
		}
		if(ms){
			ms = *cmdList++;
			if(ms==225) ms=500;
			HAL_Delay(ms);
		}
	}
}
//Thiet lap vung hien thi
static void SetAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1){
	//column address set
	ST7735_WriteCommand(ST7735_CASET);
	uint8_t data[]={0x00, x0+ST7735_XSTART, 0x00, x1+ST7735_XSTART};
	ST7735_WriteData(data, sizeof(data));
	//row address set
	ST7735_WriteCommand(ST7735_RASET);
	data[1]=y0+ST7735_YSTART;
	data[3]=y1+ST7735_YSTART;
	ST7735_WriteData(data, sizeof(data));
	ST7735_WriteCommand(ST7735_RAMWR); //Write to Ram
}
void ST7735_Init(){
	ST7735_Reset();
	SendCommads(init_cmds1);
	SendCommads(init_cmds2);
	SendCommads(init_cmds3);
}
void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color){
	if(x<ST7735_WIDTH && y<ST7735_HEIGHT){
		SetAddressWindow(x,y,x+1,y+1);
		uint8_t data[]={color >> 8, color & 0xFF};
		ST7735_WriteData(data, sizeof(data));
	}
}
void ST7735_FillRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color){
	if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT) return;
	if ((x + width - 1) >= ST7735_WIDTH) width = ST7735_WIDTH - x; //Neu kich thuoc hinh vuot gioi han man hinh thi dieu chinh cho vua man hinh
	if ((y + height - 1) >= ST7735_HEIGHT) height = ST7735_HEIGHT - y;
	SetAddressWindow(x, y, x + width - 1, y + height - 1); //Xac dinh vung hien thi
	uint8_t data[] = {color >> 8, color & 0xFF};
	ST7735_DC_Data();
	ST7735_Select();
	for (uint16_t i = 0; i < width * height; i++){
		HAL_SPI_Transmit(&hspi1, data, sizeof(data), HAL_MAX_DELAY);
  }
	ST7735_Unselect();
}
void ST7735_FillScreen(uint16_t color) {
	ST7735_FillRectangle(0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}
void ST7735_DrawImage(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t *image){
	if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT) return;
	if ((x + width - 1) >= ST7735_WIDTH) width = ST7735_WIDTH - x; //Neu kich thuoc hinh vuot gioi han man hinh thi dieu chinh cho vua man hinh
	if ((y + height - 1) >= ST7735_HEIGHT) height = ST7735_HEIGHT - y;
	SetAddressWindow(x, y, x + width - 1, y + height - 1);
	ST7735_WriteData((uint8_t*)image, sizeof(uint16_t)*width*height);
}
