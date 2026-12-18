#pragma once

class TwoWire;

namespace HAL {
    extern TwoWire *DigAnalogConvWire;

    void SetupI2C();
}
