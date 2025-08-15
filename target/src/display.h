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

//********************************************************
// Constants and static vars
//********************************************************

#define KM_TO_MILES 62/100 // Multiply by 0.6215 to convert, this should be good enough
#define MS_TO_KMH 36/10
#define TIME_UNIT_SCALE 60
#define FLASH_MESSAGE_TIME 3/2 // seconds
#define DISPLAY_WIDTH 16

typedef enum {
    ALIGN_LEFT,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;


void displayInit(void); // Initalize the display
void displayUpdate(deviceStateInfo_t deviceState, uint16_t secondsElapsed); // Update the display, given the device's state and the length of the current workout
void flashMessage(char* toShow, deviceStateInfo_t* deviceState, uint16_t flashMessageDurationSeconds);


#endif /* DISPLAY_MANAGER_H_ */
