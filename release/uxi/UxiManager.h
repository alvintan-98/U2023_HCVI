#pragma once

#ifdef __linux__
#include "idl/UxiIf.h"
#include "idl/TesterHost.h"
#include "idl/ProgramEvents.h"
#include "uipc/UipcAutoObject.h"
#include "WorkstationHost.h"
#include <memory>
#include <mutex>

namespace LTXC { namespace Uxi {
    // Manage connection to the Tester and Uipc interfaces
    class UxiManager
    {
    public:
        typedef std::function<void(std::string tester, std::string server, bool isAvailable)> ServerStatusModified;


        UxiManager(const std::string&                                       testerName,
                   std::shared_ptr<LTXC::Uxi::StreamCallbackServant>        streamCallbackImpl        = std::shared_ptr<LTXC::Uxi::StreamCallbackServant>(),
                   std::shared_ptr<LTXC::Uxi::StateCallbackServant>         stateCallbackImpl         = std::shared_ptr<LTXC::Uxi::StateCallbackServant>(),
                   std::shared_ptr<LTXC::Uxi::ErrorCallbackServant>         errorCallbackImpl         = std::shared_ptr<LTXC::Uxi::ErrorCallbackServant>(),
                   std::shared_ptr<LTXC::Uxi::ProgramEventsCallbackServant> programEventsCallbackImpl = std::shared_ptr<LTXC::Uxi::ProgramEventsCallbackServant>(),
                   std::shared_ptr<LTXC::Uxi::ProgramNotifyCallbackServant> programNotifyCallbackImpl = std::shared_ptr<LTXC::Uxi::ProgramNotifyCallbackServant>(),
                   std::shared_ptr<LTXC::Uxi::GemNotifyCallbackServant> gemNotifyCallbackImpl         = std::shared_ptr<LTXC::Uxi::GemNotifyCallbackServant>());

        ~UxiManager();

        void        setTesterName(const std::string& testerName, bool waitForHostServer = true);
        std::string getTesterName();
        
        // True means don't launch the host server, this is intended for clients that will only connect to existing sessions
        void        setNoHostServer(bool noHostServer);

        // This is a function that can be used to get push notifications when a server comes up or goes down.
        void monitorServerStatus(ServerStatusModified callback);

        bool hostServerUp() const;
        bool testerServerUp() const;
        bool programServerUp() const;
        bool famoduleServerUp() const;
        bool miuServerUp() const;
        bool gemServerUp() const;
        bool programEventsPublisherUp() const { return bool(programEventsPublisherObj); }

        // Available objects
        LTXC::Uxi::WorkstationHost&         workstationHost() { return (*workstationHostObj); }
        LTXC::Uxi::TesterHost               testerHost() { return testerHostObj.get(); }
        LTXC::Uxi::TesterSession            testerSession() { return testerSessionObj.get(); }
        LTXC::Uxi::ProgramSession           programSession() { return programSessionObj.get(); }
        LTXC::Uxi::DatalogManager           datalogManager() { return datalogManagerObj.get(); }
        LTXC::Uxi::IOStreamManager          iostreamManager() { return iostreamManagerObj.get(); }
        LTXC::Uxi::Objects                  objects() { return objectsObj.get(); }
        LTXC::Uxi::Production               production() { return productionObj.get(); }
        LTXC::Uxi::ExternalEquipmentManager equipmentManager() { return equipmentManagerObj.get(); }
        LTXC::Uxi::StreamPublisher          streamPublisher() { return streamPublisherObj.get(); }
        LTXC::Uxi::StreamPublisher          testerHostStreamPublisher() { return testerHostStreamPublisherObj.get(); }
        LTXC::Uxi::StatePublisher           statePublisher() { return statePublisherObj.get(); }
        LTXC::Uxi::ErrorPublisher           errorPublisher() { return errorPublisherObj.get(); }
        LTXC::Uxi::ErrorPublisher           testerHostErrorPublisher() { return testerHostErrorPublisherObj.get(); }
        LTXC::Uxi::ProgramEventsPublisher   programEventsPublisher() { return programEventsPublisherObj.get(); }
        LTXC::Uxi::ProgramNotifyPublisher   programNotifyPublisher() { return programNotifyPublisherObj.get(); }
        LTXC::Uxi::GemNotifyPublisher       gemNotifyPublisher() { return gemNotifyPublisherObj.get(); }
        LTXC::Uxi::Famodule                 famodule() { return famoduleObj.get(); }
        LTXC::Uxi::MIU                      miu() { return miuObj.get(); }
        LTXC::Uxi::Profiler                 profiler() { return profilerObj.get(); }
        LTXC::Uxi::Gem                      gem() { return gemObj.get(); }

