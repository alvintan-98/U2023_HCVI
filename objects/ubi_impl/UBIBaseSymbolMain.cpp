#include "UBIBaseSymbolMain.h"
#include "BaseSymbolEventImpl.h"
#include "BaseSymbolLookupImpl.h"
#include "EventsAPI.h"

using namespace LTXC::UBI;
using namespace std;

const std::string UBIServerName                       = "UBIServer";
const std::string UBIBaseSymbolLookupObjectName       = "UBIBaseSymbolLookup";
const std::string UBIBaseSymbolEventPublisherName     = "UBIBaseSymbolEventPublisher";
const std::string UBIBaseSymbolListEventPublisherName = "UBIBaseSymbolListEventPublisher";

UBILocalServer& UBILocalServer::instance()
{
    static UBILocalServer* m_instance = new UBILocalServer();
    return *m_instance;
}

namespace
{
///////////////////////////////////////////////////////////////
// Callbacks for notifications from BaseSymbols
//
// These are passed as pointers to the Event API.
//
// Note: We are ignoring exceptions here
// If we can't send an event, the system may not be up yet
void UBISendCreatedEvent(uint32_t type)
{
    try
    {
        UBIBaseSymbolListEventPublisherImpl::instance().Publish(type);
        UBIBaseSymbolLookupImpl::instance().CreatedEvent(type);
    }
    catch (std::exception&)
    {
    }
}

void UBISendDeletedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        UBIBaseSymbolEventPublisherImpl::instance().Publish(name, type, transaction_count, LTXC::UBI::EventType::EventTypeDeleted);
        UBIBaseSymbolListEventPublisherImpl::instance().Publish(type);
        UBIBaseSymbolLookupImpl::instance().DeletedEvent(name, type, transaction_count);
    }
    catch (std::exception&)
    {
    }
}

void UBISendRenamedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        UBIBaseSymbolEventPublisherImpl::instance().Publish(name, type, transaction_count, LTXC::UBI::EventType::EventTypeRenamed);
        UBIBaseSymbolListEventPublisherImpl::instance().Publish(type);
        UBIBaseSymbolLookupImpl::instance().RenamedEvent(name, type, transaction_count);
    }
    catch (std::exception&)
    {
    }
}

void UBISendChangedEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        UBIBaseSymbolEventPublisherImpl::instance().Publish(name, type, transaction_count, LTXC::UBI::EventType::EventTypeChanged);
        UBIBaseSymbolLookupImpl::instance().ChangedEvent(name, type, transaction_count);
    }
    catch (std::exception&)
    {
    }
}

void UBISendChangedExprEvent(const std::string& name, uint32_t type, uint64_t transaction_count)
{
    try
    {
        UBIBaseSymbolEventPublisherImpl::instance().Publish(name, type, transaction_count, LTXC::UBI::EventType::EventExprChanged);
        UBIBaseSymbolLookupImpl::instance().ChangedExprEvent(name, type, transaction_count);
    }
    catch (std::exception&)
    {
    }
}


//
// Static initializer. When this library is dlopened, the following class will register the
// functions in this file with the API functions in LTXC::UBI::Events.
class Initialize
{
public:
    Initialize()
    {
        UBILocalServer::instance().serve(&(UBIBaseSymbolLookupImpl::instance()), UBIBaseSymbolLookupObjectName);
        UBILocalServer::instance().serve(&(UBIBaseSymbolEventPublisherImpl::instance()),
                                         UBIBaseSymbolEventPublisherName);
        UBILocalServer::instance().serve(&(UBIBaseSymbolListEventPublisherImpl::instance()),
                                         UBIBaseSymbolListEventPublisherName);
        UBILocalServer::instance().publishService(UBIServerName);

        LTXC::UBI::Events::RegisterCallbacks(
            UBISendCreatedEvent,
            UBISendDeletedEvent,
            UBISendRenamedEvent,
            UBISendChangedEvent,
            UBISendChangedExprEvent);
    }
} registerCallback;

} // end of unnamed namespace
