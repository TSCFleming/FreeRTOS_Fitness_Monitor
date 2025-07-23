#include "average.h"
#include "unity.h"
#define DEFAULT_BUFFER_SIZE 3

static Average_t* runningAverage;

void setUp(void)
{
    runningAverage = initAverage(DEFAULT_BUFFER_SIZE);
}

void tearDown(void)
{
    freeAverage(runningAverage);
}


void test_average_initialises_average(void)
{
    TEST_ASSERT_EQUAL(runningAverage->length, DEFAULT_BUFFER_SIZE);
}

void test_add_one_value(void)
{
    addValue(runningAverage, 1);
    TEST_ASSERT_EQUAL(runningAverage->data[runningAverage->writePointer-1], 1);

}

void test_returns_average(void)
{
    addValue(runningAverage, 1);
    addValue(runningAverage, 2);
    addValue(runningAverage, 3);

    int16_t average = averageBufferContents(runningAverage);

    TEST_ASSERT_EQUAL(average, 2);
}


void test_overwrite_first_value(void)
{
    addValue(runningAverage, 1);
    addValue(runningAverage, 1);
    addValue(runningAverage, 1);
    addValue(runningAverage, 2);

    TEST_ASSERT_EQUAL(runningAverage->data[0], 2);
}


void test_buffer_too_large(void)
{
    Average_t* largeBuffer = initAverage(SIZE_MAX+1);

    TEST_ASSERT_NULL(largeBuffer);
}


void test_buffer_too_small(void)
{
    Average_t* largeBuffer = initAverage(0);

    TEST_ASSERT_NULL(largeBuffer);
}

void test_empty_buffer_average(void)
{
    int16_t average = averageBufferContents(runningAverage);
    TEST_ASSERT_EQUAL(average, 0);
}


void test_overflow_handling(void)
{
    addValue(runningAverage, INT16_MAX);
    addValue(runningAverage, INT16_MAX);
    addValue(runningAverage, INT16_MAX);
    
    int16_t average = averageBufferContents(runningAverage);
    TEST_ASSERT_EQUAL(average, INT16_MAX);
}


void test_negative_values(void)
{
    addValue(runningAverage, -1);
    addValue(runningAverage, -2);
    addValue(runningAverage, -3);

    int16_t average = averageBufferContents(runningAverage);
    TEST_ASSERT_EQUAL(average, -2);
}

void test_mixed_values(void)
{
    addValue(runningAverage, -1);
    addValue(runningAverage, 0);
    addValue(runningAverage, 1);

    int16_t average = averageBufferContents(runningAverage);
    TEST_ASSERT_EQUAL(average, 0);
}


void test_overflow_handling_negative(void)
{
    addValue(runningAverage, INT16_MIN);
    addValue(runningAverage, INT16_MIN);
    addValue(runningAverage, INT16_MIN);
    
    int16_t average = averageBufferContents(runningAverage);
    TEST_ASSERT_EQUAL(average, INT16_MIN);
}