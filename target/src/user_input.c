/*
 * Project: ENCE464 Fitness monitor v2
 * File: user_input.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * Button_management.c
 *
 * Modifies the device's state according to the user's button and switch input
 *
 *  Created on: 31/03/2022
 *      Author: Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#include <stdint.h>
#include <stdbool.h>

#include "switches.h"
#include "user_input.h"
#include "display.h"
#include "device_state.h"
#include "adc_handler.h"
#include "clock.h"

//********************************************************
// Constants and static vars
//********************************************************
#ifdef UNIT_TEST
#define LONG_PRESS_CYCLES 0
#else
#define LONG_PRESS_CYCLES 150
#endif
#define STEP_GOAL_ROUNDING 100

//********************************************************
// Function Declarations
//********************************************************
static void checkScreenState(DeviceStateSnapshot_t deviceState);
static void checkDebugMode(DeviceStateSnapshot_t deviceState);
static void manualStepUpdate(DeviceStateSnapshot_t deviceState);
static void checkUnitChange(DeviceStateSnapshot_t deviceState);
static void checkGoalUpdate(DeviceStateSnapshot_t deviceState);
static void updateStepGoal(DeviceStateSnapshot_t deviceState);

//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void userInputInit(void)
{
    user_input_hal_init(); // Initialize the hardware state of the buttons and switches
}

static void checkScreenState(DeviceStateSnapshot_t deviceState)
{
    // Changing screens
    if (user_input_hal_selectPreviousScreen()) {
        uint8_t next = (deviceState.displayMode < DISPLAY_SET_GOAL) ? (deviceState.displayMode + 1) : DISPLAY_STEPS;
        deviceStatePostSetDisplayMode(next, 0);
    } else if (user_input_hal_selectNextScreen()) {
        uint8_t next = (deviceState.displayMode > 0) ? (deviceState.displayMode - 1) : DISPLAY_SET_GOAL;
        deviceStatePostSetDisplayMode(next, 0);
    }
}

static void checkDebugMode(DeviceStateSnapshot_t deviceState)
{
    // Enable/Disable test mode
    if (user_input_hal_selectDebugMode()) {
        deviceStatePostSetDebug(true, 0);
    } else {
        deviceStatePostSetDebug(false, 0);
    }
}

static void manualStepUpdate(DeviceStateSnapshot_t deviceState)
{
    // TEST MODE OPERATION
    if (user_input_hal_incrementStepsManually()) {
        deviceStatePostIncrementSteps(DEBUG_STEP_INCREMENT, 0);
    }

    if (user_input_hal_decrementStepsManually()) {
        uint32_t newCount = (deviceState.stepsTaken >= DEBUG_STEP_DECREMENT)
            ? (deviceState.stepsTaken - DEBUG_STEP_DECREMENT)
            : 0u;
        deviceStatePostSetSteps(newCount, 0);
    }
}

static void checkUnitChange(DeviceStateSnapshot_t deviceState)
{
    // Changing units
    if (user_input_hal_selectNewUnits()) {
        uint8_t newUnits = (deviceState.displayUnits == UNITS_SI) ? UNITS_ALTERNATE : UNITS_SI;
        deviceStatePostSetUnits(newUnits, 0);
    }
}

static void checkGoalUpdate(DeviceStateSnapshot_t deviceState)
{
    static uint16_t longPressCount = 0;
    static bool allowLongPress = true;
    // Resetting steps and updating goal with long and short presses
    if (user_input_hal_resetInputActive() && (deviceState.displayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
        longPressCount++;
        if ((longPressCount >= LONG_PRESS_CYCLES)) {
            // Reset workout via queue; keep local flags for now
            deviceStatePostResetWorkout(0);
            deviceState.goalReached = false;
            allowLongPress = false; // Protection against double-registering
            deviceStatePostSetFlashMessage("Reset!", 0);
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
            deviceStatePostSetResetTick(readCurrentTick(), 0);
        }
    } else {
        if ((deviceState.displayMode == DISPLAY_SET_GOAL) &&  user_input_hal_selectNewGoal()) {
            if (deviceState.newGoal > deviceState.stepsTaken) {
                deviceStatePostSetGoalReached(false, 0); // Reset goal reached flag
            }
            
            deviceStatePostSetGoal(deviceState.newGoal, 0);
            deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0);
            allowLongPress = false; // Protection against double-registering
        }
        longPressCount = 0;
    }

    if (user_input_hal_resetInputReleased()) {
        allowLongPress = true;
    }
}

static void updateStepGoal(DeviceStateSnapshot_t deviceState)
{
    // Set the new goal value, scaling to give the desired range
    uint32_t newGoal = readADC() * POT_SCALE_COEFF;
    newGoal = (newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING; // Round to the nearest 100 steps

    
    if (newGoal == 0) { // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
        newGoal = STEP_GOAL_ROUNDING;
    }
    
    // Post the new goal to the device state instead of modifying local snapshot
    deviceStatePostSetNewGoal(newGoal, 0);
}

//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void userInputUpdateState(void)
{
    user_input_hal_update_hardware(); // Update the hardware state of the buttons and switches
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) != pdPASS) {
        return; // Failed to get snapshot, skip this update
    }
    checkScreenState(snapshot);
    checkDebugMode(snapshot);
    updateStepGoal(snapshot);

    if (snapshot.debugMode) {
        manualStepUpdate(snapshot);
    } else {
        // NORMAL OPERATION
        checkUnitChange(snapshot);
        checkGoalUpdate(snapshot);
    }
}




