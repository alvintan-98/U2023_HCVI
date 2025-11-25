#include "uxi/UxiIf.h"
#include "uxi/UxiManager.h"
#include "ubi/BaseSymbolLookupInterface.h"
#include "ubi/BaseSymbolEventInterface.h"
#include <memory>

class StreamCallbackSubscriber : public LTXC::Uxi::StreamCallbackServant
{

public:
    void Message(LTXC::Uxi::TimestampData &&/* Timestamp*/, std::string &&MessageStr, int32_t , bool , int32_t , LTXC::Uxi::StreamType ) override;
    StreamCallbackSubscriber();
    virtual ~StreamCallbackSubscriber();
};

class StateCallbackSubscriber : public LTXC::Uxi::StateCallbackServant
{
public:
    StateCallbackSubscriber();
    virtual ~StateCallbackSubscriber();
    virtual void ProgramReady(LTXC::Uxi::TimestampData &&/* Timestamp*/ ) override;
    bool programReady();
private:
    bool m_programReady;
};


//
// Container class for UBIBaseSymbolListEventSubscriberImpl.
class ListEventSubscriber : public LTXC::UBI::UBIBaseSymbolListEventSubscriberServant
{
public:
    // This function gets called by the subscriber implementation class when an event comes in
    virtual void Callback(uint32_t classId) override;

    ListEventSubscriber();
    ~ListEventSubscriber();
    uint32_t lastClassId() const { return m_lastClassId; }

private:
    uint32_t m_lastClassId;
};

//
// Implementation class for UBIBaseSymbolEventSubscriberImpl.
class EventSubscriber : public LTXC::UBI::UBIBaseSymbolEventSubscriberServant
{

public:
    virtual void Callback(const LTXC::Uipc::Object &Object, uint64_t TransactionCount, LTXC::UBI::EventType Event) override;

    EventSubscriber();
    ~EventSubscriber();
    LTXC::Uipc::Object lastObject() const { return m_lastObject; }
    uint64_t lastTransactionCount() const { return m_lastTransactionCount; }
    LTXC::UBI::EventType lastEvent() const { return m_lastEvent; }

private:
    std::unique_ptr<LTXC::UBI::UBIBaseSymbolEventPublisher> publisher;
    LTXC::Uipc::Object m_lastObject;
    uint64_t m_lastTransactionCount;
    LTXC::UBI::EventType m_lastEvent;
};

class UipcInterfaces
{
public:
    LTXC::Uipc::RemoteServer& testerServer();
    LTXC::Uipc::RemoteServer& ubiServer();
    LTXC::Uipc::RemoteServer& programServer();
    LTXC::Uxi::WorkstationHost& workstationHost();
    LTXC::Uxi::TesterHost testerHost();
    LTXC::Uxi::TesterSession testerSession();
    LTXC::Uxi::ProgramSession& programSession();
    LTXC::Uxi::StreamPublisher& streamPublisher();
    LTXC::Uxi::StatePublisher& statePublisher();
    LTXC::UBI::UBIBaseSymbolListEventPublisher& listEventPublisher();
    LTXC::UBI::UBIBaseSymbolEventPublisher& eventPublisher();
    StreamCallbackSubscriber& streamCallbackSubscriber();
    StateCallbackSubscriber& stateCallbackSubscriber();
    ListEventSubscriber& listEventSubscriber();
    EventSubscriber& eventSubscriber();
    LTXC::Uipc::LocalServer& callbackServer();
    LTXC::UBI::UBIBaseSymbolLookup& baseSymbolLookup();
    static UipcInterfaces& instance();
    void setTesterName(std::string const& testerName);
    std::string testerName;

private:
    UipcInterfaces();

    LTXC::Uxi::UxiManager manager;
    std::unique_ptr<LTXC::Uipc::RemoteServer> m_launcherServer;
    std::unique_ptr<LTXC::Uipc::RemoteServer> m_testerServer;
    std::unique_ptr<LTXC::Uipc::RemoteServer> m_ubiServer;
    std::unique_ptr<LTXC::Uipc::RemoteServer> m_programServer;
    std::unique_ptr<LTXC::Uxi::TesterSession> m_testerSession;
    std::unique_ptr<LTXC::Uxi::StreamPublisher> m_streamPublisher;
    std::unique_ptr<LTXC::Uxi::StatePublisher> m_statePublisher;
    std::unique_ptr<LTXC::Uxi::ProgramSession> m_programSession;
    std::unique_ptr<LTXC::UBI::UBIBaseSymbolLookup> m_baseSymbolLookup;
    std::unique_ptr<LTXC::UBI::UBIBaseSymbolListEventPublisher> m_listEventPublisher;
    std::unique_ptr<LTXC::UBI::UBIBaseSymbolEventPublisher> m_eventPublisher;
    std::shared_ptr<StreamCallbackSubscriber> m_streamCallbackSubscriber;
    std::shared_ptr<StateCallbackSubscriber> m_stateCallbackSubscriber;
    std::shared_ptr<ListEventSubscriber> m_listEventSubscriber;
    std::shared_ptr<EventSubscriber> m_eventSubscriber;
    LTXC::Uipc::LocalServer m_callbackServer;
};
