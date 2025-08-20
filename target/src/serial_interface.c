/*
 * Project: ENCE464 Fitness monitor v2
 * File: serial_interface.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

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
#include "serial_interface.h"


/*******************************************
 *      Global functions
 *******************************************/

// Init this library
void serialInit (void)
{
    serial_hal_init(); // Initialize the serial hardware
}


// Send a string over serial with newline at end
void serialSendWithNewline (char *str)
{
    serial_hal_send(str); // Send the string
    serial_hal_send("\n"); // Send a newline character
}

char* serialRecieveUntilNewline(char* receiveStr, uint16_t maxLength)
{
   static char rxBuffer[MAX_SERIAL_STR_LEN];
    static uint16_t rxIndex = 0;

    // Read all available characters
    while (serial_hal_char_avail()) {
        char c = serial_hal_char_get();
        
        // Ignore carriage return
        if (c == '\r') continue;

        // End of command
        if (c == '\n') {
            rxBuffer[rxIndex] = '\0';
            // Copy to output
            strncpy(receiveStr, rxBuffer, maxLength);
            rxIndex = 0; // Reset for next command
            // receiveStr[rxIndex++] = '\0'; // Ensure null termination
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


