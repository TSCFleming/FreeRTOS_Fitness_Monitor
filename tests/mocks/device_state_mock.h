#include "fff.h"
#include "device_state.h"


#define FFF_DEVICE_STATE_FAKES_LIST(FUNC) \
    FUNC(initDeviceState)               \
    FUNC(deviceStatePostSetDisplayMode) \
    FUNC(deviceStatePostIncrementSteps) \
    FUNC(deviceStatePostSetSteps)       \
    FUNC(deviceStatePostResetWorkout)   \
    FUNC(deviceStatePostSetGoal)        \
    FUNC(deviceStatePostSetUnits)       \
    FUNC(deviceStatePostSetDebug)       \
    FUNC(deviceStatePostSetFlashMessage) \
    FUNC(deviceStatePostClearFlashMessage) \
    FUNC(deviceStatePostSetNewGoal) \
    FUNC(deviceStateRequestSnapshot) \
    FUNC(deviceStatePostSetGoalReached) \
    FUNC(deviceStatePostSetWorkoutStartTick) \
    FUNC(deviceStatePostWorkoutStarted) \
    FUNC(deviceStatePostSetResetTick) \
    FUNC(deviceStatePostSetCaloriesBurned)

DECLARE_FAKE_VOID_FUNC(initDeviceState);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetDisplayMode, uint8_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostIncrementSteps, uint32_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetSteps, uint32_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostResetWorkout, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetGoal, uint32_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetUnits, uint8_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetDebug, bool, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetFlashMessage, const char*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostClearFlashMessage, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetNewGoal, uint32_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStateRequestSnapshot, DeviceStateSnapshot_t*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetGoalReached, bool, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetWorkoutStartTick, unsigned long, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostWorkoutStarted, bool, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetResetTick, unsigned long, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetCaloriesBurned, uint32_t, TickType_t);