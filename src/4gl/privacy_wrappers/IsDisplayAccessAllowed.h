#pragma once

class BaseSymbol;
class Expr;

namespace stgcore {
    enum class Privacy;
}

namespace stgcore { namespace PrivacyWrappers {

    // Returns true if access to protected data is allowed in the current context (remote debug, unencrypted, etc)
    bool IsDisplayAccessAllowed(stgcore::Privacy);
    bool IsDisplayAccessAllowed(::BaseSymbol const*);
    bool IsDisplayAccessAllowed(Expr const*);
    bool IsPartialDisplayAccessAllowed(::BaseSymbol const* ptr);

    // Precondition: This API requires holding the shared memory mutex
    // This checks the current context (ie. current test block, test, subflow)
    // to see if it is public or private when in a secure state.
    bool IsDisplayAccessAllowedInContext();
}}
