#pragma once

#include "UipcObject.h"
#include <vector>

namespace LTXC { namespace Uipc {
    class LocalServer;
    class ServerInputComms;

    class Servant : public Object
    {
    public:
        Servant();
        virtual ~Servant();

        virtual std::vector<uint32_t> uipcGetParentClassIds() const                                    = 0;
        virtual bool                  uipcDecodeMethodCall(ServerInputComms* comms, uint32_t methodId) = 0;
        virtual void                  uipcGetInterfaceMethods(std::vector<std::string>& methods)       = 0;
        virtual void                  uipcDestroy();

        void         uipcSetServer(LocalServer* server);
        LocalServer* uipcGetServer() const;
        uint32_t     uipcGetObjectId() const;

        Servant(const Servant&) = delete;
        Servant& operator=(const Servant&) = delete;

    private:
        uint32_t     objectId;
        LocalServer* localServer;
    };
}}
