/*
 * Step_Counter_Main.c
 *
 *  Created on: 23/03/2022
 *      Authors: Matthew Suter, Daniel Rabbidge, Timothy Preston-Marshall
 *
 *  Main code for the ENCE361 step counter project
 *
 *  FitnessThur9-1
 */

// Comment this out to disable serial plotting
// #define SERIAL_PLOTTING_ENABLED


#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/debug.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils/ustdlib.h"
#include "math.h"
#include "ADC_read.h"
#include "clock.h"
#include "accelerometer.h"
#include "freeFreeRTOS.h"
#include "task.h"


#ifdef SERIAL_PLOTTING_ENABLED
#include "serial_sender.h"
#endif //SERIAL_PLOTTING_ENABLED

#include "display.h"
#include "user_input.h"
#include "device_state.h"
#include "step_logic.h"

/**********************************************************
 * Constants and types
 **********************************************************/

#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_UPDATE_HZ 5 

#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_HZ 100
#endif // SERIAL_PLOTTING_ENABLED


#define TARGET_DISTANCE_DEFAULT 1000


typedef struct {
    deviceStateInfo_t  deviceState;
    unsigned long lastIoProcess;
    unsigned long lastAcclProcess;
    unsigned long lastDisplayProcess;
#ifdef SERIAL_PLOTTING_ENABLED
    unsigned long* lastSerialProcess;
#endif
} SuperLoopArgs_t;

/**********************************************************
 * Function Definitions
 **********************************************************/

//TODO add LED blinking to assert failure
void vAssertCalled( const char * pcFile, unsigned long ulLine ) {
    (void)pcFile; // unused
    (void)ulLine; // unused
    while (true);
   }
   

void superloop(void* args) {
    // Variable declarations
    SuperLoopArgs_t* loopArgs = (SuperLoopArgs_t*) args;
    deviceStateInfo_t deviceState = loopArgs->deviceState;
    unsigned long lastIoProcess = loopArgs->lastIoProcess;
    unsigned long lastAcclProcess = loopArgs->lastAcclProcess;
    unsigned long lastDisplayProcess = loopArgs->lastDisplayProcess;
    #ifdef SERIAL_PLOTTING_ENABLED
    unsigned long* lastSerialProcess = loopArgs->lastSerialProcess;
    #endif

while(1) {
    unsigned long currentTick = readCurrentTick();

        // Poll the buttons and potentiometer
        if (lastIoProcess + RATE_SYSTICK_HZ/RATE_IO_HZ < currentTick) {
            lastIoProcess = currentTick;
            userInputUpdateState(&deviceState);
        }

        // Read and process the accelerometer
        if (lastAcclProcess + RATE_SYSTICK_HZ/RATE_ACCL_HZ < currentTick) {
            lastAcclProcess = currentTick;
            updateStepLogic(&deviceState, currentTick);
        }

        // Write to the display
        if (lastDisplayProcess + RATE_SYSTICK_HZ/RATE_DISPLAY_UPDATE_HZ < currentTick) {
            lastDisplayProcess = currentTick;
            uint16_t secondsElapsed = (currentTick - deviceState.workoutStartTick)/RATE_SYSTICK_HZ;
            displayUpdate(deviceState, secondsElapsed);
        }

        // Send to USB via serial
        #ifdef SERIAL_PLOTTING_ENABLED
        if (lastSerialProcess + RATE_SYSTICK_HZ/RATE_SERIAL_PLOT_HZ < currentTick) {
            lastSerialProcess = currentTick;

            SerialPlot(deviceState.stepsTaken, mean.x, mean.y, mean.z);
        }
        #endif // SERIAL_PLOTTING_ENABLED



        // Protection in the unlikely case the device is left running for long enough for the system tick counter to overflow
        // This prevents the last process ticks from being 'in the future', which would prevent the update functions from being called,
        // rendering the device inoperable.
        // This would take ~49 days, but is not impossible if the user forgets to turn it off before they put it away (assuming th battery lasts that long)
        if (currentTick < lastIoProcess) {
            lastIoProcess = 0;
        }

        if (currentTick < lastAcclProcess) {
            lastAcclProcess = 0;
        }

        if (currentTick < lastDisplayProcess) {
            lastDisplayProcess = 0;
        }

        #ifdef SERIAL_PLOTTING_ENABLED
        if (currentTick < lastSerialProcess) {
            lastSerialProcess = 0;
        }
        #endif // SERIAL_PLOTTING_ENABLED
    }
}
   

/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    deviceStateInfo_t deviceState;
    unsigned long lastIoProcess= 0;
    unsigned long lastAcclProcess = 0;
    unsigned long lastDisplayProcess = 0;

    #ifdef SERIAL_PLOTTING_ENABLED
    unsigned long lastSerialProcess = 0;
    #endif // SERIAL_PLOTTING_ENABLED


    // Device state
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    deviceState.displayMode = DISPLAY_STEPS;
    deviceState.stepsTaken = 0;
    deviceState.currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState.debugMode = false;
    deviceState.displayUnits= UNITS_SI;
    deviceState.workoutStartTick = 0;
    deviceState.flashTicksLeft = 0;
    deviceState.flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));

    // Init libs
    clockInit();
    displayInit();
    userInputInit();
    accelerometerInit();


    #ifdef SERIAL_PLOTTING_ENABLED
    SerialInit ();
    #endif // SERIAL_PLOTTING_ENABLED


    SuperLoopArgs_t superLoopVars = {
        .deviceState = deviceState,
        .lastIoProcess = lastIoProcess,
        .lastAcclProcess = lastAcclProcess,
        .lastDisplayProcess = lastDisplayProcess,
    #ifdef SERIAL_PLOTTING_ENABLED
        .lastSerialProcess = &lastSerialProcess,
    #endif
    };

    xTaskCreate(&superloop, "superloop", 512, &superLoopVars, 1, NULL);
    vTaskStartScheduler();
    return 0; // Should never reach here

}






