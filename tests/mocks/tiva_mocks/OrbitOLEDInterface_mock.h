#include "fff.h"
#include <stdint.h>

// List all OrbitOLEDInterface functions to mock
#define FFF_ORBITOLED_FAKES_LIST(FUNC) \
    FUNC(OLEDStringDraw)               \
    FUNC(OLEDInitialise)               \
    FUNC(OLEDClear)

DECLARE_FAKE_VOID_FUNC(OLEDStringDraw, const char*, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(OLEDInitialise);
DECLARE_FAKE_VOID_FUNC(OLEDClear);