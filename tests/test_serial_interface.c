#include "fff.h"
#include "unity.h"
#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/uart_mock.h"
#include "serial_interface.h"

DEFINE_FFF_GLOBALS;





void reset_fff(void)
{
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    
}
