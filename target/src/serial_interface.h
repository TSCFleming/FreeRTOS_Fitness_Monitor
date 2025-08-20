/*
 * Project: ENCE464 Fitness monitor v2
 * File: serial_interface.h
 * Authors: Ben Hassidi, Reuben Smitheram, Thomas Fleming
 * Date: 2025-08-20
 */

#ifndef SERIAL_INTERFACE_H_
#define SERIAL_INTERFACE_H_

#include "serial_hal.h"

void serialInit (void); // Init this library
void serialSendWithNewline (char *pucBuffer);
char* serialRecieveUntilNewline (char* receiveStr, uint16_t maxLength);

#endif /* SERIAL_INTERFACE_H_ */
