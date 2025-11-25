#pragma once

#include "../Error.h"

namespace stgcore { namespace Cryptography { namespace Algorithms {

    Error SSLError(Error::Type type, size_t line, int result, std::string const&);

}}}

#define CHECK_SSL(type, expr, str) ({ int x = expr; if (x != 1) return tl::make_unexpected(stgcore::Cryptography::Algorithms::SSLError(type, __LINE__, x, str)); x; })
