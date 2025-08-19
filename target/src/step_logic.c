#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "clock.h"
#include "IIRFilter.h"
#include "serial_interface.h"

#include <stdio.h>
static unsigned long lastStepTick = 0;

static float sampleBufferx[FILTER_BUFFER_SIZE] = {0};
static float filteredDataBufferx[FILTER_BUFFER_SIZE] = {0};
static float userBufferx[FILTER_BUFFER_SIZE] = {0};
static float sampleBuffery[FILTER_BUFFER_SIZE] = {0};
static float filteredDataBuffery[FILTER_BUFFER_SIZE] = {0};    
static float userBuffery[FILTER_BUFFER_SIZE] = {0};
static float sampleBufferz[FILTER_BUFFER_SIZE] = {0};
static float filteredDataBufferz[FILTER_BUFFER_SIZE] = {0};
static float userBufferz[FILTER_BUFFER_SIZE] = {0};
static float accelerationBuffer[FILTER_BUFFER_SIZE] = {0};
static float accelerationBufferLowFiltered[FILTER_BUFFER_SIZE] = {0};
static float accelerationBufferHighFiltered[FILTER_BUFFER_SIZE] = {0};




const FilterCoefficients_t filterCoefficients_low_0Hz = {
    .alphas = {1, -1.979133761292768, 0.979521463540373},
    .betas = {0.000086384997973502, 0.000172769995947004, 0.000086384997973502}
};

const FilterCoefficients_t filterCoefficients_low_5Hz = {
    .alphas = {1, -1.80898117793047, 0.827224480562408},
    .betas = {0.095465967120306, -0.172688631608676, 0.095465967120306}
};

const FilterCoefficients_t filterCoefficients_high_1Hz = {
    .alphas = {1, -1.905384612118461, 0.910092542787947},
    .betas = {0.953986986993339, -1.907503180919730, 0.953986986993339}
};



static void calculateCombinedAcceleration(void)
{
    vector3_t acc = accelerometerGet();
    
    writeToBuffer(acc.x, sampleBufferx, FILTER_BUFFER_SIZE);
    writeToBuffer(acc.y, sampleBuffery, FILTER_BUFFER_SIZE);
    writeToBuffer(acc.z, sampleBufferz, FILTER_BUFFER_SIZE);

    updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBufferx, sampleBufferx);
    updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBuffery, sampleBuffery);
    updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBufferz, sampleBufferz); 

    writeToBuffer(sampleBufferx[0] - filteredDataBufferx[0], userBufferx, FILTER_BUFFER_SIZE);
    writeToBuffer(sampleBuffery[0] - filteredDataBuffery[0], userBuffery, FILTER_BUFFER_SIZE);
    writeToBuffer(sampleBufferz[0] - filteredDataBufferz[0], userBufferz, FILTER_BUFFER_SIZE);  

    writeToBuffer(userBufferx[0]*filteredDataBufferx[0] + 
                  userBuffery[0]*filteredDataBuffery[0] + 
                  userBufferz[0]*filteredDataBufferz[0], 
                  accelerationBuffer, FILTER_BUFFER_SIZE);   

    updateFilteredBuffer(&filterCoefficients_high_1Hz, accelerationBufferHighFiltered, accelerationBuffer);
    updateFilteredBuffer(&filterCoefficients_low_5Hz, accelerationBufferLowFiltered, accelerationBufferHighFiltered);

}

static void processStepDetection(const DeviceStateSnapshot_t* snapshot)
{
    static bool countSteps = true;
    // static unsigned long lastDebugTick = 0;
    // const unsigned long tickInterval = (unsigned long)(configTICK_RATE_HZ * 1); // 20s in ticks

    // // Initialize on first call to avoid immediate print
    // if (lastDebugTick == 0) {
    //     lastDebugTick = readCurrentTick();
    // }

    // // Send debug output every 20 seconds
    // if ((readCurrentTick() - lastDebugTick) >= tickInterval) {
    //     char accelerationBufferStr[32];
    //     // Use integer (no %f needed)
    //     long val = (long)accelerationBufferLowFiltered[0];
    //     snprintf(accelerationBufferStr, sizeof(accelerationBufferStr), "%ld\r", val);
    //     serialSendWithNewline(accelerationBufferStr); // this will add newline
    //     lastDebugTick = readCurrentTick();
    // }
    
    for (size_t i = 0; i < FILTER_BUFFER_SIZE; i++) {
        if (i < FILTER_BUFFER_SIZE - 1) {
            if (accelerationBufferLowFiltered[i] >= STEP_THRESHOLD_HIGH && accelerationBufferLowFiltered[i + 1] < STEP_THRESHOLD_HIGH) {
                if (countSteps) {
                    deviceStatePostIncrementSteps(1, 0);
                    lastStepTick = readCurrentTick();
                    deviceStatePostSetCaloriesBurned(snapshot->caloriesBurned + CALORIES_PER_STEP_WALKING(70), 0); // Assuming a weight of 70 kg
                    countSteps = false;
                }
            }

            if (accelerationBufferLowFiltered[i] < 0 && accelerationBufferLowFiltered[i + 1] >= 0) {
                countSteps = true;
            }
        }
    }
}

static void handleWorkoutStart(const DeviceStateSnapshot_t* snapshot)
{
    if ((snapshot->stepsTaken >= 1) && (!snapshot->workoutStarted)) {
        deviceStatePostSetWorkoutStartTick(readCurrentTick(), 0);
        deviceStatePostWorkoutStarted(true, 0);
    }
}

static void checkGoalReached(const DeviceStateSnapshot_t* snapshot)
{
    if ((snapshot->stepsTaken >= snapshot->currentGoal) && (!snapshot->goalReached)) {
        deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
        deviceStatePostSetFlashMessage("Goal reached!!", 0);
        deviceStatePostSetGoalReached(true, 0);
    }
}

static void handleStepReminder(void)
{
    if ((1000 * (readCurrentTick() - lastStepTick) / configTICK_RATE_HZ) >= STEP_REMINDER_MS) {
        deviceStatePostSetDisplayMode(DISPLAY_FLASH_MESSAGE, 0);
        deviceStatePostSetFlashMessage("Get moving!", 0);
        lastStepTick = readCurrentTick();
    }
}

void updateStepLogic(void)
{
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) != pdPASS) {
        return; 
    }
        
    calculateCombinedAcceleration();
    
    processStepDetection(&snapshot);
    
    handleWorkoutStart(&snapshot);
    
    checkGoalReached(&snapshot);
    
    handleStepReminder();
}