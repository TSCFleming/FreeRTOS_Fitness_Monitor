#include "IIRFilter_mock.h"

DEFINE_FAKE_VOID_FUNC(IIRFilter_writeToBuffer, float, float*, size_t);
DEFINE_FAKE_VOID_FUNC(IIRFilter_updateFilteredBuffer, const FilterCoefficients_t*, float*, float*);