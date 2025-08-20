#include "adc_handler.h"
#include "fff.h"

#define FFF_ADC_HANDLER_FAKES_LIST(FUNC) \
    FUNC(initADC) \
    FUNC(pollADC) \
    FUNC(readADC)

DECLARE_FAKE_VOID_FUNC(initADC);
DECLARE_FAKE_VOID_FUNC(pollADC);
DECLARE_FAKE_VALUE_FUNC(uint32_t, readADC);