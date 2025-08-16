#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(Average_t*, averageBufferInit, uint8_t);
DEFINE_FAKE_VOID_FUNC(averageBufferAddValue, Average_t*, int16_t);
DEFINE_FAKE_VALUE_FUNC(int16_t, averageBufferContents, Average_t*);
DEFINE_FAKE_VOID_FUNC(averageBufferFree, Average_t*);
