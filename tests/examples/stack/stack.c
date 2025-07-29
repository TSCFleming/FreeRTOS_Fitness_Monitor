// *******************************************************
// 
// stack.c
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include "stack.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>




Stack_t* stack_init(uint8_t size)
{
    if (size <= 0) {
        return NULL; // Invalid size
    }
    
    Stack_t* stack = calloc(1, sizeof(Stack_t));
    stack->data = (uint32_t *)calloc(sizeof(uint32_t), size);
    stack->size = size;
    stack->top = 0; // Stack is initially empty

    return stack;
}

uint32_t stack_pop(Stack_t *stack)
{   
    if (stack == NULL || stack->top == 0){
        return 0;
    }
    stack->top--;
    return stack->data[stack->top];
}

void stack_free(Stack_t *stack)
{
    if (stack != NULL)
    {
        free(stack->data);
        free(stack);
    }

}
bool stack_push(Stack_t *stack, uint32_t value)
{
    if (stack->top >= stack->size) {
        return false;
    }
    stack->data[stack->top] = value;
    stack->top++;
    return true;
}

uint32_t stack_peek(Stack_t* stack,uint8_t index) 
{
    if (stack != NULL)
    {
        return stack->data[index];
    } else {
        return 0;
    }
}
uint8_t stack_get_current_size(Stack_t* stack) {
    if (stack != NULL) {
        return stack->top;
    } else {
        return 0;
    }
    
};

