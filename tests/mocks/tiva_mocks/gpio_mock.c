#include "gpio_mock.h"

DEFINE_FAKE_VOID_FUNC(GPIOPinTypeUART, uint32_t, uint8_t);
DEFINE_FAKE_VOID_FUNC(GPIOPinConfigure, uint32_t);
DEFINE_FAKE_VOID_FUNC(GPIOPinTypeI2C, uint32_t, uint8_t);
DEFINE_FAKE_VOID_FUNC(GPIOPinTypeI2CSCL, uint32_t, uint8_t);
DEFINE_FAKE_VOID_FUNC(GPIOPinTypeGPIOInput, uint32_t, uint8_t);
