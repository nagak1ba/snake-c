#include "snake.h"

#include <stdlib.h>

static bool is_opposite(Direction a, Direction b) {
    return (a == DIR_UP && b == DIR_DOWN) ||
           (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) ||
           (a == DIR_RIGHT && b == DIR_LEFT);
}

static bool snake_ensure_capacity(Snake *snake, size_t needed) {
    if (needed <= snake->capacity) {
        return true;
    }
    size_t new_cap = snake->capacity > 0 ? snake->capacity * 2 : INITIAL_SNAKE_CAP;
    while (new_cap < needed) {
        new_cap *= 2;
    }
    Point *grown = realloc(snake->body, new_cap * sizeof(Point));
    if (!grown) {
        return false;
    }
    snake->body = grown;
    snake->capacity = new_cap;
    return true;
}

Snake *snake_create(Point start, size_t initial_length) {
    if (initial_length == 0) {
        initial_length = 1;
    }
    Snake *snake = calloc(1, sizeof(Snake));
    if (!snake) {
        return NULL;
    }
    size_t cap = INITIAL_SNAKE_CAP;
    while (cap < initial_length) {
        cap *= 2;
    }
    snake->body = malloc(cap * sizeof(Point));
    if (!snake->body) {
        free(snake);
        return NULL;
    }
    snake->capacity = cap;
    snake->count = initial_length;
    snake->dir = DIR_RIGHT;
    snake->next_dir = DIR_RIGHT;
    for (size_t i = 0; i < initial_length; i++) {
        snake->body[i].x = start.x - (int)i;
        snake->body[i].y = start.y;
    }
    return snake;
}

void snake_destroy(Snake *snake) {
    if (!snake) {
        return;
    }
    free(snake->body);
    free(snake);
}

bool snake_set_direction(Snake *snake, Direction candidate) {
    /* Compare against dir (the last executed step), not next_dir,
       so rapid multiple key presses cannot produce a 180-degree reversal. */
    if (!snake || is_opposite(snake->dir, candidate)) {
        return false;
    }
    snake->next_dir = candidate;
    return true;
}

bool snake_contains(const Snake *snake, Point p, bool include_tail) {
    if (!snake || snake->count == 0) {
        return false;
    }
    size_t limit = include_tail ? snake->count : snake->count - 1;
    for (size_t i = 0; i < limit; i++) {
        if (snake->body[i].x == p.x && snake->body[i].y == p.y) {
            return true;
        }
    }
    return false;
}

Point snake_next_head(const Snake *snake) {
    Point next = snake->body[0];
    switch (snake->next_dir) {
        case DIR_UP:    next.y -= 1; break;
        case DIR_DOWN:  next.y += 1; break;
        case DIR_LEFT:  next.x -= 1; break;
        case DIR_RIGHT: next.x += 1; break;
    }
    return next;
}

bool snake_move(Snake *snake, Point next_head, bool grow) {
    if (!snake) {
        return false;
    }
    if (grow) {
        if (!snake_ensure_capacity(snake, snake->count + 1)) {
            return false;
        }
        for (size_t i = snake->count; i > 0; i--) {
            snake->body[i] = snake->body[i - 1];
        }
        snake->count += 1;
    } else {
        for (size_t i = snake->count - 1; i > 0; i--) {
            snake->body[i] = snake->body[i - 1];
        }
    }
    snake->body[0] = next_head;
    snake->dir = snake->next_dir;
    return true;
}
