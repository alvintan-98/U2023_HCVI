#pragma once

namespace stgcore { namespace Encryption {
    // Simple encryption context to switch encryption key per-thread
    struct EncryptionKeyContext
    {
        enum class Context
        {
            Global,
            Program,
            UserData,
            CPPSource,
            Datalog,
            LastKey,
            Default = Program,
        };

        // Number of key contexts to support:
        static constexpr int ContextCount = static_cast<int>(Context::LastKey);

        EncryptionKeyContext(Context);
        ~EncryptionKeyContext();

        static Context    CurrentThreadContext();
        static inline int CurrentThreadContextIndex()
        {
            return static_cast<int>(CurrentThreadContext());
        }

    private:
        Context previous;
    };
}}
