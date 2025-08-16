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
#include "freeRTOS.h"
#include "task.h"


#include "serial_interface.h"

#include "display.h"
#include "user_input.h"
#include "device_state.h"
#include "step_logic.h"
#include "client_communication.h"

/**********************************************************
 * Constants and types
 **********************************************************/

#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_UPDATE_HZ 5 

#define RATE_SERIAL_HZ 100





typedef struct {
    deviceStateInfo_t  deviceState;
    unsigned long lastIoProcess;
    unsigned long lastAcclProcess;
    unsigned long lastDisplayProcess;
    unsigned long lastSerialProcess;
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
    unsigned long lastSerialProcess = loopArgs->lastSerialProcess;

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

        if (lastSerialProcess + RATE_SYSTICK_HZ/RATE_SERIAL_HZ < currentTick) {
            lastSerialProcess = currentTick;
            pollClientCommunication(&deviceState);
        }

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

        if (currentTick < lastSerialProcess) {
            lastSerialProcess = 0;
        }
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
    unsigned long lastSerialProcess = 0;


    // Device state
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    initDeviceState(&deviceState);

    // Init libs
    clockInit();
    displayInit();
    userInputInit();
    accelerometerInit();
    serialInit();



    SuperLoopArgs_t superLoopVars = {
        .deviceState = deviceState,
        .lastIoProcess = lastIoProcess,
        .lastAcclProcess = lastAcclProcess,
        .lastDisplayProcess = lastDisplayProcess,
        .lastSerialProcess = lastSerialProcess,
    };

    xTaskCreate(&superloop, "superloop", 1024, &superLoopVars, 1, NULL);
    vTaskStartScheduler();
    return 0; // Should never reach here

}






