add_tiva_executable(fitness-tracker
    accelerometer.c
    ADC_handler.c
    user_input.c
    buttons4.c
    display.c
    i2c_driver.c
    serial_interface.c
    fitness_monitor_main.c
    switches.c
    clock.c
    step_logic.c
    average.c
    client_communication.c
    IIRFilter.c
    device_state.c
    adc_hal_tiva.c
    display_hal_tiva.c
    serial_hal_tiva.c
    user_input_hal_tiva.c
    accelerometer_hal_tiva.c
    clock_hal_tiva.c
)
target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
