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
#include <string.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"

#include "serial_interface.h"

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

#ifdef UNIT_TEST
#ifndef GPIO_PA0_U0RX
#define GPIO_PA0_U0RX 0
#endif
#ifndef GPIO_PA1_U0TX
#define GPIO_PA1_U0TX 1
#endif
#endif

/*******************************************
 *      Global functions
 *******************************************/

// Init this library
void serialInit (void)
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




// Send a string over serial with newline at end
void serialSendWithNewline (char *pucBuffer)
{
    // Loop while there are more characters to send.
    while(*pucBuffer)
    {
        // Write the next character to the UART Tx FIFO.
        UARTCharPut(UART_USB_BASE, *pucBuffer);
        pucBuffer++;
    }
    UARTCharPut(UART_USB_BASE, '\n'); // Add a newline at the end
}

char* serialRecieveUntilNewline(char* receiveStr, uint16_t maxLength)
{
    static char rxBuffer[MAX_SERIAL_STR_LEN];
    static uint16_t rxIndex = 0;

    // Read all available characters
    while (UARTCharsAvail(UART_USB_BASE)) {
        char c = UARTCharGetNonBlocking(UART_USB_BASE);
        
        // Ignore carriage return
        if (c == '\r') continue;

        // End of command
        if (c == '\n') {
            rxBuffer[rxIndex] = '\0';
            // Copy to output
            strncpy(receiveStr, rxBuffer, maxLength);
            rxIndex = 0; // Reset for next command
            return receiveStr;
        }

        // Store character if buffer has space
        if (rxIndex < MAX_SERIAL_STR_LEN - 1) {
            rxBuffer[rxIndex++] = c;
        }
    }

    // No complete command yet
    return NULL;
}


