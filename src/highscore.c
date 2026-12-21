#include "highscore.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int highscore_load(const char *path) {
    if (!path) {
        return 0;
    }
    FILE *f = fopen(path, "r");
    if (!f) {
        return 0;
    }
    char buf[64];
    if (!fgets(buf, sizeof(buf), f)) {
        fclose(f);
        return 0;
    }
    fclose(f);

    errno = 0;
    char *end = NULL;
    long val = strtol(buf, &end, 10);
    if (errno != 0 || end == buf || val < 0 || val > INT_MAX) {
        return 0;
    }
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
        end++;
    }
    if (*end != '\0') {
        return 0; /* trailing garbage */
    }
    return (int)val;
}

bool highscore_save(const char *path, int score) {
    if (!path || score < 0) {
        return false;
    }
    FILE *f = fopen(path, "w");
    if (!f) {
        return false;
    }
    int ok = fprintf(f, "%d\n", score) > 0;
    if (fclose(f) != 0) {
        return false;
    }
    return ok != 0;
}
