#pragma once

#include "../Error.h"
#include "../Common.h"

#include <openssl/types.h>

namespace stgcore { namespace Cryptography { namespace Algorithms {
    constexpr const size_t PUBPRI_KEY_SIZE    = 32;
    constexpr const size_t PUBPRI_DERIVE_SIZE = 32;
    constexpr const size_t SIGNATURE_SIZE     = 64;

    struct PKeyHolder
    {
        // type refers to the openssl PKey type
        // Expected options are:
        //   EVP_PKEY_X25519 - Key derive
        //   EVP_PKEY_ED25519 - Sign/Verify
        PKeyHolder(EVP_PKEY* pkey, int type);
        PKeyHolder(PKeyHolder const&);
        ~PKeyHolder();

        PKeyHolder& operator=(PKeyHolder const&);

        operator EVP_PKEY*() const;

        // Uses openssl to generate a random key
        static expected<PKeyHolder> generateNew(int type);

        // Imports a key from an array of bytes
        static expected<PKeyHolder> fromPrivate(int type, Bytes<PUBPRI_KEY_SIZE> const& bytes);
        static expected<PKeyHolder> fromPrivate(int type, unsigned_string_view bytes);
        static expected<PKeyHolder> fromPublic(int type, Bytes<PUBPRI_KEY_SIZE> const& bytes);
        static expected<PKeyHolder> fromPublic(int type, unsigned_string_view bytes);

        // Exports just the private key
        expected<Bytes<PUBPRI_KEY_SIZE>> privateKey() const;

        // Exports just the public key
        expected<Bytes<PUBPRI_KEY_SIZE>> publicKey() const;

        // For X25519 type:
        // Derive a 32 byte secret from the provided keys
        // 'this' and 'ot' should be separate private and public keys
        expected<Bytes<PUBPRI_DERIVE_SIZE>> deriveSecret(PKeyHolder const& ot) const;

        // For ED25519 type:
        // Sign and verify a byte array
        expected<Bytes<SIGNATURE_SIZE>> sign(unsigned_string_view data) const;
        expected<bool>                  verify(Bytes<SIGNATURE_SIZE> const& signature, unsigned_string_view data) const;

    private:
        EVP_PKEY* pkey;
        int       type;
    };

}}}
