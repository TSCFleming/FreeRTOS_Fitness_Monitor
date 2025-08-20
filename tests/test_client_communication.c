#include "client_communication.h"
#include "unity.h"


#include "fff.h"
DEFINE_FFF_GLOBALS;
#include "device_state_mock.h"
#include "serial_interface_mock.h"
#include "clock_mock.h"

DeviceStateSnapshot_t state;


void assert_f1_called_before_f2(void* f1, void* f2)
{
    int8_t i_f1 = -1;
    int8_t i_f2 = -1;

    for (uint8_t i = 0; i < FFF_CALL_HISTORY_LEN; i++)
    {
        if(fff.call_history[i] == NULL)
            break;

        if (i_f1 == -1 && fff.call_history[i] == f1) i_f1 = i;
        if (i_f2 == -1 && fff.call_history[i] == f2) i_f2 = i;        
    }
    
    TEST_ASSERT(i_f1 < i_f2);
}

void reset_fff(void)
{
    FFF_DEVICE_STATE_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
    FFF_SERIAL_INTERFACES_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

void setUp(void)
{
    reset_fff();
    state.stepsTaken = 1000;
    state.distanceTravelledKm = 5;
    state.currentGoal = 2000;
    state.resetTick = 123456789;
    state.displayUnits = UNITS_ALTERNATE;
    state.distanceUnits = UNITS_ALTERNATE;
    state.displayMode = DISPLAY_DISTANCE;
    state.debugMode = true;
    readCurrentTick_fake.return_val = 123456789; // Mock the tick count to match resetTick for 0ms since reset
}

void tearDown(void)
{
    
}

void test_client_communication_get_operating_state_returns_correct_string(void)
{
    // Arrange
    DeviceStateSnapshot_t state;
    state.debugMode = true;

    // Act
    char* result = getOperatingModeFromState(state.debugMode);

    // Assert
    TEST_ASSERT_EQUAL_STRING("debug", result);

    state.debugMode = false;
    result = getOperatingModeFromState(state.debugMode);

    result = getOperatingModeFromState(state.debugMode);
    TEST_ASSERT_EQUAL_STRING("operation", result);
}

void test_client_communication_get_display_mode_returns_correct_string(void)
{
    // Arrange
    displayMode_t mode = DISPLAY_STEPS;

    // Act
    char* result = getDisplayModeFromState(mode);

    // Assert
    TEST_ASSERT_EQUAL_STRING("steps", result);

    mode = DISPLAY_DISTANCE;
    result = getDisplayModeFromState(mode);
    TEST_ASSERT_EQUAL_STRING("distance", result);

    mode = DISPLAY_SET_GOAL;
    result = getDisplayModeFromState(mode);
    TEST_ASSERT_EQUAL_STRING("goal Setting", result);

    mode = DISPLAY_FLASH_MESSAGE;
    result = getDisplayModeFromState(mode);
    TEST_ASSERT_EQUAL_STRING("flash Message", result);

    mode = DISPLAY_NUM_STATES;
    result = getDisplayModeFromState(mode);

    TEST_ASSERT_EQUAL_STRING("unknown", result);
}

void test_client_communication_get_distance_units_returns_correct_string(void)
{
    // Arrange
    displayUnits_t units = UNITS_SI;

    // Act
    char* result = getDistanceUnitsFromState(units);

    // Assert
    TEST_ASSERT_EQUAL_STRING("km", result);

    units = UNITS_ALTERNATE;
    result = getDistanceUnitsFromState(units);
    TEST_ASSERT_EQUAL_STRING("miles", result);

    units = UNITS_NUM_TYPES;
    result = getDistanceUnitsFromState(units);
    TEST_ASSERT_EQUAL_STRING("unknown", result);
}

void test_client_communication_get_display_units_returns_correct_string(void)
{
    // Arrange
    displayUnits_t units = UNITS_SI;

    // Act
    char* result = getDisplayUnitsFromState(units);

    // Assert
    TEST_ASSERT_EQUAL_STRING("steps", result);

    units = UNITS_ALTERNATE;
    result = getDisplayUnitsFromState(units);
    TEST_ASSERT_EQUAL_STRING("percentage", result);

    units = UNITS_NUM_TYPES;
    result = getDisplayUnitsFromState(units);
    TEST_ASSERT_EQUAL_STRING("unknown", result);
}

void test_client_communication_init_device_state_string_object_initializes_correctly(void)
{
    // Arrange
    state.stepsTaken = 0;
    state.distanceTravelledKm = 0;
    state.currentGoal = 0;
    state.resetTick = 0;
    state.displayUnits = UNITS_SI;
    state.distanceUnits = UNITS_SI;
    state.displayMode = DISPLAY_STEPS;
    state.debugMode = false;
    readCurrentTick_fake.return_val = 0; // Set current tick to match reset tick

    // Act
    deviceStateStrings_t result = initDeviceStateStringObject(state);

    // Assert
    TEST_ASSERT_EQUAL_STRING("0", result.stepsTaken);
    TEST_ASSERT_EQUAL_STRING("0", result.distanceTravelledKm);
    TEST_ASSERT_EQUAL_STRING("0", result.currentGoal);
    TEST_ASSERT_EQUAL_STRING("0", result.millisSinceLastReset);
    TEST_ASSERT_EQUAL_STRING("steps", result.stepUnitSetting);
    TEST_ASSERT_EQUAL_STRING("km", result.distanceUnitSetting);
    TEST_ASSERT_EQUAL_STRING("steps", result.currentScreenName);
    TEST_ASSERT_EQUAL_STRING("operation", result.currentModeName);
}

void test_client_communication_init_device_state_string_object_with_non_default_values(void)
{
    // Act
    deviceStateStrings_t result = initDeviceStateStringObject(state);

    // Assert
    TEST_ASSERT_EQUAL_STRING("1000", result.stepsTaken);
    TEST_ASSERT_EQUAL_STRING("5", result.distanceTravelledKm);
    TEST_ASSERT_EQUAL_STRING("2000", result.currentGoal);
    TEST_ASSERT_EQUAL_STRING("0", result.millisSinceLastReset); // Current tick matches reset tick = 0ms
    TEST_ASSERT_EQUAL_STRING("percentage", result.stepUnitSetting);
    TEST_ASSERT_EQUAL_STRING("miles", result.distanceUnitSetting);
    TEST_ASSERT_EQUAL_STRING("distance", result.currentScreenName);
    TEST_ASSERT_EQUAL_STRING("debug", result.currentModeName);
}

void test_client_communication_get_queried_json_returns_correct_data(void)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t jsonBufferOffset = 0;

    // Act
    bool result = getQueriedJSON(state, GET_ALL, jsonBuffer, &jsonBufferOffset);

    // Assert
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_STRING(
    "\"stepCount\": \"1000\", \"distanceTravelledKm\": \"5\", \"stepGoal\": \"2000\", "
    "\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", "
    "\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", "
    "\"millisSinceLastReset\": \"0\", ",
    jsonBuffer
    );

    jsonBufferOffset = 0; // Reset offset for next test
    result = getQueriedJSON(state, GET_PROGRESS, jsonBuffer, &jsonBufferOffset);

    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_STRING(
        "\"goalProgress\": \"1000/2000 miles\", ",
        jsonBuffer
    );
}

