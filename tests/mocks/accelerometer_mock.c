#include "accelerometer_mock.h"

DEFINE_FAKE_VOID_FUNC(accelerometerInit);
DEFINE_FAKE_VALUE_FUNC(vector3_t, accelerometerGet);