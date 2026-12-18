#pragma once

#include <stdint.h>
#include <app/funcgen_state.h>

namespace HAL {
    void SetupDAC();
    void LoopDAC();
    void SetDirectDAC(WaveOutput value);
}