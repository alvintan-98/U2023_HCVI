#include "UipcInterfaces.h"
#include "uxi/Uxi.h"
#include <boost/test/unit_test.hpp>
#include <iostream>

using namespace LTXC;
using namespace std;

void StreamCallbackSubscriber::Message(LTXC::Uxi::TimestampData &&/* Timestamp*/, string &&MessageStr, int32_t , bool , int32_t , LTXC::Uxi::StreamType )
{
    BOOST_TEST_MESSAGE(MessageStr);
}

StreamCallbackSubscriber::StreamCallbackSubscriber() {}
StreamCallbackSubscriber::~StreamCallbackSubscriber() {}

StateCallbackSubscriber::StateCallbackSubscriber() : m_programReady(false) {}
StateCallbackSubscriber::~StateCallbackSubscriber() {}

void  StateCallbackSubscriber::ProgramReady(LTXC::Uxi::TimestampData &&/* Timestamp*/)
{
    m_programReady = true;
}

bool StateCallbackSubscriber::programReady() { return m_programReady; }

Uipc::RemoteServer& UipcInterfaces::testerServer()
{
    if (!m_testerServer)
        m_testerServer = unique_ptr<Uipc::RemoteServer>(new Uipc::RemoteServer(testerName, "UxiTesterSession"));
    return *m_testerServer;
}
Uipc::RemoteServer& UipcInterfaces::ubiServer()
{
    if (!m_ubiServer)
        m_ubiServer = unique_ptr<Uipc::RemoteServer>(new Uipc::RemoteServer(testerName, "UBIServer"));
    return *m_ubiServer;
}
Uipc::RemoteServer& UipcInterfaces::programServer()
{
    if (!m_programServer)
        m_programServer = unique_ptr<Uipc::RemoteServer>(new Uipc::RemoteServer(testerName, "UxiProgramSession"));
    return *m_programServer;
}
Uxi::WorkstationHost& UipcInterfaces::workstationHost()
{
    return manager.workstationHost();
}
Uxi::TesterHost UipcInterfaces::testerHost()
{
    return manager.testerHost();
}
Uxi::TesterSession UipcInterfaces::testerSession()
{
    if (!m_testerSession)
        m_testerSession = unique_ptr<Uxi::TesterSession>(new Uxi::TesterSession(testerServer(), "TesterSession"));
    return *m_testerSession;
}
Uxi::ProgramSession& UipcInterfaces::programSession()
{
    if (!m_programSession)
        m_programSession = unique_ptr<Uxi::ProgramSession>(new Uxi::ProgramSession(programServer(), "ProgramSession"));
    return *m_programSession;
}
Uxi::StreamPublisher& UipcInterfaces::streamPublisher()
{
    if (!m_streamPublisher)
        m_streamPublisher = unique_ptr<LTXC::Uxi::StreamPublisher>(new LTXC::Uxi::StreamPublisher(testerServer(), "StreamPublisher"));
    return *m_streamPublisher;
}
Uxi::StatePublisher& UipcInterfaces::statePublisher()
{
    if (!m_statePublisher)
        m_statePublisher = unique_ptr<LTXC::Uxi::StatePublisher>(new LTXC::Uxi::StatePublisher(testerServer(), "StatePublisher"));
    return *m_statePublisher;
}

LTXC::UBI::UBIBaseSymbolListEventPublisher& UipcInterfaces::listEventPublisher()
{
    if (!m_listEventPublisher)
        m_listEventPublisher = unique_ptr<LTXC::UBI::UBIBaseSymbolListEventPublisher>(new LTXC::UBI::UBIBaseSymbolListEventPublisher(ubiServer(), "UBIBaseSymbolListEventPublisher"));
    return *m_listEventPublisher;
}

