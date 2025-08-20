//*****************************************************************************
//
// ADC_handler.c - interrupt-driven ADC interface that samples with AIN0
//
// Adapted from ADCdemo1.c by P.J. Bones (UCECE)
//
//*****************************************************************************
// Based on the 'convert' series from 2016
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "average.h"
#include "adc_hal.h"
#include "adc_handler.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define BUFFER_SIZE 10


//*****************************************************************************
// Static variables
//*****************************************************************************
static Average_t* averageADCBuffer;

//*****************************************************************************
//
// The interrupt handler for the for SysTick interrupt.
//
//*****************************************************************************
void pollADC(void)
{
    //
    // Initiate a conversion
    //
    adc_hal_start_conversion(1);
//    g_ulSampCnt++;
}


void intCallback(uint32_t adcValue)
{
    averageBufferAddValue(averageADCBuffer, adcValue);
}

//*****************************************************************************
// Initialisation functions for the ADC
//*****************************************************************************

void initADC (void)
{
    averageADCBuffer = averageBufferInit(BUFFER_SIZE);
    id_t tivaID = {1};
    adc_hal_register(tivaID, intCallback);
}  

uint32_t readADC() {
      return averageBufferContents(averageADCBuffer);
}

