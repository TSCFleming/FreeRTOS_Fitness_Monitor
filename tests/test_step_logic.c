#include "step_logic.h"
#include "unity.h"
#include "fff.h"
#include "FreeRTOS.h"
#include "math.h"


DEFINE_FFF_GLOBALS;
#include "accelerometer_mock.h"
#include "device_state_mock.h"
#include "IIRFilter_mock.h"
#include "clock_mock.h"
#include "serial_interface_mock.h"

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


static uint16_t stepCount = 0;
static float *currentMockData = NULL;

BaseType_t deviceStateRequestSnapshotCustomFake(DeviceStateSnapshot_t* arg0, TickType_t arg1) {
    // You need to copy the state data into the provided buffer
    *arg0 = deviceStateSnapshot;
    (void)arg1; // Suppress unused parameter warning
    return pdPASS;
}



// Custom fake function for IIR filter that can handle different filter types
void IIRFilter_updateFilteredBufferCustomFake(const FilterCoefficients_t* arg0, float* arg1, float* arg2) {
    
    *arg1 = *currentMockData;
}


// Add the missing custom fake function - move this before it's used
BaseType_t deviceStatePostIncrementStepsCustomFake(uint32_t steps, TickType_t timeout) {
    deviceStateSnapshot.stepsTaken += steps;
    return pdPASS;
}

void setUp(void) {
    FFF_IIRFILTER_FAKES_LIST(RESET_FAKE);
    FFF_ACCELEROMETER_FAKES_LIST(RESET_FAKE);
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();   
    readCurrentTick_fake.return_val = 100; // Default tick value
}



void tearDown(void) {
    // No teardown needed for this test
}


static int accelDataIndex = 0;

float accelerometerConvertToMgCustomFake(float raw) {
    return raw * 3.9f; // ADXL345 conversion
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
    deviceStateSnapshot.workoutStarted = false;
    deviceStateSnapshot.caloriesBurned = 0;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    // Mock accelerometer to return step pattern
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    
    // Mock the clock for step timing
    readCurrentTick_fake.return_val = 1000;
    
    // Reset the data index
    accelDataIndex = 0;
    
    // Set up mock filter functions
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Simulate the final filtered data that would trigger step detection
    // This represents the accelerationBufferLowFiltered values after all processing
    static float stepDetectionPattern[] = {
        401.0f,  // Above STEP_THRESHOLD_HIGH, triggers step detection
        120.0f,  // Still above threshold
        80.0f,   // Dropping below threshold (step detected here)
        20.0f,   // Low value
        -30.0f,  // Negative swing
        -10.0f,  // Still negative
        10.0f,   // Crossing zero (resets step detection)
        30.0f    // Back to positive
    };

    currentMockData = stepDetectionPattern;

    // Call multiple times to simulate step pattern
    for (int i = 0; i < 8; i++) {
        if (i % 2 == 0 ) currentMockData = stepDetectionPattern + (i);
        updateStepLogic();
    }
    
    // Should detect at least one step
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostIncrementSteps_fake.call_count);
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostSetCaloriesBurned_fake.call_count);
}

void test_updateStepLogic_no_false_step_detection(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    // Mock accelerometer to return stable data (no movement)
    accelerometerGet_fake.return_val = (vector3_t){0, 0, 256}; // ~1g at rest
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    
    // Reset filter state
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Mock filter to return stable low values (no step pattern)
    static float stablePattern[] = {5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f};
    
    currentMockData = stablePattern;
    // Call multiple times
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0 ) currentMockData = stablePattern + (i);
        updateStepLogic();
    }
    
    // Should not detect any steps
    TEST_ASSERT_EQUAL(0, deviceStatePostIncrementSteps_fake.call_count);
}