LTXC::UBI::UBIBaseSymbolEventPublisher& UipcInterfaces::eventPublisher()
{
    if (!m_eventPublisher)
        m_eventPublisher = unique_ptr<LTXC::UBI::UBIBaseSymbolEventPublisher>(new LTXC::UBI::UBIBaseSymbolEventPublisher(ubiServer(), "UBIBaseSymbolEventPublisher"));
    return *m_eventPublisher;
}


LTXC::UBI::UBIBaseSymbolLookup& UipcInterfaces::baseSymbolLookup()
{
    if (!m_baseSymbolLookup)
        m_baseSymbolLookup = unique_ptr<LTXC::UBI::UBIBaseSymbolLookup>(new LTXC::UBI::UBIBaseSymbolLookup(ubiServer(), "UBIBaseSymbolLookup"));
    return *m_baseSymbolLookup;
}

StreamCallbackSubscriber& UipcInterfaces::streamCallbackSubscriber()
{
    if (!m_streamCallbackSubscriber)
    {
        m_streamCallbackSubscriber = std::shared_ptr<StreamCallbackSubscriber>(new StreamCallbackSubscriber());
        callbackServer().serve(m_streamCallbackSubscriber);
        streamPublisher().Subscribe(*m_streamCallbackSubscriber, "UbiTest");
    }
    return *m_streamCallbackSubscriber;
}

StateCallbackSubscriber& UipcInterfaces::stateCallbackSubscriber()
{
    if (!m_stateCallbackSubscriber)
    {
        m_stateCallbackSubscriber = std::shared_ptr<StateCallbackSubscriber>(new StateCallbackSubscriber());
        callbackServer().serve(m_stateCallbackSubscriber);
        statePublisher().Subscribe(*m_stateCallbackSubscriber);
    }
    return *m_stateCallbackSubscriber;
}

ListEventSubscriber& UipcInterfaces::listEventSubscriber()
{
    if (!m_listEventSubscriber)
    {
        m_listEventSubscriber = std::shared_ptr<ListEventSubscriber>(new ListEventSubscriber());
        callbackServer().serve(m_listEventSubscriber);
    }
    if (!m_listEventSubscriber)
        throw std::runtime_error("could not create ListEventSubscriber");
    return *m_listEventSubscriber;
}

EventSubscriber& UipcInterfaces::eventSubscriber()
{
    if (!m_eventSubscriber)
    {
        m_eventSubscriber = std::shared_ptr<EventSubscriber>(new EventSubscriber());
        callbackServer().serve(m_eventSubscriber);
    }
    if (!m_eventSubscriber)
        throw std::runtime_error("could not create EventSubscriber");
    return *m_eventSubscriber;
}

Uipc::LocalServer& UipcInterfaces::callbackServer()
{
    return m_callbackServer;
}

UipcInterfaces& UipcInterfaces::instance() 
{
    static UipcInterfaces* m_instance = new UipcInterfaces();
    return *m_instance;
}

UipcInterfaces::UipcInterfaces() 
: manager("")
{
}

void UipcInterfaces::setTesterName(std::string const& testerNameParam)
{
    testerName = testerNameParam;
    manager.setTesterName(testerNameParam);
}

// This function gets called by the subscriber implementation class when an event comes in
void ListEventSubscriber::Callback(uint32_t ClassId)
{
    cout << __FUNCTION__ << endl;
    m_lastClassId = ClassId;
}


ListEventSubscriber::ListEventSubscriber()
    : m_lastClassId(0)
{
}

ListEventSubscriber::~ListEventSubscriber()
{
}

// This function gets called by the subscriber implementation class when an event comes in
void EventSubscriber::Callback(const LTXC::Uipc::Object& Object, uint64_t TransactionCount, LTXC::UBI::EventType Event)
{
    cout << __FUNCTION__ << endl;
    m_lastObject = Object;
    m_lastTransactionCount = TransactionCount;
    m_lastEvent = Event;
}

EventSubscriber::EventSubscriber()
    : m_lastObject()
    , m_lastTransactionCount(0)
    , m_lastEvent()
{
}

EventSubscriber::~EventSubscriber()
{
};
