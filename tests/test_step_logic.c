#include "step_logic.h"
#include "unity.h"
#include "fff.h"
#include "FreeRTOS.h"
#include "math.h"


DEFINE_FFF_GLOBALS;
#include "accelerometer_mock.h"
#include "device_state_mock.h"
#include "average_mock.h"
#include "clock_mock.h"


DeviceStateSnapshot_t deviceStateSnapshot = {
    .displayMode = 0,
    .stepsTaken = 0,
    .currentGoal = 10000,
    .debugMode = false,
    .displayUnits = 0,
    .distanceUnits = 0,
    .workoutStartTick = 0,
    .resetTick = 0,
    .flashMessage = NULL,
    .goalReached = false,
    .newGoal = 0,
    .previousDisplayMode = 0,
    .distanceTravelledKm = 0,
    .workoutStarted = false
};

BaseType_t deviceStateRequestSnapshotCustomFake(DeviceStateSnapshot_t* arg0, TickType_t arg1) {
    // You need to copy the state data into the provided buffer
    *arg0 = deviceStateSnapshot;
    (void)arg1; // Suppress unused parameter warning
    return pdPASS;
}

void setUp(void) {
    FFF_AVERAGE_FAKES_LIST(RESET_FAKE);
    FFF_ACCELEROMETER_FAKES_LIST(RESET_FAKE);
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    
}



void tearDown(void) {
    // No teardown needed for this test
}

void test_updateStepLogic_no_steps(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(0, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_step_detected(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    averageBufferContents_fake.return_val = 1000; // Default return value for average buffer contents
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;

    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(1, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_workout_started_on_first_step(void) {
    deviceStateSnapshot.stepsTaken = 1;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    averageBufferContents_fake.return_val = 1000; // Default return value for average buffer contents
    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(1, deviceStatePostSetWorkoutStartTick_fake.call_count);
}


void test_updateStepLogic_no_workout_started_on_no_steps(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    averageBufferContents_fake.return_val = 0; // Default return value for average buffer contents
    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(0, deviceStatePostSetWorkoutStartTick_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostWorkoutStarted_fake.call_count);
}


void test_updateStepLogic_multiple_steps(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    averageBufferContents_fake.return_val = 1000; // Default return value for average buffer contentxsx
    
    updateStepLogic();
    averageBufferContents_fake.return_val = 0; 
    updateStepLogic(); // Call again to simulate multiple steps
    averageBufferContents_fake.return_val = 1000; // Reset for next call
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(2, deviceStatePostIncrementSteps_fake.call_count);
}


void test_updateStepLogic_step_reminder(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    averageBufferContents_fake.return_val = 0; // No step detected
    
    // Set current tick to simulate time passing (convert milliseconds to ticks)
    readCurrentTick_fake.return_val = (STEP_REMINDER_MS + 1000) * configTICK_RATE_HZ / 1000;
    
    updateStepLogic();
    
    // Check if the step reminder was sent
    TEST_ASSERT_EQUAL(1, deviceStatePostSetFlashMessage_fake.call_count);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
}