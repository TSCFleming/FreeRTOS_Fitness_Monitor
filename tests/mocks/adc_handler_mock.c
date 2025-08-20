#include "adc_handler_mock.h"

DEFINE_FAKE_VOID_FUNC(initADC);
DEFINE_FAKE_VOID_FUNC(pollADC);
DEFINE_FAKE_VALUE_FUNC(uint32_t, readADC);

