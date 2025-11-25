#pragma once
#include <string>

#pragma GCC visibility push(default)
namespace stgcore { namespace Licensing {
    // LocalServer published IPC server name
    constexpr inline const char* ServiceName() { return "ULIPC2"; }
    void                         startServer();
    bool                         areWeTheServer();
}}
#pragma GCC visibility pop
