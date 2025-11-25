#pragma once
#ifdef __linux__
#include <map>
#include "ServerUpdateCallback.h"
#include <mutex>
#include <map>

namespace LTXC {
namespace Uipc {
    class ServerMonitor
    {
    public:
        int  subscribe(std::string service, void* instance, ServerUpdateCallback callback);
        void unsubscribe(int subscriberId);

        static ServerMonitor& instance(const std::string& tester);

    private:
        ServerMonitor(const std::string& tester);
        ServerMonitor();
        std::string tester;
        static int  nextSubscriberId;
    };
}
}
#endif
