#pragma once

namespace UTL
{

// Disables Profiler Timer's in the scope of this object


class ProfilerDisableContext
{
public:

     ProfilerDisableContext();
    ~ProfilerDisableContext();
private:
    bool PreviousValue;
};

class ProfilerContext
{
public:
    ProfilerContext(const char *contextName);
    ~ProfilerContext();
};
}
