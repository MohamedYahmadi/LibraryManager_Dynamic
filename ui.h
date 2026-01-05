#ifndef UI_H
#define UI_H

#include <stddef.h>

void readLine(const char *prompt, char *out, size_t outSize);
int  readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
void pauseConsole(void);

#endif
