#pragma once

#include "../Error.h"
#include "../Common.h"

namespace stgcore { namespace Cryptography { namespace Algorithms {
    constexpr const size_t KDF_KEY_SIZE = 32;

    // Derives a key from an input AES256 key and an input stream of bytes
    template <size_t N>
    expected<Bytes<N>> KDF(Bytes<KDF_KEY_SIZE> const& key, unsigned_string_view salt, unsigned_string_view info);

    // Support 32 byte key derives
    extern template expected<Bytes<32>> KDF<32>(Bytes<KDF_KEY_SIZE> const&, unsigned_string_view, unsigned_string_view);

}}}
