#include "Chip8Keypad.h"

#include <Arduino.h>
#include <Wire.h>

Chip8Keypad::Chip8Keypad(uint8_t sda, uint8_t scl, uint8_t address) : sda(sda), scl(scl), PCF8574_ADDRESS(address) {}

bool Chip8Keypad::init() {
    Wire.begin(sda, scl);
    
    lastScan = millis();
    return true;
}

bool Chip8Keypad::readPCF8574(uint8_t &data) {
}

bool Chip8Keypad::writePCF8574(uint8_t data) {
}

void Chip8Keypad::update(uint8_t keypad[KEYS]) {
}