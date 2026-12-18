#include "hal/i2c.h"
#include "hal/spi.h"

#include <Arduino.h>
#include <Wire.h>

#include "hal/gpio.h"

namespace HAL {
  TwoWire* DigAnalogConvWire;

  void setupDACWire() {
      DigAnalogConvWire = new TwoWire{0};
      DigAnalogConvWire->begin(PIN_SPI_CS_1, PIN_SPI_CLK_1);

      for (uint8_t addr = 1; addr < 127; addr++) {
      DigAnalogConvWire->beginTransmission(addr);
      if (DigAnalogConvWire->endTransmission() == 0) {
        Serial.printf("Found device at 0x%02X\n", addr);
      }
    }
  }

  void SetupI2C() {
      setupDACWire();
  }
}
