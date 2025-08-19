#include "step_logic.h"
#include "accelerometer.h"
#include "device_state.h"
#include "math.h"
#include "average.h"
#include "clock.h"

#define BUFFER_SIZE 20

static unsigned long lastStepTick = 0;
static uint8_t stepHigh = false;
static bool initBuffer = false;
static Average_t* averageAccBufferx;
static Average_t* averageAccBuffery;
static Average_t* averageAccBufferz;

static void initializeAccelerometerBuffers(void)
{
    if (!initBuffer) {
        averageAccBufferx = averageBufferInit(BUFFER_SIZE);
        averageAccBuffery = averageBufferInit(BUFFER_SIZE);
        averageAccBufferz = averageBufferInit(BUFFER_SIZE);
        initBuffer = true;
    }
}

static uint16_t calculateCombinedAcceleration(void)
{
    vector3_t acc = accelerometerGet();
    
    averageBufferAddValue(averageAccBufferx, acc.x);
    averageBufferAddValue(averageAccBuffery, acc.y);
    averageBufferAddValue(averageAccBufferz, acc.z);

    uint16_t bufferedx = averageBufferContents(averageAccBufferx);
    uint16_t bufferedy = averageBufferContents(averageAccBuffery);
    uint16_t bufferedz = averageBufferContents(averageAccBufferz);
    
    return sqrt(
        (bufferedx * bufferedx) +
        (bufferedy * bufferedy) +
        (bufferedz * bufferedz)
    );
}

static void processStepDetection(uint16_t combined, const DeviceStateSnapshot_t* snapshot)
{
    if (combined >= STEP_THRESHOLD_HIGH && stepHigh == false) {
        stepHigh = true;
        lastStepTick = readCurrentTick();
        deviceStatePostSetCaloriesBurned(snapshot->caloriesBurned + CALORIES_PER_STEP_RUNNING(70), 0); // Assuming a weight of 70 kg
        deviceStatePostIncrementSteps(1, 0);
    } else if (combined <= STEP_THRESHOLD_LOW) {
        stepHigh = false;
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
    
    initializeAccelerometerBuffers();
    
    uint16_t combined = calculateCombinedAcceleration();
    
    processStepDetection(combined, &snapshot);
    
    handleWorkoutStart(&snapshot);
    
    checkGoalReached(&snapshot);
    
    handleStepReminder();
}