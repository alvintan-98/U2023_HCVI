#include "PKeyHolder.h"
#include "OpenSSLErrors.h"

#include "../Obfuscate.h"

#include "encrypt/cryptography/Common.h"
#include "encrypt/cryptography/Obfuscate.h"

#include <openssl/evp.h>

namespace stgcore { namespace Cryptography { namespace Algorithms {

    namespace {
        struct PKeyContextHolder
        {
            ~PKeyContextHolder()
            {
                EVP_PKEY_CTX_free(ctx);
            }
            EVP_PKEY_CTX* ctx;
        };
        struct MDContextHolder
        {
            ~MDContextHolder()
            {
                EVP_MD_CTX_free(ctx);
            }
            EVP_MD_CTX* ctx;
        };
    }

    PKeyHolder::PKeyHolder(EVP_PKEY* pkey, int type)
        : pkey(pkey)
        , type(type)
    {
    }

    PKeyHolder::PKeyHolder(PKeyHolder const& ot)
        : pkey(ot.pkey)
        , type(ot.type)
    {
        EVP_PKEY_up_ref(pkey);
    }

    PKeyHolder::~PKeyHolder()
    {
        EVP_PKEY_free(pkey);
    }

    PKeyHolder& PKeyHolder::operator=(PKeyHolder const& ot)
    {
        EVP_PKEY_free(pkey);
        pkey = ot.pkey;
        EVP_PKEY_up_ref(pkey);
        type = ot.type;
        return *this;
    }

    PKeyHolder::operator EVP_PKEY*() const { return pkey; }

    expected<PKeyHolder> PKeyHolder::generateNew(int type)
    {
        EVP_PKEY*         pkey = NULL;
        EVP_PKEY_CTX*     pctx = EVP_PKEY_CTX_new_id(type, nullptr);
        PKeyContextHolder cleanup {pctx};

        constexpr auto errorStr = details::NoStringTable("Failed to generate an ECDH keypair");
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_keygen_init(pctx), errorStr);
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_keygen(pctx, &pkey), errorStr);
        return PKeyHolder(pkey, type);
    }

    expected<PKeyHolder> PKeyHolder::fromPrivate(int type, Bytes<PUBPRI_KEY_SIZE> const& bytes)
    {
        auto pkey = EVP_PKEY_new_raw_private_key(type, nullptr, bytes.data(), bytes.size());
        if (!pkey)
            return error(Error::Type::ECDH, __LINE__, -1, details::NoStringTable("Failed to import key"));

        return PKeyHolder(pkey, type);
    }

    expected<PKeyHolder> PKeyHolder::fromPrivate(int type, unsigned_string_view bytes)
    {
        auto pkey = EVP_PKEY_new_raw_private_key(type, nullptr, bytes.data(), bytes.size());
        if (!pkey)
            return error(Error::Type::ECDH, __LINE__, -1, details::NoStringTable("Failed to import key"));
        return PKeyHolder(pkey, type);
    }

    expected<PKeyHolder> PKeyHolder::fromPublic(int type, Bytes<PUBPRI_KEY_SIZE> const& bytes)
    {
        auto pkey = EVP_PKEY_new_raw_public_key(type, nullptr, bytes.data(), bytes.size());
        if (!pkey)
            return error(Error::Type::ECDH, __LINE__, -1, details::NoStringTable("Failed to import key"));
        return PKeyHolder(pkey, type);
    }

    expected<PKeyHolder> PKeyHolder::fromPublic(int type, unsigned_string_view bytes)
    {
        auto pkey = EVP_PKEY_new_raw_public_key(type, nullptr, bytes.data(), bytes.size());
        if (!pkey)
            return error(Error::Type::ECDH, __LINE__, -1, details::NoStringTable("Failed to import key"));
        return PKeyHolder(pkey, type);
    }

    expected<Bytes<PUBPRI_KEY_SIZE>> PKeyHolder::privateKey() const
    {
        Bytes<PUBPRI_KEY_SIZE> ret;

        size_t len = ret.size();
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_get_raw_private_key(pkey, ret.data(), &len), details::NoStringTable("Failed to export key"));

        return ret;
    }

    expected<Bytes<PUBPRI_KEY_SIZE>> PKeyHolder::publicKey() const
    {
        Bytes<PUBPRI_KEY_SIZE> ret;

        size_t len = ret.size();
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_get_raw_public_key(pkey, ret.data(), &len), details::NoStringTable("Failed to export key"));

        return ret;
    }

    expected<Bytes<PUBPRI_DERIVE_SIZE>> PKeyHolder::deriveSecret(PKeyHolder const& ot) const
    {
        Bytes<PUBPRI_DERIVE_SIZE> ret;
        size_t                    len           = ret.size();
        EVP_PKEY_CTX*             derivationCtx = EVP_PKEY_CTX_new(pkey, nullptr);
        PKeyContextHolder         cleanup {derivationCtx};
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_derive_init(derivationCtx), details::NoStringTable("Failed to decrypt"));
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_derive_set_peer(derivationCtx, ot.pkey), details::NoStringTable("Failed to decrypt"));
        CHECK_SSL(Error::Type::ECDH, EVP_PKEY_derive(derivationCtx, ret.data(), &len), details::NoStringTable("Failed to decrypt"));
        return ret;
    }

    expected<Bytes<SIGNATURE_SIZE>> PKeyHolder::sign(unsigned_string_view data) const
    {
        EVP_MD_CTX*     ctx = EVP_MD_CTX_new();
        MDContextHolder cleanup {ctx};

        Bytes<SIGNATURE_SIZE> output {};
        CHECK_SSL(Error::Type::ECDSA, EVP_DigestSignInit(ctx, nullptr, nullptr, nullptr, pkey), details::NoStringTable("Password signing failure"));

        size_t len = output.size();
        CHECK_SSL(Error::Type::ECDSA, EVP_DigestSign(ctx, output.data(), &len, data.data(), data.size()), details::NoStringTable("Password signing failure"));

        return output;
    }

    expected<bool> PKeyHolder::verify(Bytes<SIGNATURE_SIZE> const& signature, unsigned_string_view data) const
    {
        EVP_MD_CTX*     ctx = EVP_MD_CTX_new();
        MDContextHolder cleanup {ctx};

        CHECK_SSL(Error::Type::ECDSA, EVP_DigestVerifyInit(ctx, nullptr, nullptr, nullptr, pkey), details::NoStringTable("Password verification failure"));

        auto ret = EVP_DigestVerify(ctx, signature.data(), signature.size(), data.data(), data.size());

        return ret == 1;
    }

}}}
