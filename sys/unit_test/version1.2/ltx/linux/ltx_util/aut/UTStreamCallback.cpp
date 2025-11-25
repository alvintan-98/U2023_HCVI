#include "UTStreamCallback.h"
#include "uxi/idl/UxiDefs.h"
#include <iostream>

using namespace std;
using namespace LTXC;

std::atomic<bool> UTStreamCallback::startHardwareReader = false;


void UTStreamCallback::Message(LTXC::Uxi::TimestampData&& /* TimeStamp */, string&& MessageStr, int32_t /* MessageSerialNumber */, bool /* ResponseNeeded */, int32_t /* Module */, Uxi::StreamType /* Source */)
{
    if (UTStreamCallback::startHardwareReader)
    {
        std::cout << MessageStr << std::flush;
    }
}