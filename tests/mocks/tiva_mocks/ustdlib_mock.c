#include "ustdlib_mock.h"

DEFINE_FAKE_VALUE_FUNC(int, usnprintf, char*, size_t, const char*, ...);