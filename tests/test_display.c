#include "unity.h"
#include "display.h"
#include "display_hal.h"

#include "tiva_mocks/OrbitOLEDInterface_mock.h"
#include "device_state_mock.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include <string.h>
#include <stdbool.h>
#include <stdio.h>


static uint8_t display_width = 32;
static uint8_t captured_row[32];
static char captured_text[32][32 + 1];
static int captured_count = 0;

static void capture_OLEDStringDraw(const char *s, uint32_t x, uint32_t y);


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
}

deviceState_t exampleState = {
    .displayMode = DISPLAY_STEPS,
    .displayUnits = UNITS_SI,
    .stepsTaken = 123,
    .currentGoal = 200,
    .newGoal = 0,
    .flashMessage = ""
};

void test_displayInit_calls_OLEDInitialise(void)
{
    TEST_ASSERT_EQUAL(1, OLEDInitialise_fake.call_count);
}

void test_displayUpdate_draws_string(void)
{
    deviceState_t state = exampleState;
    displayUpdate(&state, 42);
    TEST_ASSERT_TRUE(OLEDStringDraw_fake.call_count > 0);
}

void test_displayUpdate_draws_steps(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    state.stepsTaken = 321;
    state.currentGoal = 400;
    state.displayUnits = UNITS_SI;
    displayUpdate(&state, 10);
    bool found_steps = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "321 steps")) found_steps = true;
    }
    TEST_ASSERT_TRUE(found_steps);
}

void test_displayUpdate_draws_goal(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_SET_GOAL;
    state.newGoal = 999;
    displayUpdate(&state, 0);
    bool found_goal = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        printf("captured_text[%d]: '%s'\n", i, captured_text[i]);
        if (strstr(captured_text[i], "999 stps")) found_goal = true;
    }
    TEST_ASSERT_TRUE(found_goal);
}

void test_displayUpdate_distance_si(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 1000;
    displayUpdate(&state, 60);
    bool found_speed = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Speed 54 kph")) found_speed = true;
    }
    TEST_ASSERT_TRUE(found_speed);
}

void test_displayUpdate_distance_imperial(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_ALTERNATE;
    state.stepsTaken = 1000;
    displayUpdate(&state, 60);
    bool found_speed = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Speed 33 mph")) found_speed = true;
    }
    TEST_ASSERT_TRUE(found_speed);
}

void test_displayUpdate_time_under_hour(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    displayUpdate(&state, 59);
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Time: 0:59")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}

void test_displayUpdate_time_over_hour(void)
{
    deviceState_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    displayUpdate(&state, 3665);
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(captured_text[i], "Time: 1:01:05")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}
