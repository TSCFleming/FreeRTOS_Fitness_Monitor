#ifndef SERIAL_HAL_H_
#define SERIAL_HAL_H_

#include <stdint.h>
#include <stdbool.h>

#define MAX_SERIAL_STR_LEN 32

void serial_hal_init(void); // Initialise the serial hardware
void serial_hal_send(const char *str); // Send a string over serial
bool serial_hal_char_avail(void); // Check if a character is available to read
char serial_hal_char_get(void);

#endif