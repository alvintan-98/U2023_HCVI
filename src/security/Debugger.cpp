// Determine if a debugger is currently attached when one is detected
// and act on it somehow

#include "RemoteDebugPermissions.h"
#include "Damage.h"
#include <iostream>

#pragma GCC visibility            push(hidden)
__attribute__((used)) static void debuggerDetected(int param)
{
    std::cerr << "Debugger detected: " << param << std::endl;
    stgcore::GetDebugging();
    //@@: location DebuggerDetectedStart
    //@@: range DamageUnisonHere {
    stgcore::DamageUnison_Destroy();
    //@@: } DamageUnisonHere
}
#pragma GCC visibility pop
