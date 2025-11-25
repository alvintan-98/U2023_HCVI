#pragma once

#ifdef __linux__
#include "BaseSymbolLookupInterface.h"
#include "BaseSymbolEventInterface.h"
#include "uipc/UipcAutoObject.h"
#include <memory>
#include <mutex>

// Manage connection to the Tester and Uipc interfaces
class UbiManager
{
public:
    typedef std::function<void(std::string tester, std::string server, bool isAvailable)> ServerStatusModified;


    UbiManager(const std::string&                                testerName);
    ~UbiManager();

    void        setTesterName(const std::string& testerName);
    std::string getTesterName();

    // This is a function that can be used to get push notifications when a server comes up or goes down.
    void monitorServerStatus(ServerStatusModified callback);

    bool ubiServerUp() const;

    // Available objects
    LTXC::UBI::UBIBaseSymbolLookup         baseSymbolLookup() { return baseSymbolLookupObj.get(); }
    LTXC::UBI::UBIBaseSymbolEventPublisher eventPublisher() { return eventPublisherObj.get(); }

    LTXC::Uipc::LocalServer& localServer();

    // Ping all servers and update pointers as appropriate
    void ServerPing();

    void forceTesterDisconnect();

private:
    static void staticServerCallback(void* instance, const std::string& service, LTXC::Uipc::ServerChangeType changeType);
    void        serverCallback(const std::string& service, LTXC::Uipc::ServerChangeType changeType);

    mutable std::mutex mutex;
    std::string        testerName; // tester / simulator to which we are connected

    LTXC::Uipc::AutoRemoteServer ubiServerObj;

    LTXC::Uipc::AutoObject<LTXC::UBI::UBIBaseSymbolLookup>         baseSymbolLookupObj;
    LTXC::Uipc::AutoObject<LTXC::UBI::UBIBaseSymbolEventPublisher> eventPublisherObj;

    LTXC::Uipc::LocalServer localServerObj;

    ServerStatusModified serverModifiedCallback;
};
#endif // __linux__