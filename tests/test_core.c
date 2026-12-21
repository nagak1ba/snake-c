#include "../src/food.h"
#include "../src/game.h"
#include "../src/highscore.h"
#include "../src/snake.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void test_turn_guard(void) {
    Snake *s = snake_create((Point){5, 5}, 3);
    assert(s != NULL);
    /* Initial dir is DIR_RIGHT */
    assert(!snake_set_direction(s, DIR_LEFT));
    /* Queue UP, then rapidly try LEFT before a tick executes */
    assert(snake_set_direction(s, DIR_UP));
    assert(s->next_dir == DIR_UP);
    assert(!snake_set_direction(s, DIR_LEFT));
    assert(s->next_dir == DIR_UP);
    /* Execute step UP; now LEFT is allowed */
    Point nh = snake_next_head(s);
    assert(nh.x == 5 && nh.y == 4);
    assert(snake_move(s, nh, false));
    assert(s->dir == DIR_UP);
    assert(snake_set_direction(s, DIR_LEFT));
    assert(!snake_set_direction(s, DIR_DOWN));
    snake_destroy(s);
}

static void test_realloc_and_growth(void) {
    Snake *s = snake_create((Point){10, 5}, 3);
    assert(s != NULL);
    assert(s->capacity == INITIAL_SNAKE_CAP);
    assert(s->count == 3);

    /* Grow past capacity 4 -> 8 -> 16 */
    for (int i = 0; i < 6; i++) {
        Point nh = snake_next_head(s);
        Point prev_head = s->body[0];
        assert(snake_move(s, nh, true));
        assert(s->body[0].x == nh.x && s->body[0].y == nh.y);
        assert(s->body[1].x == prev_head.x && s->body[1].y == prev_head.y);
    }
    assert(s->count == 9);
    assert(s->capacity == 16);
    snake_destroy(s);
}

static void test_tail_vacate_collision(void) {
    GameState *g = game_create(5, 5, false);
    assert(g != NULL);
    assert(game_reset(g, SPEED_SLOW));

    /* Build a 2x2 loop: head (2,2), (2,3), (1,3), tail (1,2), moving LEFT into (1,2) */
    g->snake->count = 4;
    g->snake->body[0] = (Point){2, 2};
    g->snake->body[1] = (Point){2, 3};
    g->snake->body[2] = (Point){1, 3};
    g->snake->body[3] = (Point){1, 2};
    g->snake->dir = DIR_UP;
    g->snake->next_dir = DIR_LEFT;
    g->food->pos = (Point){4, 4};
    g->food->active = true;

    game_step_once(g);
    assert(g->mode == STATE_PLAYING);
    assert(g->snake->body[0].x == 1 && g->snake->body[0].y == 2);
    game_destroy(g);
}

static void test_wall_and_self_collision(void) {
    GameState *g = game_create(5, 5, false);
    assert(g != NULL);
    assert(game_reset(g, SPEED_SLOW));
    g->food->pos = (Point){0, 0};
    g->food->active = true;

    /* Move right until hitting right wall */
    while (g->mode == STATE_PLAYING) {
        game_step_once(g);
    }
    assert(g->mode == STATE_OVER);
    game_destroy(g);

    /* Self-collision on 6x6 grid */
    g = game_create(6, 6, false);
    assert(g != NULL);
    assert(game_reset(g, SPEED_FAST));
    g->food->pos = (Point){5, 5};
    g->food->active = true;
    /* Initial: (3,3), (2,3), (1,3). Grow to 5 segments cleanly. */
    assert(snake_move(g->snake, (Point){4, 3}, true));
    assert(snake_move(g->snake, (Point){4, 2}, true));
    /* Now head=(4,2), (4,3), (3,3), (2,3), tail=(1,3); move LEFT then DOWN into (3,3) */
    g->snake->dir = DIR_UP;
    g->snake->next_dir = DIR_LEFT;
    game_step_once(g);
    assert(g->mode == STATE_PLAYING);
    assert(snake_set_direction(g->snake, DIR_DOWN));
    game_step_once(g);
    assert(g->mode == STATE_OVER);
    game_destroy(g);
}

