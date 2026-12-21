#include "render.h"

#include "raylib.h"
#include <stdio.h>

void render_get_window_size(const GameState *state, int *out_w, int *out_h) {
    int board_w = state->grid_w * CELL_SIZE;
    int board_h = state->grid_h * CELL_SIZE + HUD_HEIGHT;
    *out_w = board_w < MIN_WINDOW_W ? MIN_WINDOW_W : board_w;
    *out_h = board_h < MIN_WINDOW_H ? MIN_WINDOW_H : board_h;
}

void render_game(const GameState *state) {
    if (!state) {
        return;
    }

    int screen_w = 0;
    int screen_h = 0;
    render_get_window_size(state, &screen_w, &screen_h);

    int board_w = state->grid_w * CELL_SIZE;
    int board_h = state->grid_h * CELL_SIZE;
    int offset_x = (screen_w - board_w) / 2;
    int offset_y = HUD_HEIGHT + ((screen_h - HUD_HEIGHT) - board_h) / 2;

    BeginDrawing();
    ClearBackground((Color){24, 24, 28, 255});

    /* HUD */
    char hud[128];
    snprintf(hud, sizeof(hud), "Score: %d   Best: %d   Speed: %s (%.2fs)",
             state->score,
             state->high_score,
             state->speed_preset == SPEED_FAST ? "Fast" : "Slow",
             state->move_interval);
    DrawText(hud, 12, 18, 18, RAYWHITE);
    DrawLine(0, HUD_HEIGHT - 1, screen_w, HUD_HEIGHT - 1, DARKGRAY);

    /* Grid */
    for (int y = 0; y < state->grid_h; y++) {
        for (int x = 0; x < state->grid_w; x++) {
            DrawRectangleLines(offset_x + x * CELL_SIZE,
                               offset_y + y * CELL_SIZE,
                               CELL_SIZE, CELL_SIZE, (Color){45, 45, 55, 255});
        }
    }

    /* Food */
    if (state->food && state->food->active) {
        DrawRectangle(offset_x + state->food->pos.x * CELL_SIZE + 4,
                      offset_y + state->food->pos.y * CELL_SIZE + 4,
                      CELL_SIZE - 8, CELL_SIZE - 8, RED);
    }

    /* Snake */
    if (state->snake) {
        for (size_t i = 0; i < state->snake->count; i++) {
            Color c = (i == 0) ? LIME : GREEN;
            DrawRectangle(offset_x + state->snake->body[i].x * CELL_SIZE + 2,
                          offset_y + state->snake->body[i].y * CELL_SIZE + 2,
                          CELL_SIZE - 4, CELL_SIZE - 4, c);
        }
    }

    /* State overlays */
    if (state->mode == STATE_START) {
        DrawRectangle(0, 0, screen_w, screen_h, (Color){0, 0, 0, 175});
        const char *title = state->test_mode ? "SNAKE (TEST MODE 4x4)" : "SNAKE";
        DrawText(title, 24, HUD_HEIGHT + 24, 28, LIME);
        DrawText("Move: Arrows or WASD", 24, HUD_HEIGHT + 68, 18, RAYWHITE);
        DrawText("Pause: P   Restart: R", 24, HUD_HEIGHT + 94, 18, RAYWHITE);
        DrawText(state->speed_preset == SPEED_SLOW ? "[1] Slow   2 Fast" : "1 Slow   [2] Fast",
                 24, HUD_HEIGHT + 128, 18, YELLOW);
        DrawText("Press ENTER or SPACE to start", 24, HUD_HEIGHT + 162, 18, RAYWHITE);
    } else if (state->mode == STATE_PAUSED) {
        DrawRectangle(0, 0, screen_w, screen_h, (Color){0, 0, 0, 140});
        DrawText("PAUSED", 24, HUD_HEIGHT + 40, 32, YELLOW);
        DrawText("Press P to resume", 24, HUD_HEIGHT + 84, 18, RAYWHITE);
    } else if (state->mode == STATE_OVER || state->mode == STATE_WIN) {
        DrawRectangle(0, 0, screen_w, screen_h, (Color){0, 0, 0, 175});
        const char *msg = (state->mode == STATE_WIN) ? "YOU WIN! BOARD FULL" : "GAME OVER";
        Color col = (state->mode == STATE_WIN) ? LIME : RED;
        DrawText(msg, 24, HUD_HEIGHT + 28, 28, col);
        char score_line[64];
        snprintf(score_line, sizeof(score_line), "Score: %d   Best: %d", state->score, state->high_score);
        DrawText(score_line, 24, HUD_HEIGHT + 72, 20, RAYWHITE);
        DrawText(state->speed_preset == SPEED_SLOW ? "[1] Slow   2 Fast" : "1 Slow   [2] Fast",
                 24, HUD_HEIGHT + 108, 18, YELLOW);
        DrawText("Press R or ENTER to restart", 24, HUD_HEIGHT + 142, 18, RAYWHITE);
    }

    EndDrawing();
}
