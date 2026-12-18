#pragma once

/*
*   Note about function generator storage and access
*   The function generator variable will be a static variable within a seperate source file
*   This is done to make it "private" and not be directly modifiable, rather only done with functions
*   Functions should do error checking and have hard limits in place
*/

namespace APP {
    /*
    *   Types of waveforms
    */
    enum Waveform {
        SINUS,
        SQUARE,
        TRIANGLE,
        SAWTOOTH
    };

    /*
    *   Errors that are returned by the functions that are used to configure the function generator
    */
    enum Errors {
        NO_ERROR,
        OVER_MAXIMUM,
        UNDER_MINIMUM,
        INVALID_INPUT,
        BUSY_WITH_RECIPE
    };

    /*
    *   This struct contains the values that will be used to configure the function generator
    */
    struct funcGenVars_st {
        enum Waveform waveform;
        unsigned int pulseWidth;
        double freq;
        double amp;
    };

    /*
    *   Modes of func gen.
    *   FREE: Can freely alter recipe
    *   RECIPE_MODE: Is currently executing a recipe
    */
    enum FuncGenMode {
        FREE,
        RECIPE_MODE
    };

    /*
    *   HAL Interface functions
    */
    void LoopFuncGen();
    void SetupFuncGen();
    void SetupGlobalFuncGenVars();

    /*
    *   Getters and setters
    */
    enum Waveform getWaveform();
    unsigned int getPulseWidth();
    double getFreq();
    double getAmp();
    bool isOn();

    enum Errors SetWaveForm(enum Waveform, funcGenVars_st *st = nullptr);
    enum Errors SetPulseWidth(unsigned int, funcGenVars_st *st = nullptr);
    enum Errors SetFreq(double, funcGenVars_st *st = nullptr);
    enum Errors SetAmp(double, funcGenVars_st *st = nullptr);

    enum Errors TurnOnFgen();
    enum Errors TurnOffFgen();

    enum Errors StartFgenRecipe();
    enum Errors StopFgenRecipe();


}
