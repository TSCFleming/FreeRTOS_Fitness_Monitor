#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "average.h"
#include "clock.h"

#define BUFFER_SIZE 20

void updateStepLogic(void)
{
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) != pdPASS) {
        return; 
    }

    static uint8_t stepHigh = false;
    static bool initBuffer = false;
    static uint32_t localStepCount = 0; // Track steps locally to avoid race conditions

    static Average_t* averageAccBufferx;
    static Average_t* averageAccBuffery;
    static Average_t* averageAccBufferz;
    vector3_t acc = accelerometerGet();

    if (!initBuffer) {
        averageAccBufferx = averageBufferInit(BUFFER_SIZE);
        averageAccBuffery = averageBufferInit(BUFFER_SIZE);
        averageAccBufferz = averageBufferInit(BUFFER_SIZE);
        initBuffer = true;
        localStepCount = snapshot.stepsTaken; // Initialize local counter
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
        if (deviceStatePostIncrementSteps(1, 0) == pdPASS) {
            localStepCount++; // Update local counter only if queue post succeeded
        }

        // Use local step count for goal check to avoid race condition
        uint32_t predictedSteps = localStepCount;

        // flash a message if the user has reached their goal
        if ((predictedSteps >= snapshot.currentGoal) && (!snapshot.goalReached)) {
            deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
            deviceStatePostSetFlashMessage("Goal reached!!", 0);
            // Post goal reached flag via queue system too
            deviceStatePostSetGoalReached(true, 0);
        }

    } else if (combined <= STEP_THRESHOLD_LOW) {
        stepHigh = false;
    }

    // Don't start the workout until the user begins walking
    if (localStepCount == 1) { // First step detected
        deviceStatePostSetWorkoutStartTick(readCurrentTick(), 0);
    }
}