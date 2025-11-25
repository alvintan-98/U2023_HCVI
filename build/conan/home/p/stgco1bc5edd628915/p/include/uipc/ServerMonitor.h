#pragma once
#ifdef __linux__
#include <map>
#include "ServerUpdateCallback.h"
#include <mutex>
#include <map>
#include <memory>

namespace LTXC {
namespace Uipc {
    class AutoRemoteServerImpl;
    class ServerMonitor
    {
    public:
        int  subscribe(std::string service, std::weak_ptr<AutoRemoteServerImpl> const& instance);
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
