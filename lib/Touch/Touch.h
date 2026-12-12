#ifndef TOUCH_H
#define TOUCH_H

#include <Arduino.h>
#include <XPT2046_Touchscreen.h>

class Touch {
    public:
        Touch(uint8_t cs);
        bool init();
        bool update();

    private:
        XPT2046_Touchscreen touchscreen;

        bool ready = false;
        bool rawPressed = false;
        bool stablePressed = false;

        uint32_t lastScan = 0;
        uint32_t lastChange = 0;
        const uint32_t DEBOUNCE_INTERVAL = 25;
        const uint32_t SCAN_INTERVAL = 10;
};

#endif
