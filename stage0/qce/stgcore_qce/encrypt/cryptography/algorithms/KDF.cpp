#include "KDF.h"
#include "OpenSSLErrors.h"

#include "../Obfuscate.h"

#include <openssl/evp.h>
#include <openssl/kdf.h>
#include <openssl/core_names.h>

namespace stgcore { namespace Cryptography { namespace Algorithms {

    namespace {
        struct KDFContextHolder
        {
            ~KDFContextHolder()
            {
                EVP_KDF_CTX_free(ctx);
            }
            EVP_KDF_CTX* ctx;
        };
    }

    template <size_t N>
    expected<Bytes<N>> KDF(Bytes<KDF_KEY_SIZE> const& key, unsigned_string_view salt, unsigned_string_view info)
    {
        Bytes<N> out {};

        OSSL_PARAM params[7];

        // Hide at least our string usage from the strings table
        constexpr auto AES256_data   = details::NoStringTable("AES256");
        constexpr auto CMAC_data     = details::NoStringTable("CMAC");
        constexpr auto FEEDBACK_data = details::NoStringTable("FEEDBACK");
        constexpr auto KBKDF_data    = details::NoStringTable("KBKDF");
        auto           AES256        = AES256_data.array();
        auto           CMAC          = CMAC_data.array();
        auto           FEEDBACK      = FEEDBACK_data.array();
        auto           KBKDF         = KBKDF_data.array();

        // KBKDF is the NIST 108 KDF
        auto kdf  = EVP_KDF_fetch(NULL, KBKDF.data(), NULL);
        auto kctx = EVP_KDF_CTX_new(kdf);
        EVP_KDF_free(kdf);
        KDFContextHolder cleanup {kctx};

        // Build up the parameters to the KDF function

        // Type of KDF to do - AES256 with CMAC in feedback mode
        params[0] = OSSL_PARAM_construct_utf8_string(OSSL_KDF_PARAM_CIPHER, AES256.data(), 0);
        params[1] = OSSL_PARAM_construct_utf8_string(OSSL_KDF_PARAM_MAC, CMAC.data(), 0);
        params[2] = OSSL_PARAM_construct_utf8_string(OSSL_KDF_PARAM_MODE, FEEDBACK.data(), 0);
        // The AES key
        params[3] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_KEY, const_cast<uint8_t*>(key.data()), key.size());
        // The label/context info for KBKDF
        params[4] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_SALT, const_cast<uint8_t*>(salt.data()), salt.size());
        params[5] = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_INFO, const_cast<uint8_t*>(info.data()), info.size());
        params[6] = OSSL_PARAM_construct_end();

        CHECK_SSL(Error::Type::KDF, EVP_KDF_derive(kctx, out.data(), out.size(), params), details::NoStringTable("Decryption failure"));

        return out;
    }

    template expected<Bytes<32>> KDF<32>(Bytes<KDF_KEY_SIZE> const&, unsigned_string_view, unsigned_string_view);

}}}
