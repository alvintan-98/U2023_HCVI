#include "UipcLocalServer.h"
#ifdef __linux__
#include <unistd.h>
#include <atomic>
#else
#include <process.h>
#include <atomic>
#endif


using namespace std;
using namespace LTXC::Uipc;


namespace {
    uint32_t nextObjectId()
    {
        static auto* instance = new atomic<uint32_t>(0);

        return ++(*instance);
    }
}

Servant::Servant()
{
    objectId    = nextObjectId();
    localServer = 0;
}


Servant::~Servant()
{
    if (localServer)
        localServer->unregisterServant(this);
}


void Servant::uipcSetServer(LocalServer* s)
{
    localServer = s;

    if (localServer)
    {
        oref->ipAddress.host = ""; // We don't know a resolved IP address yet.
        oref->ipAddress.port = localServer->getPort();
#ifdef __linux__
        oref->pid = getpid();
#else
        oref->pid = _getpid();
#endif
        oref->classId  = uipcGetClassId();
        oref->objectId = objectId;
    }
}


LocalServer* Servant::uipcGetServer() const
{
    return localServer;
}


uint32_t Servant::uipcGetObjectId() const
{
    return objectId;
}


//-----------------------------------------------------------------------------
//
// The derived class should implement this method if it needs to destroy
// servants.
//
//-----------------------------------------------------------------------------

void Servant::uipcDestroy()
{
}
