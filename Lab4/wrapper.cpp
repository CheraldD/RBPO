#include "badFunction.h"
#include <iostream>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, std::size_t size)
{

    badFunction(data, size);

    return 0;
}
