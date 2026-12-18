#pragma once

#include <cstdint>

namespace APP {
    void SetupSquareWaveTimer();
    void StartSquareWaveTimer(double frequency_hz, uint32_t pulse_width_us);
    void UpdateSquareWavePulseWidth(uint32_t pulse_width_us);
    void UpdateSquareWaveFrequency(double frequency_hz);
    void StopSquareWaveTimer();
}

