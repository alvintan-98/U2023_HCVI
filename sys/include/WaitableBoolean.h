//-----------------------------------------------------------------------------
//
// This class implements a thread-safe boolean variable 
// that can be waited on with a timeout.
//
//-----------------------------------------------------------------------------

#pragma once
#include <chrono>
#include <condition_variable>
#include <mutex>


namespace LTXC
{
class WaitableBoolean
{
public:
    WaitableBoolean(bool init);
    ~WaitableBoolean();

    WaitableBoolean &operator=(bool val);
    bool operator==(const bool val);
    void waitFor(bool condition);
    bool waitFor(bool condition, std::chrono::milliseconds duration);

private:
    std::mutex mtx;
    std::condition_variable cv;
    bool value;
};
}

