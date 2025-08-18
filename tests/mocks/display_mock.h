#include "fff.h"
#include "display.h"

#define FFF_DISPLAY_FAKES_LIST(FUNC) \
    FUNC(displayInit)                \
    FUNC(displayUpdate)              


DECLARE_FAKE_VOID_FUNC(displayInit);
DECLARE_FAKE_VOID_FUNC(displayUpdate, uint32_t);
