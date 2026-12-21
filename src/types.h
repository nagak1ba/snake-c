#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>

#define DEFAULT_GRID_W 20
#define DEFAULT_GRID_H 15
#define TEST_GRID_W    4
#define TEST_GRID_H    4
#define INITIAL_SNAKE_CAP 4

#define SLOW_INTERVAL   0.20f
#define FAST_INTERVAL   0.12f
#define MIN_INTERVAL    0.06f
#define SPEED_STEP      0.015f
#define FOODS_PER_LEVEL 3

#define HIGHSCORE_FILE "highscore.txt"

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    DIR_UP = 0,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    STATE_START = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_OVER,
    STATE_WIN
} GameMode;

typedef enum {
    SPEED_SLOW = 0,
    SPEED_FAST
} SpeedPreset;

typedef struct {
    Point *body;       /* heap array: body[0] is head */
    size_t count;
    size_t capacity;
    Direction dir;      /* direction used on the last completed step */
    Direction next_dir; /* queued direction for the next step */
} Snake;

typedef struct {
    Point pos;
    bool active;
} Food;

typedef struct {
    int grid_w;
    int grid_h;
    Snake *snake;
    Food *food;
    GameMode mode;
    SpeedPreset speed_preset;
    int score;
    int high_score;
    int foods_eaten;
    float move_interval;
    float timer;
    bool test_mode;
} GameState;

#endif
