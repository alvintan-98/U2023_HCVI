#include "UipcAutoObject.h"
#ifdef __linux__
using namespace LTXC::Uipc;
using namespace std;

AutoObjectBase::AutoObjectBase(AutoRemoteServer& server, std::string const& objectName)
    : server(server)
    , objectName(objectName)
    , remoteServerSubscriberId(-1)
{
    remoteServerSubscriberId = server.subscribe(this, staticCallbackFromRemoteServer);
}

AutoObjectBase::~AutoObjectBase()
{
    destroy();
    server.unsubscribe(remoteServerSubscriberId);
}

AutoObjectBase::operator bool() const
{
    std::lock_guard<std::mutex> guard(mutex);
    return (objectPtr != NULL);
}

LTXC::Uipc::Object& AutoObjectBase::getObj()
{
    if (!objectPtr)
        throw ObjectNotAvailableException(objectName + " is not available");
    return *objectPtr;
}


void AutoObjectBase::destroy()
{
    std::lock_guard<std::mutex> guard(mutex);
    objectPtr.reset();
}

void AutoObjectBase::instantiate()
{
    std::shared_ptr<LTXC::Uipc::RemoteServer> remoteServer = server.getServer();
    if (remoteServer)
    {
        std::lock_guard<std::mutex> guard(mutex);
        objectPtr = createObject(*remoteServer, objectName);
    }
}

void AutoObjectBase::staticCallbackFromRemoteServer(void* instance, const std::string& service, ServerChangeType changeType)
{
    static_cast<AutoObjectBase*>(instance)->callbackFromRemoteServer(service, changeType);
}

void AutoObjectBase::callbackFromRemoteServer(const std::string& /*service*/, ServerChangeType changeType)
{
    if (changeType == ServerChangeType::Created)
        instantiate();
    else
        destroy();
}
#endif
