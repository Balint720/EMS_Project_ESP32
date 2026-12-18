#pragma once

#include <stdint.h>

namespace HAL {
    void SetupADC();
    void LoopADC();

    uint32_t getFgenADCInput();
    uint32_t getFgenADCInput2();
}
