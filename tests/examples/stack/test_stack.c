#include "unity.h"
#include "stack.h"


#define DEFAULT_STACK_SIZE_LIMIT 3

Stack_t* stack;
void setUp(void)
{
    stack = stack_init(DEFAULT_STACK_SIZE_LIMIT);
}

void tearDown(void)
{
    stack_free(stack);
}

void test_stack_size_limit(void)
{
    stack = stack_init(0);
    TEST_ASSERT_NULL(stack);
}

void test_stack_created_then_size_is_zero(void)
{
 // Assert
 TEST_ASSERT_EQUAL(0, stack_get_size(stack));
}

void test_stack_size_increments(void)
{
    stack_push(stack, 1);
    TEST_ASSERT_EQUAL(1, stack_get_size(stack));
}

void test_stack_top_increments(void)
{
    stack_push(stack, 1);
    TEST_ASSERT_EQUAL(1,stack->top);
}

void test_stack_stores_value(void)
{
    TEST_ASSERT_EQUAL(0,stack->data[0]);
    stack_push(stack, 1);
    TEST_ASSERT_EQUAL(1,stack->data[0]);
}

void test_stack_pop_one_val(void)
{
    stack_push(stack,1);
    uint32_t val = stack_pop(stack);
    TEST_ASSERT_EQUAL(1, val);
    TEST_ASSERT_EQUAL(0, stack->top);
}

void test_stack_LIFO(void)
{
    stack_push(stack,1);
    stack_push(stack,2);
    stack_push(stack,3);

    uint32_t val = stack_pop(stack);
    TEST_ASSERT_EQUAL(3, val);
    val = stack_pop(stack);
    TEST_ASSERT_EQUAL(2, val);
    val = stack_pop(stack);
    TEST_ASSERT_EQUAL(1, val);
}


void test_stack_peek(void)
{
    stack_push(stack,1);
    uint32_t val = stack_peek(stack);
    TEST_ASSERT_EQUAL(1, val);
    stack_push(stack,2);
    val = stack_peek(stack);
    TEST_ASSERT_EQUAL(2, val);
    stack_push(stack,3);
    val = stack_peek(stack);
    TEST_ASSERT_EQUAL(3, val);
}


void test_stack_pushing_past_limit(void)
{
    stack_push(stack,1);
    stack_push(stack,2);
    stack_push(stack,3);
    TEST_ASSERT_FALSE(stack_push(stack, 4));
}

void test_stack_pop_off_empty(void)
{
    TEST_ASSERT_EQUAL(0, stack_pop(stack));
}

void test_stack_filled_then_empty_stack_pop(void)
{
    stack_push(stack,1);
    stack_push(stack,2);
    stack_push(stack,3);
    stack_pop(stack);
    stack_pop(stack);
    stack_pop(stack);

    TEST_ASSERT_EQUAL(0, stack_pop(stack));
}