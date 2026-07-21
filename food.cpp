#include "food.h"
#include <stdlib.h>
#include "../GameConfig.h/GameConfig.h"


static Food food;
static int foodInit = 0;


void FoodGenerate()
{

    food.x =
        (rand() % (GAME_WIDTH / BLOCK_SIZE - 1))
        * BLOCK_SIZE;


    food.y =
        (rand() % (GAME_HEIGHT / BLOCK_SIZE - 1))
        * BLOCK_SIZE;


    foodInit = 1;

}



int FoodIsInit()
{
    return foodInit;
}


Food FoodGet()
{
    return food;
}