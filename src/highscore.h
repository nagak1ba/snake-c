#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include <stdbool.h>

int highscore_load(const char *path);
bool highscore_save(const char *path, int score);

#endif
