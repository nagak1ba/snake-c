#include "food.h"
#include "snake.h"

#include <stdlib.h>

Food *food_create(void) {
    Food *food = calloc(1, sizeof(Food));
    if (!food) {
        return NULL;
    }
    food->active = false;
    return food;
}

void food_destroy(Food *food) {
    free(food);
}

bool food_spawn(Food *food, const Snake *snake, int grid_w, int grid_h) {
    if (!food || !snake || grid_w <= 0 || grid_h <= 0) {
        return false;
    }
    size_t total = (size_t)grid_w * (size_t)grid_h;
    if (snake->count >= total) {
        food->active = false;
        return false; /* board is full */
    }

    size_t empty_count = total - snake->count;
    size_t target = (size_t)(rand() % (int)empty_count);
    size_t seen = 0;

    for (int y = 0; y < grid_h; y++) {
        for (int x = 0; x < grid_w; x++) {
            Point p = {x, y};
            if (!snake_contains(snake, p, true)) {
                if (seen == target) {
                    food->pos = p;
                    food->active = true;
                    return true;
                }
                seen++;
            }
        }
    }

    food->active = false;
    return false;
}
