/*
 * Project: ENCE464 Fitness monitor v2
 * File: display.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * display_manager.c
 *
 * Handles drawing to the device's screen, given its current state
 *
 *  Created on: 23/03/2022
 *      Author: Matthew Suter
 *
 *  FitnessThur9-1
 */


#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "stdio.h"

#include "display.h"
#include "device_state.h"
#include "FreeRTOS.h"
#include "clock.h"

uint8_t display_width = 0;

/*******************************************
 *      Local prototypes
 *******************************************/
static void displayLine(char* inStr, uint8_t row, textAlignment_t alignment);
static void displayValue(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting);
static void displayTime(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment);


/*******************************************
 *      Global functions
 *******************************************/
// Init the screen library
void displayInit(void)
{
    display_hal_init();
    display_width = display_hal_get_width();
}



// Update the display, called on a loop
void displayUpdate(uint32_t currentTick)
{
    static uint32_t flashTicksLeft = 0;
    static bool flashTicksInit = false;
    static displayMode_t savedPreviousMode = DISPLAY_STEPS;
    
    // Get atomic snapshot - NO MORE DIRECT READS
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) == pdFAIL) {
        return; // Failed to get snapshot, skip this update
    }

    uint16_t secondsElapsed = snapshot.workoutStarted ? (uint16_t)((currentTick - snapshot.workoutStartTick) / configTICK_RATE_HZ) : 0;
    // Flash message logic using snapshot
    if ((snapshot.displayMode == DISPLAY_FLASH_MESSAGE) && (!flashTicksInit)) {
        flashTicksInit = true;
        flashTicksLeft = FLASH_MESSAGE_TIME;
        savedPreviousMode = snapshot.previousDisplayMode; // Cache from snapshot
    }
    
    if (flashTicksInit) {
        if (flashTicksLeft > 0) {
            flashTicksLeft--;
        } else {
            flashTicksInit = false;
            deviceStatePostSetDisplayMode(savedPreviousMode, 0);
        }
    }
    
    char toDraw[display_width+1];
    uint32_t mTravelled = 0;
    
    switch (snapshot.displayMode) { // Use snapshot.displayMode
    case DISPLAY_STEPS:
        displayValue("", "kCal", snapshot.caloriesBurned / 1000, 0, ALIGN_CENTRE, false);

        if (snapshot.displayUnits == UNITS_SI) { // Use snapshot.displayUnits
            displayValue("", "steps", snapshot.stepsTaken, 1, ALIGN_CENTRE, false); // Use snapshot.stepsTaken
        } else {
            displayValue("", "% of goal", snapshot.stepsTaken * 100 / snapshot.currentGoal, 1, ALIGN_CENTRE, false);
        }
        displayTime("Time:", secondsElapsed, 2, ALIGN_CENTRE);
        break;
        
    case DISPLAY_DISTANCE:
        displayTime("Time:", secondsElapsed, 1, ALIGN_CENTRE);
        mTravelled = snapshot.stepsTaken * M_PER_STEP; // Use snapshot.stepsTaken

        uint16_t speed;
        if (secondsElapsed != 0) {
            speed = (mTravelled / secondsElapsed) * MS_TO_KMH;
        } else {
            speed = mTravelled * MS_TO_KMH;
        }

        if (snapshot.displayUnits == UNITS_SI) { // Use snapshot.displayUnits
            displayValue("Dist:", "km", mTravelled, 0, ALIGN_CENTRE, true);
            displayValue("Speed", "kph", speed, 2, ALIGN_CENTRE, false);
        } else {
            displayValue("Dist:", "mi", mTravelled * KM_TO_MILES, 0, ALIGN_CENTRE, true);
            displayValue("Speed", "mph", speed * KM_TO_MILES, 2, ALIGN_CENTRE, false);
        }
        break;
        
    case DISPLAY_SET_GOAL:
        displayLine("Set goal:", 0, ALIGN_CENTRE);
        displayValue("Current:", "", snapshot.currentGoal, 2, ALIGN_CENTRE, false); // Use snapshot.currentGoal

        uint16_t distance = snapshot.newGoal * M_PER_STEP; // Use snapshot.newGoal
        if (snapshot.displayUnits != UNITS_SI) { // Use snapshot.displayUnits
            distance = distance * KM_TO_MILES;
        }

        if (distance < 10*1000) {
            display_hal_snprintf(toDraw, display_width + 1, "%d stps/%d.%01d%s", 
                snapshot.newGoal, distance / 1000, (distance % 1000)/100, 
                snapshot.displayUnits == UNITS_SI ? "km" : "mi");
        } else {
            display_hal_snprintf(toDraw, display_width + 1, "%d stps/%d%s", 
                snapshot.newGoal, distance / 1000, 
                snapshot.displayUnits == UNITS_SI ? "km" : "mi");
        }
        displayLine(toDraw, 1, ALIGN_CENTRE);
        break;
        
    case DISPLAY_FLASH_MESSAGE:
        char* emptyLine = "                ";
        display_hal_draw_string(emptyLine, 0, 0);
        displayLine(snapshot.flashMessage, 1, ALIGN_CENTRE); // Use snapshot.flashMessage
        display_hal_draw_string(emptyLine, 0, 2);
        display_hal_draw_string(emptyLine, 0, 3);
        break;
        
    case DISPLAY_NUM_STATES:
        break;
    }
}


