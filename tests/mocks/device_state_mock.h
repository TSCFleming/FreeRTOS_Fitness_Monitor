#include "fff.h"
#include "device_state.h"

#define FFF_DEVICE_STATE_FAKES_LIST(FUNC) \
    FUNC(initDeviceState)               \

DECLARE_FAKE_VOID_FUNC(initDeviceState, deviceStateInfo_t*);
