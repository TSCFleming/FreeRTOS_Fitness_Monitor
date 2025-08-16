add_tiva_executable(fitness-tracker
    accelerometer.c
    ADC_read.c
    user_input.c
    buttons4.c
    display.c
    i2c_driver.c
    serial_sender.c
    step_counter_main.c
    switches.c
    clock.c
    step_logic.c
    average.c
    adc_hal_tiva.c
    display_hal_tiva.c
)
target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
