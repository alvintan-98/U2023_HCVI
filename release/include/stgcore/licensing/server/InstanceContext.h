#pragma once
#include <string>

namespace stgcore::Licensing::IPC {
    class API;
}

#pragma GCC visibility push(default)
namespace stgcore { namespace Licensing {

    class InstanceContext
    {
    public:
        enum class Mode
        {
            PerSession,
            PerInstance
        };

        InstanceContext(Mode newMode);
        ~InstanceContext();

        static Mode     currentMode();
        static IPC::API api(Mode mode = currentMode());

        // True if we're in instancing mode and have a separate session object
        // Instance 0 will not have a separate session object
        static bool hasSession();

    private:
        Mode previousMode;
    };
}}

#pragma GCC visibility pop
