#include "snake.h"

void update(Snake* s, Pos cur) {
    for(int i = s->len - 1; i > 0; i--) 
        s->body[i] = s->body[i - 1];
    s->body[0] = cur;  // new head
}

void drawSnake(Snake* s, uint16_t color) {
    for (int i = 0; i < s->len; i++) {
        drawPixel(s->body[i].x, s->body[i].y, color, 4);
    }
}