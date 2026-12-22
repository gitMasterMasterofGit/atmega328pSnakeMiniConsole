#pragma once

#include <stdint.h>
#include "ST7735R_driver.h"

#define MAX_LEN 750 // 1500 bytes worth of snake

typedef struct {
    uint8_t x;
    uint8_t y;
} Pos;

typedef struct {
    Pos body[MAX_LEN];
    int len;
} Snake;

void drawSnake(Snake* s, uint16_t color);
void update(Snake* s, Pos cur);