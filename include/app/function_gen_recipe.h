#pragma once

#include "function_gen_vars.h"
#include "sys/sys.h"

namespace APP {
    struct funcGenRecipe_st {
        unsigned int stepCount;
        funcGenVars_st recipe[MAX_RECIPE_STEP_COUNT];
        time_t time[MAX_RECIPE_STEP_COUNT];
    };

    enum RecipeVars {
        RV_WAVEFORM,
        RV_FREQUENCY,
        RV_AMPLTIUDE,
        RV_PULSEWIDTH,
        RV_TIME
    };

    void SetupGlobalRecipe();
    void LoopFuncGenRecipe();

    struct funcGenVars_st* GetCurrentRecipeStep();
    struct funcGenVars_st* GetCurrentRecipeStepIndexed(unsigned int);
    struct funcGenRecipe_st* GetCurrentRecipe();
    time_t GetCurrentStepTime();
    time_t GetCurrentStepTimeIndexed(unsigned int index);

    int SetCurrentRecipe(const struct funcGenRecipe_st&);
    int SetCurrentStepTime(time_t newTime);
    int SaveCurrentRecipe();
    int LoadCurrentRecipe(int);

    int GetRecipeSelectionNumber();
    int GetRecipeStepNumber();
    bool SetRecipeSelectionNumber(unsigned int);
    bool SetRecipeStepNumber(unsigned int);

    bool ActionOnRecipe(uint8_t command, uint8_t value);

    template <typename T>
    int UpdateCurrentRecipe(unsigned int step, RecipeVars valType, T value) {
        funcGenVars_st* currStep = GetCurrentRecipeStep();
        if (currStep == nullptr) return -1;

        switch (valType) {
            case RV_WAVEFORM:
                currStep->waveform = value;
                break;
            case RV_FREQUENCY:
                currStep->freq = value;
            case RV_AMPLTIUDE:
                currStep->amp = value;
            case RV_PULSEWIDTH:
                currStep->pulseWidth = value;
            default:
                debug_print("Error: invalid variable type\n");
                return -1;
        }
    }
}

