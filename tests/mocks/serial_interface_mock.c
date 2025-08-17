#include "serial_interface_mock.h"

DEFINE_FAKE_VOID_FUNC(serialSendWithNewline, char *);
DEFINE_FAKE_VALUE_FUNC(char*, serialRecieveUntilNewline, char*, uint16_t);
DEFINE_FAKE_VOID_FUNC(serialInit);