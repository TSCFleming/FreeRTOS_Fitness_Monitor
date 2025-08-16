#include "display_mock.h"

DEFINE_FAKE_VOID_FUNC(displayInit);
DEFINE_FAKE_VOID_FUNC(displayUpdate, deviceStateInfo_t, uint16_t);
DEFINE_FAKE_VOID_FUNC(flashMessage, char*, deviceStateInfo_t*, uint16_t);