#include "fff.h"
#include "average.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_AVERAGE_FAKES_LIST(FUNC) \
    FUNC(averageBufferInit)               \
    FUNC(averageBufferAddValue)          \
    FUNC(averageBufferContents)                \
    FUNC(averageBufferFree)      

DECLARE_FAKE_VALUE_FUNC(Average_t*, averageBufferInit, uint8_t);
DECLARE_FAKE_VOID_FUNC(averageBufferAddValue, Average_t*, int16_t);
DECLARE_FAKE_VALUE_FUNC(int16_t, averageBufferContents, Average_t*);
DECLARE_FAKE_VOID_FUNC(averageBufferFree, Average_t*);
