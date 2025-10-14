#include "badFunction.h"
#include <exception>

void badFunction(const uint8_t *data, std::size_t size)
{

    if (size >= 6)
    {
        if (data[0] == 'A' and
            data[1] == 'n' and
            data[2] == 'd' and
            data[3] == 'r' and
            data[4] == 'e' and
            data[5] == 'w')
        {
            throw std::exception();
        }
    }
}