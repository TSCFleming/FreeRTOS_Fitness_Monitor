#include "buttons4_mock.h"

DEFINE_FAKE_VOID_FUNC(initButtons);
DEFINE_FAKE_VALUE_FUNC(uint8_t, checkButton, uint8_t);
DEFINE_FAKE_VOID_FUNC(updateButtons);
DEFINE_FAKE_VALUE_FUNC(bool, isDown, uint8_t);