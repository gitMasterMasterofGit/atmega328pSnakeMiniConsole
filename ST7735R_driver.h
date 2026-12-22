#pragma once

#include <stdint.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 160

// ---- ST7735R SPI Commands ----
// Screen is 160x128
// DDB0 controls whether the byte is command or data (0 com, 1 data)
#define ST7735R_DC_SET_COM (PORTB &= ~(1 << DDB2))
#define ST7735R_DC_SET_DATA (PORTB |= (1 << DDB2))
#define CS_SETL (PORTB &= ~(1 << DDB1)) // required for display to accept data
#define CS_SETH (PORTB |= (1 << DDB1))

// ---- BGR565 colours ----
//                               R,   G,   B
#define BLACK       0x0000  //   0,   0,   0
#define WHITE       0xFFFF  // 255, 255, 255
#define RED         0x001F  // 255,   0,   0
#define GREEN       0x07E0  //   0, 255,   0
#define BLUE        0xF800  //   0,   0, 255
#define YELLOW      0x07FF  // 255, 255,   0
#define CYAN        0xFFE0  //   0, 255, 255
#define MAGENTA     0xF81F  // 255,   0, 255

#define ORANGE      0x053F  // 255, 165,   0
#define GOLD        0x06BF  // 255, 215,   0
#define PINK        0xCE1F  // 255, 192, 203
#define PURPLE      0x8010  // 128,   0, 128
#define VIOLET      0xEC1D  // 238, 130, 238
#define BROWN       0x2954  // 165,  42,  42
#define MAROON      0x0010  // 128,   0,   0
#define OLIVE       0x0410  // 128, 128,   0
#define DARKGREEN   0x0400  //   0, 128,   0
#define GREENYELLOW 0x2FF5  // 173, 255,  47
#define TEAL        0x8400  //   0, 128, 128
#define DARKCYAN    0x8C40  //   0, 139, 139
#define NAVY        0x8000  //   0,   0, 128
#define SKYBLUE     0xEE70  // 135, 206, 235

#define DARKGREY    0x4208  //  64,  64,  64
#define GREY        0x8410  // 128, 128, 128
#define LIGHTGREY   0xC618  // 192, 192, 192

void SPI_MasterInit(void);
void SPI_MasterTransmit(uint8_t data);
void SPI_SlaveInit(void);
uint8_t SPI_SlaveReceive(void);
void colAddrSet(uint8_t start, uint8_t end);
void rowAddrSet(uint8_t start, uint8_t end);
void sendPixelColor(uint16_t color);
void drawPixel(uint8_t x, uint8_t y, uint16_t color, uint8_t scale);
void drawHLine(uint8_t startX, uint8_t endX, uint8_t Y, uint16_t color, uint8_t scale);
void drawVLine(uint8_t startY, uint8_t endY, uint8_t X, uint16_t color, uint8_t scale);
void drawDigit(uint8_t digit, uint8_t x, uint8_t y, uint16_t color);
void clearScreen();
void fillScreen(uint16_t color);
void ST7735R_init(void);