        LTXC::Uipc::LocalServer& localServer();

        // Ping all servers and update pointers as appropriate
        void ServerPing();

        void setStreamCallback(std::shared_ptr<LTXC::Uxi::StreamCallbackServant> streamCallbackImpl);
        void setStateCallback(std::shared_ptr<LTXC::Uxi::StateCallbackServant> stateCallbackImpl);
        void setErrorCallback(std::shared_ptr<LTXC::Uxi::ErrorCallbackServant> errorCallbackImpl);
        void setProgramEventsCallback(std::shared_ptr<LTXC::Uxi::ProgramEventsCallbackServant> programEventsCallbackImpl);
        void setProgramNotifyCallback(std::shared_ptr<LTXC::Uxi::ProgramNotifyCallbackServant> programNotifyCallbackImpl);
        void setGemNotifyCallback(std::shared_ptr<LTXC::Uxi::GemNotifyCallbackServant> gemNotifyCallbackImpl);

        void unsubscribeAll();
        void forceTesterDisconnect();

    private:
        static void staticServerCallback(void* instance, const std::string& service, LTXC::Uipc::ServerChangeType changeType);
        void        serverCallback(const std::string& service, LTXC::Uipc::ServerChangeType changeType);
        void        connectToTesterHost();

        mutable std::mutex mutex;
        std::string        testerName; // tester / simulator to which we are connected

        LTXC::Uipc::AutoRemoteServer hostServerObj;
        LTXC::Uipc::AutoRemoteServer testerServerObj;
        LTXC::Uipc::AutoRemoteServer programServerObj;
        LTXC::Uipc::AutoRemoteServer famoduleServerObj;
        LTXC::Uipc::AutoRemoteServer miuServerObj;
        LTXC::Uipc::AutoRemoteServer gemServerObj;

        std::shared_ptr<LTXC::Uxi::StreamCallbackServant>        streamCallbackImpl;
        std::shared_ptr<LTXC::Uxi::StateCallbackServant>         stateCallbackImpl;
        std::shared_ptr<LTXC::Uxi::ErrorCallbackServant>         errorCallbackImpl;
        std::shared_ptr<LTXC::Uxi::ProgramEventsCallbackServant> programEventsCallbackImpl;
        std::shared_ptr<LTXC::Uxi::ProgramNotifyCallbackServant> programNotifyCallbackImpl;
        std::shared_ptr<LTXC::Uxi::GemNotifyCallbackServant>     gemNotifyCallbackImpl;

        LTXC::Uipc::AutoObject<LTXC::Uxi::TesterHost>               testerHostObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::TesterSession>            testerSessionObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::DatalogManager>           datalogManagerObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::IOStreamManager>          iostreamManagerObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::Objects>                  objectsObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::Production>               productionObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ProgramSession>           programSessionObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ExternalEquipmentManager> equipmentManagerObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::StreamPublisher>          streamPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::StreamPublisher>          testerHostStreamPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::StatePublisher>           statePublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ErrorPublisher>           errorPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ErrorPublisher>           testerHostErrorPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ProgramEventsPublisher>   programEventsPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::ProgramNotifyPublisher>   programNotifyPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::GemNotifyPublisher>       gemNotifyPublisherObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::Famodule>                 famoduleObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::MIU>                      miuObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::Gem>                      gemObj;
        LTXC::Uipc::AutoObject<LTXC::Uxi::Profiler>                 profilerObj;

        LTXC::Uipc::LocalServer localServerObj;

        std::shared_ptr<LTXC::Uxi::WorkstationHost> workstationHostObj;

        int hostServerSubscriberId;
        int testerServerSubscriberId;
        int programServerSubscriberId;
        int famoduleServerSubscriberId;
        int miuServerSubscriberId;
        int gemServerSubscriberId;
        bool noHostServer;

        ServerStatusModified serverModifiedCallback;
    };
}}
#endif // __linux__
