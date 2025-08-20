#include "IIRFilter.h"
#include "fff.h"

#define FFF_IIRFILTER_FAKES_LIST(FUNC) \
    FUNC(IIRFilter_writeToBuffer); \
    FUNC(IIRFilter_updateFilteredBuffer);

DECLARE_FAKE_VOID_FUNC(IIRFilter_writeToBuffer, float, float*, size_t);
DECLARE_FAKE_VOID_FUNC(IIRFilter_updateFilteredBuffer, const FilterCoefficients_t*, float*, float*);