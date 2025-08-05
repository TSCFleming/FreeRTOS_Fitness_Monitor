#include "device_state.h"
#include <stdlib.h>

#define TARGET_DISTANCE_DEFAULT 1000

void resetDeviceState(deviceStateInfo_t* deviceState) {
    deviceState->displayMode = DISPLAY_STEPS;
    deviceState->stepsTaken = 0;
    deviceState->currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState->debugMode = false;
    deviceState->displayUnits= UNITS_SI;
    deviceState->workoutStartTick = 0;
    deviceState->flashTicksLeft = 0;
    deviceState->flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));
}