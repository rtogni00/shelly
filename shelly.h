#ifndef SHELLY_H
#define SHELLY_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#ifdef DEBUG
#define DBG_PRINT(...) fprintf(stderr, "DEBUG: " __VA_ARGS__)
#else
#define DBG_PRINT(...)  // Nothing
#endif

#endif
