#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"

void updateStepLogic(deviceStateInfo_t* deviceState, unsigned long currentTick)
{
    static uint8_t stepHigh = false;
    vector3_t acc = accelerometerGet();

    uint16_t combined = sqrt(acc.x*acc.x + acc.y*acc.y + acc.z*acc.z);

    if (combined >= STEP_THRESHOLD_HIGH && stepHigh == false) {
        stepHigh = true;
        deviceState->stepsTaken++;

        // flash a message if the user has reached their goal
        if (deviceState->stepsTaken == deviceState->currentGoal && deviceState->flashTicksLeft == 0) {
            // flashMessage("Goal reached!", &deviceState, displayUpdateHz * FLASH_MESSAGE_TIME); FIXME!!
        }

    } else if (combined <= STEP_THRESHOLD_LOW) {
        stepHigh = false;
    }

    // Don't start the workout until the user begins walking
    if (deviceState->stepsTaken == 0) {
        deviceState->workoutStartTick = currentTick;
    }
}