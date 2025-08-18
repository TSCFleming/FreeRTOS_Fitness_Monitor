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
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/tm4c123gh6pm.h"

#include "device_state.h"
#include "buttons4.h"
#include "user_input.h"
#include "switches.h"
#include "display.h"
#include "ADC_read.h"
#include "clock.h"
#include "FreeRTOS.h"

//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 150
#define STEP_GOAL_ROUNDING 100

static uint16_t longPressCount = 0;
static bool allowLongPress = true;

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
    initButtons();
    initSwitch();
    initADC();
}

static void checkScreenState(DeviceStateSnapshot_t deviceState)
{
    // Changing screens
    if (checkButton(LEFT) == PUSHED) {
        uint8_t next = (deviceState.displayMode < DISPLAY_SET_GOAL) ? (deviceState.displayMode + 1) : DISPLAY_STEPS;
        deviceStatePostSetDisplayMode(next, 0);
    } else if (checkButton(RIGHT) == PUSHED) {
        uint8_t next = (deviceState.displayMode > 0) ? (deviceState.displayMode - 1) : DISPLAY_SET_GOAL;
        deviceStatePostSetDisplayMode(next, 0);
    }
}

static void checkDebugMode(DeviceStateSnapshot_t deviceState)
{
    // Enable/Disable test mode
    if (isSwitchUp()) {
        deviceStatePostSetDebug(true, 0);
    } else if (!deviceState.debugModeSerial) {
        deviceStatePostSetDebug(false, 0);
    }
}

static void manualStepUpdate(DeviceStateSnapshot_t deviceState)
{
    // TEST MODE OPERATION
    if (checkButton(UP) == PUSHED) {
        deviceStatePostIncrementSteps(DEBUG_STEP_INCREMENT, 0);
    }

    if (checkButton(DOWN) == PUSHED) {
        uint32_t newCount = (deviceState.stepsTaken >= DEBUG_STEP_DECREMENT)
            ? (deviceState.stepsTaken - DEBUG_STEP_DECREMENT)
            : 0u;
        deviceStatePostSetSteps(newCount, 0);
    }
}

static void checkUnitChange(DeviceStateSnapshot_t deviceState)
{
    // Changing units
    if (checkButton(UP) == PUSHED) {
        uint8_t newUnits = (deviceState.displayUnits == UNITS_SI) ? UNITS_ALTERNATE : UNITS_SI;
        deviceStatePostSetUnits(newUnits, 0);
    }
}

static void checkGoalUpdate(DeviceStateSnapshot_t deviceState)
{
    // Resetting steps and updating goal with long and short presses
    if ((isDown(DOWN) == true) && (deviceState.displayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
        longPressCount++;
        if ((longPressCount >= LONG_PRESS_CYCLES)) {
            // Reset workout via queue; keep local flags for now
            deviceStatePostResetWorkout(0);
            deviceState.goalReached = false;

            // Preserve previous screen locally, then request flash message + screen
            if (deviceState.displayMode != DISPLAY_FLASH_MESSAGE) {
                deviceState.previousDisplayMode = deviceState.displayMode;
            }
            allowLongPress = false; // Protection against double-registering
            deviceStatePostSetFlashMessage("Reset!", 0);
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
            deviceStatePostSetResetTick(readCurrentTick(), 0);
        }
    } else {
        if ((deviceState.displayMode == DISPLAY_SET_GOAL) && checkButton(DOWN) == PUSHED) {
            if (deviceState.newGoal > deviceState.stepsTaken) {
                deviceStatePostSetGoalReached(false, 0); // Reset goal reached flag
            }
            
            deviceStatePostSetGoal(deviceState.newGoal, 0);
            deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0);
            allowLongPress = false; // Protection against double-registering
        }
        longPressCount = 0;
    }

    if (checkButton(DOWN) == RELEASED) {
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
    updateButtons();
    updateSwitch();
    pollADC();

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




