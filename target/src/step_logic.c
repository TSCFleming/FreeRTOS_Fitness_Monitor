/*
 * Project: ENCE464 Fitness monitor v2
 * File: step_logic.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "clock.h"
#include "IIRFilter.h"
#include "serial_interface.h"

#include <stdio.h>

#define DEBUG 1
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

    // Convert raw counts to mg
    float convertedx = accelerometer_convert_to_mg(acc.x);
    float convertedy = accelerometer_convert_to_mg(acc.y);
    float convertedz = -accelerometer_convert_to_mg(acc.z); // invert once for board orientation

    IIRFilter_writeToBuffer(convertedx, sampleBufferx, FILTER_BUFFER_SIZE);
    IIRFilter_writeToBuffer(convertedy, sampleBuffery, FILTER_BUFFER_SIZE);
    IIRFilter_writeToBuffer(convertedz, sampleBufferz, FILTER_BUFFER_SIZE);

    IIRFilter_updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBufferx, sampleBufferx);
    IIRFilter_updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBuffery, sampleBuffery);
    IIRFilter_updateFilteredBuffer(&filterCoefficients_low_0Hz, filteredDataBufferz, sampleBufferz); 

    // dynamic = raw - lowpass(gravity)
    IIRFilter_writeToBuffer(sampleBufferx[0] - filteredDataBufferx[0], userBufferx, FILTER_BUFFER_SIZE);
    IIRFilter_writeToBuffer(sampleBuffery[0] - filteredDataBuffery[0], userBuffery, FILTER_BUFFER_SIZE);
    IIRFilter_writeToBuffer(sampleBufferz[0] - filteredDataBufferz[0], userBufferz, FILTER_BUFFER_SIZE);  

    // Project onto normalized gravity -> mg (not mg^2)
    float gx = filteredDataBufferx[0], gy = filteredDataBuffery[0], gz = filteredDataBufferz[0];
    float gnorm = sqrtf(gx*gx + gy*gy + gz*gz);
    gnorm = fmaxf(gnorm, 100.0f); // clamp to avoid blow-up; ~1000 mg expected at rest
    float proj_mg = (userBufferx[0]*gx + userBuffery[0]*gy + userBufferz[0]*gz) / gnorm;

    IIRFilter_writeToBuffer(proj_mg, accelerationBuffer, FILTER_BUFFER_SIZE);

    IIRFilter_updateFilteredBuffer(&filterCoefficients_high_1Hz, accelerationBufferHighFiltered, accelerationBuffer);
    IIRFilter_updateFilteredBuffer(&filterCoefficients_low_5Hz, accelerationBufferLowFiltered, accelerationBufferHighFiltered);
}

static void processStepDetection(const DeviceStateSnapshot_t* snapshot)
{
    static bool countSteps = true;


    #if DEBUG
    // DEBUGGING: Print acceleration values
    char accelerationBufferStr[32];
    // Print in milli-g
    int val_mg = (int)lroundf(accelerationBufferLowFiltered[0]); // already mg after normalization
    snprintf(accelerationBufferStr, sizeof(accelerationBufferStr), "%d\r", val_mg);
    serialSendWithNewline(accelerationBufferStr);
    #endif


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
    static bool firstRun = true;
    static unsigned long firstRunTick = 0;

    if (firstRun) {
        firstRun = false;
        firstRunTick = readCurrentTick();
    }
    DeviceStateSnapshot_t snapshot;
    if (deviceStateRequestSnapshot(&snapshot, pdMS_TO_TICKS(10)) != pdPASS) {
        return; 
    }
    calculateCombinedAcceleration();

    if ((1000 * (readCurrentTick() - firstRunTick) / configTICK_RATE_HZ) >= FIRST_RUN_DELAY_MS) {
        
        processStepDetection(&snapshot);
        
        handleWorkoutStart(&snapshot);
        
        checkGoalReached(&snapshot);
        
        handleStepReminder();
    }
    
}