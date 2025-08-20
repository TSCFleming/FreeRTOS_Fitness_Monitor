/*
 * Project: ENCE464 Fitness monitor v2
 * File: user_input_hal_tiva.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include <stdbool.h>
#include <stdint.h>
#include "user_input_hal.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/tm4c123gh6pm.h"
#include "buttons4.h"
#include "switches.h"
#include "adc_handler.h"


bool user_input_hal_selectNextScreen(void)
{
    if (checkButton(RIGHT) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_selectPreviousScreen(void)
{
    if (checkButton(LEFT) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_selectDebugMode(void)
{
    if (isSwitchUp()){
        return true;
    }
    return false;
}

bool user_input_hal_incrementStepsManually(void)
{
    if (checkButton(UP) == PUSHED){
        return true;
    }
    return false;
}


bool user_input_hal_decrementStepsManually(void)
{
    if (checkButton(DOWN) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_selectNewUnits(void)
{
    if (checkButton(UP) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_selectNewGoal(void)
{
    if (checkButton(DOWN) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_resetInputActive(void)
{
    if (isDown(DOWN) == PUSHED){
        return true;
    }
    return false;
}

bool user_input_hal_resetInputReleased(void)
{
    if (checkButton(DOWN) == RELEASED){
        return true;
    }
    return false;
}



void user_input_hal_update_hardware(void)
{
    updateButtons();
    updateSwitch();
    pollADC();
}

void user_input_hal_init(void)
{
    initButtons();
    initSwitch();
    initADC();
}