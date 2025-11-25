#pragma once

#include "UipcComms.h"

namespace LTXC { namespace Uipc {
    class LocalServer;

    class ServerInputComms : public Comms
    {
    public:
        ServerInputComms(LocalServer* server, RawSocket sock);
        virtual ~ServerInputComms();

        void serviceLoop();

    private:
        void saveClientInfo();
        void getNamedObject();
        void methodCall();
        void destroyObject();
        void resetBuffers();
        void skipUnknown(const std::string& what, bool commsError);

        LocalServer* server;
        std::string  clientHost;
        uint32_t     clientPid;
    };
}}
