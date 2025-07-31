/*
 * serial_interface.c
 *
 * Sends comma-separated values over serial to a plotter
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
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
#include "driverlib/uart.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/debug.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils/ustdlib.h"


#include "serial_interface.h"
#include "device_state.h"

//********************************************************
// Constants and static vars
//********************************************************

//---USB Serial comms: UART0, Rx:PA0 , Tx:PA1
#define BAUD_RATE 9600
#define UART_USB_BASE           UART0_BASE
#define UART_USB_PERIPH_UART    SYSCTL_PERIPH_UART0
#define UART_USB_PERIPH_GPIO    SYSCTL_PERIPH_GPIOA
#define UART_USB_GPIO_BASE      GPIO_PORTA_BASE
#define UART_USB_GPIO_PIN_RX    GPIO_PIN_0
#define UART_USB_GPIO_PIN_TX    GPIO_PIN_1
#define UART_USB_GPIO_PINS      UART_USB_GPIO_PIN_RX | UART_USB_GPIO_PIN_TX

#define JSON_BUFFER_SIZE 512
//--Circular Buffer



static char sendStr[MAX_SERIAL_STR_LEN + 1];


/*******************************************
 *      Forward Declarations
 *******************************************/
static char* getDisplayUnitsFromState(displayUnits_t displayUnits);
static char* getDistanceUnitsFromState(displayUnits_t distanceUnits);
static char* getDisplayModeFromState(displayMode_t displayMode);
static char* getOperatingModeFromState(bool debugMode);
static char* serialCreateDeviceStateJSON(deviceStateInfo_t* deviceState);

/*******************************************
 *      Global functions
 *******************************************/

// Init this library
void SerialInit (void)
{
    //
    // Enable GPIO port A which is used for UART0 pins.
    //
    SysCtlPeripheralEnable(UART_USB_PERIPH_UART);
    SysCtlPeripheralEnable(UART_USB_PERIPH_GPIO);
    //
    // Select the alternate (UART) function for these pins.
    //
    GPIOPinTypeUART(UART_USB_GPIO_BASE, UART_USB_GPIO_PINS);
    GPIOPinConfigure (GPIO_PA0_U0RX);
    GPIOPinConfigure (GPIO_PA1_U0TX);

    UARTConfigSetExpClk(UART_USB_BASE, SysCtlClockGet(), BAUD_RATE,
            UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
            UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART_USB_BASE);
    UARTEnable(UART_USB_BASE);
}



// Send a string over serial
void SerialSend (char *pucBuffer)
{
    // Loop while there are more characters to send.
    while(*pucBuffer)
    {
        // Write the next character to the UART Tx FIFO.
        UARTCharPut(UART_USB_BASE, *pucBuffer);
        pucBuffer++;
    }
}

// Plot four values over serial
void SerialPlot(int16_t value1, int16_t value2, int16_t value3, int16_t value4)
{
    usprintf(sendStr, "%d, %d, %d, %d\n", value1, value2, value3, value4);
    SerialSend(sendStr);
}



/*******************************************
 *      Private functions
 *******************************************/
static char* getDisplayUnitsFromState(displayUnits_t displayUnits)
{
    char* str;
    switch(displayUnits)
    {
        case (UNITS_SI):
            str = "steps\0";
            break;
        case(UNITS_ALTERNATE):
            str = "percentage\0";
            break;
        case(UNITS_NUM_TYPES):
            break; 
    }
    return str;
}

static char* getDistanceUnitsFromState(displayUnits_t distanceUnits)
{
    char* str;
    switch(distanceUnits)
    {
        case (UNITS_SI):
            str = "km\0";
            break;
        case(UNITS_ALTERNATE):
            str = "miles\0";
            break;
        case(UNITS_NUM_TYPES):
            break;
    }
    return str;
}


static char* getDisplayModeFromState(displayMode_t displayMode)
{
    char* str;
    switch(displayMode)
    {
        case (DISPLAY_STEPS):
            str = "Steps\0";
            break;
        case(DISPLAY_DISTANCE):
            str = "Distance\0";
            break;
        case(DISPLAY_SET_GOAL):
            str = "Goal Setting\0";
            break;
        case(DISPLAY_FLASH_MESSAGE):
            str = "Flash Message\0";
            break;
    }
    return str;
}

static char* getOperatingModeFromState(bool debugMode)
{
    char* str;
    switch(debugMode)
    {
        case (true):
            str = "Debug\0";
            break;
        case(false):
            str = "Operation\0";
            break;
    }
    return str;
}


// TODO make these the device state variables
static char* serialCreateDeviceStateJSON(deviceStateInfo_t* deviceState)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    char* stepUnitSetting = getDisplayUnitsFromState(deviceState->displayUnits); // TODO fix the display units name
    char* distanceUnitSetting = getDistanceUnitsFromState(deviceState->distanceUnits);
    char* currentScreenName = getDisplayModeFromState(deviceState->displayMode);
    char* currentModeName = getOperatingModeFromState(deviceState->debugMode);


    snprintf(jsonBuffer, sizeof(jsonBuffer),
        "{\n"
        "  \"stepCount\": %ul,\n"
        "  \"distanceTravelledKm\": %ul,\n"
        "  \"stepGoal\": %ul,\n"
        "  \"stepUnitSetting\": \"%s\",\n"
        "  \"distanceUnitSetting\": \"%s\",\n"
        "  \"currentScreenName\": \"%s\",\n"
        "  \"currentModeName\": \"%s\",\n"
        "  \"millisSinceLastReset\": %ull\n"
        "}",
        deviceState->stepsTaken,
        deviceState->distanceTravelledKm,
        deviceState->currentGoal,
        stepUnitSetting,
        distanceUnitSetting,
        currentScreenName,
        currentModeName,
        deviceState->millisSinceLastReset
    );

    return jsonBuffer;
}
