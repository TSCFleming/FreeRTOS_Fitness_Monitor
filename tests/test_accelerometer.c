#include "fff.h"
#include "unity.h"
#include "accelerometer.h"
#include <string.h>

DEFINE_FFF_GLOBALS;

#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/i2c_mock.h"
#include "tiva_mocks/gpio_mock.h"
#include "driverlib/pin_map.h"

#define ADXL345_MG_PER_LSB 3.9f


void reset_fff(void)
{
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_I2C_FAKES_LIST(RESET_FAKE);
    FFF_GPIO_FAKES_LIST(RESET_FAKE);
    
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

void setUp(void) {
    reset_fff();
    // Reset custom fakes to ensure clean state
    I2CGenTransmit_fake.custom_fake = NULL;
}

void tearDown(void) {
    // No teardown needed for this test
}

void test_accelerometer_init_enables_peripheral(void) {
    // Act
    accelerometerInit();

    // Assert
    TEST_ASSERT_GREATER_OR_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
}

void test_getAccelerometerData_calls_i2c_with_correct_parameters(void) {
    // Act
    accelerometerGet();

    // Assert - Check only the last call (should be the READ operation)
    TEST_ASSERT_GREATER_OR_EQUAL(1, I2CGenTransmit_fake.call_count);
    // Get the last call index
    int lastCall = I2CGenTransmit_fake.call_count - 1;
    TEST_ASSERT_EQUAL(6, I2CGenTransmit_fake.arg1_history[lastCall]);
    TEST_ASSERT_EQUAL(READ, I2CGenTransmit_fake.arg2_history[lastCall]);
}

// Custom fake function for I2C transmit with positive values
char i2c_transmit_positive_values(char* pbData, int32_t cSize, bool fRW, char bAddr) {
    if (fRW == READ && cSize == 6 ) {
        // Fill contiguous 6 bytes starting at pbData[1]
        const char data[6] = { 0x34, 0x12, 0x78, 0x56, 0x00, 0x1A };
        memcpy(&pbData[1], data, 6);
    }
    return 0;
}

void test_getAccelerometerData_processes_positive_values_correctly(void) {
    // Arrange - ensure init traffic is done, then set the READ fake
    accelerometerInit();
    I2CGenTransmit_fake.custom_fake = i2c_transmit_positive_values;

    // Act
    vector3_t result = accelerometerGet();

    // Assert
    TEST_ASSERT_EQUAL_HEX16(0x1234, result.x);
    TEST_ASSERT_EQUAL_HEX16(0x5678, result.y);
    TEST_ASSERT_EQUAL_HEX16(0x1A00, result.z);
}

// Custom fake function for I2C transmit with negative values
char i2c_transmit_negative_values(char* pbData, int32_t cSize, bool fRW, char bAddr) {
    if (fRW == READ && cSize == 6) {
        const char data[6] = { 0xFF, 0xFF, 0x00, 0x80, 0x01, 0x80 };
        memcpy(&pbData[1], data, 6);
    }
    return 0;
}

void test_getAccelerometerData_processes_negative_values_correctly(void) {
    // Arrange
    accelerometerInit();
    I2CGenTransmit_fake.custom_fake = i2c_transmit_negative_values;

    // Act
    vector3_t result = accelerometerGet();

    // Assert
    TEST_ASSERT_EQUAL_HEX16(0xFFFF, result.x);
    TEST_ASSERT_EQUAL_HEX16(0x8000, result.y);
    TEST_ASSERT_EQUAL_HEX16(0x8001, result.z);
}

// Custom fake function for I2C transmit with zero values
char i2c_transmit_zero_values(char* pbData, int32_t cSize, bool fRW, char bAddr) {
    if (fRW == READ && cSize == 6) {
        const char data[6] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
        memcpy(&pbData[1], data, 6);
    }
    return 0;
}

void test_getAccelerometerData_processes_zero_values_correctly(void) {
    // Arrange
    accelerometerInit();
    I2CGenTransmit_fake.custom_fake = i2c_transmit_zero_values;

    // Act
    vector3_t result = accelerometerGet();

    // Assert
    TEST_ASSERT_EQUAL_HEX16(0x0000, result.x);
    TEST_ASSERT_EQUAL_HEX16(0x0000, result.y);
    TEST_ASSERT_EQUAL_HEX16(0x0000, result.z);
}


void test_accelerometer_convert_to_mg(void)
{
    // Arrange
    vector3_t rawData = { .x = 0x1234, .y = 0x5678, .z = 0x1A00 };
    float mgPerLSB = ADXL345_MG_PER_LSB; // Example conversion factor

    float expectedX = rawData.x * mgPerLSB;
    float expectedY = rawData.y * mgPerLSB;
    float expectedZ = rawData.z * mgPerLSB;

    TEST_ASSERT_FLOAT_WITHIN(0.01f, expectedX, accelerometer_convert_to_mg(rawData.x));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, expectedY, accelerometer_convert_to_mg(rawData.y));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, expectedZ, accelerometer_convert_to_mg(rawData.z));
}
