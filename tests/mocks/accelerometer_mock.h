#include "accelerometer.h"
#include "fff.h"


#define FFF_ACCELEROMETER_FAKES_LIST(FUNC) \
    FUNC(accelerometerInit) \
    FUNC(accelerometerGet) \
    FUNC(accelerometer_convert_to_mg)

DECLARE_FAKE_VOID_FUNC(accelerometerInit);
DECLARE_FAKE_VALUE_FUNC(vector3_t, accelerometerGet);
DECLARE_FAKE_VALUE_FUNC(float, accelerometer_convert_to_mg, float);