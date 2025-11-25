#include "lib.h"

#include <map>

void maptest()
{
    // std::map generates gnu unique symbols in AL9, verify -fno-gnu-unique is working
    std::map<int, int> m;
    m[4] = 2;
    m[2] = 4;
}