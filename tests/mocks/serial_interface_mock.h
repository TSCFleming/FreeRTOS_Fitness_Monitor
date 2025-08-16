#include "fff.h"
#include <stdint.h>

#define FFF_ADC_FAKES_LIST(FUNC)        \
    FUNC(serialSend) \
    FUNC(serialRecieve) \
    FUNC(serialInit) \

DECLARE_FAKE_VOID_FUNC(serialSend, char *);
DECLARE_FAKE_VALUE_FUNC(char*, serialRecieve, char*, uint16_t);
DECLARE_FAKE_VOID_FUNC(serialInit);