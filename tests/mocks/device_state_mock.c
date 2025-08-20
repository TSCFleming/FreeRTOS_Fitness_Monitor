#include "device_state_mock.h"

DEFINE_FAKE_VOID_FUNC(initDeviceState);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetDisplayMode, uint8_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostIncrementSteps, uint32_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetSteps, uint32_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostResetWorkout, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetGoal, uint32_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetUnits, uint8_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetDebug, bool, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetFlashMessage, const char*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostClearFlashMessage, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetNewGoal, uint32_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStateRequestSnapshot, DeviceStateSnapshot_t*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetGoalReached, bool, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetWorkoutStartTick, unsigned long, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostWorkoutStarted, bool, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetResetTick, unsigned long, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, deviceStatePostSetCaloriesBurned, uint32_t, TickType_t);
