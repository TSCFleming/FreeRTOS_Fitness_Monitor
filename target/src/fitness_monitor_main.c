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
#include "semphr.h"

#include "serial_interface.h"
#include "display.h"
#include "user_input.h"
#include "device_state.h"
#include "step_logic.h"
#include "client_communication.h"

// Declare the task function implemented in device_state.c
extern void deviceStateManager_Task(void* args);

/**********************************************************
 * Constants and types
 **********************************************************/

#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_UPDATE_HZ 5 
#define RATE_SERIAL_HZ 100


typedef struct {
    deviceState_t*  deviceState;
} TaskArgs_t;

/**********************************************************
 * Function Definitions
 **********************************************************/

//TODO add LED blinking to assert failure
void vAssertCalled( const char * pcFile, unsigned long ulLine ) {
    (void)pcFile; // unused
    (void)ulLine; // unused
    

    for (;;)
    {
        static uint8_t on = 0;
        on ^= 1u;
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, on ? GPIO_PIN_1 : 0);
        // crude ~100 ms @ current system clock
        
    }
   }
   

   void userInputUpdateState_Task(void* args)
   {
       TaskArgs_t* ta = (TaskArgs_t*)args;
       deviceState_t* deviceState = ta->deviceState;

       const TickType_t period = pdMS_TO_TICKS(1000 / RATE_IO_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
           userInputUpdateState(deviceState);
           vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void updateStepLogic_Task(void* args)
   {
       TaskArgs_t* ta = (TaskArgs_t*)args;
       deviceState_t* deviceState = ta->deviceState;
   
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_ACCL_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
           updateStepLogic(deviceState, readCurrentTick());
           vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void displayUpdate_Task(void* args)
   {
       TaskArgs_t* ta = (TaskArgs_t*)args;
       deviceState_t* deviceState = ta->deviceState;
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_DISPLAY_UPDATE_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
            unsigned long currentTick = readCurrentTick();
            /* Use FreeRTOS tick rate instead of SysCtlClockGet() */
            uint16_t secondsElapsed = (uint16_t)((currentTick - deviceState->workoutStartTick) / configTICK_RATE_HZ);
            displayUpdate(deviceState, secondsElapsed);
            vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void pollClientCommunication_Task(void* args)
   {
       TaskArgs_t* ta = (TaskArgs_t*)args;
       deviceState_t* deviceState = ta->deviceState;
   
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_SERIAL_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
           pollClientCommunication(deviceState);
           vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   



/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1);

    static deviceState_t deviceState;

    // Device state
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    initDeviceState(&deviceState);
    // Init libs
    clockInit();
    displayInit();
    userInputInit();
    accelerometerInit();
    serialInit();

    static TaskArgs_t taskArgs;
    taskArgs.deviceState = &deviceState;

    xTaskCreate(&userInputUpdateState_Task, "userInputUpdateState", 256, &taskArgs, 2, NULL);
    xTaskCreate(&updateStepLogic_Task, "updateStepLogic", 256, &taskArgs, 3, NULL);
    xTaskCreate(&displayUpdate_Task, "displayUpdate", 256, &taskArgs, 1, NULL);
    xTaskCreate(&pollClientCommunication_Task, "pollClientCommunication", 256, &taskArgs, 2, NULL);

    // New: centralised device state manager (queue-based)
    xTaskCreate(&deviceStateManager_Task, "deviceStateManager", 256, &deviceState, 4, NULL);

    vTaskStartScheduler();
    return 0; // Should never reach here

}






