#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include "ST7735R_driver.h"

// ---- ATmega SPI Registers and Commands ----
// CPOL and CPHA will be kept at 0, meaning idle low and sampling on the rising edge
#define DD_SPI DDRB
#define DD_MOSI DDB3
#define DD_MISO DDB4
#define DD_SCK DDB5
#define DD_DC DDB2
#define DD_CS DDB1
#define DD_RST DDB0

// ---- The following 2 functions are taken straight from the ATmega datasheet ----

/*
 * This function was slightly modified to set more pins to data out
 */
void SPI_MasterInit(void)
{
    /* Set MOSI, SCK, D/C, CS, and RST pin output*/
    DD_SPI = (1<<DD_MOSI)|(1<<DD_SCK)|(1<<DD_DC)|(1<<DD_CS)|(1<<DD_RST);
    /* Enable SPI, Master, set clock rate fck/4 */
    SPCR = (1<<SPE)|(1<<MSTR);
}

void SPI_MasterTransmit(uint8_t data)
{
    /* Start transmission */
    SPDR = data;
    /* Wait for transmission complete */
    while(!(SPSR & (1<<SPIF)));
}

/* ST7735R stores each pixel address in 2 bytes.
 * The Adafruit 1.8" TFT is small enough that all address fit in 1 byte.
 * Due to this, the high byte of each pixel address will always be 0 in this driver.
 */
void colAddrSet(uint8_t start, uint8_t end) {
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2A); // CASET command
    ST7735R_DC_SET_DATA;
    SPI_MasterTransmit(0);
    SPI_MasterTransmit(start);
    SPI_MasterTransmit(0);
    SPI_MasterTransmit(end);
    CS_SETH;
}

/* 
 * The same 2 byte format applies here as in colAddrSet
 */
void rowAddrSet(uint8_t start, uint8_t end) {
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2B); // RASET command
    ST7735R_DC_SET_DATA;
    SPI_MasterTransmit(0);
    SPI_MasterTransmit(start);
    SPI_MasterTransmit(0);
    SPI_MasterTransmit(end);
    CS_SETH;
}

/*
 * This function assumes 2 byte per pixel color format
 * Setting CS high/low and calling RAMWR must be done outside this function
 */
void sendPixelColor(uint16_t color) {
    ST7735R_DC_SET_DATA;
    SPI_MasterTransmit((uint8_t)(color >> 8)); // send MSBs first (R+G)
    SPI_MasterTransmit((uint8_t)(color)); // send LSBs second (G+B)
}

void drawPixel(uint8_t x, uint8_t y, uint16_t color, uint8_t scale) {
    colAddrSet(x * scale, x * scale + scale - 1);
    rowAddrSet(y * scale, y * scale + scale - 1);
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2C); // RAMWR
    uint16_t count = (uint16_t)scale * scale;
    for (uint16_t i = 0; i < count; i++) {
        sendPixelColor(color);
    }
    CS_SETH;
}

void drawHLine(uint8_t startX, uint8_t endX, uint8_t Y, uint16_t color, uint8_t scale) {
    colAddrSet(startX * scale, endX * scale + scale - 1);
    rowAddrSet(Y * scale, Y * scale + scale - 1);
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2C); // RAMWR
    uint16_t count = (uint16_t)(endX - startX + 1) * scale * scale;
    for(uint16_t i = 0; i < count; i++) {
        sendPixelColor(color);
    }
    CS_SETH;
}

void drawVLine(uint8_t startY, uint8_t endY, uint8_t X, uint16_t color, uint8_t scale) {
    colAddrSet(X * scale, X * scale + scale - 1);
    rowAddrSet(startY * scale, endY * scale + scale - 1);
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2C); // RAMWR
    uint16_t count = (uint16_t)(endY - startY + 1) * scale * scale;
    for(uint16_t i = 0; i < count; i++) {
        sendPixelColor(color);
    }
    CS_SETH;
}

// 3x5 digits: 3 bits per row, top row first, bit 14 = top-left pixel
const uint16_t DIGITS[10] = {
    0x7B6F, // 0: 111 101 101 101 111
    0x2C97, // 1: 010 110 010 010 111
    0x73E7, // 2: 111 001 111 100 111
    0x73CF, // 3: 111 001 111 001 111
    0x5BC9, // 4: 101 101 111 001 001
    0x79CF, // 5: 111 100 111 001 111
    0x79EF, // 6: 111 100 111 101 111
    0x7249, // 7: 111 001 001 001 001
    0x7BEF, // 8: 111 101 111 101 111
    0x7BCF, // 9: 111 101 111 001 111
};
// MADCTL 0xC8 (MX+MY) rotates the panel 180 degrees relative to how it's viewed,
// so the glyph is drawn rotated: bottom-right pixel first (bit 0 at row 0, col 0).
void drawDigit(uint8_t digit, uint8_t x, uint8_t y, uint16_t color) {
    for (uint8_t row = 0; row < 15; row++) {
        for (uint8_t col = 0; col < 9; col++) {
            uint8_t bit = (row / 3) * 3 + col / 3;
            uint8_t on = (DIGITS[digit] >> bit) & 1;
            drawPixel(x + col, y + row, on ? color : BLACK, 4);
        }
    }
}

void fillScreen(uint16_t color) {
    colAddrSet(0, 127);
    rowAddrSet(0, 159);
    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x2C); // RAMWR
    for(int i = 0; i < 128; i++) {
        for(int j = 0; j < 160; j++) {
            sendPixelColor(color);
        }
    }
    CS_SETH;
}

void clearScreen() {
    fillScreen(BLACK);
}

void ST7735R_init(void) {
    SPI_MasterInit();

    // hardware reset
    PORTB &= ~(1<<DD_RST);
    _delay_ms(10);
    PORTB |= (1<<DD_RST);
    _delay_ms(120);

    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x11); // sleep out
    _delay_ms(120); // necessary delay
    CS_SETH;

    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x36); // MADCTL command
    ST7735R_DC_SET_DATA;
    SPI_MasterTransmit(0xC8); // left to right, top to bottom, BGR
    CS_SETH;

    CS_SETL;
    uint8_t TWO_BYTE_PER_PIXEL = 0b00000101;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x3A); // COLMOD command
    ST7735R_DC_SET_DATA;
    SPI_MasterTransmit(TWO_BYTE_PER_PIXEL);
    CS_SETH;

    CS_SETL;
    ST7735R_DC_SET_COM;
    SPI_MasterTransmit(0x29); // display on
    CS_SETH;
}