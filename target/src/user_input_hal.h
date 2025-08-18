#ifndef USER_INPUT_HAL_H
#define USER_INPUT_HAL_H

#include <stdbool.h>


bool user_input_hal_selectNextScreen(void);

bool user_input_hal_selectPreviousScreen(void);

bool user_input_hal_selectDebugMode(void);

bool user_input_hal_incrementStepsManually(void);

bool user_input_hal_decrementStepsManually(void);

bool user_input_hal_selectNewUnits(void);

bool user_input_hal_selectNewGoal(void);

bool user_input_hal_resetInputActive(void);

bool user_input_hal_resetInputReleased(void);

void user_input_hal_update_hardware(void);

void user_input_hal_init(void);

#endif