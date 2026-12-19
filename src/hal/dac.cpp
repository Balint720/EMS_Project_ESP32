#include "hal/dac.h"

#include <MCP4725.h>
#include "hal/i2c.h"

namespace HAL {
    
    DAC::DAC(uint8_t device_address, TwoWire *i2c_wire) 
        : dac_chip_(device_address, i2c_wire) {}

    int DAC::initialize() {
        bool res = dac_chip_.begin();
        return (res) ? 0 : 1;
    }

    int DAC::setPercent(float percentage)
    {
        return dac_chip_.setPercentage(percentage);
    }

    int DAC::setDirect(WaveOutput value)
    {
        return dac_chip_.setValue(static_cast<uint16_t>(value));
    }

    DAC& getDac() {
        static DAC dac{0x60, DigAnalogConvWire};
        return dac;
    }

    void setupDAC() {
        getDac().initialize();
    }
}
