#include "fff.h"
#include <stdint.h>

#define FFF_SERIAL_INTERFACES_FAKES_LIST(FUNC)        \
    FUNC(serialSendWithNewline) \
    FUNC(serialRecieveUntilNewline) \
    FUNC(serialInit) \

DECLARE_FAKE_VOID_FUNC(serialSendWithNewline, char *);
DECLARE_FAKE_VALUE_FUNC(char*, serialRecieveUntilNewline, char*, uint16_t);
DECLARE_FAKE_VOID_FUNC(serialInit);