#pragma once

#include "UipcRemoteServer.h"
#include "UipcCommsManager.h"

namespace LTXC { namespace Uipc {
    class Client : public Object
    {
    public:
        Client();
        Client(const Object& obj);
        Client(const Client& rhs);
        virtual ~Client();

        Client& operator=(const Client&) = default;

        void                     uipcDestroy();
        void                     uipcPing();
        std::vector<std::string> uipcGetInterfaceMethods();

    protected:
        std::shared_ptr<CommsManager> commsMgr;
    };
}}
