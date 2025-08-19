#include "unity.h"
#include "display.h"
#include "display_hal.h"

#include "tiva_mocks/OrbitOLEDInterface_mock.h"
#include "device_state_mock.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;
#include "clock_mock.h"


#include <string.h>
#include <stdbool.h>
#include <stdio.h>


static uint8_t display_width = 32;
static uint8_t captured_row[32];
static char captured_text[32][32 + 1];
static int captured_count = 0;


DeviceStateSnapshot_t state = {
    .displayMode = DISPLAY_STEPS,
    .displayUnits = UNITS_SI,
    .stepsTaken = 123,
    .currentGoal = 200,
    .newGoal = 0,
    .flashMessage = ""
};

static void capture_OLEDStringDraw(const char *s, uint32_t x, uint32_t y);

BaseType_t deviceStateRequestSnapshotCustomFake(DeviceStateSnapshot_t* arg0, TickType_t arg1)
{
   
    // You need to copy the state data into the provided buffer
    *arg0 = state;
    (void)arg1;
    
    return pdPASS;
}

void reset_state(void)
{
    state.displayMode = DISPLAY_STEPS;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 123;
    state.currentGoal = 200;
    state.newGoal = 0;
    state.flashMessage = "";
    state.workoutStartTick = 0;  // Add this line
    state.workoutStarted = false;  // Add this line
}

void reset_fff(void)
{
    FFF_ORBITOLED_FAKES_LIST(RESET_FAKE);
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setUp(void)
{
    reset_fff();
    captured_count = 0;
    displayInit();
    display_width = display_hal_get_width();
    OLEDStringDraw_fake.custom_fake = capture_OLEDStringDraw;
    deviceStateRequestSnapshot_fake.custom_fake = deviceStateRequestSnapshotCustomFake;
    reset_state();
}

static void capture_OLEDStringDraw(const char *s, uint32_t x, uint32_t y) {
    (void)x;
    if (captured_count < 32) {
        size_t len = strnlen(s, display_width);
        memcpy(captured_text[captured_count], s, len);
        captured_text[captured_count][len] = '\0';
        captured_row[captured_count] = (uint8_t)y;
        captured_count++;
    }
}

void tearDown(void)
{
    OLEDStringDraw_fake.custom_fake = NULL;
    deviceStateRequestSnapshot_fake.return_val = pdPASS;
}



void test_displayInit_calls_OLEDInitialise(void)
{
    TEST_ASSERT_EQUAL(1, OLEDInitialise_fake.call_count);
}

void test_displayUpdate_draws_string(void)
{
    displayUpdate(0);
    TEST_ASSERT_EQUAL(3, OLEDStringDraw_fake.call_count);
}

void test_displayUpdate_draws_steps(void)
{
    state.displayMode = DISPLAY_STEPS;
    state.stepsTaken = 321;
    state.currentGoal = 400;
    state.displayUnits = UNITS_SI;
    displayUpdate(0);
    bool found_steps = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "321 steps")) found_steps = true;
    }
    TEST_ASSERT_TRUE(found_steps);
}

void test_displayUpdate_draws_goal(void)
{
    state.displayMode = DISPLAY_SET_GOAL;
    state.newGoal = 999;
    displayUpdate(0);
    bool found_goal = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "999 stps")) found_goal = true;
    }
    TEST_ASSERT_TRUE(found_goal);
}

void test_displayUpdate_distance_si(void)
{
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 1000;
    state.workoutStartTick = 0;
    state.workoutStarted = true;  // Add this line!
    
    displayUpdate(pdMS_TO_TICKS(60000)); // 60 seconds
    bool found_speed = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "Speed 54 kph")) found_speed = true;
    }
    TEST_ASSERT_TRUE(found_speed);
}

void test_displayUpdate_distance_imperial(void)
{
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_ALTERNATE;
    state.stepsTaken = 1000;
    state.workoutStartTick = 0;
    state.workoutStarted = true; 
    
    displayUpdate(pdMS_TO_TICKS(60000));
    bool found_speed = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "Speed 33 mph")) found_speed = true;
    }
    TEST_ASSERT_TRUE(found_speed);
}

void test_displayUpdate_time_under_hour(void)
{
    state.displayMode = DISPLAY_STEPS;
    state.workoutStarted = true;  // Add this line!
    displayUpdate(pdMS_TO_TICKS(59000));
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Time: 0:59")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}

void test_displayUpdate_time_over_hour(void)
{
    state.displayMode = DISPLAY_STEPS;
    state.workoutStarted = true; 
    displayUpdate(pdMS_TO_TICKS(3665000)); // 1 hour, 1 minute, 5 seconds
     
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Time: 1:01:05")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}


void test_displayUpdate_speed_calculation_zero_time(void)
{
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 1000;
    state.workoutStarted = false; // No workout started, time = 0
    
    displayUpdate(0);
    
    // Should handle zero division gracefully
    bool found_speed = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Speed")) found_speed = true;
    }
    TEST_ASSERT_TRUE(found_speed);
}

void test_displayUpdate_snapshot_failure(void)
{
    deviceStateRequestSnapshot_fake.custom_fake = NULL; // Disable custom fake
    deviceStateRequestSnapshot_fake.return_val = pdFAIL;
    
    displayUpdate(0);
    
    // Should not attempt to draw anything if snapshot fails
    TEST_ASSERT_EQUAL(0, OLEDStringDraw_fake.call_count);
}

