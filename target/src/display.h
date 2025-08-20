/*
 * Project: ENCE464 Fitness monitor v2
 * File: display.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * display_manager.h
 *
 * Handles drawing to the device's screen, given its current state
 *
 *  Created on: 23/03/2022
 *      Author: Matthew Suter
 *
 *  FitnessThur9-1
 */

#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

#include "device_state.h"
#include "display_hal.h"

//********************************************************
// Constants and static vars
//********************************************************

#define KM_TO_MILES 62/100 // Multiply by 0.6215 to convert, this should be good enough
#define MS_TO_KMH 36/10
#define TIME_UNIT_SCALE 60
#define FLASH_MESSAGE_TIME 3/2 // seconds



typedef enum {
    ALIGN_LEFT,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;


void displayInit(void); // Initalize the display
void displayUpdate(uint32_t currentTick); // Update the display, called on a loop


#endif /* DISPLAY_MANAGER_H_ */
