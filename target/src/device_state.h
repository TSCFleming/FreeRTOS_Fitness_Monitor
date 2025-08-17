/*
 * display_manager.h
 *
 *  Created on: 10/04/2022
 *      Author: Matthew Suter, Tim Preston-Marshall, Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#ifndef DEVICE_STATE_H_
#define DEVICE_STATE_H_

#include <stdint.h>
#include <stdbool.h>

#include "FreeRTOS.h"




#define M_PER_STEP 9/10
#define MAX_STR_LEN 16

#define DEBUG_STEP_INCREMENT 100
#define DEBUG_STEP_DECREMENT 500



typedef enum {
    DISPLAY_STEPS = 0,
    DISPLAY_DISTANCE,
    DISPLAY_SET_GOAL,
    DISPLAY_FLASH_MESSAGE,
    DISPLAY_NUM_STATES, // Automatically enumerates to the number of display states there can be
} displayMode_t;


// TODO: make seperate enumeration for distance travelled mode in display
typedef enum {
    UNITS_SI = 0,       // Steps/km
    UNITS_ALTERNATE,    // Percent/miles
    UNITS_NUM_TYPES,
} displayUnits_t;

typedef struct {
    uint32_t stepsTaken;
    uint32_t distanceTravelledKm;
    uint32_t currentGoal;       // Goal the user is aiming for
    uint32_t newGoal;           // Value from the potentiometer, processed to give a new goal
    
    bool debugModeSerial;
    bool goalReached;
    bool debugMode;             // Is enable/disable debug functionality
    displayMode_t displayMode;
    displayUnits_t displayUnits;
    displayUnits_t distanceUnits;
    uint32_t millisSinceLastReset;
    unsigned long workoutStartTick;
    displayMode_t previousDisplayMode;
    // For displaying temporary     messages over the top of everything else
    char *flashMessage;

} deviceState_t;

// Simple, private message API for future queue-based updates
typedef enum {
    DEVICE_STATE_MSG_SET_DISPLAY_MODE,
    DEVICE_STATE_MSG_INCREMENT_STEPS,
    DEVICE_STATE_MSG_SET_STEPS,
    DEVICE_STATE_MSG_RESET_WORKOUT,
    DEVICE_STATE_MSG_SET_GOAL,
    DEVICE_STATE_MSG_SET_UNITS,          // applies to displayUnits and/or distanceUnits
    DEVICE_STATE_MSG_SET_DEBUG,
    DEVICE_STATE_MSG_SET_FLASH_MESSAGE,
    DEVICE_STATE_MSG_CLEAR_FLASH_MESSAGE
} DeviceStateMsgType_t;

typedef struct {
    DeviceStateMsgType_t type;
    union {
        uint8_t  displayMode;   // enum backing type
        uint32_t stepDelta;
        uint32_t stepCount;
        uint32_t newGoal;
        uint8_t  units;         // enum backing type
        bool     debug;
        const char* flashMessage;
    } data;
} DeviceStateMsg_t;


BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait);
BaseType_t deviceStatePostIncrementSteps(uint32_t delta, TickType_t ticksToWait);
BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait);
BaseType_t deviceStatePostResetWorkout(TickType_t ticksToWait);
BaseType_t deviceStatePostSetGoal(uint32_t goal, TickType_t ticksToWait);
BaseType_t deviceStatePostSetUnits(uint8_t units, TickType_t ticksToWait);
BaseType_t deviceStatePostSetDebug(bool debug, TickType_t ticksToWait);
BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait);
BaseType_t deviceStatePostClearFlashMessage(TickType_t ticksToWait);
BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait);

void initDeviceState(deviceState_t* deviceState);

#endif /* DEVICE_STATE_H_ */
