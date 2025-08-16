/*
 * serial_sender.h
 *
 * Sends comma-separated values over serial to a plotter
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *
 *  FitnessThur9-1
 */

#ifndef SERIAL_INTERFACE_H_
#define SERIAL_INTERFACE_H_


#define MAX_SERIAL_STR_LEN 32

void serialInit (void); // Init this library
void serialSend (char *pucBuffer); // Send an arbitrary string over serial
char* serialRecieve (char* receiveStr, uint16_t maxLength);



#endif /* SERIAL_INTERFACE_H_ */