void test_client_communication_get_queried_json_returns_correct_data_with_max_values(void)
{
    // Arrange
    state.stepsTaken = UINT32_MAX;
    state.distanceTravelledKm = UINT32_MAX;
    state.currentGoal = UINT32_MAX;
    state.resetTick = UINT32_MAX;
    state.displayUnits = UNITS_ALTERNATE;
    state.distanceUnits = UNITS_ALTERNATE;
    state.displayMode = DISPLAY_DISTANCE;
    state.debugMode = true;
    readCurrentTick_fake.return_val = UINT32_MAX; // Set current tick to match reset tick

    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t jsonBufferOffset = 0;

    // Act
    bool result = getQueriedJSON(state, GET_ALL, jsonBuffer, &jsonBufferOffset);

    // Assert
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_STRING(
        "\"stepCount\": \"4294967295\", \"distanceTravelledKm\": \"4294967295\", \"stepGoal\": \"4294967295\", "
        "\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", "
        "\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", "
        "\"millisSinceLastReset\": \"0\", ",
        jsonBuffer
    );

    jsonBufferOffset = 0; // Reset offset for next test
    result = getQueriedJSON(state, GET_PROGRESS, jsonBuffer, &jsonBufferOffset);

    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_STRING(
        "\"goalProgress\": \"4294967295/4294967295 miles\", ",
        jsonBuffer
    );
}


