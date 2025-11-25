#pragma once
#include <condition_variable>
#include <mutex>
#include <atomic>
#include <functional>

namespace stgcore { namespace Encryption {
    class RemoteDebugCallbacks
    {
    public:
        RemoteDebugCallbacks();
        static RemoteDebugCallbacks& getInstance();

        std::function<void(bool)>        remoteDebugChangedCallback;
        std::function<bool(std::string)> remoteDebugRefreshCallback;
        std::function<void()>            closeRemoteDebugRefreshCallback;
        std::function<bool(bool)>        licenseCheckCallback;

        std::mutex              conditionVariableMutex;
        std::condition_variable conditionVariable;
        std::atomic<bool>       refreshCallbackCalled {false};
    };
}}
