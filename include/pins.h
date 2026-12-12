#ifndef PINS_H
#define PINS_H

// SPI pins
#define SPI_SCK 18
#define SPI_MOSI 23
#define SPI_MISO 19

// Display pins
#define TFT_CS 15
#define TFT_DC 2
#define TFT_RST 14

// MicroSD card 
#define SD_CS 4

// Touchscreen
#define TOUCH_CS 13

// I2C pins
#define I2C_SDA 21
#define I2C_SCL 22

// I2C Addresses
#define KEYPAD_ADDRESS 0x38
#define ACCELEROMETER_ADDRESS 0x18


// Rotary encoder and button pins
#define ENCODER_A 34
#define ENCODER_B 35
#define ENCODER_BUTTON 5
#define BACK_BUTTON 12

// Buzzer pin
#define BUZZER 33

#endif