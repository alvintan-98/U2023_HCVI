#include "RemoteDebugCallbacks.h"
#include "KeyUipcServer.h"

namespace stgcore { namespace Encryption {
    RemoteDebugCallbacks::RemoteDebugCallbacks() { }

    RemoteDebugCallbacks& RemoteDebugCallbacks::getInstance()
    {
        static RemoteDebugCallbacks* instance = new RemoteDebugCallbacks();
        return *instance;
    }
}}