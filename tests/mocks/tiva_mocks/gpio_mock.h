#include <stdint.h>
#include <stdbool.h>
#include "driverlib/gpio.h"
#include "fff.h"


#define FFF_GPIO_FAKES_LIST(FUNC)        \
    FUNC(GPIOPinTypeUART)              \
    FUNC(GPIOPinConfigure) \
    FUNC(GPIOPinTypeI2C) \
    FUNC(GPIOPinTypeI2CSCL) \
    FUNC(GPIOPinTypeGPIOInput)


DECLARE_FAKE_VOID_FUNC(GPIOPinTypeUART, uint32_t, uint8_t);
DECLARE_FAKE_VOID_FUNC(GPIOPinConfigure, uint32_t);
DECLARE_FAKE_VOID_FUNC(GPIOPinTypeI2C, uint32_t, uint8_t);
DECLARE_FAKE_VOID_FUNC(GPIOPinTypeI2CSCL, uint32_t, uint8_t);
DECLARE_FAKE_VOID_FUNC(GPIOPinTypeGPIOInput, uint32_t, uint8_t);
