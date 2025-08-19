#include "IIRFilter.h"
#include "fff.h"

#define FFF_IIRFILTER_FAKES_LIST(FUNC) \
    FUNC(writeToBuffer); \
    FUNC(updateFilteredBuffer);

DECLARE_FAKE_VOID_FUNC(writeToBuffer, float, float*, size_t);
DECLARE_FAKE_VOID_FUNC(updateFilteredBuffer, const FilterCoefficients_t*, float*, float*);