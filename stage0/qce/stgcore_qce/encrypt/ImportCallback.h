#pragma once
#include <condition_variable>
#include <mutex>
#include <atomic>
#include <functional>

namespace stgcore { namespace Encryption {
    class ImportCallbacks
    {
    public:
        ImportCallbacks();
        static ImportCallbacks& getInstance();
        std::function<void()>   ImportCalledCallback;
    };

    void SetImportKeyNotificationCallback(std::function<void()> const& callback);

}}
