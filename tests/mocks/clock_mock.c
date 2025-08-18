#include "clock_mock.h"

DEFINE_FAKE_VOID_FUNC(clockInit);
DEFINE_FAKE_VALUE_FUNC(unsigned long, readCurrentTick);
