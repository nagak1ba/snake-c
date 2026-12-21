#ifndef RENDER_H
#define RENDER_H

#include "types.h"

#define CELL_SIZE 32
#define HUD_HEIGHT 56
#define MIN_WINDOW_W 440
#define MIN_WINDOW_H 280

void render_get_window_size(const GameState *state, int *out_w, int *out_h);
void render_game(const GameState *state);

#endif
