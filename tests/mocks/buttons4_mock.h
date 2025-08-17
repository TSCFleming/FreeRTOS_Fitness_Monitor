#include "fff.h"
#include "buttons4.h"

#define FFF_BUTTONS4_FAKES_LIST(FUNC) \
    FUNC(initButtons) \
    FUNC(checkButton) \
    FUNC(updateButtons) \
    FUNC(isDown) 

DECLARE_FAKE_VOID_FUNC(initButtons);
DECLARE_FAKE_VALUE_FUNC(uint8_t, checkButton, uint8_t);
DECLARE_FAKE_VOID_FUNC(updateButtons);
DECLARE_FAKE_VALUE_FUNC(bool, isDown, uint8_t);