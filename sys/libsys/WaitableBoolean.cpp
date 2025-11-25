#include "WaitableBoolean.h"

using namespace std;
using namespace LTXC;


WaitableBoolean::WaitableBoolean(bool init)
 : value(init)
{
}


WaitableBoolean::~WaitableBoolean()
{
}


//-----------------------------------------------------------------------------
//
// Sets the value of the boolean variable
//
//-----------------------------------------------------------------------------

WaitableBoolean &WaitableBoolean::operator=(bool val)
{
    unique_lock<mutex> lock(mtx);

    // Remember the value (which may be the same as the current value)

    value = val;

    // Tell everybody that's waiting that the value may have changed

    cv.notify_all();

    // All done

    return *this;
}

//-----------------------------------------------------------------------------
//
// Check the value of the boolean variable
//
//-----------------------------------------------------------------------------

bool WaitableBoolean::operator==(const bool val)
{
    unique_lock<mutex> lock(mtx);
    return val == value;
}



//-----------------------------------------------------------------------------
//
// Waits for the boolean to be set to the condition value
//
//-----------------------------------------------------------------------------

void WaitableBoolean::waitFor(bool condition)
{
    unique_lock<mutex> lock(mtx);

    // Wait for somebody to call the set method

    cv.wait(lock, [&]{return condition == value;});
}


//-----------------------------------------------------------------------------
//
// Waits for the boolean to be set to the condition value, or for the timeout
// to occur.
//
// Returns the current value of the boolean variable.
//
//-----------------------------------------------------------------------------

bool WaitableBoolean::waitFor(bool condition, chrono::milliseconds duration)
{
    unique_lock<mutex> lock(mtx);

    // Wait for somebody to call the set method

    cv.wait_for(lock, duration, [&]{return condition == value;});

    // Return the current value of the boolean. It may not have changed if
    // we timed out.

    return value;
}

