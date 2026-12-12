#include "Touch.h"

Touch::Touch(uint8_t cs) : touchscreen(cs) {}

bool Touch::init() {
    ready = touchscreen.begin();

    rawPressed = false;
    stablePressed = false;

    lastScan = millis();

    return ready;
}

bool Touch::update() {
    uint32_t now = millis();

    if (!ready || now - lastScan < SCAN_INTERVAL) return false;
    lastScan = now;

    bool pressed = touchscreen.touched();

    if (pressed != rawPressed) {
        rawPressed = pressed;
        lastChange = now;
    }

    if (stablePressed != rawPressed && now - lastChange >= DEBOUNCE_INTERVAL) {
        stablePressed = rawPressed;
        return stablePressed;
    }

    return false;
}
