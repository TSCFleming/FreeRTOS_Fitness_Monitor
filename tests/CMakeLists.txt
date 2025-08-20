cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

enable_testing()
add_subdirectory(unity)

add_compile_definitions(UNIT_TEST)

set(SRC_DIR ../target/src)
set(MOCKS_DIR mocks)
set(TIVAWARE_DIR ../target/libs/tivaware)
set(LIBS_DIR ../target/libs)


add_unity_test(test_example examples/test_example.c)

# test double example
set(TEST_DOUBLES_DIR examples/test_doubles)
add_unity_test(test_doubles_example 
    ${TEST_DOUBLES_DIR}/test_unit.c 
    ${TEST_DOUBLES_DIR}/unit.c 
    ${TEST_DOUBLES_DIR}/dependency_mock.c)
target_include_directories(test_doubles_example PRIVATE ${TEST_DOUBLES_DIR})

# circular buffer test example
set(CIRCULAR_BUFFER_DIR examples/circular_buffer)
add_unity_test(test_circular_buffer 
    ${CIRCULAR_BUFFER_DIR}/test_circular_buffer.c 
    ${CIRCULAR_BUFFER_DIR}/circBufT.c)
target_include_directories(test_circular_buffer PRIVATE ${CIRCULAR_BUFFER_DIR})

# stack test example
set(STACK_DIR examples/stack)
add_unity_test(test_stack 
    ${STACK_DIR}/test_stack.c 
    ${STACK_DIR}/stack.c) 
target_include_directories(test_stack PRIVATE ${STACK_DIR})

# Average module (uncomment below when using)
add_unity_test(test_average 
   test_average.c 
   ${SRC_DIR}/average.c)
target_include_directories(test_average PRIVATE ${SRC_DIR})


add_unity_test(test_IIRFilter 
   test_IIRFilter.c 
   ${SRC_DIR}/IIRFilter.c)
target_include_directories(test_IIRFilter PRIVATE ${SRC_DIR})


# Display module (uncomment below when using)
add_unity_test(test_display 
   test_display.c 
   ${SRC_DIR}/display.c
   ${SRC_DIR}/display_hal_tiva.c
   ${TIVAWARE_DIR}/utils/ustdlib.c
   ${MOCKS_DIR}/tiva_mocks/OrbitOLEDInterface_mock.c
   ${MOCKS_DIR}/device_state_mock.c
   ${MOCKS_DIR}/clock_mock.c)
target_include_directories(test_display PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR} ${LIBS_DIR})


add_unity_test(test_client_communication
   test_client_communication.c 
   ${SRC_DIR}/client_communication.c
   ${MOCKS_DIR}/device_state_mock.c
   ${MOCKS_DIR}/serial_interface_mock.c
   ${MOCKS_DIR}/device_state_mock.c
   ${MOCKS_DIR}/clock_mock.c)
target_include_directories(test_client_communication PRIVATE ${SRC_DIR} ${MOCKS_DIR})


# ADC_handler module (uncomment below when using)
add_unity_test(test_adc_handler 
    test_adc_handler.c
    ${SRC_DIR}/ADC_handler.c
    ${SRC_DIR}/adc_hal_tiva.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/average_mock.c)
target_include_directories(test_adc_handler PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})

add_unity_test(test_serial_interface 
   test_serial_interface.c
   ${SRC_DIR}/serial_interface.c
   ${SRC_DIR}/serial_hal_tiva.c
   ${MOCKS_DIR}/tiva_mocks/uart_mock.c
   ${MOCKS_DIR}/tiva_mocks/gpio_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c)
target_include_directories(test_serial_interface PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})



add_unity_test(test_user_input 
   test_user_input.c 
   ${SRC_DIR}/user_input.c
   ${SRC_DIR}/user_input_hal_tiva.c
   ${MOCKS_DIR}/tiva_mocks/gpio_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
   ${MOCKS_DIR}/buttons4_mock.c
   ${MOCKS_DIR}/display_mock.c
   ${MOCKS_DIR}/switches_mock.c
   ${MOCKS_DIR}/adc_handler_mock.c
   ${MOCKS_DIR}/device_state_mock.c
   ${MOCKS_DIR}/clock_mock.c)
target_include_directories(test_user_input PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})


add_unity_test(test_accelerometer 
   test_accelerometer.c  
   ${SRC_DIR}/accelerometer.c
   ${SRC_DIR}/accelerometer_hal_tiva.c
   ${MOCKS_DIR}/tiva_mocks/gpio_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
   ${MOCKS_DIR}/tiva_mocks/i2c_mock.c)
target_include_directories(test_accelerometer PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})



add_unity_test(test_device_state 
   test_device_state.c  
   ${SRC_DIR}/device_state.c
   ${MOCKS_DIR}/task_mock.c
   ${MOCKS_DIR}/clock_mock.c
   ${MOCKS_DIR}/queue_mock.c)
target_include_directories(test_device_state PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})



add_unity_test(test_clock
   test_clock.c
   ${SRC_DIR}/clock.c
   ${SRC_DIR}/clock_hal_tiva.c
   ${MOCKS_DIR}/task_mock.c
   ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c)
target_include_directories(test_clock PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})



add_unity_test(test_step_logic
   test_step_logic.c
   ${SRC_DIR}/step_logic.c
   ${MOCKS_DIR}/accelerometer_mock.c
   ${MOCKS_DIR}/device_state_mock.c
   ${MOCKS_DIR}/clock_mock.c
   ${MOCKS_DIR}/IIRFilter_mock.c
   ${MOCKS_DIR}/serial_interface_mock.c)
target_include_directories(test_step_logic PRIVATE ${SRC_DIR} ${MOCKS_DIR} ${TIVAWARE_DIR})


