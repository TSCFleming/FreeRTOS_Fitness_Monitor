#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "average.h"


#define BUFFER_SIZE 25

void updateStepLogic(deviceStateInfo_t* deviceState, unsigned long currentTick)
{
    static uint8_t stepHigh = false;
    static bool initBuffer = false;

    static average_t* averageAccBufferx;
    static average_t* averageAccBuffery;
    static average_t* averageAccBufferz;
    vector3_t acc = accelerometerGet();

    if (!initBuffer) {
        averageAccBufferx = averageBufferInit(BUFFER_SIZE);
        averageAccBuffery = averageBufferInit(BUFFER_SIZE);
        averageAccBufferz = averageBufferInit(BUFFER_SIZE);
        initBuffer = true;
    }

    //TODO rename
    averageBufferAddValue(averageAccBufferx, acc.x);
    averageBufferAddValue(averageAccBuffery, acc.y);
    averageBufferAddValue(averageAccBufferz, acc.z);

    uint16_t bufferedx =  averageBufferContents(averageAccBufferx);
    uint16_t bufferedy =  averageBufferContents(averageAccBuffery);
    uint16_t bufferedz =  averageBufferContents(averageAccBufferz);
    uint16_t combined = sqrt(
        (bufferedx * bufferedx) +
        (bufferedy * bufferedy) +
        (bufferedz * bufferedz)
    );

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