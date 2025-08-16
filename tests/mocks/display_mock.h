#include "fff.h"
#include "display.h"
#include "OrbitOLEDInterface.h"

#define FFF_DISPLAY_FAKES_LIST(FUNC) \
    FUNC(displayInit)                \
    FUNC(displayUpdate)              \
    FUNC(flashMessage)

DECLARE_FAKE_VOID_FUNC(displayInit);
DECLARE_FAKE_VOID_FUNC(displayUpdate, deviceStateInfo_t, uint16_t);
DECLARE_FAKE_VOID_FUNC(flashMessage, char*, deviceStateInfo_t*, uint16_t);