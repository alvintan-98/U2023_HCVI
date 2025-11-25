#include "AES.h"
#include "OpenSSLErrors.h"

#include "../Obfuscate.h"

#include <endian.h>
#include <openssl/evp.h>

namespace stgcore { namespace Cryptography { namespace Algorithms {

    namespace {
        struct CIPHERContextHolder
        {
            ~CIPHERContextHolder()
            {
                EVP_CIPHER_CTX_free(ctx);
            }
            EVP_CIPHER_CTX* ctx;
        };
    }

    expected<void> AES(Bytes<AES256_KEY_SIZE> const& key, Bytes<AES256_IV_SIZE> const& iv, unsigned_string_view input, uint8_t* output)
    {
        /* Create and initialise the context */
        auto                ctx = EVP_CIPHER_CTX_new();
        CIPHERContextHolder cleanup {ctx};

        CHECK_SSL(Error::Type::AES, EVP_EncryptInit_ex(ctx, EVP_aes_256_ctr(), NULL, key.data(), iv.data()), details::NoStringTable("Decryption failure"));
        int written = 0;
        CHECK_SSL(Error::Type::AES, EVP_EncryptUpdate(ctx, output, &written, input.data(), input.size()), details::NoStringTable("Decryption failure"));

        return {};
    }

    void AES_inc_IV(Bytes<AES256_IV_SIZE>& iv, size_t count)
    {
        reinterpret_cast<unsigned __int128&>(*iv.data()) += count;
    }

    Bytes<AES256_IV_SIZE> AES_openssl_IV(Bytes<AES256_IV_SIZE> const& iv)
    {
        union {
            uint64_t              u64[2];
            Bytes<AES256_IV_SIZE> bytes;
        } input {.bytes = iv}, output;

        output.u64[1] = __bswap_64(input.u64[0]);
        output.u64[0] = __bswap_64(input.u64[1]);

        return output.bytes;
    }
}}}
