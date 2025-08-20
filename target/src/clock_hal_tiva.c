/*
 * Project: ENCE464 Fitness monitor v2
 * File: clock_hal_tiva.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include "clock_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"

void clock_hal_clockInit(void)
{
    // Set the clock rate to 20 MHz
    SysCtlClockSet (SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);
}