void test_client_communication_handle_test_command_updates_state(void)
{
    state.debugMode = true;

    // Act
    const char* result = handleTestCommand("_steps=5000", state);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetSteps_fake.call_count);

    result = handleTestCommand("invalid_command", state);
    TEST_ASSERT_EQUAL_STRING("error: invalid test command", result);
}

void test_client_communication_handle_test_command_invalid_command(void)
{
    // Act
    const char* result = handleTestCommand("invalid_command", state);

    // Assert
    TEST_ASSERT_EQUAL_STRING("error: invalid test command", result);
}

void test_client_communication_handle_test_command_invalid_number(void)
{
    state.debugMode = true;

    // Act
    const char* result = handleTestCommand("_steps=invalid", state);

    // Assert
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
    TEST_ASSERT_EQUAL_UINT32(1000, state.stepsTaken); // Should remain unchanged
}

void test_client_communication_handle_fm_commmand_gets_all_data(void)
{
    char buffer[JSON_BUFFER_SIZE];
    uint16_t offset = 0;

    // Act
    const char* result = handleFmCommand("get", state, buffer, &offset);


    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL_STRING(
        "\"stepCount\": \"1000\", \"distanceTravelledKm\": \"5\", \"stepGoal\": \"2000\", ""\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", ""\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", ""\"millisSinceLastReset\": \"0\", ",
        buffer
    );
}


void test_client_communication_handle_fm_command_gets_goal_progress(void)
{
    char buffer[JSON_BUFFER_SIZE];
    uint16_t offset = 0;
    state.displayUnits = UNITS_SI;
    state.distanceUnits = UNITS_SI;
    // Act
    const char* result = handleFmCommand("get_goal_progress", state, buffer, &offset);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL_STRING(
        "\"goalProgress\": \"1000/2000 km\", ",
        buffer
    );
}

