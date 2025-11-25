#include "EncryptionKeyContext.h"

namespace stgcore { namespace Encryption {
    namespace {
        using Context = EncryptionKeyContext::Context;
        Context& globalContext()
        {
            static __thread Context context = Context::Default;
            return context;
        }
    }

    EncryptionKeyContext::EncryptionKeyContext(Context context)
        : previous(CurrentThreadContext())
    {
        globalContext() = context;
    }

    EncryptionKeyContext::~EncryptionKeyContext()
    {
        globalContext() = previous;
    }

    EncryptionKeyContext::Context EncryptionKeyContext::CurrentThreadContext()
    {
        return globalContext();
    }
}}
