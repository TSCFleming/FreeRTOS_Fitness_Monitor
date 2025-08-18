#ifndef USER_INPUT_HAL_H
#define USER_INPUT_HAL_H

#include <stdbool.h>


bool selectNextScreen(void);
bool selectPreviousScreen(void);
bool selectDebugMode(void);
bool incrementStepsManually(void);
bool decrementStepsManually(void);
bool selectNewUnits(void);
bool selectNewGoal(void);
bool resetInfo(void);


#endif