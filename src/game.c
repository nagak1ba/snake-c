#include "game.h"
#include "food.h"
#include "highscore.h"
#include "snake.h"

#include <stdlib.h>

static float preset_interval(SpeedPreset preset) {
    return preset == SPEED_FAST ? FAST_INTERVAL : SLOW_INTERVAL;
}

GameState *game_create(int grid_w, int grid_h, bool test_mode) {
    GameState *state = calloc(1, sizeof(GameState));
    if (!state) {
        return NULL;
    }
    state->grid_w = grid_w;
    state->grid_h = grid_h;
    state->test_mode = test_mode;
    state->speed_preset = SPEED_SLOW;
    state->move_interval = preset_interval(state->speed_preset);
    state->high_score = highscore_load(HIGHSCORE_FILE);
    state->food = food_create();
    if (!state->food) {
        free(state);
        return NULL;
    }

    Point start = {grid_w / 2, grid_h / 2};
    size_t init_len = test_mode ? 2 : 3;
    state->snake = snake_create(start, init_len);
    if (!state->snake) {
        food_destroy(state->food);
        free(state);
        return NULL;
    }

    state->mode = STATE_START;
    return state;
}

void game_destroy(GameState *state) {
    if (!state) {
        return;
    }
    snake_destroy(state->snake);
    food_destroy(state->food);
    free(state);
}

bool game_reset(GameState *state, SpeedPreset preset) {
    if (!state) {
        return false;
    }
    snake_destroy(state->snake);
    food_destroy(state->food);
    state->snake = NULL;
    state->food = NULL;

    state->food = food_create();
    if (!state->food) {
        return false;
    }
    Point start = {state->grid_w / 2, state->grid_h / 2};
    size_t init_len = state->test_mode ? 2 : 3;
    state->snake = snake_create(start, init_len);
    if (!state->snake) {
        food_destroy(state->food);
        state->food = NULL;
        return false;
    }

    state->speed_preset = preset;
    state->move_interval = preset_interval(preset);
    state->timer = 0.0f;
    state->score = 0;
    state->foods_eaten = 0;
    state->mode = STATE_PLAYING;

    if (!food_spawn(state->food, state->snake, state->grid_w, state->grid_h)) {
        state->mode = STATE_WIN;
    }
    return true;
}

void game_toggle_pause(GameState *state) {
    if (!state) {
        return;
    }
    if (state->mode == STATE_PLAYING) {
        state->mode = STATE_PAUSED;
    } else if (state->mode == STATE_PAUSED) {
        state->mode = STATE_PLAYING;
    }
}

void game_step_once(GameState *state) {
    if (!state || state->mode != STATE_PLAYING || !state->snake || !state->food) {
        return;
    }

    Point next = snake_next_head(state->snake);

    /* Wall collision */
    if (next.x < 0 || next.x >= state->grid_w || next.y < 0 || next.y >= state->grid_h) {
        state->mode = STATE_OVER;
        return;
    }

    bool eating = state->food->active &&
                  next.x == state->food->pos.x &&
                  next.y == state->food->pos.y;

    /* When not growing, the tail vacates its cell on this tick so moving into it is valid. */
    if (snake_contains(state->snake, next, eating)) {
        state->mode = STATE_OVER;
        return;
    }

    if (!snake_move(state->snake, next, eating)) {
        state->mode = STATE_OVER;
        return;
    }

    if (eating) {
        state->score += 1;
        state->foods_eaten += 1;
        if (state->score > state->high_score) {
            state->high_score = state->score;
            highscore_save(HIGHSCORE_FILE, state->high_score);
        }
        if (state->foods_eaten % FOODS_PER_LEVEL == 0) {
            float faster = state->move_interval - SPEED_STEP;
            state->move_interval = faster < MIN_INTERVAL ? MIN_INTERVAL : faster;
        }
        if (!food_spawn(state->food, state->snake, state->grid_w, state->grid_h)) {
            state->mode = STATE_WIN;
        }
    }
}

void game_update(GameState *state, float dt) {
    if (!state || state->mode != STATE_PLAYING) {
        return;
    }
    state->timer += dt;
    while (state->timer >= state->move_interval && state->mode == STATE_PLAYING) {
        state->timer -= state->move_interval;
        game_step_once(state);
    }
}
