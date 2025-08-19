#include "accelerometer.h"
#include "fff.h"

#define FFF_ACCELEROMETER_FAKES_LIST(FUNC) \
    FUNC(accelerometerInit) \
    FUNC(accelerometerGet) 

DECLARE_FAKE_VOID_FUNC(accelerometerInit);
DECLARE_FAKE_VALUE_FUNC(vector3_t, accelerometerGet);