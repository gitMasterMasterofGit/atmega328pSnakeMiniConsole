#include <avr/io.h>
#include <util/delay.h>
#include <time.h>
#include "ST7735R_driver.h"
#include "joystick_input.h"
#include "snake.h"

#define FPS 25
#define NONE -1
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
int get_dir_input(void) {
    float deadzone = JOYSTICK_MAX * DEADZONE_PERCENT;
    float v = get_stick_input(AXIS_VER, deadzone);
    float h = get_stick_input(AXIS_HOR, deadzone);
    if(v > 0.5f) return UP;
    if(v < -0.5f) return DOWN;
    if(h > 0.5f) return RIGHT;
    if(h < -0.5f) return LEFT;
    return NONE;
}

#define WALL_COLLIDE_DELAY_FRAMES 3
int facing_wall(Pos head, int dir) {
    switch(dir) {
        case UP:    return head.y == 0;
        case DOWN:  return head.y == 39;
        case RIGHT: return head.x == 0;
        case LEFT:  return head.x == 31;
        default:    return 0;
    }
}

void generate_apple(Pos* apple_pos, Pos* cur, Snake* S) {
    int apple_x = cur->x;
    int apple_y = cur->y;
    int in_body = 0;
    
    while((apple_x == cur->x && apple_y == cur->y) || in_body) {
        in_body = 0;
        apple_x = 0 + rand() % 32;
        apple_y = 0 + rand() % 40;
        for(int i = 0; i < S->len; i++) {
        if((apple_x == S->body[i].x) && (apple_y == S->body[i].y)) {
                in_body = 1;
                break;
        }
    }
    }
    apple_pos->x = apple_x;
    apple_pos->y = apple_y;
}

void init_game(Snake* snake, Pos* cur, Pos* apple_pos, int* prev_input, int intput_dir, int* wall_facing_count) {
    clearScreen();
    snake->len = 1;
    snake->body[0].x = 45/2;
    snake->body[0].y = 32/2;
    cur->x = 45/2;
    cur->y = 32/2 + 1;
    generate_apple(apple_pos, cur, snake);
    *prev_input = intput_dir;
    *wall_facing_count = 0;
}

int max(int a, int b) {
    return (a > b) ? a : b; 
}

int main(void) {
    ST7735R_init();
    joystick_init();
    clearScreen();

    int prev_input, wall_facing_count;
    Pos cur, apple_pos;
    Snake snake;
    Snake* S = &snake;
    int max_score = 0;
    snake.len = 1; // score 0 on first start screen
    init:
    // draw pattern before start
    for(int x = 0; x < 32; x+=2)
        for(int y = 1; y < 40; y+=2) {
            drawPixel(x, y, GREEN, 4);
        }
    // score drawn in blue if it's a session record
    int score = S->len - 1;
    uint16_t score_color = (score > max_score) ? BLUE : WHITE;
    max_score = max(max_score, score);
    drawDigit(score / 100,       22, 12, score_color);
    drawDigit((score / 10) % 10, 11, 12, score_color);
    drawDigit(score % 10,         0, 12, score_color);
    uint16_t seed = 0;
    int input = get_dir_input();
    while (input == NONE) {
        seed++;
        input = get_dir_input();
    }
    srand(seed);
    init_game(S, &cur, &apple_pos, &prev_input, input, &wall_facing_count);
                
    while(1) {
        int is_facing_wall = 0;
        do {
            input = get_dir_input();
            if(input == NONE) input = prev_input;
            if((input == UP && prev_input == DOWN) ||
            (input == DOWN && prev_input == UP) ||
            (input == LEFT && prev_input == RIGHT) ||
            (input == RIGHT && prev_input == LEFT))
                input = prev_input;
            
            // pause snake before colliding with wall
            is_facing_wall = facing_wall(cur, input);
            wall_facing_count += is_facing_wall;
            if(wall_facing_count <= WALL_COLLIDE_DELAY_FRAMES &&
               is_facing_wall) {
                _delay_ms(1000/FPS); // stop snake from moving
                continue;
            }
            else if(!is_facing_wall) {
                wall_facing_count = 0;
            }
        } while(wall_facing_count < WALL_COLLIDE_DELAY_FRAMES &&
           is_facing_wall);

        prev_input = input;
        switch (input)
        {
            case DOWN:
                cur.y++;
                break;
            case RIGHT:
                cur.x--;
                break;
            case LEFT:
                cur.x++;
                break;
            case UP:
            default:
                cur.y--;
        }

        // collision
        if((cur.x < 0 || cur.x > 31) || (cur.y < 0 || cur.y > 39)) {
            fillScreen(RED);
            _delay_ms(1500);
            clearScreen();
            goto init;
        }
        for(int i = 1; i < S->len; i++) {
            if((cur.x == S->body[i].x) && (cur.y == S->body[i].y)) {
                fillScreen(RED);
                _delay_ms(1500);
                clearScreen();
                goto init;
            }
        }

        if((cur.x == apple_pos.x) && (cur.y == apple_pos.y)) {
            S->body[S->len] = S->body[S->len - 1];
            S->len++;
            if(S->len == MAX_LEN) {
                for(int i = 0; i < 5; i++) {
                    fillScreen(BLUE);
                    _delay_ms(250);
                    clearScreen();
                    _delay_ms(250);
                }
                max_score = max(max_score, snake.len - 1);
                break;
            }
            generate_apple(&apple_pos, &cur, S);
        }

        Pos tail = S->body[S->len - 1];
        update(S, cur);
        drawPixel(tail.x, tail.y, BLACK, 4);      // erase old tail
        drawPixel(cur.x, cur.y, GREEN, 4);        // draw new head
        drawPixel(apple_pos.x, apple_pos.y, RED, 4);

        _delay_ms(1000/FPS);
    }
}