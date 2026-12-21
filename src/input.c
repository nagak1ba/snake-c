#include "input.h"
#include "game.h"
#include "snake.h"

#include "raylib.h"

void input_handle(GameState *state) {
    if (!state) {
        return;
    }

    if (state->mode == STATE_START) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
            state->speed_preset = SPEED_SLOW;
        } else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
            state->speed_preset = SPEED_FAST;
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            game_reset(state, state->speed_preset);
        }
        return;
    }

    if (state->mode == STATE_OVER || state->mode == STATE_WIN) {
        if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1)) {
            state->speed_preset = SPEED_SLOW;
        } else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2)) {
            state->speed_preset = SPEED_FAST;
        }
        if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER)) {
            game_reset(state, state->speed_preset);
        }
        return;
    }

    if (IsKeyPressed(KEY_P)) {
        game_toggle_pause(state);
        return;
    }

    if (state->mode == STATE_PLAYING) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            snake_set_direction(state->snake, DIR_UP);
        } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            snake_set_direction(state->snake, DIR_DOWN);
        } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
            snake_set_direction(state->snake, DIR_LEFT);
        } else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
            snake_set_direction(state->snake, DIR_RIGHT);
        }
    }
}
