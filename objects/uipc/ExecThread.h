#pragma once
#include <functional>

namespace LTXC
{
    namespace ObjectAccess
    {
        std::function<void()> GetFunction();
        void                  SetFunction(std::function<void()> const &func);
        void                  ExecuteFunction();
    }
}
