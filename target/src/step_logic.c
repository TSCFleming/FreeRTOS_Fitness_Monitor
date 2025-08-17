#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "average.h"
#include "freeRTOS.h"

// Queue post API (implemented in device_state.c)
BaseType_t deviceStatePostIncrementSteps(uint32_t delta, TickType_t ticksToWait);
BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait);
BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait);

#define BUFFER_SIZE 20

void updateStepLogic(deviceState_t* deviceState, unsigned long currentTick)
{
    static uint8_t stepHigh = false;
    static bool initBuffer = false;

    static Average_t* averageAccBufferx;
    static Average_t* averageAccBuffery;
    static Average_t* averageAccBufferz;
    vector3_t acc = accelerometerGet();

    if (!initBuffer) {
        averageAccBufferx = averageBufferInit(BUFFER_SIZE);
        averageAccBuffery = averageBufferInit(BUFFER_SIZE);
        averageAccBufferz = averageBufferInit(BUFFER_SIZE);
        initBuffer = true;
    }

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

        // Queue-based step increment
        deviceStatePostIncrementSteps(1, 0);

        // Predict step count locally for goal check
        uint32_t predictedSteps = deviceState->stepsTaken + 1;

        // flash a message if the user has reached their goal
        if ((predictedSteps == deviceState->currentGoal) && (!deviceState->goalReached)) {
            if (deviceState->displayMode != DISPLAY_FLASH_MESSAGE) {
                deviceState->previousDisplayMode = deviceState->displayMode;
            }
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
            deviceStatePostSetFlashMessage("Goal reached!!", 0);
            deviceState->goalReached = true;
        }

    } else if (combined <= STEP_THRESHOLD_LOW) {
        stepHigh = false;
    }

    // Don't start the workout until the user begins walking
    if (deviceState->stepsTaken == 0) {
        deviceState->workoutStartTick = currentTick;
    }
}