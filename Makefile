# ---- Configuration ----
MCU        = atmega328p
F_CPU      = 16000000UL
PORT       = COM5
BAUD       = 115200
TARGET     = main

# ---- Toolchain ----
CC      = avr-gcc
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE    = avr-size
AVRDUDE = avrdude

# ---- Flags ----
CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu11
CFLAGS += -ffunction-sections -fdata-sections
LDFLAGS = -mmcu=$(MCU) -Wl,--gc-sections
CXX     = avr-g++
CXXFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu++11 -DARDUINO=100
CXXFLAGS += -ffunction-sections -fdata-sections

# ---- Libraries ----
ARDUINO_HOME ?= $(subst \,/,$(LOCALAPPDATA))/Arduino15/packages/arduino/hardware/avr/1.8.8
ARDUINO_LIBS = $(ARDUINO_HOME)/libraries
INCLUDES = \
    -Ilibs/Adafruit-GFX-Library \
    -Ilibs/Adafruit_SSD1306 \
    -Ilibs/Adafruit_BusIO \
	-Ilibs/libs/Adafruit-ST7735-Library \
    -I"$(ARDUINO_HOME)/cores/arduino" \
    -I"$(ARDUINO_HOME)/variants/standard" \
	-I"$(ARDUINO_LIBS)/Wire/src" \
	-I"$(ARDUINO_LIBS)/SPI/src"

# ---- Source files ----
SRCS = $(wildcard *.c) \
	$(wildcard *.cpp) \
	$(wildcard libs/Adafruit-GFX-Library/*.cpp) \
	$(wildcard libs/Adafruit_SSD1306/*.cpp) \
	$(wildcard libs/Adafruit_BusIO/*.cpp)
OBJS = $(patsubst %.cpp,%.o,$(patsubst %.c,%.o,$(SRCS)))

# ---- Build rules ----
all: $(TARGET).hex size

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $(TARGET).elf $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c -o $*.o $*.c

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $(TARGET).elf $(TARGET).hex

size: $(TARGET).elf
	$(SIZE) --format=berkeley $(TARGET).elf

# ---- Flash ----
flash: $(TARGET).hex
	$(AVRDUDE) -c arduino -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:$(TARGET).hex:i

# ---- Disassembly ----
disasm: $(TARGET).elf
	$(OBJDUMP) -d $(TARGET).elf > $(TARGET).lst

# ---- Cleanup ----
clean:
	del /F /Q *.o *.elf *.hex *.lst 2>nul & exit 0 #windows

.PHONY: all flash disasm size clean