/*******************************************
 *      Local Functions
 *******************************************/
// Draw a line to the screen, with the specified alignment
static void displayLine(char* inStr, uint8_t row, textAlignment_t alignment)
{
    // Get the length of the string, but prevent it from being more than 16 chars long
    uint8_t inStrLength = 0;
    while (inStr[inStrLength] != '\0' && inStrLength < display_width) {
        inStrLength++;
    }

    // Create a 16-char long array to write to
    uint8_t i = 0;
    char toDraw[display_width+1]; // Must be one character longer to account for EOFs
    for (i = 0; i < display_width; i++) {
        toDraw[i] = ' ';
    }
    toDraw[display_width] = '\0'; // Set the last character to EOF

    // Set the starting position based on the alignment specified
    uint8_t startPos = 0;
    switch (alignment) {
    case ALIGN_LEFT:
        startPos = 0;
        break;
    case ALIGN_CENTRE:
        startPos = (display_width - inStrLength) /  2;
        break;
    case ALIGN_RIGHT:
        startPos = (display_width - inStrLength);
        break;
    }

    // Copy the string we were given onto the 16-char row
    for (i = 0; i < inStrLength; i++) {
        toDraw[i + startPos] = inStr[i];
    }

    display_hal_draw_string (toDraw, 0, row);
}



// Display a value, with a prefix and suffix
// Can optionally divide the value by 1000, to mimic floats without actually having to use them
static void displayValue(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting)
{
    char toDraw[display_width+1]; // Must be one character longer to account for EOFs

    if (thousandsFormatting) {
        // Print a number/1000 to 3dp, with decimal point and sign
        // Use a mega cool ternary operator to decide whether to use a minus sign
        display_hal_snprintf(toDraw, display_width + 1, "%s%c%d.%03d %s", prefix, value<0? '-':' ', abs(value / 1000), abs(value) % 1000, suffix);
    } else {
        display_hal_snprintf(toDraw, display_width + 1, "%s %d %s", prefix, value, suffix); // Can use %4d if we want uniform spacing
    }

    displayLine(toDraw, row, alignment);
}



// Display a given number of seconds, formatted as mm:ss or hh:mm:ss
static void displayTime(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment)
{
    char toDraw[display_width+1]; // Must be one character longer to account for EOFs
    uint16_t minutes = (time / TIME_UNIT_SCALE) % TIME_UNIT_SCALE;
    uint16_t seconds = time % TIME_UNIT_SCALE;
    uint16_t hours =   time / (TIME_UNIT_SCALE * TIME_UNIT_SCALE);

    if (hours == 0) {
        display_hal_snprintf(toDraw, display_width + 1, "%s %01d:%02d", prefix, minutes, seconds);
    } else {
        display_hal_snprintf(toDraw, display_width + 1, "%s %01d:%02d:%02d", prefix, hours, minutes, seconds);
    }

    displayLine(toDraw, row, alignment);
}
