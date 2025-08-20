#ifndef STEP_LOGIC_H_
#define STEP_LOGIC_H_

#define STEP_THRESHOLD_HIGH 400.0f // Threshold in milli-g (e.g., 90 mg)
#define STEP_REMINDER_MS 15000

#define CALORIES_PER_STEP_WALKING(weight_kg) (1000 * (weight_kg) * 0.00053)
// Running: approximately 0.063 calories per step per kg of body weight  
#define CALORIES_PER_STEP_RUNNING(weight_kg) (1000 * (weight_kg) * 0.00137)

#include "device_state.h"
void updateStepLogic(void);

#endif