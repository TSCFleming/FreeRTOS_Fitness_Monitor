#ifndef ADC_HANDLER_H_
#define ADC_HANDLER_H_

#include <stdint.h>

//*****************************************************************************
//
// The handler for the ADC conversion complete interrupt.
//
//*****************************************************************************

void initADC (void);
void pollADC(void);         // Called periodically at high frequency
uint32_t readADC(void);     // Call to read the stored reading

#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

#endif //ADC_HANDLER_H_
