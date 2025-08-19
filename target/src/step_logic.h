#ifndef STEP_LOGIC_H_
#define STEP_LOGIC_H_

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235
#define STEP_REMINDER_MS 3000

#define CALORIES_PER_STEP_WALKING(weight_kg) ((weight_kg) * 400 / 100)
// Running: approximately 0.063 calories per step per kg of body weight  
#define CALORIES_PER_STEP_RUNNING(weight_kg) ((weight_kg) * 63 / 1000)

#include "device_state.h"
void updateStepLogic(void);

#endif