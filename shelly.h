#ifndef SHELLY_H
#define SHELLY_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

/* Helper functions */
char *get_file_path(char *file_name);
char *get_file_loc(char *path, char *file_name);
int startsWithForwardSlash(const char *str);

#ifdef DEBUG
#define DBG_PRINT(...) fprintf(stderr, "DEBUG: " __VA_ARGS__)
#else
#define DBG_PRINT(...)  // Nothing
#endif

#endif