void test_client_communication_handle_fm_command_switches_units(void)
{
    // Act
    const char* result = handleFmCommand("switch_units_SI", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetUnits_fake.call_count);
    TEST_ASSERT_EQUAL(UNITS_SI, deviceStatePostSetUnits_fake.arg0_val);

    // Act
    result = handleFmCommand("switch_units_Alt", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(2, deviceStatePostSetUnits_fake.call_count);
    TEST_ASSERT_EQUAL(UNITS_ALTERNATE, deviceStatePostSetUnits_fake.arg0_val);

}

void test_client_communication_handle_fm_command_switches_screens(void)
{
    // Act
    const char* result = handleFmCommand("distance_screen", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_DISTANCE, deviceStatePostSetDisplayMode_fake.arg0_val);

    // Act
    result = handleFmCommand("step_screen", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(2, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_STEPS, deviceStatePostSetDisplayMode_fake.arg0_val);
}


void test_client_communication_handle_fm_command_resets_state(void)
{
    // Act
    const char* result = handleFmCommand("reset", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(1, deviceStatePostResetWorkout_fake.call_count);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetFlashMessage_fake.call_count);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetDisplayMode_fake.call_count);
    TEST_ASSERT_EQUAL(DISPLAY_FLASH_MESSAGE, deviceStatePostSetDisplayMode_fake.arg0_val);
}


void test_client_communication_handle_fm_command_sets_goal(void)
{
    // Act
    const char* result = handleFmCommand("set_goal=3000", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(1, deviceStatePostSetGoal_fake.call_count);
    TEST_ASSERT_EQUAL(3000, deviceStatePostSetGoal_fake.arg0_val);

    // Test with invalid command
    result = handleFmCommand("set_goal=invalid", state, NULL, NULL);
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
}

void test_client_communication_handle_fm_command_invalid_command(void)
{
    // Act
    const char* result = handleFmCommand("invalid_command", state, NULL, NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING("error: not a valid operation", result);
}


void test_client_communication_process_client_command_handles_valid_commands(void)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t offset = 0;
    const char* result  = processClientCommand("fm!get", state, jsonBuffer, &offset);

    TEST_ASSERT_EQUAL_STRING("ok", result);

    state.debugMode = true;
    result = processClientCommand("fm!test_steps=5000", state, jsonBuffer, &offset);
    TEST_ASSERT_EQUAL_STRING("ok", result);
}

void test_client_communication_process_client_command_handles_invalid_commands(void)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t offset = 0;

    // Test with an invalid command
    const char* result = processClientCommand("fm!invalid", state, jsonBuffer, &offset);
    TEST_ASSERT_EQUAL_STRING("error: not a valid operation", result);

    // Test with a command that is not recognized
    result = processClientCommand("!unknown_command", state, jsonBuffer, &offset);
    TEST_ASSERT_EQUAL_STRING("error: invalid fm command", result);
}

void test_client_communication_client_get_response_json_from_get_is_valid(void)
{
    char* buffer = clientGetResponseJSON("fm!get", state);
    
    TEST_ASSERT_EQUAL_STRING(
        "{\"stepCount\": \"1000\", \"distanceTravelledKm\": \"5\", \"stepGoal\": \"2000\", "
        "\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", "
        "\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", "
        "\"millisSinceLastReset\": \"0\", \"status\": \"ok\"}",
        buffer
    );
}

void test_client_communication_client_get_response_json_from_get_progress_is_valid(void)
{
    char* buffer = clientGetResponseJSON("fm!get_goal_progress", state);
    
    TEST_ASSERT_EQUAL_STRING(
        "{\"goalProgress\": \"1000/2000 miles\", \"status\": \"ok\"}",
        buffer
    );
}

void test_client_communication_client_get_response_json_from_invalid_command_returns_error(void)
{
    char* buffer = clientGetResponseJSON("fm!invalid_command", state);
    
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\": \"error: not a valid operation\"}",
        buffer
    );
}

void test_client_communication_client_get_response_json_from_test_mode_is_valid(void)
{
    char* buffer = clientGetResponseJSON("fm!test_steps=500", state);
    
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\": \"ok\"}",
        buffer
    );
}

void test_client_communication_client_get_response_json_from__invalid_test_mode_is_invalid(void)
{
    state.debugMode = true;
    char* buffer = clientGetResponseJSON("fm!test_steps=invalid", state);
    
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\": \"error: invalid number\"}",
        buffer
    );
}

void test_client_communication_millis_since_last_reset_calculation_with_time_passed(void)
{
    // Arrange - simulate 5 seconds have passed (5000 ticks at 1000Hz)
    state.resetTick = 100000;
    readCurrentTick_fake.return_val = 105000; // 5000 ticks later
    
    // Act
    deviceStateStrings_t result = initDeviceStateStringObject(state);
    
    // Assert - 5000 ticks * 1000ms/s / 1000 ticks/s = 5000ms
    TEST_ASSERT_EQUAL_STRING("5000", result.millisSinceLastReset);
}

void test_client_communication_millis_since_last_reset_calculation_with_large_values(void)
{
    // Arrange - simulate 1 hour has passed (3600000 ticks at 1000Hz)
    state.resetTick = 1000000;
    readCurrentTick_fake.return_val = 4600000; // 3600000 ticks later
    
    // Act
    deviceStateStrings_t result = initDeviceStateStringObject(state);
    
    // Assert - 3600000 ticks * 1000ms/s / 1000 ticks/s = 3600000ms (1 hour)
    TEST_ASSERT_EQUAL_STRING("3600000", result.millisSinceLastReset);
}