void test_updateStepLogic_multiple_peaks_single_step(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateSnapshot.caloriesBurned = 0;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    readCurrentTick_fake.return_val = 1000;
    
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Multiple peaks without crossing zero should only count as one step
    static float multiplePeaksPattern[] = {
        401.0f,  // Peak 1
        80.0f,   // Drop
        401.0f,  // Peak 2 (still same step)
        70.0f,   // Drop
        401.0f,  // Peak 3 (still same step)
        50.0f,   // Drop below threshold
        -10.0f,  // Negative
        10.0f    // Cross zero (reset)
    };
    

    currentMockData = multiplePeaksPattern;
    for (int i = 0; i < 8; i++) {
        if (i % 2 == 0 ) currentMockData = multiplePeaksPattern + (i);
        updateStepLogic();
    }
    
    // Should only detect one step despite multiple peaks
    TEST_ASSERT_EQUAL(1, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_rapid_steps(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateSnapshot.caloriesBurned = 0;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    readCurrentTick_fake.return_val = 1000;
    
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Simulate rapid stepping (running)
    static float rapidStepsPattern[] = {
        401.0f, 80.0f, -20.0f, 20.0f,    // Step 1
        401.0f, 75.0f, -25.0f, 15.0f,    // Step 2
        401.0f, 70.0f, -30.0f, 10.0f,    // Step 3
        401.0f, 85.0f, -15.0f, 25.0f     // Step 4
    };
    
    currentMockData = rapidStepsPattern;
    for (int i = 0; i < 16; i++) {
        if (i % 2 == 0 ) currentMockData = rapidStepsPattern + (i);
        updateStepLogic();
    }
    
    // Should detect 4 rapid steps
    TEST_ASSERT_EQUAL(4, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_goal_not_reached_below_threshold(void) {
    deviceStateSnapshot.stepsTaken = 5000;
    deviceStateSnapshot.currentGoal = 10000;
    deviceStateSnapshot.goalReached = false;
    deviceStateSnapshot.workoutStarted = true;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    updateStepLogic();
    
    // Should not trigger goal reached notifications
    TEST_ASSERT_EQUAL(0, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostSetFlashMessage_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostSetGoalReached_fake.call_count);
}

void test_updateStepLogic_goal_already_reached(void) {
    deviceStateSnapshot.stepsTaken = 12000;
    deviceStateSnapshot.currentGoal = 10000;
    deviceStateSnapshot.goalReached = true; // Already reached
    deviceStateSnapshot.workoutStarted = true;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    updateStepLogic();
    
    // Should not trigger goal reached notifications again
    
    // Call multiple times
    for (int i = 0; i < 10; i++) {
        updateStepLogic();
    }
    
    // Should not detect any steps
    TEST_ASSERT_EQUAL(0, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_multiple_steps_detected(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateSnapshot.caloriesBurned = 0;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    readCurrentTick_fake.return_val = 1000;
    
    // Reset filter state
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Simulate two complete step cycles
    static float twoStepPattern[] = {
        // First step cycle
        401.0f, 120.0f, 80.0f, 20.0f, -30.0f, -10.0f, 10.0f, 30.0f,
        // Second step cycle  
        401.0f, 110.0f, 75.0f, 15.0f, -25.0f, -15.0f, 5.0f, 25.0f
    };

    currentMockData = twoStepPattern;
        
    // Call enough times for two steps
    for (int i = 0; i < 16; i++) {
        if (i % 2 == 0 ) currentMockData = twoStepPattern + (i);
        updateStepLogic();
    }
    
    // Should detect two steps
    TEST_ASSERT_EQUAL(2, deviceStatePostIncrementSteps_fake.call_count);
}

void test_updateStepLogic_goal_reached(void) {
    deviceStateSnapshot.stepsTaken = 9999;
    deviceStateSnapshot.currentGoal = 10000;
    deviceStateSnapshot.goalReached = false;
    deviceStateSnapshot.workoutStarted = true;
    deviceStateSnapshot.caloriesBurned = 0;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    readCurrentTick_fake.return_val = 1000;
    
    // Reset filter state
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Mock filter to simulate one step that reaches the goal
    static float oneStepPattern[] = {401.0f, 120.0f, 80.0f, 20.0f, -30.0f};

    
    // Update the snapshot to reflect the step that was just taken
    deviceStatePostIncrementSteps_fake.custom_fake = deviceStatePostIncrementStepsCustomFake;
    
    currentMockData = oneStepPattern;
    for (int i = 0; i < 5; i++) {
        if (i % 2 == 0 ) currentMockData = oneStepPattern + (i);
        updateStepLogic();
    }
    
    // Should trigger goal reached
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostSetFlashMessage_fake.call_count);
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostSetGoalReached_fake.call_count);
}

void test_updateStepLogic_calories_calculation(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateSnapshot.caloriesBurned = 100.0f;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    accelerometer_convert_to_mg_fake.custom_fake = accelerometerConvertToMgCustomFake;
    readCurrentTick_fake.return_val = 1000;
    
    // Reset filter state
    IIRFilter_updateFilteredBuffer_fake.custom_fake = IIRFilter_updateFilteredBufferCustomFake;
    
    // Mock filter to simulate one step
    static float oneStepPattern[] = {401.0f, 120.0f, 80.0f, 20.0f, -30.0f};

    currentMockData = oneStepPattern;
    for (int i = 0; i < 5; i++) {
        if (i % 2 == 0 ) currentMockData = oneStepPattern + (i);
        updateStepLogic();
    }
    
    // Should increment calories
    TEST_ASSERT_GREATER_OR_EQUAL(1, deviceStatePostSetCaloriesBurned_fake.call_count);
}

void test_updateStepLogic_workout_not_started_multiple_steps(void) {
    deviceStateSnapshot.stepsTaken = 5;
    deviceStateSnapshot.workoutStarted = true; // Already started
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    updateStepLogic();
    
    // Should not try to start workout again
    TEST_ASSERT_EQUAL(0, deviceStatePostSetWorkoutStartTick_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostWorkoutStarted_fake.call_count);
}

void test_updateStepLogic_step_reminder_not_triggered_recent_step(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    // Simulate recent step (within reminder threshold)
    readCurrentTick_fake.return_val = 1000; // Current time
    // lastStepTick would be set to 1000 in the actual function, so no reminder should trigger
    
    updateStepLogic();
    
    // Should not trigger reminder
    TEST_ASSERT_EQUAL(0, deviceStatePostSetFlashMessage_fake.call_count);
}

void test_updateStepLogic_device_snapshot_failure(void) {
    // Mock device state request to fail
    deviceStateRequestSnapshot_fake.return_val = pdFAIL;
    
    updateStepLogic();
    
    // Should not call any other device state functions
    TEST_ASSERT_EQUAL(0, deviceStatePostIncrementSteps_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostSetWorkoutStartTick_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostWorkoutStarted_fake.call_count);
}

void test_updateStepLogic_workout_started_on_first_step(void) {
    deviceStateSnapshot.stepsTaken = 1;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    readCurrentTick_fake.return_val = 5000;
    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(1, deviceStatePostSetWorkoutStartTick_fake.call_count);
    TEST_ASSERT_EQUAL(1, deviceStatePostWorkoutStarted_fake.call_count);
}


void test_updateStepLogic_no_workout_started_on_no_steps(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false; // Ensure workout has not started
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    
    updateStepLogic();
    
    TEST_ASSERT_EQUAL(0, deviceStatePostSetWorkoutStartTick_fake.call_count);
    TEST_ASSERT_EQUAL(0, deviceStatePostWorkoutStarted_fake.call_count);
}



void test_updateStepLogic_step_reminder(void) {
    deviceStateSnapshot.stepsTaken = 0;
    deviceStateSnapshot.workoutStarted = false;
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    
    // Set current tick to simulate time passing (convert milliseconds to ticks)
    readCurrentTick_fake.return_val = (STEP_REMINDER_MS + 1000) * configTICK_RATE_HZ / 1000;
    
    updateStepLogic();
    
    // Check if the step reminder was sent
    TEST_ASSERT_EQUAL(1, deviceStatePostSetFlashMessage_fake.call_count);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
}