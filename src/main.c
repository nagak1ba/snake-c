#include "game.h"
#include "input.h"
#include "render.h"
#include "types.h"

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(int argc, char **argv) {
    bool test_mode = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--test") == 0) {
            test_mode = true;
        }
    }

    srand((unsigned int)time(NULL));

    int grid_w = test_mode ? TEST_GRID_W : DEFAULT_GRID_W;
    int grid_h = test_mode ? TEST_GRID_H : DEFAULT_GRID_H;

    GameState *state = game_create(grid_w, grid_h, test_mode);
    if (!state) {
        fprintf(stderr, "Failed to allocate game state.\n");
        return 1;
    }

    int screen_w = 0;
    int screen_h = 0;
    render_get_window_size(state, &screen_w, &screen_h);
    InitWindow(screen_w, screen_h, test_mode ? "Snake - Test Mode (4x4)" : "Snake");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        input_handle(state);
        game_update(state, GetFrameTime());
        render_game(state);
    }

    CloseWindow();
    game_destroy(state);
    return 0;
}
