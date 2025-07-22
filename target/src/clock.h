#ifndef CLOCK_H_
#define CLOCK_H_

#define RATE_SYSTICK_HZ 1000
extern unsigned long ticksElapsed; // Incremented once every system tick. Must be read with SysTickIntHandler(), or you can get garbled data!


void SysTickIntHandler (void);
void clockInit (void);

unsigned long readCurrentTick(void); // Read the current systick value, without mangling the data 


#endif /* CLOCK_H_ */