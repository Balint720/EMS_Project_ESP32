#include "hal/hal.h"

#if INCLUDE_BT
#include "hal/bluetooth/bluetooth.h"
#endif
#include "hal/bluetooth/bluetooth_uuid.h"
#include "hal/web.h"
#include "hal/funcgen_chip.h"
#include "hal/spi.h"
#include "hal/pot.h"
#include "hal/adc.h"
#include "hal/serial.h"
#include "hal/gpio.h"

#include "sys/sys.h"
#include "sys/convert.h"
#include "app/funcgen_state.h"
#include "hal/timer.h"
#include "app/funcgen_state_update.h"
#include <hal/dac.h>
#include <hal/i2c.h>


namespace HAL {
    void Setup() {
        debug_print("Setting up GPIO pins...\n");
        SetupGPIO();
        debug_print("GPIO setup completed!\n");
        debug_print("Setting up ADC...\n");
        SetupADC();
        debug_print("ADC setup completed!\n");
        #if INCLUDE_WIFI
        SetupWiFi();
        SetupWebServer();
        #endif
        #if INCLUDE_BT
        debug_print("Setting up bluetooth...\n");
        SetupBluetooth();
        debug_print("Bluetooth setup completed!\n");
        #endif
        debug_print("Setting up SPI...\n");
        SetupSPI();
        debug_print("SPI setup completed!\n");
        debug_print("Setting up Potmeter...\n");
        SetupPotmeter();
        debug_print("Potmeter setup completed!\n");
        debug_print("Setting up Function Generator Chip...\n");
        SetupFuncGenChip();
        debug_print("Function Generator chip setup completed!\n");
        debug_print("Setting up I2C...\n");
        SetupI2C();
        debug_print("I2C setup completed!\n");
        debug_print("Setting up DAC...\n");
        setupDAC();
        debug_print("DAC setup completed!\n");
    }

    static unsigned long timer = millis();

    void Loop() {
        LoopADC();
        LoopSerialRead();
        digitalWrite(PIN_FGENOUTPUT_LED, APP::CurrWave.getState() == APP::SquareWaveState::A_PLUS || APP::CurrWave.getState() == APP::SquareWaveState::A_MINUS); 
    }

    void ReactToValueChange(Char_UUID_Index cI) {
        switch (cI) {
            case FREQUENCY:
                //APP::SetFreqAD9833(APP::getFreq());
                SetTimerInterruptTime(HW_TIMERS::FUNCTION_FREQUENCY, SYS::frequencyToMicroseconds(APP::getFreq()));
                APP::UpdateSquareWaveFrequency(APP::getFreq());
                break;
            case FG_STATE:
                //if (isOn()) startAD9833();
                //else        stopAD9833();
                if (APP::isOn()) {
                    APP::StartSquareWaveTimer(APP::getFreq(), APP::getPulseWidth());
                }
                else {
                    APP::StopSquareWaveTimer();
                }
                break;
            case PULSEWIDTH:
                APP::UpdateSquareWavePulseWidth(APP::getPulseWidth());
                break;
            case AMPLITUDE:
                // setValueOfResistance(calcResistorValueToSet(APP::getAmp()));
                //setValueOfResistance((APP::getAmp()/10000)*255);
                APP::CurrWave.set_max_val(static_cast<uint16_t>(APP::getAmp()));
                break;
            case WAVEFORM:
                //setWaveFormAD9833(APP::getWaveform());
                if (APP::getWaveform() == APP::Waveform::SQUARE && APP::isOn()) {
                    APP::StartSquareWaveTimer(APP::getFreq(), APP::getPulseWidth());
                }
                else if (APP::getWaveform() != APP::Waveform::SQUARE) {
                    APP::StopSquareWaveTimer();
                }
                break;
            default:
                break;
        }
    }
}