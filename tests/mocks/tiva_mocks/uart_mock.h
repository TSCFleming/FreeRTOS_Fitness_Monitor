#include "driverlib/uart.h"
#include "fff.h"

#define FFF_UART_FAKES_LIST(FUNC)        \
    FUNC(UARTCharPut)              \
    FUNC(UARTCharGet)              \
    FUNC(UARTCharGetNonBlocking)    \
    FUNC(UARTCharsAvail) \
    FUNC(UARTFIFOEnable)          \
    FUNC(UARTEnable)

DECLARE_FAKE_VOID_FUNC(UARTCharPut, (uint32_t ui32Base, unsigned char ucData));
DECLARE_FAKE_VALUE_FUNC(int32_t, UARTCharGet, (uint32_t ui32Base));
DECLARE_FAKE_VALUE_FUNC(int32_t, UARTCharGetNonBlocking, (uint32_t ui32Base));
DECLARE_FAKE_VALUE_FUNC(bool, UARTCharsAvail, (uint32_t ui32Base));
DECLARE_FAKE_VOID_FUNC(UARTFIFOEnable, (uint32_t ui32Base));
DECLARE_FAKE_VOID_FUNC(UARTEnable, (uint32_t ui32Base));

