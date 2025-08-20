/*
 * Project: ENCE464 Fitness monitor v2
 * File: fitness_monitor_main.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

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
#include "ADC_handler.h"
#include "clock.h"
#include "accelerometer.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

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
#define RATE_ACCL_HZ 100
#define RATE_DISPLAY_UPDATE_HZ 5 
#define RATE_SERIAL_HZ 100

// #define DEBUG 1


typedef struct {
} TaskArgs_t;

/**********************************************************
 * Function Definitions
 **********************************************************/


void vAssertCalled( const char * pcFile, unsigned long ulLine ) {
    (void)pcFile; // unused
    (void)ulLine; // unused
    

    for (;;)
    {
        GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
    }
   }
   

   void userInputUpdateState_Task(void* args)
   {
    //    TaskArgs_t* ta = (TaskArgs_t*)args;

       const TickType_t period = pdMS_TO_TICKS(1000 / RATE_IO_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
           userInputUpdateState();
           vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void updateStepLogic_Task(void* args)
   {
    //    TaskArgs_t* ta = (TaskArgs_t*)args;
   
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_ACCL_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
           updateStepLogic();
           vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void displayUpdate_Task(void* args)
   {
    //    TaskArgs_t* ta = (TaskArgs_t*)args;
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_DISPLAY_UPDATE_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();
   
       for (;;) {
            /* Use FreeRTOS tick rate instead of SysCtlClockGet() */
           
            displayUpdate(readCurrentTick());
            vTaskDelayUntil(&xLastWakeTime, period);
       }
   }
   
   void pollClientCommunication_Task(void* args)
   {
    //    TaskArgs_t* ta = (TaskArgs_t*)args;
   
       const TickType_t period = pdMS_TO_TICKS(1000 /RATE_SERIAL_HZ);
       TickType_t xLastWakeTime = xTaskGetTickCount();

   
       for (;;) {
           pollClientCommunication();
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


    // Device state
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    initDeviceState();
    // Init libs
    clockInit();
    displayInit();
    userInputInit();
    accelerometerInit();
    serialInit();

    static TaskArgs_t taskArgs;
    configASSERT(xTaskCreate(&userInputUpdateState_Task, "userInputUpdateState", 128, &taskArgs, 2, NULL) == pdPASS);
    configASSERT(xTaskCreate(&updateStepLogic_Task, "updateStepLogic", 128, &taskArgs, 3, NULL) == pdPASS);
    configASSERT(xTaskCreate(&displayUpdate_Task, "displayUpdate", 128, &taskArgs, 1, NULL) == pdPASS);
    configASSERT(xTaskCreate(&deviceStateManager_Task, "deviceStateManager", 128, &taskArgs, 4, NULL) == pdPASS);

    configASSERT(xTaskCreate(&pollClientCommunication_Task, "pollClientCommunication", 512, &taskArgs, 2, NULL) == pdPASS);


    vTaskStartScheduler();
    return 0; 
}






