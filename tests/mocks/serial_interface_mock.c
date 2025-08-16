#include "serial_interface_mock.h"

DEFINE_FAKE_VOID_FUNC(serialSend, char *);
DEFINE_FAKE_VALUE_FUNC(char*, serialRecieve, char*, uint16_t);
DEFINE_FAKE_VOID_FUNC(serialInit);