#pragma once

#include <string>
#include <vector>

namespace LTXC { namespace Uipc {
    // Function to split a vector

    std::vector<std::string> split(const std::string& input,
                                   const std::string& delims);
}}
