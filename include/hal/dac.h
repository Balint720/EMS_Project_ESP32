#pragma once

#include <stdint.h>
#include <app/funcgen_state.h>
#include <Wire.h>
#include <MCP4725.h>

namespace HAL {
    void setupDAC();

    class DAC {
        private:
            MCP4725 dac_chip_;

        public:
            DAC(uint8_t device_address, TwoWire *i2c_wire = &Wire);

            int initialize();

            int setPercent(float percentage);
            int setDirect(WaveOutput value);
    };

    DAC& getDac();
}