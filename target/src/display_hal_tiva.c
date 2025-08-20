/*
 * Project: ENCE464 Fitness monitor v2
 * File: display_hal_tiva.c
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#include "display_hal.h"
#include "OrbitOLED/OrbitOLEDInterface.h"
#include "utils/ustdlib.h"


#define TIVA_DISPLAY_WIDTH 16

void display_hal_init(void) {
    OLEDInitialise();
}

void display_hal_draw_string(const char *str, uint32_t col, uint32_t row) {
    OLEDStringDraw(str, col, row);
}

uint8_t display_hal_get_width(void) {
    return TIVA_DISPLAY_WIDTH;
}

int display_hal_snprintf(char *buf, size_t size, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int ret = uvsnprintf(buf, size, fmt, args);
    va_end(args);
    return ret;
}