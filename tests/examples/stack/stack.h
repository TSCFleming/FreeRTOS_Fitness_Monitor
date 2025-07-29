#ifndef STACK_H_
#define STACK_H_

// *******************************************************
// 
// stack.h
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    uint32_t *data;  // Pointer to the stack data
    uint8_t size;   // Maximum size of the stack
    uint8_t top;    // Index of the top element in the stack
} Stack_t;

void stack_free(Stack_t *stack);
Stack_t* stack_init(uint8_t size);
uint32_t stack_pop(Stack_t *stack);
bool stack_push(Stack_t *stack, uint32_t value);
uint8_t stack_get_current_size(Stack_t* stack);
uint32_t stack_peek(Stack_t* stack,uint8_t index);


#endif /*STACK_H_*/
