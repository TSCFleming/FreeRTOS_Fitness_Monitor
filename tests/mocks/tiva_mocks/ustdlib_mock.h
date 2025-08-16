#include "fff.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdarg.h>
#include "driverlib/debug.h"

// List all usnprintf functions to mock
#define FFF_USNPRINTF_FAKES_LIST(FUNC) \
    FUNC(usnprintf)

DECLARE_FAKE_VALUE_FUNC(int, usnprintf, char * restrict, size_t, const char * restrict format, ...);