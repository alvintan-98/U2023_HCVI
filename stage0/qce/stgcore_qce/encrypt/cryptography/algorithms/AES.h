#pragma once

#include "../Error.h"
#include "../Common.h"

namespace stgcore { namespace Cryptography { namespace Algorithms {

    constexpr const size_t AES256_KEY_SIZE = 32;
    constexpr const size_t AES256_IV_SIZE  = 16;

    // Uses AES-256-CTR to encrypt/decrypt
    // Key must be 32 bytes
    // Do not encrypt two things using the same key and IV as this is a weakness
    expected<void> AES(Bytes<AES256_KEY_SIZE> const& key, Bytes<AES256_IV_SIZE> const& iv, unsigned_string_view input, uint8_t* output);

    void                  AES_inc_IV(Bytes<AES256_IV_SIZE>& iv, size_t count = 1);
    Bytes<AES256_IV_SIZE> AES_openssl_IV(Bytes<AES256_IV_SIZE> const& iv);
}}}
