#include "device_state.h"
#include <stdlib.h>
#include "clock.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#define TARGET_DISTANCE_DEFAULT 1000

// Simple, private message API for future queue-based updates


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
    DEVICE_STATE_MSG_SET_WORKOUT_START_TICK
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
} DeviceStateMsgData_t;

typedef struct {
    DeviceStateMsgType_t type;
    DeviceStateMsgData_t data;
} DeviceStateMsg_t;


// Private queue handle
static QueueHandle_t s_deviceStateQueue = NULL;

void initDeviceState(deviceState_t* deviceState) {
    deviceState->displayMode = DISPLAY_STEPS;
    deviceState->stepsTaken = 0;
    deviceState->currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState->debugMode = false;
    deviceState->displayUnits= UNITS_SI;
    deviceState->workoutStartTick = 0;
    deviceState->distanceUnits = UNITS_SI;
    deviceState->millisSinceLastReset = 0;
    deviceState->flashMessage = NULL;

    // Prepare queue for future producers (modules migrating to queue-based updates)
    if (s_deviceStateQueue == NULL) {
        // Depth tuned conservatively; adjust as producers migrate
        s_deviceStateQueue = xQueueCreate(16, sizeof(DeviceStateMsg_t));
    }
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

// FreeRTOS task: consumes messages and mutates deviceState atomically in one place
void deviceStateManager_Task(void* args)
{
    deviceState_t* deviceState = (deviceState_t*)args;

    // If queue not ready yet, wait briefly (should be ready after initDeviceState)
    while (s_deviceStateQueue == NULL) {
        vTaskDelay(pdMS_TO_TICKS(5));
    }

    for (;;) {
        DeviceStateMsg_t msg;
        if (xQueueReceive(s_deviceStateQueue, &msg, portMAX_DELAY) == pdPASS) {
            switch (msg.type) {
                case DEVICE_STATE_MSG_SET_DISPLAY_MODE:
                    deviceState->displayMode = (uint8_t)msg.data.displayMode;
                    break;

                case DEVICE_STATE_MSG_INCREMENT_STEPS:
                    deviceState->stepsTaken += msg.data.stepDelta;
                    break;

                case DEVICE_STATE_MSG_SET_STEPS:
                    deviceState->stepsTaken = msg.data.stepCount;
                    break;

                case DEVICE_STATE_MSG_RESET_WORKOUT:
                    deviceState->stepsTaken = 0;
                    deviceState->workoutStartTick = xTaskGetTickCount();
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

                default:
                    // Unknown message; ignore
                    break;
            }
        }
    }
}