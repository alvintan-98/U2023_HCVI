#pragma once
#include <optional>

namespace stgcore { namespace Licensing {
    namespace IPC {
        class API;
    }

    IPC::API getAPISingleton();
}}
