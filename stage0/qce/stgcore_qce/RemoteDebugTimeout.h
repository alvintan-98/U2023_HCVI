#pragma once
#include <string>
#include <functional>

namespace stgcore { namespace Encryption {
    void DisableRemoteDebug();
    void SetRemoteDebugNotificationCallback(std::function<void(bool)> const& callback);
    void SetRemoteDebugTimingOutCallback(std::function<bool(std::string)> const& openTimingOut, std::function<void()> const& closeTimingOut);
    void RemoteDebugTimer();
    void EnableRemoteDebug();
}}