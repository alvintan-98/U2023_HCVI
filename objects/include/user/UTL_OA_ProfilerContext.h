#pragma once

namespace UTL
{

// Disables Profiler Timer's in the scope of this object
    /** @file
    @brief Defines @ref ProfilerAPIs "Profiler" Disables */
    /** @addtogroup ProfilerAPIs Profiler
    @{ */
class ProfilerDisableContext
{
public:
     /**     
     @par Synopsis
     - ProfilerDisableContext myProfilersOff;
     @par Description
     
     Instantiating a ProfilerDisableContext class causes recording of profiler data
     from event execution to pause until the class goes out of scope. This enables 
     skipping the timing of code that is uninteresting or time-variant, such as a 
     time-variant search routine. The overall timers continue to run, and any time 
     elapsed while the class was in scope is recorded in the relevant calling events.
     
     @par Example
     
     @code
     {
     ProfilerDisableContext DisableProfilers;
     while (status == DIGITAL_PATTERN_RUNNING) {
        Digital.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    	}
     }
     @endcode
     */
     ProfilerDisableContext();
    ~ProfilerDisableContext();
private:
    bool PreviousValue;
};
    /** @} */

class ProfilerContext
{
public:
    ProfilerContext(const char *contextName);
    ~ProfilerContext();
};
}
