/*
 * Project: ENCE464 Fitness monitor v2
 * File: clock.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef CLOCK_H_
#define CLOCK_H_

#include "clock_hal.h"
#define RATE_SYSTICK_HZ 1000
extern unsigned long ticksElapsed; // Incremented once every system tick. Must be read with SysTickIntHandler(), or you can get garbled data!


void SysTickIntHandler (void);
void clockInit (void);

unsigned long readCurrentTick(void); // Read the current systick value, without mangling the data 


#endif /* CLOCK_H_ */