#ifndef GAME_H
#define GAME_H

#include "types.h"

GameState *game_create(int grid_w, int grid_h, bool test_mode);
void game_destroy(GameState *state);
bool game_reset(GameState *state, SpeedPreset preset);
void game_toggle_pause(GameState *state);
void game_update(GameState *state, float dt);
void game_step_once(GameState *state);

#endif
