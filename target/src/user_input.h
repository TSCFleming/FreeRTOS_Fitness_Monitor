/*
 * Project: ENCE464 Fitness monitor v2
 * File: user_input.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

/*
 * button_manager.h
 *
 *  Created on: 1/04/2022
 *      Author: Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#ifndef BUTTON_MANAGER_H_
#define BUTTON_MANAGER_H_
#include "device_state.h"
#include "user_input_hal.h"

// Init this library
void userInputInit(void);

// Run at a fixed rate, modifies the device state according to the user's button and switch inputs
void userInputUpdateState(void);

#endif /* BUTTON_MANAGER_H_ */
