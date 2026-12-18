#pragma once

#include "app/function_gen_recipe.h"

class SPIClass;

namespace HAL   {
    int     SetupSPI();
    int     SaveRecipeToFlash(const APP::funcGenRecipe_st *recipe, int index = -1);
    int     LoadRecipeFromFlash(int, APP::funcGenRecipe_st* out);

    /*
    *   SPI for AD9833 and Resistor
    */
    extern SPIClass *SPI_A;
    void setupSPI_A();

    /*
    *   SPI Flash code
    */

    int setupSPI_Flash();

    int readRecipe(int recipeIndex, APP::funcGenRecipe_st *outRecipe);
    int writeRecipe(int recipeIndex, const APP::funcGenRecipe_st *recipe);
}