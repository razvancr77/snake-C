
#ifndef FOOD_H
#define FOOD_H

typedef struct
{
  int x,y;
}FOOD;

#include "snake.h"

void generateFood(FOOD *food,int latime,int  lungime,NOD *snake);
int isFoodEaten(FOOD *food,NOD *snake);

#endif
