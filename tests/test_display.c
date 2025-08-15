#include "unity.h"
#include "display.h"
#include "device_state.h"
#include "tiva_mocks/OrbitOLEDInterface_mock.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include <string.h>
#include <stdbool.h>


static char captured_text[32][DISPLAY_WIDTH + 1];
static uint8_t captured_row[32];
static int captured_count = 0;

static void capture_OLEDStringDraw(const char *s, uint32_t x, uint32_t y) {
    (void)x;
    if (captured_count < 32) {
        size_t len = strnlen(s, DISPLAY_WIDTH);
        memcpy(captured_text[captured_count], s, len);
        captured_text[captured_count][len] = '\0';
        captured_row[captured_count] = (uint8_t)y;
        captured_count++;
    }
}

void reset_fff(void)
{
    FFF_ORBITOLED_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setUp(void)
{
    reset_fff();
    captured_count = 0;
    OLEDStringDraw_fake.custom_fake = capture_OLEDStringDraw;
}

void tearDown(void)
{
    OLEDStringDraw_fake.custom_fake = NULL;
}

deviceStateInfo_t exampleState = {
    .displayMode = DISPLAY_STEPS,
    .displayUnits = UNITS_SI,
    .stepsTaken = 123,
    .currentGoal = 200,
    .newGoal = 0,
    .flashTicksLeft = 0,
    .flashMessage = ""
};

void test_displayInit_calls_OLEDInitialise(void)
{
    displayInit();
    TEST_ASSERT_EQUAL(1, OLEDInitialise_fake.call_count);
}

void test_displayUpdate_draws_string(void)
{
    deviceStateInfo_t state = exampleState;
    displayUpdate(state, 42);
    TEST_ASSERT_TRUE(OLEDStringDraw_fake.call_count > 0);
}

void test_displayUpdate_draws_steps(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    state.stepsTaken = 321;
    displayUpdate(state, 10);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("Time:", OLEDStringDraw_fake.arg0_history[0], 5);
}

void test_displayUpdate_draws_goal(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_SET_GOAL;
    state.newGoal = 999;
    displayUpdate(state, 0);
    TEST_ASSERT_EQUAL_CHAR_ARRAY(" 999 stps/", OLEDStringDraw_fake.arg0_history[0], 10);
}

void test_displayUpdate_distance_si(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_SI;
    state.stepsTaken = 1000;
    displayUpdate(state, 60);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("  Speed 54 kph", OLEDStringDraw_fake.arg0_history[1], 14);
}

void test_displayUpdate_distance_imperial(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_DISTANCE;
    state.displayUnits = UNITS_ALTERNATE;
    state.stepsTaken = 1000;
    displayUpdate(state, 60);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("  Speed 33 mph", OLEDStringDraw_fake.arg0_history[1], 14);
}

void test_displayUpdate_time_under_hour(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    displayUpdate(state, 59);
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(OLEDStringDraw_fake.arg0_history[i], "Time: 0:59")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}

void test_displayUpdate_time_over_hour(void)
{
    deviceStateInfo_t state = exampleState;
    state.displayMode = DISPLAY_STEPS;
    displayUpdate(state, 3665);
    bool found_time = false;
    for (int i = 0; i < OLEDStringDraw_fake.call_count; i++) {
        if (strstr(OLEDStringDraw_fake.arg0_history[i], "Time: 1:01:05")) found_time = true;
    }
    TEST_ASSERT_TRUE(found_time);
}
