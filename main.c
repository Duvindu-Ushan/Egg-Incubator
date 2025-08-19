#include <avr/io.h>
#include <util/delay.h>
#include <math.h>  // Include math.h for log function
#include "lcd_16x2.h"

#define THERMISTOR_PIN PC3   // ADC pin for thermistor
#define HUMIDITY_PIN PC4     // ADC pin for humidity sensor
#define SERIES_RESISTOR 10000.0 // Series resistor value in ohms
#define RELAY_PIN PC5        // Relay control pin
#define SERVO_PIN PB6        // Servo motor pin

// Function prototypes
void ADC_Init(void);
uint16_t ADC_Read(uint8_t channel);
float calculateTemperature(uint16_t adcValue);
float readHumidity(void);
void init_timer1(void);
void set_servo_angle(uint16_t angle);

// Function to initialize ADC
void ADC_Init(void) {
    ADMUX = (1 << REFS0); // AVcc with external capacitor on AREF pin
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC and set prescaler to 64
}

// Function to read ADC value
uint16_t ADC_Read(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // Select ADC channel
    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for conversion to complete
    return ADCW; // Return ADC value
}

// Function to calculate temperature in Celsius
float calculateTemperature(uint16_t adcValue) {
    float voltage = (adcValue / 1024.0) * 5.0;  // Assuming 5V Vcc
    float resistance = SERIES_RESISTOR * ((5.0 / voltage) - 1.0);
    float temperature = 1.0 / ((log(resistance / 10000.0) / 3435.0) + (1.0 / 298.15)); // Kelvin
    return temperature - 273.15; // Convert to Celsius
}

// Function to read humidity
float readHumidity(void) {
    uint16_t adcValue = ADC_Read(HUMIDITY_PIN);
    float voltage = (adcValue / 1024.0) * 5.0;
    return (voltage / 5.0) * 100; // Convert to percentage (adjust based on sensor)
}

// Function to initialize Timer1 for PWM (for servo control)
void init_timer1(void) {
    DDRB |= (1 << SERVO_PIN); // Set servo pin as output
    TCCR1A |= (1 << COM1A1) | (1 << WGM10); // Fast PWM, 8-bit
    TCCR1B |= (1 << CS11) | (1 << WGM12);   // Prescaler 8
    OCR1A = 0; // Initialize duty cycle to 0
}

// Function to set the servo angle (0-180 degrees)
void set_servo_angle(uint16_t angle) {
    // Convert angle to pulse width (between 1000 and 2000 microseconds)
    uint16_t pulse_width = (angle * 11) + 1000;
    OCR1A = pulse_width / 8; // Convert to Timer1 value (assumes 16MHz clock, 8 prescaler)
}

int main(void) {
    LCD_Init();  // Initialize LCD
    ADC_Init();  // Initialize ADC
    init_timer1(); // Initialize Timer1 for servo control
    DDRC |= (1 << RELAY_PIN); // Set RELAY_PIN (PC5) as output

    while (1) {
        // Read temperature and humidity
        uint16_t adcValue = ADC_Read(THERMISTOR_PIN); // Read ADC for temperature
        float temperature = calculateTemperature(adcValue);
        float humidity = readHumidity();  // Read humidity
        
        // Separate temperature and humidity into integer and decimal parts for display
        int temp_int_part = (int)temperature;
        int temp_deci_part = (int)((temperature - temp_int_part) * 10);
        int humidity_int_part = (int)humidity;
        int humidity_deci_part = (int)((humidity - humidity_int_part) * 10);

        // Display temperature on LCD
        char tempBuffer[16];
        snprintf(tempBuffer, sizeof(tempBuffer), "Temp: %d.%d C", temp_int_part, abs(temp_deci_part));
        LCD_String_xy(1, 0, tempBuffer);

        // Display humidity on LCD
        char humidityBuffer[16];
        snprintf(humidityBuffer, sizeof(humidityBuffer), "Hum: %d.%d%%", humidity_int_part, abs(humidity_deci_part));
        LCD_String_xy(2, 0, humidityBuffer);

        // Control relay based on temperature
        if (temperature > 38.0) {
            PORTC |= (1 << RELAY_PIN); // Turn relay ON
        } else if (temperature < 37.0) {
            PORTC &= ~(1 << RELAY_PIN); // Turn relay OFF
        }

        // Control servo motor based on humidity
        if (humidity > 60.0) {
            set_servo_angle(90);  // Turn servo to 90 degrees
        } else {
            set_servo_angle(0);   // Return servo to 0 degrees
        }

        _delay_ms(1000); // Delay for 1 second
    }
}

