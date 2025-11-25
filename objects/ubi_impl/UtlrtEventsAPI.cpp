#if 0
// This file contains a local (not over uipc) implementation of the
// Event API callbacks.
// Currently I'm using a common implementation of these callbacks for calls
// which are both inside and outside utlrt. If that proves impractical we can 
// use these instead.
// Once we are ready to ship APHELEIA this file can be deleted
#include "EventsAPI.h"
#include "symtab.hxx"

using namespace LTXC::UBI;

namespace {

// No need to use the Event client here, we are calling objects in the same process so just
// invoke the impl singletons directly.
void SendCreatedEvent(BaseSymbol *ptr) {
    try {
        UBIBaseSymbolListEventPublisherImpl::instance().publish(ptr->GetType());
    } catch (std::exception &) {
    }
}

void SendDeletedEvent(BaseSymbol *ptr) {
    try {
        if (ptr) {
            ptr->IncrementTransactionId();
            UBIBaseSymbolEventPublisherImpl::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                                                LTXC::UBI::EventTypeDeleted);
            UBIBaseSymbolListEventPublisherImpl::instance().publish(ptr->GetType());
        }
    } catch (std::exception &) {
    }
}

void SendRenamedEvent(BaseSymbol *ptr) {
    try {
        if (ptr) {
            ptr->IncrementTransactionId();
            UBIBaseSymbolEventPublisherImpl::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                                                LTXC::UBI::EventTypeRenamed);
            UBIBaseSymbolListEventPublisherImpl::instance().publish(ptr->GetType());
        }
    } catch (std::exception &) {
    }
}

void SendChangedEvent(BaseSymbol *ptr, Events::ChangeType type) {
    try {
        ptr->IncrementTransactionId();
        UBIBaseSymbolEventPublisherImpl::instance().publish(ptr->GetName(), ptr->GetType(), ptr->GetTransactionId(),
                                                            LTXC::UBI::EventTypeChanged);
    } catch (std::exception &) {
    }
}

void SendChangedExprEvent(Expr const *ptr) {
    try {
        BaseSymbol *parent = ptr->GetBaseSymbol();
        if (parent) {
            parent->IncrementTransactionId();
            UBIBaseSymbolEventPublisherImpl::instance().publish(
                parent->GetName(), parent->GetType(), parent->GetTransactionId(), LTXC::UBI::EventExprChanged);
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
}
#endif
