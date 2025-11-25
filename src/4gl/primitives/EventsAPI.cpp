#include "EventsAPI.h"
#include "symtab.hxx"

// This file implements functions that are used by libev_com to send change events to the tools
// This file is built in phase_ev_com. This file is softlinked into /vobs/src/4gl/primitives
// The functions being called are in a library called libubi_events.
// These wrappers exist to prevent libubi_events from having to access BaseSymbol so that it doesn't
// need to depend on the core component.
//
// This file is part of the core component. The functions being called are part of the gui component.
class BaseSymbol;
class Expr;

namespace LTXC {
namespace UBI {
namespace Events {

// Callback functions to be invoked when the Event functions are called
static void (*createdCB)(uint32_t) = nullptr;
static void (*deletedCB)(const std::string &, uint32_t, uint64_t) = nullptr;
static void (*renamedCB)(const std::string &, uint32_t, uint64_t) = nullptr;
static void (*changedCB)(const std::string &, uint32_t, uint64_t) = nullptr;
static void (*changedExprCB)(const std::string &, uint32_t, uint64_t) = nullptr;

// Register callbacks to be invoked when the Event functions are called
void RegisterCallbacks (
    void (*createdCallback)(uint32_t),
    void (*deletedCallback)(const std::string &, uint32_t, uint64_t),
    void (*renamedCallback)(const std::string &, uint32_t, uint64_t),
    void (*changedCallback)(const std::string &, uint32_t, uint64_t),
    void (*changedExprCallback)(const std::string &, uint32_t, uint64_t))
    {
        createdCB     = createdCallback;
        deletedCB     = deletedCallback;
        renamedCB     = renamedCallback;
        changedCB     = changedCallback;
        changedExprCB = changedExprCallback;
    }

void SendCreatedEvent(BaseSymbol *ptr) {
    if (!ptr)
        return;

    ptr->IncrementTransactionId(); // Bump the BaseSymbol transaction count
    uint32_t type = ptr->GetType();
    uint64_t transactionCount = ptr->GetTransactionId();

    if (createdCB)
        (*createdCB)(type);
}

void SendDeletedEvent(BaseSymbol *ptr) {
    if (!ptr)
        return;

    ptr->IncrementTransactionId(); // Bump the BaseSymbol transaction count
    const std::string name = ptr->GetName() ?: "";
    uint32_t type = ptr->GetType();
    uint64_t transactionCount = ptr->GetTransactionId();

    if (deletedCB)
        (*deletedCB)(name, type, transactionCount);
}

void SendRenamedEvent(BaseSymbol *ptr) {
    if (!ptr)
        return;

    ptr->IncrementTransactionId(); // Bump the BaseSymbol transaction count
    const std::string name = ptr->GetName() ?: "";
    uint32_t type = ptr->GetType();
    uint64_t transactionCount = ptr->GetTransactionId();

    if (renamedCB)
        (*renamedCB)(name, type, transactionCount);
}

void SendChangedEvent(BaseSymbol *ptr, ChangeType changeType) {
    if (!ptr)
        return;

    ptr->IncrementTransactionId(); // Bump the BaseSymbol transaction count
    const std::string name = ptr->GetName() ?: "";
    uint32_t type = ptr->GetType();
    uint64_t transactionCount = ptr->GetTransactionId();

    if (changedCB)
        (*changedCB)(name, type, transactionCount);
}

void SendChangedEvent(Expr const *exprPtr, std::string expressionValue, int site) {
    if (!exprPtr)
        return;

    BaseSymbol *ptr = exprPtr->GetBaseSymbol();
    if (!ptr)
        return;

    ptr->IncrementTransactionId(); // Bump the BaseSymbol transaction count
    const std::string name = ptr->GetName() ?: "";
    uint32_t type = ptr->GetType();
    uint64_t transactionCount = ptr->GetTransactionId();

    if (changedExprCB)
        (*changedExprCB)(name, type, transactionCount);
}

}
}
}
