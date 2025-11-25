#pragma once
#include "uipc/UipcLocalServer.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        class Server : public LTXC::Uipc::LocalServer
        {
        public:
            static Server & instance();
        private:
            Server();
        };   
    }
}