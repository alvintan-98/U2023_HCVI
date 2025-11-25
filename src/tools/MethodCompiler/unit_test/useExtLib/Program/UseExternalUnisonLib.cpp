#include <Unison.h>
#include "ExtLib.h"

TMResultM CallExternalFunction(const IntS &param)
{
    std::cout << "In test program: " << param << std::endl;
    return UseExternalFunc(param);
}
