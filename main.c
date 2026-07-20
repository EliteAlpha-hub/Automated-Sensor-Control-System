#define F_CPU 8000000UL

#include <avr/io.h>
#include <util/delay.h>

// setup the analog to digital converter
void setup_adc() {
    ADMUX = (1 << REFS0); // use AVCC reference
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // enable adc, set prescaler to 64
}

uint16_t get_adc_value(uint8_t ch) {
    // clear the old channel and set the new one
    ADMUX = (ADMUX & 0xF8) | (ch & 0x07);
    
    ADCSRA |= (1 << ADSC); // start the reading
    
    while(ADCSRA & (1 << ADSC)); // wait until conversion is done
    
    return ADC;
}

int main(void) {
    // configure inputs and outputs
    DDRA = 0x00; // PA0 is input for LM35
    DDRB = 0x00; // PB0 is input for motion sensor toggle
    
    DDRC |= (1 << PC0) | (1 << PC1); // PC0 is fan, PC1 is light (outputs)
    
    // make sure both are off initially
    PORTC &= ~((1 << PC0) | (1 << PC1));

    setup_adc();

    while (1) {
        // check if motion is detected
        if (PINB & (1 << PB0)) {
            PORTC |= (1 << PC1);  // turn on LED
        } else {
            PORTC &= ~(1 << PC1); // turn off LED
        }

        // read temperature sensor on channel 0
        uint16_t current_temp = get_adc_value(0);
        
        // threshold is approx 61 for 30 degrees celsius
        if (current_temp > 61) {
            PORTC |= (1 << PC0);  // trigger fan transistor
        } else {
            PORTC &= ~(1 << PC0); // stop fan
        }

        _delay_ms(100); // short delay for stability
    }
    
    return 0;
}