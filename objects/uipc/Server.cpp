#include "client_lib/ObjectAccessUipc.h"
#include "Server.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        // This is the global ObjectAccess UIPC server
        // It serves both the Object servants and Event system.
        // It is initialized in utl_ObjectAccessor.cpp by updateUTLObjectAccessor
        // This function is called once SharedMemory is up and ready.
        Server::Server() : LTXC::Uipc::LocalServer(CALLBACKS_SERVER_NAME)
        {
        }
        Server & Server::instance()
        {
            static Server instance;
            return instance;
        }
    }
}