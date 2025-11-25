#include <Unison.h>
// #include "UTLErrorHandler.hxx"
#include "DeviceSetupTestSource.h"

using namespace std;

TMResultM functionCall(IntS param)
{
    if (param > 0)
    {
        GetDeviceSetupFunctionCallCache()["functionCallPass"] = param;
        return TM_PASS;
    }
    else
    {
        GetDeviceSetupFunctionCallCache()["functionCallFail"] = param;
        return TM_FAIL;
    }
}
