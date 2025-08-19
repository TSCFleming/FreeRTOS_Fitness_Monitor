#include "IIRFilter_mock.h"

DEFINE_FAKE_VOID_FUNC(writeToBuffer, float, float*, size_t);
DEFINE_FAKE_VOID_FUNC(updateFilteredBuffer, const FilterCoefficients_t*, float*, float*);