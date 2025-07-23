#include "unity.h"

#include "stack.h"


#define DEFAULT_STACK_SIZE_LIMIT 10
void setUp(void)
{
    
}

void tearDown(void)
{
    
}


void test_create_stack(void)
{
 Stack_t* stack = stack_init(10);
}

void test_when_stack_created_then_size_is_zero(void)
{
 // Act
 Stack_t* stack = stack_init(DEFAULT_STACK_SIZE_LIMIT);
 // Assert
 TEST_ASSERT_EQUAL(0, stack_get_size(stack));
}
