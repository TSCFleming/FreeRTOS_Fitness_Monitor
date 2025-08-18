#include "clock.h"
#include "fff.h"


#define FFF_CLOCK_FAKES_LIST(FUNC) \
    FUNC(clockInit) \
    FUNC(readCurrentTick)

DECLARE_FAKE_VOID_FUNC(clockInit);
DECLARE_FAKE_VALUE_FUNC(unsigned long, readCurrentTick);