#ifndef STEP_LOGIC_H_
#define STEP_LOGIC_H_

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235

#include "device_state.h"
void updateStepLogic(deviceStateInfo_t* deviceState, unsigned long currentTick );

#endif