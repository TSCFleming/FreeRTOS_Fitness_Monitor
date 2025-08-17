#include "switches.h"
#include "fff.h"

#define FFF_SWITCH_FAKES_LIST(FUNC) \
    FUNC(initSwitch) \
    FUNC(updateSwitch) \
    FUNC(isSwitchUp)

DECLARE_FAKE_VOID_FUNC(initSwitch);
DECLARE_FAKE_VOID_FUNC(updateSwitch);
DECLARE_FAKE_VALUE_FUNC(bool, isSwitchUp);