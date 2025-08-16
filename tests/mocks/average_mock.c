#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(average_t*, averageBufferInit, uint8_t);
DEFINE_FAKE_VOID_FUNC(averageBufferAddValue, average_t*, int16_t);
DEFINE_FAKE_VALUE_FUNC(int16_t, averageBufferContents, average_t*);
DEFINE_FAKE_VOID_FUNC(averageBufferFree, average_t*);
