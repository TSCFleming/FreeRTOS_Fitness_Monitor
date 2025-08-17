#ifndef GPIO_PA0_U0RX
#define GPIO_PA0_U0RX 0
#endif
#ifndef GPIO_PA1_U0TX
#define GPIO_PA1_U0TX 1
#endif


#include "fff.h"
#include "unity.h"
#include "tiva_mocks/sysctl_mock.h"
#include "tiva_mocks/uart_mock.h"
#include "driverlib/pin_map.h"
#include "serial_interface.h"
#include "serial_hal.h"

#define MAX_UART_SEQ 12  // Length of "Hello\nWorld\n"
static char uart_sequence[MAX_UART_SEQ] = {'H','e','l','l','o','\n','W','o','r','l','d', '\n'};
static uint8_t uart_index = 0;


bool UARTCharsAvail_fake_custom(uint32_t arg0) {
    // Return 1 if there are characters left, 0 otherwise
    return uart_index < MAX_UART_SEQ;
}

int32_t UARTCharGetNonBlocking_fake_custom(uint32_t arg0) {
    // Return next character from sequence
    if (uart_index < MAX_UART_SEQ) {
        return uart_sequence[uart_index++];
    }
    return 0;
}

DEFINE_FFF_GLOBALS;

void reset_fff(void)
{
    uart_index = 0;
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
    UARTCharsAvail_fake.custom_fake = UARTCharsAvail_fake_custom;
    UARTCharGetNonBlocking_fake.custom_fake = UARTCharGetNonBlocking_fake_custom;
}

void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    
}


void test_serial_init_initialises(void)
{
    serialInit();
    // Assert
    TEST_ASSERT_EQUAL(2, SysCtlPeripheralEnable_fake.call_count);
}


void test_serial_sends_data(void)
{
    // Arrange
    char* data = "Hello, World!";
    
    // Act
    serialSendWithNewline(data);
    
    
    for (size_t i = 0; i < strlen(data); i++) {
        TEST_ASSERT_EQUAL(data[i], UARTCharPut_fake.arg1_history[i]);
    }
}

void test_serial_send_calls_uart_char_put(void)
{
    // Arrange
    char* data = "Test Data";
    
    // Act
    serialSendWithNewline(data);
    
    // Assert
    size_t i;
    TEST_ASSERT_EQUAL(strlen(data) + 1, UARTCharPut_fake.call_count);
    for (i = 0; i < strlen(data); i++) {
        TEST_ASSERT_EQUAL(data[i], UARTCharPut_fake.arg1_history[i]);
    }
    TEST_ASSERT_EQUAL('\n', UARTCharPut_fake.arg1_history[i]);
}

void test_serialRecieveUntilNewline_over_multiple_calls(void) {
    char receiveStr[MAX_SERIAL_STR_LEN];
    char* ret;
    
    // First call: should return "Hello"
    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("Hello", ret);

    // Second call: should return "World"
    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("World", ret);
}

void test_serialRecieveUntilNewline_partial_input_returns_null(void) {
    char receiveStr[MAX_SERIAL_STR_LEN];
    char* ret;

    // Set UART sequence to only part of a line
    static const char partial_seq[] = {'H','e','l','l','o', '\0', '\0', '\0', '\0', '\0', '\0', '\0'};
    uart_index = 0;
    for (int i = 0; i < sizeof(partial_seq); i++) {
        ((char*)uart_sequence)[i] = partial_seq[i];
    }



    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NULL(ret);  // Should be NULL because no newline yet
}

void test_serialRecieveUntilNewline_empty_input_returns_null(void) {
    char receiveStr[MAX_SERIAL_STR_LEN];
    char* ret;

    uart_index = MAX_UART_SEQ;  // No data left
    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NULL(ret);
}

void test_serialRecieveUntilNewline_ignores_carriage_return(void) {
    char receiveStr[MAX_SERIAL_STR_LEN];
    char* ret;

    static const char seq_with_cr[] = {'H','e','l','l','o','\r','\n'};
    uart_index = 0;
    for (int i = 0; i < sizeof(seq_with_cr); i++) {
        ((char*)uart_sequence)[i] = seq_with_cr[i];
    }

    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("Hello", ret);  // CR is ignored
}

void test_serialRecieveUntilNewline_handles_buffer_overflow(void) {
    char receiveStr[6];  // Small buffer
    char* ret;

    static const char long_seq[] = {'1','2','3','4','5','6','7','\n'};
    uart_index = 0;
    for (int i = 0; i < sizeof(long_seq); i++) {
        ((char*)uart_sequence)[i] = long_seq[i];
    }

    ret = serialRecieveUntilNewline(receiveStr, sizeof(receiveStr));
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING_LEN("12345", receiveStr, 5);  // Should truncate
}


void test_serialRecieveUntilNewline_multiple_newlines(void) {
    char receiveStr[MAX_SERIAL_STR_LEN];
    char* ret;

    static const char seq[] = {'\n','\n','H','i','\n'};
    uart_index = 0;
    for (int i = 0; i < sizeof(seq); i++) {
        ((char*)uart_sequence)[i] = seq[i];
    }

    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("", ret);  // First empty line

    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("", ret);  // Second empty line

    ret = serialRecieveUntilNewline(receiveStr, MAX_SERIAL_STR_LEN);
    TEST_ASSERT_NOT_NULL(ret);
    TEST_ASSERT_EQUAL_STRING("Hi", ret);  // Third line
}