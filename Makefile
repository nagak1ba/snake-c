CC := gcc
CFLAGS := -Wall -Wextra -Werror -std=c11 -O2
CORE_SRC := src/snake.c src/food.c src/highscore.c src/game.c
GAME_SRC := $(CORE_SRC) src/input.c src/render.c src/main.c

# Linux / macOS default flags (override if raylib is in a custom path)
LDLIBS := -lraylib -lm -lpthread -ldl -lrt -lX11

# Windows (MSYS2/MinGW-w64): run `make windows`
WIN_LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm

.PHONY: all windows asan test clean

all:
	$(CC) $(CFLAGS) $(GAME_SRC) -o snake $(LDLIBS)

windows:
	$(CC) $(CFLAGS) $(GAME_SRC) -o snake.exe $(WIN_LDLIBS)

asan:
	$(CC) -Wall -Wextra -Werror -std=c11 -g -fsanitize=address,undefined $(GAME_SRC) -o snake_asan $(LDLIBS)

test:
	$(CC) -Wall -Wextra -Werror -std=c11 -g -fsanitize=address,undefined $(CORE_SRC) tests/test_core.c -o test_core
	./test_core

clean:
	rm -f snake snake.exe snake_asan test_core
