#ifndef FOOD_H
#define FOOD_H

#include "types.h"

Food *food_create(void);
void food_destroy(Food *food);
bool food_spawn(Food *food, const Snake *snake, int grid_w, int grid_h);

#endif
