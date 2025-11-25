#ifdef __linux__
#include "UbiManager.h"
#include "BaseSymbolLookupInterface.h"
#include "BaseSymbolEventInterface.h"
#include <mutex>

using namespace LTXC::Uipc;
using namespace std;

UbiManager::UbiManager(const std::string&                                testerName)
    : ubiServerObj(testerName, "UBIServer")
    , baseSymbolLookupObj(ubiServerObj, "UBIBaseSymbolLookup")
    , eventPublisherObj(ubiServerObj, "UBIBaseSymbolEventPublisher")
{
    if (!testerName.empty())
        setTesterName(testerName);
}

UbiManager::~UbiManager()
{
}

void UbiManager::setTesterName(const std::string& testerNameArg)
{
    ubiServerObj.setTesterName(testerNameArg);
}

void UbiManager::monitorServerStatus(ServerStatusModified callback)
{
    serverModifiedCallback = callback;
}

bool UbiManager::ubiServerUp() const
{
    return ubiServerObj.isServerUp();
}

void UbiManager::ServerPing()
{
    ubiServerObj.pingServer();
}

void UbiManager::staticServerCallback(void* instance, const string& service, ServerChangeType changeType)
{
    static_cast<UbiManager*>(instance)->serverCallback(service, changeType);
}

void UbiManager::serverCallback(const string& service, ServerChangeType changeType)
{

    if (serverModifiedCallback)
        serverModifiedCallback(testerName, service, (changeType == ServerChangeType::Created));
}

void UbiManager::forceTesterDisconnect()
{
    ubiServerObj.disconnect();
}

LTXC::Uipc::LocalServer& UbiManager::localServer()
{
    return localServerObj;
}

string UbiManager::getTesterName()
{
    return testerName;
}
#endif // __linux__
