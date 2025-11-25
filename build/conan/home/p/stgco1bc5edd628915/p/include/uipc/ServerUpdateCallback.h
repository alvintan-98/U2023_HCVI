#pragma once

#include <string>
#include <functional>

namespace LTXC {
namespace Uipc {
    enum class ServerChangeType
    {
        Created,
        Destroyed,
        Ping
    };
    using ServerUpdateCallback = std::function<void(void*, const std::string& service, ServerChangeType changeType)>;
}
}
