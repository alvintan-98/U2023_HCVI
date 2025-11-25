#pragma once

#include "UipcRemoteServer.h"
#include "ServerUpdateCallback.h"
#include <atomic>
#include <map>
#include <memory>

#ifdef __linux__

namespace LTXC {
namespace Uipc {
    class AutoRemoteServerImpl;
    class AutoRemoteServer
    {
    public:
        AutoRemoteServer(const std::string& tester, const std::string& service);
        virtual ~AutoRemoteServer();

        void                          setTesterName(const std::string& tester);
        // some subscribers need to be notified before we say the server is available and some after, hence the beforeServerUpFlag
        int32_t                       subscribe(void* instance, ServerUpdateCallback callback, bool beforeServerUpFlag = false);
        void                          unsubscribe(int32_t subscriberId);
        bool                          isServerUp() const;
        void                          pingServer();
        std::shared_ptr<RemoteServer> getServer();
        void                          disconnect();
        void                          notifySubscribers();

    private:
        std::shared_ptr<LTXC::Uipc::AutoRemoteServerImpl> impl;
    };

    class AutoRemoteServerImpl : public std::enable_shared_from_this<AutoRemoteServerImpl>
    {
        struct privateStruct
        {
        }; // hack to make constructor private without making it private
    public:
        static std::shared_ptr<AutoRemoteServerImpl> create(const std::string& tester, const std::string& service);

        void                          initialize();
        void                          setTesterName(const std::string& tester);
        int32_t                       subscribe(void* instance, ServerUpdateCallback callback, bool beforeServerUpFlag);
        void                          unsubscribe(int32_t subscriberId);
        bool                          isServerUp() const;
        void                          pingServer();
        std::shared_ptr<RemoteServer> getServer();
        void                          disconnect();
        void                          notifySubscribers();
        static void                   staticCallbackFromServerMonitor(std::weak_ptr<AutoRemoteServerImpl> const& weakInstance, const std::string& service, ServerChangeType changeType);

        AutoRemoteServerImpl(const std::string& tester, const std::string& service, privateStruct = privateStruct {});
        virtual ~AutoRemoteServerImpl();

    private:
        struct SubscriberInfo {
            void *userData;
            ServerUpdateCallback callback;
            bool beforeServerUpFlag;
        };
        mutable std::mutex                                        serverMutex;
        std::shared_ptr<RemoteServer>                             server;
        std::string                                               tester;
        std::string                                               service;
        mutable std::mutex                                        subscribersMutex;
        std::map<int32_t, SubscriberInfo>                         subscribers;
        int                                                       serverMonitorSubscriberId;
        std::atomic<bool>                                         serverUpFlag;
        static int                                                nextSubscriberId;

        void instantiate();
        void subscribeToServerMonitor();
        void unsubscribeFromServerMonitor();
        void callbackFromServerMonitor(const std::string& service, ServerChangeType changeType);
        void notifySubscribers(ServerChangeType changeType, bool beforeServerUpFlag);
    };
}
}
#endif