void test_client_communication_get_queried_json_with_time_elapsed(void)
{
    // Arrange - simulate 10 seconds have passed
    state.resetTick = 50000;
    readCurrentTick_fake.return_val = 60000; // 10000 ticks later
    
    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t jsonBufferOffset = 0;

    // Act
    bool result = getQueriedJSON(state, GET_ALL, jsonBuffer, &jsonBufferOffset);

    // Assert
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_EQUAL_STRING(
        "\"stepCount\": \"1000\", \"distanceTravelledKm\": \"5\", \"stepGoal\": \"2000\", "
        "\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", "
        "\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", "
        "\"millisSinceLastReset\": \"10000\", ",
        jsonBuffer
    );
}

void test_client_communication_client_get_response_json_with_elapsed_time(void)
{
    // Arrange - simulate 2.5 seconds have passed
    state.resetTick = 200000;
    readCurrentTick_fake.return_val = 202500; // 2500 ticks later
    
    char* buffer = clientGetResponseJSON("fm!get", state);
    
    // Assert - 2500 ticks * 1000ms/s / 1000 ticks/s = 2500ms
    TEST_ASSERT_EQUAL_STRING(
        "{\"stepCount\": \"1000\", \"distanceTravelledKm\": \"5\", \"stepGoal\": \"2000\", "
        "\"stepUnitSetting\": \"percentage\", \"distanceUnitSetting\": \"miles\", "
        "\"currentScreenName\": \"distance\", \"currentModeName\": \"debug\", "
        "\"millisSinceLastReset\": \"2500\", \"status\": \"ok\"}",
        buffer
    );
}

void test_client_communication_handle_fm_command_set_goal_boundary_values(void)
{
    // Test maximum valid goal value
    const char* result = handleFmCommand("set_goal=65535", state, NULL, NULL);
    TEST_ASSERT_EQUAL_STRING("ok", result);
    TEST_ASSERT_EQUAL(65535, deviceStatePostSetGoal_fake.arg0_val);
    
    // Test value too large
    result = handleFmCommand("set_goal=65536", state, NULL, NULL);
    TEST_ASSERT_EQUAL_STRING("error: number too large", result);
    
    // Test empty goal value
    result = handleFmCommand("set_goal=", state, NULL, NULL);
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
}

void test_client_communication_parse_fm_command_boundary_cases(void)
{
    TEST_ASSERT_EQUAL(CMD_SET_GOAL, parseFmCommand("set_goal=0"));
    TEST_ASSERT_EQUAL(CMD_SET_GOAL, parseFmCommand("set_goal=123"));
    TEST_ASSERT_EQUAL(CMD_UNKNOWN, parseFmCommand("set_goal"));
    TEST_ASSERT_EQUAL(CMD_UNKNOWN, parseFmCommand(""));
}

void test_client_communication_process_client_command_edge_cases(void)
{
    char jsonBuffer[JSON_BUFFER_SIZE];
    uint16_t offset = 0;
    
    // Test command without fm! prefix
    const char* result = processClientCommand("get", state, jsonBuffer, &offset);
    TEST_ASSERT_EQUAL_STRING("error: invalid fm command", result);
    
    // Test fm!test without proper suffix
    result = processClientCommand("fm!test", state, jsonBuffer, &offset);
    TEST_ASSERT_EQUAL_STRING("error: invalid test command", result);
}

void test_client_communication_handle_test_command_edge_cases(void)
{
    // Test with leading/trailing spaces in number
    const char* result = handleTestCommand("_steps= 123 ", state);
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
    
    // Test with negative number
    result = handleTestCommand("_steps=-100", state);
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
    
    // Test with empty steps value
    result = handleTestCommand("_steps=", state);
    TEST_ASSERT_EQUAL_STRING("error: invalid number", result);
}