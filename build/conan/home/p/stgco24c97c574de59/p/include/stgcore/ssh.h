#pragma once
#include <string>

namespace stgcore { namespace ssh {
    __attribute__((__visibility__("default")))
    std::string
    execute(std::string const& hostname, std::string const& username, std::string const& password, std::string const& command);
}}