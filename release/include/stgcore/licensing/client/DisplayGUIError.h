#pragma once
#include <exception>

#pragma GCC visibility push(hidden)
namespace stgcore { namespace Licensing {
    // Uses xmsg to display a license error
    void DisplayGUIError(std::exception&);
}}

#pragma GCC visibility pop
