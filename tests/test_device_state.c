#include "device_state.h"
#include "FreeRTOS.h"
#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS;
#include "task_mock.h"
#include "clock_mock.h"
#include "queue_mock.h"



void reset_fff(void)
{
    FFF_TASK_FAKES_LIST(RESET_FAKE);
    FFF_CLOCK_FAKES_LIST(RESET_FAKE);
    FFF_QUEUE_FAKES_LIST(RESET_FAKE);
}


void setUp(void)
{
    reset_fff();
    xQueueCreate_fake.return_val = (QueueHandle_t) 1;
    xQueueSend_fake.return_val = pdPASS;
}

void tearDown(void)
{

}


void test_device_state_initialises_queues(void)
{
    // Act
    initDeviceState();

    // Assert
    TEST_ASSERT_EQUAL(3, xQueueCreate_fake.call_count);

}

void test_deviceStatePostSetDisplayMode_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint8_t mode = DISPLAY_DISTANCE;

    // Act
    BaseType_t result = deviceStatePostSetDisplayMode(mode, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}


void test_deviceStatePostIncrementSteps_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint32_t delta = 100;

    // Act
    BaseType_t result = deviceStatePostIncrementSteps(delta, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetSteps_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint32_t steps = 500;

    // Act
    BaseType_t result = deviceStatePostSetSteps(steps, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostResetWorkout_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();

    // Act
    BaseType_t result = deviceStatePostResetWorkout(0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetGoal_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint32_t goal = 10000;

    // Act
    BaseType_t result = deviceStatePostSetGoal(goal, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetUnits_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint8_t units = UNITS_SI;

    // Act
    BaseType_t result = deviceStatePostSetUnits(units, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetDebug_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    bool debug = true;

    // Act
    BaseType_t result = deviceStatePostSetDebug(debug, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetFlashMessage_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    const char* msg = "Test Flash Message";

    // Act
    BaseType_t result = deviceStatePostSetFlashMessage(msg, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostClearFlashMessage_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();

    // Act
    BaseType_t result = deviceStatePostClearFlashMessage(0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetGoalReached_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    bool reached = true;

    // Act
    BaseType_t result = deviceStatePostSetGoalReached(reached, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetWorkoutStartTick_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    unsigned long tick = 1000;

    // Act
    BaseType_t result = deviceStatePostSetWorkoutStartTick(tick, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetNewGoal_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    uint32_t newGoal = 15000;

    // Act
    BaseType_t result = deviceStatePostSetNewGoal(newGoal, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}   

void test_deviceStatePostWorkoutStarted_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    bool started = true;

    // Act
    BaseType_t result = deviceStatePostWorkoutStarted(started, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

void test_deviceStatePostSetResetTick_sends_message_to_queue(void)
{
    // Arrange
    initDeviceState();
    unsigned long tick = 2000;

    // Act
    BaseType_t result = deviceStatePostSetResetTick(tick, 0);

    // Assert
    TEST_ASSERT_EQUAL(pdPASS, result);
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count);
}

// New comprehensive test cases

void test_device_state_post_functions_handle_queue_failure(void)
{
    // Arrange
    initDeviceState();
    xQueueSend_fake.return_val = errQUEUE_FULL;

    // Act & Assert
    TEST_ASSERT_EQUAL(errQUEUE_FULL, deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0));
    TEST_ASSERT_EQUAL(errQUEUE_FULL, deviceStatePostIncrementSteps(100, 0));
    TEST_ASSERT_EQUAL(errQUEUE_FULL, deviceStatePostSetSteps(500, 0));
    TEST_ASSERT_EQUAL(errQUEUE_FULL, deviceStatePostResetWorkout(0));
}

void test_device_state_post_functions_with_different_tick_values(void)
{
    // Arrange
    initDeviceState();
    TickType_t testTicks = 100;

    // Act
    deviceStatePostSetDisplayMode(DISPLAY_DISTANCE, testTicks);
    deviceStatePostIncrementSteps(50, testTicks);
    deviceStatePostSetGoal(2000, testTicks);

    // Assert
    TEST_ASSERT_EQUAL(3, xQueueSend_fake.call_count);
    // Verify the tick parameter was passed correctly
    TEST_ASSERT_EQUAL(testTicks, xQueueSend_fake.arg2_history[0]);
    TEST_ASSERT_EQUAL(testTicks, xQueueSend_fake.arg2_history[1]);
    TEST_ASSERT_EQUAL(testTicks, xQueueSend_fake.arg2_history[2]);
}

void test_device_state_boundary_values(void)
{
    // Arrange
    initDeviceState();

    // Act & Assert - Test boundary values
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostSetSteps(0, 0));
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostSetSteps(UINT32_MAX, 0));
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostSetGoal(1, 0));
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostSetGoal(UINT32_MAX, 0));
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostIncrementSteps(1, 0));
    TEST_ASSERT_EQUAL(pdPASS, deviceStatePostIncrementSteps(UINT32_MAX, 0));
}

void test_device_state_multiple_operations_sequence(void)
{
    // Arrange
    initDeviceState();

    // Act - Perform multiple operations in sequence
    deviceStatePostSetDisplayMode(DISPLAY_STEPS, 0);
    deviceStatePostIncrementSteps(100, 0);
    deviceStatePostSetGoal(1000, 0);
    deviceStatePostSetUnits(UNITS_ALTERNATE, 0);
    deviceStatePostSetDebug(true, 0);

    // Assert
    TEST_ASSERT_EQUAL(5, xQueueSend_fake.call_count);
}

void test_device_state_flash_message_operations(void)
{
    // Arrange
    initDeviceState();
    const char* message1 = "Test Message 1";
    const char* message2 = "";
    const char* longMessage = "This is a very long message that exceeds normal length";

    // Act
    deviceStatePostSetFlashMessage(message1, 0);
    deviceStatePostSetFlashMessage(message2, 0);
    deviceStatePostSetFlashMessage(longMessage, 0);
    deviceStatePostClearFlashMessage(0);

    // Assert
    TEST_ASSERT_EQUAL(4, xQueueSend_fake.call_count);
}



void test_device_state_null_flash_message_handling(void)
{
    // Arrange
    initDeviceState();

    // Act
    deviceStatePostSetFlashMessage(NULL, 0);
    deviceStatePostClearFlashMessage(0);

    // Assert
    TEST_ASSERT_EQUAL(2, xQueueSend_fake.call_count);
}
