#include "joystick_input.h"
#include <avr/io.h>
#include <math.h>

void joystick_init(void) {
    DDRC &= ~((1<<DDC2)|(1<<DDC3)); // set pin data direction to input
    ADCSRA |= (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1); // enable ADC, prescaler 64
    PRR &= ~(1<<PRADC); // disable power reduction so conversion isn't blocked
    ADCSRB |= (1<<ADTS2)|(1<<ADTS0); // Timer1 compare match B trigger
    ADMUX = (ADMUX & ~((1<<REFS1)|(1<<REFS0))) | (1<<REFS0); // AVcc voltage ref

    // timer settings
    // CTC mode, 16 MHz / 64 = 250 kHz, TOP = 249 -> 1 kHz
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10);
    OCR1A  = 249;
    OCR1B  = 249;
}

// channel: 0-8, correspond to pins
uint16_t read_ADC(int channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // clear old channel and set new
    ADCSRA |= (1<<ADSC); // start conversion bit
    while((ADCSRA & (1<<ADSC))); // wait for conversion
    TIFR1 = (1 << OCF1B); 
    return ADC;
}

// axis: 0 ver, 1 hor
// returns -1 to 1, 0 at center
float get_stick_input(int axis, float deadzone) {
    float center = (JOYSTICK_MAX - 1) / 2.0f;
    float v = read_ADC(axis == AXIS_VER ? 2 : 3) - center; // joystick on pins 2 and 3, centers input at 0
    if (v > -deadzone && v < deadzone) return 0.0f;
    float sign = v < 0 ? -1.0f : 1.0f;
    return sign * (fabsf(v) - deadzone) / (center - deadzone);
}