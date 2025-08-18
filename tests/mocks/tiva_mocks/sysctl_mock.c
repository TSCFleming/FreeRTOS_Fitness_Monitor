#include "sysctl_mock.h"  

DEFINE_FAKE_VOID_FUNC(SysCtlPeripheralEnable, uint32_t);
DEFINE_FAKE_VALUE_FUNC(bool, SysCtlPeripheralReady, uint32_t);
DEFINE_FAKE_VALUE_FUNC(uint32_t, SysCtlClockGet);
DEFINE_FAKE_VOID_FUNC(SysCtlPeripheralReset, uint32_t);
DEFINE_FAKE_VOID_FUNC(SysCtlClockSet, uint32_t);
