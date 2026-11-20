#include "hal/dac.h"

#include <MCP4725.h>
#include "hal/i2c.h"

static MCP4725 *dac_chip;

void initMCP4725() {
    dac_chip = new MCP4725{0x60, HAL_DigAnalogConvWire};

    dac_chip->begin();
}

void setPercent(float percentage) {
    dac_chip->setPercentage(percentage);
}


void HAL::HAL_SetDirectDAC(WaveOutput value) {
    dac_chip->setValue(static_cast<uint16_t>(value));
}

void HAL::HAL_SetupDAC() {
    initMCP4725();
}