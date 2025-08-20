/*
 * Project: ENCE464 Fitness monitor v2
 * File: display_hal.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include <stdint.h>
#include <stdint.h>
#include <stdarg.h>
#include <stddef.h>


// Initialise the display hardware
void display_hal_init(void);

// Draw a string to the display at (column, row)
void display_hal_draw_string(const char *str, uint32_t col, uint32_t row);

// Get the display width for the current hardware
uint8_t display_hal_get_width(void);

// Device-dependent formatted string function
int display_hal_snprintf(char *buf, size_t size, const char *fmt, ...);