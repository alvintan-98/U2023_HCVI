//-----------------------------------------------------------------------------
//
// This class implements a high-resolution timer.
//
//-----------------------------------------------------------------------------

#pragma once
#include <chrono>

namespace LTXC
{
    class HighResTimer
    {
    public:
        HighResTimer();
        ~HighResTimer();

        int elapsedSeconds();

    private:
        std::chrono::high_resolution_clock::time_point start;
    };
}

