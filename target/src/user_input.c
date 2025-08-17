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
#include "buttons4.h"
#include "user_input.h"
#include "switches.h"
#include "display.h"
#include "ADC_read.h"
#include "freeRTOS.h"

// Queue post API (implemented in device_state.c)
BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait);
BaseType_t deviceStatePostSetUnits(uint8_t units, TickType_t ticksToWait);
BaseType_t deviceStatePostIncrementSteps(uint32_t delta, TickType_t ticksToWait);
BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait);
BaseType_t deviceStatePostResetWorkout(TickType_t ticksToWait);
BaseType_t deviceStatePostSetGoal(uint32_t goal, TickType_t ticksToWait);
BaseType_t deviceStatePostSetDebug(bool debug, TickType_t ticksToWait);
BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait);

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
static void checkScreenState(deviceState_t* deviceState);
static void checkDebugMode(deviceState_t* deviceState);
static void manualStepUpdate(deviceState_t* deviceState);
static void checkUnitChange(deviceState_t* deviceState);
static void checkGoalUpdate(deviceState_t* deviceState);
static void updateStepGoal(deviceState_t* deviceState);

//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void userInputInit(void)
{
    initButtons();
    initSwitch();
    initADC();
}

static void checkScreenState(deviceState_t* deviceState)
{
    // Changing screens
    if (checkButton(LEFT) == PUSHED) {
        uint8_t next = (deviceState->displayMode < DISPLAY_SET_GOAL) ? (deviceState->displayMode + 1) : DISPLAY_STEPS;
        deviceStatePostSetDisplayMode(next, 0);
    } else if (checkButton(RIGHT) == PUSHED) {
        uint8_t next = (deviceState->displayMode > 0) ? (deviceState->displayMode - 1) : DISPLAY_SET_GOAL;
        deviceStatePostSetDisplayMode(next, 0);
    }
}

static void checkDebugMode(deviceState_t* deviceState)
{
    // Enable/Disable test mode
    if (isSwitchUp()) {
        deviceStatePostSetDebug(true, 0);
    } else if (!deviceState->debugModeSerial) {
        deviceStatePostSetDebug(false, 0);
    }
}

static void manualStepUpdate(deviceState_t* deviceState)
{
    // TEST MODE OPERATION
    if (checkButton(UP) == PUSHED) {
        deviceStatePostIncrementSteps(DEBUG_STEP_INCREMENT, 0);
    }

    if (checkButton(DOWN) == PUSHED) {
        uint32_t newCount = (deviceState->stepsTaken >= DEBUG_STEP_DECREMENT)
            ? (deviceState->stepsTaken - DEBUG_STEP_DECREMENT)
            : 0u;
        deviceStatePostSetSteps(newCount, 0);
    }
}

static void checkUnitChange(deviceState_t* deviceState)
{
    // Changing units
    if (checkButton(UP) == PUSHED) {
        uint8_t newUnits = (deviceState->displayUnits == UNITS_SI) ? UNITS_ALTERNATE : UNITS_SI;
        deviceStatePostSetUnits(newUnits, 0);
    }
}

static void checkGoalUpdate(deviceState_t* deviceState)
{
    // Resetting steps and updating goal with long and short presses
    if ((isDown(DOWN) == true) && (deviceState->displayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
        longPressCount++;
        if ((longPressCount >= LONG_PRESS_CYCLES)) {
            // Reset workout via queue; keep local flags for now
            deviceStatePostResetWorkout(0);
            deviceState->goalReached = false;

            // Preserve previous screen locally, then request flash message + screen
            if (deviceState->displayMode != DISPLAY_FLASH_MESSAGE) {
                deviceState->previousDisplayMode = deviceState->displayMode;
            }
            deviceStatePostSetFlashMessage("Reset!", 0);
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
        }
    } else {
        if ((deviceState->displayMode == DISPLAY_SET_GOAL) && checkButton(DOWN) == PUSHED) {
            if (deviceState->newGoal > deviceState->stepsTaken) {
                deviceState->goalReached = false;
            }
            deviceStatePostSetGoal(deviceState->newGoal, 0);
            deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0);
            allowLongPress = false; // Protection against double-registering
        }
        longPressCount = 0;
    }

    if (checkButton(DOWN) == RELEASED) {
        allowLongPress = true;
    }
}

static void updateStepGoal(deviceState_t* deviceState)
{
    // Set the new goal value, scaling to give the desired range
    deviceState->newGoal = readADC() * POT_SCALE_COEFF;
    deviceState->newGoal = (deviceState->newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING; // Round to the nearest 100 steps
    if (deviceState->newGoal == 0) { // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
        deviceState->newGoal = STEP_GOAL_ROUNDING;
    }
}

//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void userInputUpdateState(deviceState_t* deviceState)
{
    updateButtons();
    updateSwitch();
    pollADC();

    checkScreenState(deviceState);
    checkDebugMode(deviceState);
    updateStepGoal(deviceState);

    if (deviceState->debugMode) {
        manualStepUpdate(deviceState);
    } else {
        // NORMAL OPERATION
        checkUnitChange(deviceState);
        checkGoalUpdate(deviceState);
    }
}




