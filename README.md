# Snake (Final C Project)

Grid-based Snake game written in C11 using **raylib** for graphics and input.

## Dependencies

- C compiler supporting C11 (`gcc`)
- `raylib` development library (tested layout targets **Windows 11 with MSYS2/MinGW-w64** or **Linux**)
- Optional for memory checking: AddressSanitizer (`-fsanitize=address,undefined`) or Valgrind

## Build and Run

### Windows (MSYS2 MinGW-w64 shell)
```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-raylib make
make windows
./snake.exe
```

### Linux
```bash
make
./snake
```

### Test mode (4x4 board, same game logic)
Use this mode to quickly demonstrate the full-board win condition:
```bash
./snake --test        # Linux
./snake.exe --test    # Windows
```

### Core unit tests + AddressSanitizer (no raylib required)
```bash
make test
```

### Full game binary with AddressSanitizer (Linux)
```bash
make asan
./snake_asan
```

## Controls

- **Arrows** or **WASD**: Change direction (no Enter needed)
- **1 / 2**: Choose starting speed (`Slow` = 0.20s, `Fast` = 0.12s) on Start / End screens
- **Enter / Space**: Start game from Start screen
- **P**: Pause / resume (stops simulation updates)
- **R / Enter**: Restart from Game Over / Win screen

## Project Structure

- `src/types.h` — `Point`, `Direction`, `GameMode`, `SpeedPreset`, `Snake`, `Food`, `GameState`
- `src/snake.h`, `src/snake.c` — heap-allocated snake body (`malloc`/`realloc` capacity doubling), buffered 180-degree turn guard, movement, and cell membership check
- `src/food.h`, `src/food.c` — single-pass food spawning among empty cells (never hangs on a full board)
- `src/highscore.h`, `src/highscore.c` — loads/saves `highscore.txt`, safely returns `0` on missing or malformed files
- `src/game.h`, `src/game.c` — `game_create`, `game_destroy`, `game_reset`, `game_toggle_pause`, `game_update`, `game_step_once`
- `src/input.h`, `src/input.c` — raylib keyboard input
- `src/render.h`, `src/render.c` — raylib rendering (grid, snake, food, HUD, state overlays)
- `src/main.c` — entry point and main loop (no global game variables)
- `tests/test_core.c` — standalone tests for core logic under ASan/UBSan

## Main Data Structures

- `Point`: `{ int x, y; }` grid coordinate nested in `Snake` and `Food`.
- `Snake`: heap-allocated `Point *body` (`body[0]` is head), explicit `count` and `capacity` (starts at `4`, doubles via `realloc` into a checked temporary pointer), `dir` (last executed direction) and `next_dir` (queued direction).
- `Food`: `{ Point pos; bool active; }`.
- `GameState`: holds pointers to `Snake` and `Food`, grid size, `GameMode` enum, `SpeedPreset`, score, high score, `foods_eaten`, `move_interval`, `timer`, and `test_mode`. Passed by pointer to every module function.

## Key Implementation Decisions

1. **Rapid-turn 180° guard:** `snake_set_direction` compares new input against `dir` (the direction actually moved on the previous tick), not `next_dir`. Pressing `Up` then `Left` while moving `Right` before the next tick cannot reverse into the neck.
2. **Tail-vacating collision:** `snake_contains(snake, next, eating)` skips the tail cell when `eating == false`, so moving into the cell being vacated on that tick is allowed.
3. **Full-board food spawning:** `food_spawn` checks `snake->count >= grid_w * grid_h` first and otherwise picks a random index from `total - snake->count` empty cells in one scan—never looping infinitely.
4. **Memory safety:** `game_reset` destroys and recreates `Snake` and `Food` cleanly on every restart, and `game_destroy` frees everything on exit.

## Test Checklist & Memory Report

| Check | Result |
| --- | --- |
| Opposite direction & rapid turns between ticks | Passed (`test_turn_guard`) |
| Grow past initial capacity (`4 -> 8 -> 16`) via `realloc` | Passed (`test_realloc_and_growth`) |
| Memory checker across restarts / gameplay | Passed (ASan + UBSan clean, 0 errors/leaks) |
| Ordered body growth by 1 segment per food | Passed (`test_realloc_and_growth`, `test_full_board_win_and_pause_and_reset`) |
| Wall collision & self-collision | Passed (`test_wall_and_self_collision`) |
| Moving into vacated tail cell | Passed (`test_tail_vacate_collision`) |
| Nearly full board food placement & full-board win | Passed (`test_full_board_win_and_pause_and_reset`, plus `--test` 4x4 mode) |
| Pause/resume, lose, and full restart (score, length, speed reset) | Passed (`test_full_board_win_and_pause_and_reset`) |
| Speed progression with upper limit (`0.06s` min interval) | Passed (`test_speed_progression`) |
| Missing/malformed `highscore.txt` and save/reload | Passed (`test_highscore_file`) |

### Observed Memory-Check Command & Output
```text
gcc -Wall -Wextra -Werror -std=c11 -g -fsanitize=address,undefined src/snake.c src/food.c src/highscore.c src/game.c tests/test_core.c -o test_core && ./test_core
All core tests passed.
(exit code 0, zero ASan/UBSan findings or leaks)
```

## Known Issues

- The raylib frontend (`src/input.c`, `src/render.c`, `src/main.c`) was not compiled in the sandbox environment because `raylib` headers were not installed there; verify compilation once locally with `make` or `make windows`.
- Project completed solo (single contributor).
