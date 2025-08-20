#include "accelerometer_mock.h"

DEFINE_FAKE_VOID_FUNC(accelerometerInit);
DEFINE_FAKE_VALUE_FUNC(vector3_t, accelerometerGet);
DEFINE_FAKE_VALUE_FUNC(float, accelerometer_convert_to_mg, float);