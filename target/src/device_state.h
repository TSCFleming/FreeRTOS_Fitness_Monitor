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

// Add snapshot structure for race-free reads
typedef struct {
    displayMode_t displayMode;
    uint32_t stepsTaken;
    uint32_t currentGoal;
    bool debugMode;
    displayUnits_t displayUnits;
    displayUnits_t distanceUnits;
    unsigned long workoutStartTick;
    unsigned long resetTick;
    char* flashMessage;
    bool goalReached;
    uint32_t newGoal;
    displayMode_t previousDisplayMode;
    uint32_t distanceTravelledKm;
    bool workoutStarted;
    uint32_t caloriesBurned; // New field for calories burned
} DeviceStateSnapshot_t;


BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait);
BaseType_t deviceStatePostIncrementSteps(uint32_t delta, TickType_t ticksToWait);
BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait);
BaseType_t deviceStatePostResetWorkout(TickType_t ticksToWait);
BaseType_t deviceStatePostSetGoal(uint32_t goal, TickType_t ticksToWait);
BaseType_t deviceStatePostSetUnits(uint8_t units, TickType_t ticksToWait);
BaseType_t deviceStatePostSetDebug(bool debug, TickType_t ticksToWait);
BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait);
BaseType_t deviceStatePostClearFlashMessage(TickType_t ticksToWait);
BaseType_t deviceStateRequestSnapshot(DeviceStateSnapshot_t* snapshot, TickType_t ticksToWait);
BaseType_t deviceStatePostSetGoalReached(bool reached, TickType_t ticksToWait);
BaseType_t deviceStatePostSetWorkoutStartTick(unsigned long tick, TickType_t ticksToWait);
BaseType_t deviceStatePostSetNewGoal(uint32_t newGoal, TickType_t ticksToWait);
BaseType_t deviceStatePostWorkoutStarted(bool started, TickType_t ticksToWait);
BaseType_t deviceStatePostSetResetTick(unsigned long tick, TickType_t ticksToWait);
BaseType_t deviceStatePostSetCaloriesBurned(uint32_t calories, TickType_t ticksToWait);

void initDeviceState(void);
void deviceStateManager_Task(void* args);

#endif /* DEVICE_STATE_H_ */
