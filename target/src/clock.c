#include "clock_hal.h"
#include "clock.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "FreeRTOS.h"
#include "task.h"


/***********************************************************
 * Initialisation functions
 ***********************************************************/



void clockInit (void)
{
    // Set the clock rate to 20 MHz
    clock_hal_clockInit();
}


/***********************************************************
 * Helper functions
 ***********************************************************/
// Read the current systick value, without mangling the data
unsigned long readCurrentTick(void)
{
    return xTaskGetTickCount();
}