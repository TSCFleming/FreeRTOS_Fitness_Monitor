#include "uart_mock.h"

DEFINE_FAKE_VOID_FUNC(UARTCharPut, uint32_t ui32Base, unsigned char ucData);
DEFINE_FAKE_VALUE_FUNC(int32_t, UARTCharGet, uint32_t ui32Base);
DEFINE_FAKE_VALUE_FUNC(int32_t, UARTCharGetNonBlocking, uint32_t ui32Base);
DEFINE_FAKE_VALUE_FUNC(bool, UARTCharsAvail, uint32_t ui32Base);
DEFINE_FAKE_VOID_FUNC(UARTFIFOEnable, uint32_t ui32Base);
DEFINE_FAKE_VOID_FUNC(UARTEnable, uint32_t ui32Base);