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
static void checkScreenState(deviceStateInfo_t* deviceStateInfo);
static void checkDebugMode(deviceStateInfo_t* deviceStateInfo);
static void manualStepUpdate(deviceStateInfo_t* deviceStateInfo);
static void checkUnitChange(deviceStateInfo_t* deviceStateInfo);
static void checkGoalUpdate(deviceStateInfo_t* deviceStateInfo);
static void updateStepGoal(deviceStateInfo_t* deviceStateInfo);

//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void userInputInit(void)
{
    initButtons();
    initSwitch();
    initADC();
}

static void checkScreenState(deviceStateInfo_t* deviceStateInfo)
{
    // Changing screens
    if (checkButton(LEFT) == PUSHED) {
        if (deviceStateInfo -> displayMode < DISPLAY_SET_GOAL) {
            deviceStateInfo -> displayMode++;
        } else {
        deviceStateInfo -> displayMode = DISPLAY_STEPS;
        }     

    } else if (checkButton(RIGHT) == PUSHED) {
        // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
        if (deviceStateInfo -> displayMode > 0) {
            deviceStateInfo -> displayMode--;
        } else {
            deviceStateInfo -> displayMode = DISPLAY_SET_GOAL;
        }
    }
}

static void checkDebugMode(deviceStateInfo_t* deviceStateInfo)
{
    // Enable/Disable test mode
    if (isSwitchUp()) {
        deviceStateInfo -> debugMode = true;
    } else if (!deviceStateInfo -> debugModeSerial) {
        deviceStateInfo -> debugMode = false;
    }
}

static void manualStepUpdate(deviceStateInfo_t* deviceStateInfo)
{
    // TEST MODE OPERATION
    if (checkButton(UP) == PUSHED) {
        deviceStateInfo -> stepsTaken = deviceStateInfo -> stepsTaken + DEBUG_STEP_INCREMENT;
    }

    if (checkButton(DOWN) == PUSHED) {
        if (deviceStateInfo -> stepsTaken >= DEBUG_STEP_DECREMENT) {
            deviceStateInfo -> stepsTaken = deviceStateInfo -> stepsTaken - DEBUG_STEP_DECREMENT;
        } else {
            deviceStateInfo -> stepsTaken = 0;
        }
    }
}


static void checkUnitChange(deviceStateInfo_t* deviceStateInfo)
{
    // Changing units
    if (checkButton(UP) == PUSHED) {
        if (deviceStateInfo -> displayUnits == UNITS_SI) {
            deviceStateInfo -> displayUnits = UNITS_ALTERNATE;
        } else {
            deviceStateInfo -> displayUnits = UNITS_SI;
        }
    }
}

static void checkGoalUpdate(deviceStateInfo_t* deviceStateInfo)
{
    // Resetting steps and updating goal with long and short presses
    if ((isDown(DOWN) == true) && (deviceStateInfo ->displayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
        longPressCount++;
        if (longPressCount >= LONG_PRESS_CYCLES) {
            deviceStateInfo -> stepsTaken = 0;
            // flashMessage("Reset!", displayState, displayUpdateHz * FLASH_MESSAGE_TIME); FIXME!!
        }
    } else {
        if ((deviceStateInfo ->displayMode == DISPLAY_SET_GOAL) && checkButton(DOWN) == PUSHED) {
            deviceStateInfo -> currentGoal = deviceStateInfo -> newGoal;
            deviceStateInfo -> displayMode = DISPLAY_STEPS;

            allowLongPress = false; // Hacky solution: Protection against double-registering as a short press then a long press
        }
        longPressCount = 0;
    }

    if (checkButton(DOWN) == RELEASED) {
        allowLongPress = true;
    }
}


static void updateStepGoal(deviceStateInfo_t* deviceStateInfo)
{
    // Set the new goal value, scaling to give the desired range
    deviceStateInfo->newGoal = readADC() * POT_SCALE_COEFF;
    deviceStateInfo->newGoal = (deviceStateInfo->newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING; // Round to the nearest 100 steps
    if (deviceStateInfo->newGoal == 0) { // Prevent a goal of zero, instead setting to the minimum goal (this also makes it easier to test the goal-reaching code on a small but non-zero target)
        deviceStateInfo->newGoal = STEP_GOAL_ROUNDING;
    }
}
//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void userInputUpdateState(deviceStateInfo_t* deviceStateInfo)
{
    updateButtons();
    updateSwitch();
    pollADC();


    checkScreenState(deviceStateInfo);
    checkDebugMode(deviceStateInfo);
    updateStepGoal(deviceStateInfo);
    


    if (deviceStateInfo -> debugMode) {
        manualStepUpdate(deviceStateInfo);
    } else {
        // NORMAL OPERATION
        checkUnitChange(deviceStateInfo);
        checkGoalUpdate(deviceStateInfo);
    }

}




