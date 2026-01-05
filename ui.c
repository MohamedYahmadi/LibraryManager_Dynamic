#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

static void trimNewline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

void readLine(const char *prompt, char *out, size_t outSize) {
    for (;;) {
        if (prompt) printf("%s", prompt);

        if (!fgets(out, (int)outSize, stdin)) {
            clearerr(stdin);
            out[0] = '\0';
            return;
        }

        trimNewline(out);

        if (out[0] == '\0') {
            printf("Input cannot be empty. Try again.\n");
            continue;
        }
        return;
    }
}

static int parseIntStrict(const char *s, int *value) {
    char *end = NULL;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (errno != 0) return 0;
    if (end == s) return 0;
    while (*end) {
        if (!isspace((unsigned char)*end)) return 0;
        end++;
    }
    if (v < -2147483648L || v > 2147483647L) return 0;
    *value = (int)v;
    return 1;
}

int readInt(const char *prompt, int min, int max) {
    char buf[128];
    int v;

    for (;;) {
        readLine(prompt, buf, sizeof(buf));
        if (!parseIntStrict(buf, &v)) {
            printf("Invalid number. Try again.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Please enter a value between %d and %d.\n", min, max);
            continue;
        }
        return v;
    }
}

static int parseFloatStrict(const char *s, float *value) {
    char *end = NULL;
    errno = 0;
    float v = strtof(s, &end);
    if (errno != 0) return 0;
    if (end == s) return 0;
    while (*end) {
        if (!isspace((unsigned char)*end)) return 0;
        end++;
    }
    *value = v;
    return 1;
}

float readFloat(const char *prompt, float min, float max) {
    char buf[128];
    float v;

    for (;;) {
        readLine(prompt, buf, sizeof(buf));
        if (!parseFloatStrict(buf, &v)) {
            printf("Invalid number. Try again.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Please enter a value between %.2f and %.2f.\n", min, max);
            continue;
        }
        return v;
    }
}

void pauseConsole(void) {
    char tmp[8];
    printf("Press Enter to continue...");
    fgets(tmp, sizeof(tmp), stdin);
}
