// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// \file 
/// \brief Defines APIs for the core component to call the UBI interface
/// \ingroup UBIBaseSymbol

/// This file contains the following structs:
#pragma once

#include <stdint.h>
#include <string>

class BaseSymbol;
class Expr;

namespace LTXC {
namespace UBI {
namespace Events {

enum class ChangeType { Data, Children };

// This API is used to register callbacks that will be called by the other APIs
void RegisterCallbacks (
    void (*createdCallback)(uint32_t),
    void (*deletedCallback)(const std::string &, uint32_t, uint64_t),
    void (*renamedCallback)(const std::string &, uint32_t, uint64_t),
    void (*changedCallback)(const std::string &, uint32_t, uint64_t),
    void (*changedExprCallback)(const std::string &, uint32_t, uint64_t));


//
// These APIs are called by the core component and can only be changed
// in a long-term supported release.
void Initialize();
void SendCreatedEvent(BaseSymbol *ptr);
void SendDeletedEvent(BaseSymbol *ptr);
void SendRenamedEvent(BaseSymbol *ptr);
void SendChangedEvent(BaseSymbol *ptr, ChangeType type=ChangeType::Data);
void SendChangedEvent(Expr const *ptr, std::string expressionValue="", int site=0);
}
}
}
