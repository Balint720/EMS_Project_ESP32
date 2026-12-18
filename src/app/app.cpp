#include "app/app.h"

#include "app/function_gen_vars.h"
#include "app/function_gen_recipe.h"
#include "app/funcgen_state_update.h"

namespace APP{
    void SetupGlobals() {
        SetupGlobalFuncGenVars();
        SetupGlobalRecipe();
    }

    void Setup() {
        SetupGlobals();
        SetupFuncGen();
        SetupSquareWaveTimer();
    }

    void Loop() {
        LoopFuncGen();
        LoopFuncGenRecipe();
    }
}
