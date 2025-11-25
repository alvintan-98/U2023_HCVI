#include "ubi/client/EventsAPI.h"
#include "/vobs/ltx_ui/ubi/client/BaseSymbolEventInterface.h"
#include "/vobs/ltx_ui/ubi/client/UBIClient.h"
#include "EventsInterface.h"
#include "ObjectAccessUipc.h"
#include "symtab.hxx"
#include <memory>

extern bool LtxSoftwareUnitTest;
extern bool tr_sw_test_program;
using namespace LTXC::UBI;

namespace {
class UBIPublisher : public UBIBaseSymbolEventPublisher {
  public:
    static UBIPublisher &instance() {
        static UBIPublisher *m_instance =
            new UBIPublisher(LTXC::Uipc::RemoteServer(UBIServerName), UBIBaseSymbolEventPublisherName);
        return *m_instance;
    }

  private:
    UBIPublisher(LTXC::Uipc::RemoteServer comms, const std::string &name) : UBIBaseSymbolEventPublisher(comms, name) {}
};
class ListPublisher : public UBIBaseSymbolListEventPublisher {
  public:
    static ListPublisher &instance() {
        static ListPublisher *m_instance =
            new ListPublisher(LTXC::Uipc::RemoteServer(UBIServerName), UBIBaseSymbolListEventPublisherName);
        return *m_instance;
    }

  private:
    ListPublisher(LTXC::Uipc::RemoteServer comms, const std::string &name)
        : UBIBaseSymbolListEventPublisher(comms, name) {}
};

            // Note: We are ignoring exceptions here
            // If we can't send an event, the system may not be up yet
void SendCreatedEvent(BaseSymbol *ptr) {
    try {
        if (ptr)
            ListPublisher::instance().publish(ptr->GetType());
    } catch (std::exception &) {
    }
}
void SendDeletedEvent(BaseSymbol *ptr) {
    try {
        if (ptr) {
            ptr->IncrementTransactionId();
            UBIPublisher::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                             LTXC::UBI::EventTypeDeleted);
            ListPublisher::instance().publish(ptr->GetType());
        }
    } catch (std::exception &) {
    }
}
void SendRenamedEvent(BaseSymbol *ptr) {
    try {
        if (ptr) {
            ptr->IncrementTransactionId();
            UBIPublisher::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                             LTXC::UBI::EventTypeRenamed);
            ListPublisher::instance().publish(ptr->GetType());
        }
    } catch (std::exception &) {
    }
}
void SendChangedEvent(BaseSymbol *ptr, Events::ChangeType type) {
    try {
        if (ptr) {
            ptr->IncrementTransactionId();
            UBIPublisher::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                             LTXC::UBI::EventTypeChanged);
        }
    } catch (std::exception &) {
    }
}
void SendChangedExprEvent(Expr const *ptr) {
    try {
        BaseSymbol *parent = ptr ? ptr->GetBaseSymbol() : NULL;
        if (parent) {
            parent->IncrementTransactionId();
            UBIPublisher::instance().publish(parent->GetName(), parent->GetType(), parent->GetTransactionId(),
                                             LTXC::UBI::EventExprChanged);
        }
    } catch (std::exception &) {
    }
}

class _register {
  public:
    _register() {
        Events::Callbacks::registerSendCreatedEventCallback(SendCreatedEvent);
        Events::Callbacks::registerSendDeletedEventCallback(SendDeletedEvent);
        Events::Callbacks::registerSendRenamedEventCallback(SendRenamedEvent);
        Events::Callbacks::registerSendChangedEventCallback(SendChangedEvent);
        Events::Callbacks::registerSendChangedExprEventCallback(SendChangedExprEvent);
    }
} Register;
