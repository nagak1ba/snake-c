#ifndef SNAKE_H
#define SNAKE_H

#include "types.h"

Snake *snake_create(Point start, size_t initial_length);
void snake_destroy(Snake *snake);
bool snake_set_direction(Snake *snake, Direction candidate);
bool snake_contains(const Snake *snake, Point p, bool include_tail);
Point snake_next_head(const Snake *snake);
bool snake_move(Snake *snake, Point next_head, bool grow);

#endif