static void test_full_board_win_and_pause_and_reset(void) {
    GameState *g = game_create(2, 2, true);
    assert(g != NULL);
    assert(game_reset(g, SPEED_SLOW));
    /* 2x2 board, initial snake len 2 -> 2 empty cells */
    g->snake->body[0] = (Point){0, 0};
    g->snake->body[1] = (Point){0, 1};
    g->snake->count = 2;
    g->snake->dir = DIR_RIGHT;
    g->snake->next_dir = DIR_RIGHT;

    /* Pause blocks updates */
    game_toggle_pause(g);
    assert(g->mode == STATE_PAUSED);
    game_update(g, 1.0f);
    assert(g->snake->body[0].x == 0 && g->snake->body[0].y == 0);
    game_toggle_pause(g);
    assert(g->mode == STATE_PLAYING);

    /* Eat 3rd cell */
    g->food->pos = (Point){1, 0};
    g->food->active = true;
    game_step_once(g);
    assert(g->score == 1);
    assert(g->snake->count == 3);
    assert(g->mode == STATE_PLAYING);
    /* Only remaining cell (1,1) must hold the food */
    assert(g->food->active);
    assert(g->food->pos.x == 1 && g->food->pos.y == 1);

    /* Eat 4th cell -> board full -> WIN */
    assert(snake_set_direction(g->snake, DIR_DOWN));
    game_step_once(g);
    assert(g->score == 2);
    assert(g->snake->count == 4);
    assert(g->mode == STATE_WIN);
    assert(!g->food->active);

    /* Full reset restores score, length, interval */
    assert(game_reset(g, SPEED_FAST));
    assert(g->score == 0);
    assert(g->foods_eaten == 0);
    assert(g->snake->count == 2);
    assert(fabsf(g->move_interval - FAST_INTERVAL) < 1e-5f);
    assert(g->mode == STATE_PLAYING);
    game_destroy(g);
}

static void test_speed_progression(void) {
    GameState *g = game_create(20, 15, false);
    assert(g != NULL);
    assert(game_reset(g, SPEED_SLOW));
    float start_interval = g->move_interval;

    for (int i = 0; i < 15; i++) {
        Point nh = snake_next_head(g->snake);
        if (nh.x >= g->grid_w - 1) {
            snake_set_direction(g->snake, DIR_DOWN);
            nh = snake_next_head(g->snake);
        } else if (nh.x <= 1 && g->snake->dir == DIR_LEFT) {
            snake_set_direction(g->snake, DIR_DOWN);
            nh = snake_next_head(g->snake);
        }
        g->food->pos = nh;
        g->food->active = true;
        game_step_once(g);
        if (g->snake->dir == DIR_DOWN && g->snake->body[0].x >= g->grid_w - 1) {
            snake_set_direction(g->snake, DIR_LEFT);
        } else if (g->snake->dir == DIR_DOWN && g->snake->body[0].x <= 1) {
            snake_set_direction(g->snake, DIR_RIGHT);
        }
    }
    assert(g->move_interval < start_interval);
    assert(g->move_interval >= MIN_INTERVAL - 1e-5f);
    game_destroy(g);
}

static void test_highscore_file(void) {
    const char *path = "/tmp/snake_test_hs.txt";
    remove(path);
    assert(highscore_load(path) == 0); /* missing file */

    assert(highscore_save(path, 42));
    assert(highscore_load(path) == 42);

    FILE *f = fopen(path, "w");
    assert(f != NULL);
    fprintf(f, "not_a_number\n");
    fclose(f);
    assert(highscore_load(path) == 0);

    f = fopen(path, "w");
    assert(f != NULL);
    fprintf(f, "-10\n");
    fclose(f);
    assert(highscore_load(path) == 0);

    f = fopen(path, "w");
    assert(f != NULL);
    fprintf(f, "12abc\n");
    fclose(f);
    assert(highscore_load(path) == 0);

    remove(path);
}

int main(void) {
    srand(1234);
    test_turn_guard();
    test_realloc_and_growth();
    test_tail_vacate_collision();
    test_wall_and_self_collision();
    test_full_board_win_and_pause_and_reset();
    test_speed_progression();
    test_highscore_file();
    printf("All core tests passed.\n");
    return 0;
}
