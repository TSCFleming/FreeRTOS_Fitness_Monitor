/*
 * Project: ENCE464 Fitness monitor v2
 * File: device_state.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include "device_state.h"
#include <stdlib.h>
#include "clock.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#define TARGET_DISTANCE_DEFAULT 1000

// Simple, private message API for future queue-based updates
typedef struct {
    uint32_t stepsTaken;
    uint32_t distanceTravelledKm;
    uint32_t currentGoal;       // Goal the user is aiming for
    uint32_t newGoal;           // Value from the potentiometer, processed to give a new goal
    
    bool debugModeSerial;
    bool goalReached;
    bool debugMode;             // Is enable/disable debug functionality
    displayMode_t displayMode;
    displayUnits_t displayUnits;
    displayUnits_t distanceUnits;
    unsigned long resetTick;
    unsigned long workoutStartTick;
    displayMode_t previousDisplayMode;
    bool workoutStarted;        // Flag to indicate if a workout has started
    // For displaying temporary     messages over the top of everything else
    char *flashMessage;
    uint32_t caloriesBurned; // New field for calories burned
} deviceState_t;

typedef enum {
    DEVICE_STATE_MSG_SET_DISPLAY_MODE,
    DEVICE_STATE_MSG_INCREMENT_STEPS,
    DEVICE_STATE_MSG_SET_STEPS,
    DEVICE_STATE_MSG_RESET_WORKOUT,
    DEVICE_STATE_MSG_SET_GOAL,
    DEVICE_STATE_MSG_SET_UNITS,
    DEVICE_STATE_MSG_SET_DEBUG,
    DEVICE_STATE_MSG_SET_FLASH_MESSAGE,
    DEVICE_STATE_MSG_CLEAR_FLASH_MESSAGE,
    DEVICE_STATE_MSG_SET_GOAL_REACHED,
    DEVICE_STATE_MSG_SET_WORKOUT_START_TICK,
    DEVICE_STATE_MSG_SET_NEW_GOAL,  // Add this new message type
    DEVICE_STATE_MSG_START_WORKOUT, // New message type for workout started
    DEVICE_STATE_MSG_SET_RESET_TICK,
    DEVICE_STATE_MSG_SET_CALORIES_BURNED, // New message type for calories burned 
    DEVICE_STATE_MSG_SET_PREVIOUS_DISPLAY_MODE  
} DeviceStateMsgType_t;

typedef union {
    uint8_t displayMode;
    uint32_t stepDelta;
    uint32_t stepCount;
    uint32_t newGoal;
    uint8_t units;
    bool debug;
    const char* flashMessage;
    bool goalReached;
    unsigned long workoutStartTick;
    unsigned long resetTick;
    bool started; // For workout started message
    uint32_t caloriesBurned; // For calories burned message
    displayMode_t previousDisplayMode; // For previous display mode message
} DeviceStateMsgData_t;

typedef struct {
    DeviceStateMsgType_t type;
    DeviceStateMsgData_t data;
} DeviceStateMsg_t;


// Private queue handle
static QueueHandle_t s_deviceStateQueue = NULL;

// Add snapshot request queue
static QueueHandle_t s_snapshotRequestQueue = NULL;
static QueueHandle_t s_snapshotResponseQueue = NULL;

static deviceState_t* deviceState = NULL;

void initDeviceState(void) {
    // Add memory allocation for deviceState
    if (deviceState == NULL) {
        deviceState = (deviceState_t*)malloc(sizeof(deviceState_t));
        if (deviceState == NULL) {
            // Handle allocation failure
            return;
        }
    }
    
    deviceState->displayMode = DISPLAY_STEPS;
    deviceState->stepsTaken = 0;
    deviceState->currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState->debugMode = false;
    deviceState->displayUnits= UNITS_SI;
    deviceState->workoutStartTick = 0;
    deviceState->distanceUnits = UNITS_SI;
    deviceState->resetTick = 0;
    deviceState->flashMessage = NULL;
    deviceState->goalReached = false;  // Add this missing initialization
    deviceState->newGoal = TARGET_DISTANCE_DEFAULT;  // Add this missing initialization
    deviceState->previousDisplayMode = DISPLAY_STEPS;  // Add this missing initialization
    deviceState->debugModeSerial = false;  // Add this missing initialization
    deviceState->distanceTravelledKm = 0;  // Add this missing initialization
    deviceState->workoutStarted = false;  // Add this missing initialization
    deviceState->caloriesBurned = 0; // Initialize calories burned

    s_deviceStateQueue = xQueueCreate(16, sizeof(DeviceStateMsg_t));
    s_snapshotRequestQueue = xQueueCreate(4, sizeof(uint8_t));
    s_snapshotResponseQueue = xQueueCreate(4, sizeof(DeviceStateSnapshot_t));
    configASSERT(s_deviceStateQueue != NULL);
    configASSERT(s_snapshotRequestQueue != NULL);
    configASSERT(s_snapshotResponseQueue != NULL);
}

// Optional helper to be used later when migrating producers
static BaseType_t deviceStatePost_(const DeviceStateMsg_t* msg, TickType_t ticksToWait)
{
    if (s_deviceStateQueue == NULL) {
        return errQUEUE_FULL;
    }
    return xQueueSend(s_deviceStateQueue, msg, ticksToWait);
}

// Public post helpers for modules (non-blocking by default; pass ticks if needed)
BaseType_t deviceStatePostSetDisplayMode(uint8_t mode, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_DISPLAY_MODE };
    m.data.displayMode = mode;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostPreviousDisplayMode(uint8_t mode, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_PREVIOUS_DISPLAY_MODE };
    m.data.displayMode = mode;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostIncrementSteps(uint32_t delta, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_INCREMENT_STEPS };
    m.data.stepDelta = delta;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetSteps(uint32_t steps, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_STEPS };
    m.data.stepCount = steps;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostResetWorkout(TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_RESET_WORKOUT };
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetGoal(uint32_t goal, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_GOAL };
    m.data.newGoal = goal;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetUnits(uint8_t units, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_UNITS };
    m.data.units = units;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetDebug(bool debug, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_DEBUG };
    m.data.debug = debug;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetFlashMessage(const char* msg, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_FLASH_MESSAGE };
    m.data.flashMessage = msg;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostClearFlashMessage(TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_CLEAR_FLASH_MESSAGE };
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetGoalReached(bool reached, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_GOAL_REACHED };
    m.data.goalReached = reached;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetWorkoutStartTick(unsigned long tick, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_WORKOUT_START_TICK };
    m.data.workoutStartTick = tick;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetNewGoal(uint32_t newGoal, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_NEW_GOAL };
    m.data.newGoal = newGoal;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostWorkoutStarted(bool started, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_START_WORKOUT };
    m.data.started = started;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetResetTick(unsigned long tick, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_RESET_TICK };
    m.data.resetTick = tick;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStatePostSetCaloriesBurned(uint32_t calories, TickType_t ticksToWait)
{
    DeviceStateMsg_t m = { .type = DEVICE_STATE_MSG_SET_CALORIES_BURNED };
    m.data.caloriesBurned = calories;
    return deviceStatePost_(&m, ticksToWait);
}

BaseType_t deviceStateRequestSnapshot(DeviceStateSnapshot_t* snapshot, TickType_t ticksToWait)
{
    uint8_t request = 1;
    
    // Request snapshot
    if (xQueueSend(s_snapshotRequestQueue, &request, ticksToWait) != pdPASS) {
        return pdFAIL;
    }
    
    // Wait for response
    return xQueueReceive(s_snapshotResponseQueue, snapshot, ticksToWait);
}

// FreeRTOS task: consumes messages and mutates deviceState atomically in one place
void deviceStateManager_Task(void* args)
{

    // If queue not ready yet, wait briefly (should be ready after initDeviceState)
    while (s_deviceStateQueue == NULL) {
        vTaskDelay(pdMS_TO_TICKS(5));
    }

    for (;;) {
        // Check for snapshot requests (non-blocking)
        uint8_t snapshotRequest;
        if (xQueueReceive(s_snapshotRequestQueue, &snapshotRequest, 0) == pdPASS) {
            // Create atomic snapshot
            DeviceStateSnapshot_t snapshot;
            snapshot.displayMode = deviceState->displayMode;
            snapshot.stepsTaken = deviceState->stepsTaken;
            snapshot.currentGoal = deviceState->currentGoal;
            snapshot.debugMode = deviceState->debugMode;
            snapshot.displayUnits = deviceState->displayUnits;
            snapshot.distanceUnits = deviceState->distanceUnits;
            snapshot.workoutStartTick = deviceState->workoutStartTick;
            snapshot.resetTick = deviceState->resetTick;
            snapshot.flashMessage = deviceState->flashMessage;
            snapshot.goalReached = deviceState->goalReached;
            snapshot.newGoal = deviceState->newGoal;
            snapshot.previousDisplayMode = deviceState->previousDisplayMode;
            snapshot.distanceTravelledKm = deviceState->stepsTaken * M_PER_STEP; // Calculate here
            snapshot.workoutStarted = deviceState->workoutStarted; // Add workoutStarted to snapshot
            snapshot.caloriesBurned = deviceState->caloriesBurned; // Add calories burned to snapshot

            // Send snapshot back
            xQueueSend(s_snapshotResponseQueue, &snapshot, 0);
        }

        // Process state update messages
        DeviceStateMsg_t msg;
        if (xQueueReceive(s_deviceStateQueue, &msg, pdMS_TO_TICKS(1)) == pdPASS) {
            switch (msg.type) {
                case DEVICE_STATE_MSG_SET_DISPLAY_MODE:
                    deviceState->previousDisplayMode = deviceState->displayMode; // Save current mode before changing
                    deviceState->displayMode = (uint8_t)msg.data.displayMode;
                    break;

                case DEVICE_STATE_MSG_INCREMENT_STEPS:
                    deviceState->stepsTaken += msg.data.stepDelta;
                    break;

                case DEVICE_STATE_MSG_SET_STEPS:
                    deviceState->stepsTaken = msg.data.stepCount;
                    break;

                case DEVICE_STATE_MSG_RESET_WORKOUT:
                    deviceState->displayMode = DISPLAY_STEPS;
                    deviceState->caloriesBurned = 0; // Reset calories burned
                    deviceState->stepsTaken = 0;
                    deviceState->currentGoal = TARGET_DISTANCE_DEFAULT;
                    deviceState->debugMode = false;
                    deviceState->displayUnits= UNITS_SI;
                    deviceState->workoutStartTick = 0;
                    deviceState->distanceUnits = UNITS_SI;
                    deviceState->resetTick = readCurrentTick();
                    deviceState->flashMessage = NULL;
                    deviceState->goalReached = false;  // Add this missing initialization
                    deviceState->newGoal = TARGET_DISTANCE_DEFAULT;  // Add this missing initialization
                    deviceState->debugModeSerial = false;  // Add this missing initialization
                    deviceState->distanceTravelledKm = 0;  // Add this missing initialization
                    deviceState->workoutStarted = false;  // Add this missing initialization
                    break;

                case DEVICE_STATE_MSG_SET_GOAL:
                    deviceState->currentGoal = msg.data.newGoal;
                    break;

                case DEVICE_STATE_MSG_SET_UNITS:
                    deviceState->displayUnits = (uint8_t)msg.data.units;
                    deviceState->distanceUnits = (uint8_t)msg.data.units;
                    break;

                case DEVICE_STATE_MSG_SET_DEBUG:
                    deviceState->debugMode = msg.data.debug;
                    break;

                case DEVICE_STATE_MSG_SET_FLASH_MESSAGE:
                    deviceState->flashMessage = (char*) msg.data.flashMessage;
                    break;

                case DEVICE_STATE_MSG_CLEAR_FLASH_MESSAGE:
                    deviceState->flashMessage = NULL;
                    break;

                case DEVICE_STATE_MSG_SET_GOAL_REACHED:
                    deviceState->goalReached = msg.data.goalReached;
                    break;

                case DEVICE_STATE_MSG_SET_WORKOUT_START_TICK:
                    deviceState->workoutStartTick = msg.data.workoutStartTick;
                    break;

                case DEVICE_STATE_MSG_SET_NEW_GOAL:
                    deviceState->newGoal = msg.data.newGoal;
                    break;
                
                case DEVICE_STATE_MSG_START_WORKOUT:
                    deviceState->workoutStarted = msg.data.started;
                    break;
                
                case DEVICE_STATE_MSG_SET_RESET_TICK:
                    deviceState->resetTick = msg.data.resetTick;
                    break;
                
                case DEVICE_STATE_MSG_SET_CALORIES_BURNED:
                    deviceState->caloriesBurned = msg.data.caloriesBurned;
                    break;
                    
                case DEVICE_STATE_MSG_SET_PREVIOUS_DISPLAY_MODE:
                    deviceState->previousDisplayMode = msg.data.previousDisplayMode;
                    break;
                default:
                    // Unknown message; ignore
                    break;
            }
        }
    }
}