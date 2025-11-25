#include "ExtLib.h"
#include "External.h"

TMResultM UseExternalFunc(const IntS &my_int)
{
    std::cout << "In external Unison function: " << my_int << std::endl;
    ext_func(my_int);
    return TM_PASS;
}
