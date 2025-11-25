#pragma once

#include "UipcCommsManager.h"

namespace LTXC { namespace Uipc {
    class RemoteServer
    {
    public:
        RemoteServer();
#ifdef __linux__
        RemoteServer(const std::string& tester, const std::string& service);
#endif
        RemoteServer(const std::string& ipAddr, uint16_t port);
        RemoteServer(const std::string& address);
        virtual ~RemoteServer();

        Object getNamedObject(uint32_t classId, const std::string& instanceName);
        void   ping();
        void   resetBuffers();

    private:
        void sendConnectionInfo();

        std::shared_ptr<CommsManager> commsMgr;
    };

#ifdef __linux__
    // Lookup the remote service
    std::string lookupService(const std::string& tester,
                              const std::string& service);
#endif
}}
