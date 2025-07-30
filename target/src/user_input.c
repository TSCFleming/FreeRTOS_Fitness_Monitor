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
#include "driverlib/debug.h"
#include "inc/tm4c123gh6pm.h"
#include "buttons4.h"
#include "user_input.h"
#include "switches.h"
#include "display.h"
#include "ADC_read.h"

//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 20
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
        if (deviceState -> displayMode < DISPLAY_SET_GOAL) {
            deviceState -> displayMode++;
        } else {
        deviceState -> displayMode = DISPLAY_STEPS;
        }     

    } else if (checkButton(RIGHT) == PUSHED) {
        // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
        if (deviceState -> displayMode > 0) {
            deviceState -> displayMode--;
        } else {
            deviceState -> displayMode = DISPLAY_SET_GOAL;
        }
    }
}

static void checkDebugMode(deviceState_t* deviceState)
{
    // Enable/Disable test mode
    if (isSwitchUp()) {
        deviceStateInfo -> debugMode = true;
    } else if (!deviceStateInfo -> debugModeSerial) {
        deviceStateInfo -> debugMode = false;
    }
}

static void manualStepUpdate(deviceState_t* deviceState)
{
    // TEST MODE OPERATION
    if (checkButton(UP) == PUSHED) {
        deviceState -> stepsTaken = deviceState -> stepsTaken + DEBUG_STEP_INCREMENT;
    }

    if (checkButton(DOWN) == PUSHED) {
        if (deviceState -> stepsTaken >= DEBUG_STEP_DECREMENT) {
            deviceState -> stepsTaken = deviceState -> stepsTaken - DEBUG_STEP_DECREMENT;
        } else {
            deviceState -> stepsTaken = 0;
        }
    }
}


static void checkUnitChange(deviceState_t* deviceState)
{
    // Changing units
    if (checkButton(UP) == PUSHED) {
        if (deviceState -> displayUnits == UNITS_SI) {
            deviceState -> displayUnits = UNITS_ALTERNATE;
        } else {
            deviceState -> displayUnits = UNITS_SI;
        }
    }
}

static void checkGoalUpdate(deviceState_t* deviceState)
{
    // Resetting steps and updating goal with long and short presses
    if ((isDown(DOWN) == true) && (deviceState ->displayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
        longPressCount++;
        if ((longPressCount >= LONG_PRESS_CYCLES)) {
            deviceState -> stepsTaken = 0;
            deviceState->goalReached = false;
            // flashMessage("Reset!", displayState, displayUpdateHz * FLASH_MESSAGE_TIME); FIXME!!
            if (deviceState->displayMode != DISPLAY_FLASH_MESSAGE) {
                deviceState->previousDisplayMode = deviceState->displayMode;
            }
            deviceState->displayMode = DISPLAY_FLASH_MESSAGE;
            deviceState->flashMessage = "Reset!";
            
        }
    } else {
        if ((deviceState ->displayMode == DISPLAY_SET_GOAL) && checkButton(DOWN) == PUSHED) {
            if (deviceState->newGoal > deviceState->stepsTaken)
            {
                deviceState->goalReached = false;
            }
            deviceState -> currentGoal = deviceState -> newGoal;
            deviceState -> displayMode = DISPLAY_STEPS;
            allowLongPress = false; // Hacky solution: Protection against double-registering as a short press then a long press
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
    


    if (deviceState -> debugMode) {
        manualStepUpdate(deviceState);
    } else {
        // NORMAL OPERATION
        checkUnitChange(deviceState);
        checkGoalUpdate(deviceState);
    }

}




