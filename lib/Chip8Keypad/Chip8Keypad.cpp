#include "Chip8Keypad.h"

#include <Arduino.h>
#include <Wire.h>

Chip8Keypad::Chip8Keypad(uint8_t sda, uint8_t scl, uint8_t address) : sda(sda), scl(scl), PCF8574_ADDRESS(address) {}

bool Chip8Keypad::init() {
    ready = Wire.begin(sda, scl) && writePCF8574(0xFF);
    lastScan = millis();
    return ready;
}

bool Chip8Keypad::readPCF8574(uint8_t &data) {
    uint8_t bytesRead = Wire.requestFrom(PCF8574_ADDRESS, (uint8_t)1);
    if (bytesRead != 1 || Wire.available() < 1) return false;

    data = (uint8_t)Wire.read();
    return true;
}

bool Chip8Keypad::writePCF8574(uint8_t data) {
    Wire.beginTransmission(PCF8574_ADDRESS);
    if (Wire.write(data) != 1) {
        Wire.endTransmission();
        return false;
    }

    return Wire.endTransmission() == 0;
}

void Chip8Keypad::reportIOFailure() {
    if (!ioErrorReported) {
        Serial.println("PCF8574 keypad I2C communication failed.");
        ioErrorReported = true;
    }
}

void Chip8Keypad::update(uint8_t keypad[KEYS]) {
    if (!ready || millis() - lastScan < SCAN_INTERVAL) return;
    lastScan = millis();

    for (uint8_t row = 0; row < CHIP8_ROWS; row++) {
        if (!writePCF8574(~(1 << (row + CHIP8_COLS)))) {
            reportIOFailure();
            writePCF8574(0xFF);
            return;
        }

        delayMicroseconds(10);

        uint8_t portData;
        if (!readPCF8574(portData)) {
            reportIOFailure();
            writePCF8574(0xFF);
            return;
        }

        for (uint8_t column = 0; column < CHIP8_COLS; column++) {
            uint8_t keyReading = (portData & (1 << column)) == 0;

            if (keyReading != rawKeys[row][column]) {
                rawKeys[row][column] = keyReading;
                debounceTimer[row][column] = millis();
            }

            if (rawKeys[row][column] != cleanKeys[row][column] &&
                millis() - debounceTimer[row][column] >= DEBOUNCE_TIME) {
                cleanKeys[row][column] = rawKeys[row][column];
                keypad[KEY_MAP[row][column]] = cleanKeys[row][column];
            }
        }
    }

    if (!writePCF8574(0xFF)) {
        reportIOFailure();
        return;
    }

    ioErrorReported = false;
}