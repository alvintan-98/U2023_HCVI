#include "EncryptContext.h"
#include <mutex>

namespace stgcore { namespace TestProgram {
    namespace {
        EncryptContext& instance()
        {
            static EncryptContext* ptr = new EncryptContext();
            return *ptr;
        }
        std::mutex mtx;
    }
    void SetEncryptContext(EncryptContext&& ctx)
    {
        std::lock_guard<std::mutex> lock {mtx};
        instance() = std::move(ctx);
    }

    EncryptContext const& GetEncryptContext()
    {
        std::lock_guard<std::mutex> lock {mtx};
        return instance();
    }
}}
