#pragma once

#include "UipcRemoteServer.h"
#include "ServerMonitor.h"
#include "ServerUpdateCallback.h"
#include <atomic>

#ifdef __linux__

namespace LTXC {
namespace Uipc {
    class AutoRemoteServer
    {
    public:
        AutoRemoteServer(const std::string& tester, const std::string& service);
        virtual ~AutoRemoteServer();

        void                          setTesterName(const std::string& tester);
        int32_t                       subscribe(void* instance, ServerUpdateCallback callback);
        void                          unsubscribe(int32_t subscriberId);
        bool                          isServerUp() const;
        void                          pingServer();
        std::shared_ptr<RemoteServer> getServer();
        void                          disconnect();

    private:
        mutable std::mutex                                        serverMutex;
        std::shared_ptr<RemoteServer>                             server;
        std::string                                               tester;
        std::string                                               service;
        mutable std::mutex                                        subscribersMutex;
        std::map<int32_t, std::pair<void*, ServerUpdateCallback>> subscribers;
        int                                                       serverMonitorSubscriberId;
        std::atomic<bool>                                         serverUpFlag;
        static int                                                nextSubscriberId;

        void        instantiate();
        void        subscribeToServerMonitor();
        void        unsubscribeFromServerMonitor();
        static void staticCallbackFromServerMonitor(void* instance, const std::string& service, ServerChangeType changeType);
        void        callbackFromServerMonitor(const std::string& service, ServerChangeType changeType);
        void        notifySubscribers(const std::string& service, ServerChangeType changeType);
    };
}
}
#endif
