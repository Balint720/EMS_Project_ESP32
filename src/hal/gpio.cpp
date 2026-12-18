#include "hal/gpio.h"

#include <Arduino.h>

namespace HAL {
    void SetupGPIO() {
        pinMode(PIN_FGENOUTPUT_LED, OUTPUT);
    }

    void SetPinDigital(uint8_t pin, uint8_t val) {

    }
    void SetPinPWN(uint8_t pin, uint8_t val) {
        
    }
}
