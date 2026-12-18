#pragma once

#include <stdint.h>
#include "app/function_gen_vars.h"

namespace HAL {
    void initPot();

    APP::Errors setValueOfResistance(uint8_t resistance);
    APP::Errors setValueOfResistanceScaled(double resistance);

    double getValueOfResistance();

    void SetupPotmeter();
}
