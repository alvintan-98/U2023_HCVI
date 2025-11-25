#pragma once

#include <array>

#include <boost/utility/string_view.hpp>

namespace stgcore { namespace Cryptography {

    template <size_t N>
    using Bytes = std::array<uint8_t, N>;

    using unsigned_string_view = boost::basic_string_view<uint8_t>;

}}
