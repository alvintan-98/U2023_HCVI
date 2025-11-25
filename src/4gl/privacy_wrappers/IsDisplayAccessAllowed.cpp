#include "IsDisplayAccessAllowed.h"

#include "symtab.hxx"
#include "expr.hxx"

#include "include/PrivacyEnum.h"
#include "encryption/EncryptionInterface.h"

#include "UTL_UTest.h"
#include "TestProg.hxx"

namespace stgcore { namespace PrivacyWrappers {

    // Returns true if access to protected data is allowed in the current context (remote debug, unencrypted, etc)
    bool IsDisplayAccessAllowed(stgcore::Privacy privacy)
    {
        if (!Encryption::IsProtectedProgram())
            return true;
        if (Encryption::IsRemoteDebug())
            return true;
        return privacy == Privacy::Public;
    }

    bool IsDisplayAccessAllowed(::BaseSymbol const* ptr)
    {
        return IsDisplayAccessAllowed(ptr->GetDerivedPrivacy());
    }

    bool IsDisplayAccessAllowed(Expr const* ptr)
    {
        return IsDisplayAccessAllowed(ptr->GetDerivedPrivacy());
    }

    bool IsPartialDisplayAccessAllowed(::BaseSymbol const* ptr)
    {
        switch (ptr->GetType())
        {
        case EV_FLOWNODE:
            {
                BaseSymbol * execObj = ((EVO_FlowNode*)ptr)->GetExecuteObj();
                if (execObj)
                    return IsPartialDisplayAccessAllowed(execObj);
                return IsDisplayAccessAllowed(ptr);
            }
        case EV_LIMIT_TABLE:
        case EV_LIMIT_STRUCT:
        case EV_UTEST:
        case EV_CTEST:
        case EV_TESTGROUP:
        case EV_CTESTGROUP:
            return true;
        default:
            return IsDisplayAccessAllowed(ptr);
        }
    }

    bool IsDisplayAccessAllowedInContext()
    {
        if (!Encryption::IsProtectedProgram())
            return true;

        if (Encryption::IsRemoteDebug())
            return true;

        // Check depth first, TestBlock then Test then NewFlow

        auto* block = EV_CURTP->GetActiveTestBlock();
        if (block)
            return block->GetDerivedPrivacy() == Privacy::Public;

        auto* test = EV_CURTP->GetActiveTest();
        if (test)
            return test->GetDerivedPrivacy() == Privacy::Public;

        auto* flow = EV_CURTP->GetActiveNewFlow();
        if (flow)
            return flow->GetDerivedPrivacy() == Privacy::Public;

        return false;
    }
}}
