#pragma once
#include <stdio.h>
#include <iostream>
#include <memory>

namespace UTL
{
    FILE* GetStreamFilePtr(std::unique_ptr<std::istream>& fileStrm);
    FILE* GetStreamFilePtr(std::unique_ptr<std::ostream>& fileStrm);
}
