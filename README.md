# ATmega328P Snake Mini Console

A tiny game console that plays Snake, built on an Arduino Uno R3 with a color TFT display and a joystick.

I built this to learn the basics of embedded C, so it uses no Arduino libraries. The display driver, joystick input, and game logic are all written in C against the ATmega328P's registers.

<img src="docs/console.jpg" width="450" alt="The console on a wooden table: an Arduino Uno wired to a breadboard with a joystick and a small TFT display showing a score of 000 on the green start screen">

<img src="docs/demo.webp" width="450" alt="Animation of someone playing Snake with the joystick: the snake eats apples and grows, the game ends, and the start screen shows a score of 008 in blue">

## Hardware

- Arduino Uno R3 (ATmega328P at 16 MHz)
- Adafruit 1.8" color TFT display, 128x160 (ST7735R)
- 2-axis analog joystick from RobotShop

### Wiring

| Part | Signal | Uno pin | ATmega328P pin |
| --- | --- | --- | --- |
| Display | RESET | D8 | PB0 |
| Display | TFT_CS | D9 | PB1 |
| Display | D/C | D10 | PB2 |
| Display | MOSI | D11 | PB3 |
| Display | SCK | D13 | PB5 |
| Joystick | Vertical axis | A2 | PC2 |
| Joystick | Horizontal axis | A3 | PC3 |

Both parts also need power and ground. The code only writes to the display, so MISO can stay unconnected.

> **Disclaimer:** Yes, the wiring sucks. I'm not a hardware guy and this is my first project, so go by the table and not the photo.

## Build and flash

You need `avr-gcc` (with avr-libc), `avrdude`, and `make`.

1. Clone the repo:

   ```sh
   git clone https://github.com/gitMasterMasterofGit/atmega328pSnakeMiniConsole.git
   cd atmega328pSnakeMiniConsole
   ```

2. Build it:

   ```sh
   make
   ```

3. Plug in the Uno and flash it, using your board's serial port:

   ```sh
   make flash PORT=COM5
   ```

   On Linux the port is usually something like `/dev/ttyACM0`.

The Makefile's include paths for Arduino and Adafruit libraries aren't used by the current code, so you don't need to install those libraries.

`make disasm` writes a disassembly to `main.lst`. `make clean` deletes the build files, but it uses the Windows `del` command, so it won't work on Linux or macOS.

## How to play

- Push the joystick in any direction to leave the green start screen. The snake sets off that way.
- Push the joystick to steer. The snake keeps moving when you let go, and it can't reverse direction.
- Eat the red apples to grow by one segment each.
- Hitting a wall or yourself turns the screen red, then takes you back to the start screen.
- At a wall, the snake pauses for about a tenth of a second, which gives you a last chance to turn.
- Reaching 150 segments wins. The screen flashes blue, then takes you back to the start screen.

## How it works

**Display.** The driver talks to the ST7735R over the ATmega's hardware SPI at 4 MHz. To draw, it sets a column and row window, then streams 16-bit colors into it.

**Drawing.** Each game cell is a 4x4 pixel block, so the 128x160 screen becomes a 32x40 grid. Each frame redraws only the new head, the old tail, and the apple, not the whole screen.

**Joystick.** The ADC reads each axis, and the result is scaled to between -1 and 1, with a dead zone around the center.

**Random apples.** The Uno has no clock to seed the random number generator with. Instead, the start screen counts until you push the joystick and uses that count as the seed, so your timing decides where the apples appear.

**Score screen.** The start screen also shows the score from the last game, which is the snake's length minus one. It's blue if it beats the best score since the board was last powered on or reset, and white otherwise. Each digit is a 3x5 sprite packed into the bits of one 16-bit number. `drawDigit` checks each bit and draws it as a 12x12 pixel block, so a digit is 36x60 pixels. The display is mounted upside down, so the bits are read in reverse order to make the digits appear upright.

**Memory.** The ATmega328P has only 2 KB of SRAM. Each segment is stored as two bytes, so the longest snake, 150 segments, takes 300 bytes of it. To change the winning length, edit `MAX_LEN` in `snake.h`. The compiled program is about 4 KB of the chip's 32 KB of flash.

## Code layout

| File | Contents |
| --- | --- |
| `main.c` | Game loop, controls, collisions, and apple placement |
| `snake.c`, `snake.h` | Snake data structure and movement |
| `joystick_input.c`, `joystick_input.h` | ADC setup and joystick reading |
| `ST7735R_driver.c`, `ST7735R_driver.h` | SPI and display driver, plus color definitions |
| `Makefile` | Build, flash, and disassembly commands |

To change the game speed, edit `FPS` in `main.c`.

## Known limitations

- If you're already holding the joystick when the start screen appears, the game starts at once with the same seed every time, so the apples follow the same sequence.
- The best score isn't saved, so it's lost when the board is reset or loses power.
- The hardware setup is awful. I did not put the components together with the playability of Snake in mind. Also I think the breadboard is just cheap so the components don't connect that well. I usually need to physically push down on the screen to prevent the header pins from disconnecting from the breadboard. The joystick is also hanging off the breadboard so it leans and can disconnect if I push too hard on it.

## What I'd do differently

If I were to do this project again or continue it, I’d configure the hardware in a way that makes the game comfortable to play and doesn’t require the user to physically push on components with exposed connections.

I’d also want to have the console play multiple similar games with similar controls (Tron, Pong, Breakout, etc). Having more games would force me to do 2 things:

1. Write better code with reusable systems that can apply to multiple games
2. Optimize the memory usage of each game so I can flash them all to the ATmega328P at once

Making those changes would let me learn about hardware design and make me adhere to core principles of embedded and general software engineering.

## AI usage

The majority of AI coding use in this project was for debugging the game logic and getting Snake to work (Claude was particularly used to write the wall facing detection and helped debug the logic of pausing the snake in that case). Claude also wrote the list of colors in the ST7735R driver and the Makefile, and made the score screen.

The majority of overall AI use in this project was to help me find information in the datasheets (Ex. I need to read input from an analog joystick, which part of the ATmega328p datasheet explains how to do that).

Claude also helped significantly with getting the screen to initialize. The ST7735R datasheet didn’t do a very good job explaining how to actually get the screen to start up, so I used Claude to help search through the datasheet and the Adafruit C++ drivers until I had the minimum necessary start up sequence, which is the current `ST7735R_init` function.

Claude also helped put together this README.
