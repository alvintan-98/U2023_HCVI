#include "Encryption_AES256CTR.h"
#include "cryptography/Cryptography.h"

#include <array>
#include <mutex>
#include <condition_variable>
#include "encrypt/ImportCallback.h"
#include "encrypt/cryptography/algorithms/AES.h"

using namespace stgcore;
using namespace stgcore::Encryption;

namespace {
    struct KeyData
    {
        // Random bytes to pass to the key derivation function
        Cryptography::Bytes<32> saltBytes;
        // If true, we use a key that can be decrypted with at a trusted environment without needing to load a program
        bool trusted;
    };

    KeyData keyData(EncryptionKeyContext::Context key)
    {
        // These were randomly generated with `openssl rand -hex 32`
        // They can NEVER change without breaking existing encrypted programs
        constexpr const std::array<uint8_t, 32> ProgramKey {0x24, 0x82, 0x7b, 0x75, 0x66, 0x05, 0x2c, 0xb9, 0x89, 0x43, 0x76, 0x9d, 0xe2, 0x61, 0xff, 0xd5, 0x24, 0x87, 0x50, 0x68, 0xea, 0x98, 0x35, 0x7a, 0xb6, 0xb3, 0x98, 0xe7, 0xec, 0x79, 0x2c, 0x43};
        constexpr const std::array<uint8_t, 32> UserDataKey {0x13, 0xf9, 0xe6, 0x1b, 0x0f, 0x47, 0xa1, 0x72, 0xc7, 0xe1, 0x9b, 0x24, 0x4e, 0x85, 0x5a, 0x15, 0x6f, 0x93, 0x09, 0x04, 0x59, 0xf5, 0x03, 0xf5, 0x16, 0xe1, 0xa2, 0x69, 0x48, 0x06, 0x57, 0x2e};
        constexpr const std::array<uint8_t, 32> CPPSourceKey {0xdc, 0x7f, 0x2c, 0x87, 0xa2, 0xa1, 0x91, 0xec, 0x7d, 0x94, 0xfe, 0xf3, 0x44, 0x77, 0xee, 0xbc, 0x6e, 0xc6, 0xd6, 0x72, 0x85, 0x0b, 0x6b, 0x5d, 0xcb, 0x20, 0x1c, 0xcb, 0x60, 0xa4, 0x49, 0x90};
        constexpr const std::array<uint8_t, 32> DatalogKey {0xd5, 0x02, 0xfc, 0x39, 0x50, 0x3e, 0x2c, 0xee, 0xa5, 0x0c, 0xb4, 0x21, 0x16, 0x7a, 0x05, 0x02, 0xef, 0x29, 0xb6, 0x0b, 0x53, 0xf5, 0x42, 0x5e, 0x9d, 0x40, 0x19, 0xfc, 0xe6, 0xc4, 0x75, 0x88};

        // Do not add a default: case, we want compiler errors for missing entries
        switch (key)
        {
        case EncryptionKeyContext::Context::Global:
            return {}; // Global key is hard coded
        case EncryptionKeyContext::Context::Program:
            return {ProgramKey, false};
        case EncryptionKeyContext::Context::UserData:
            return {UserDataKey, false};
        case EncryptionKeyContext::Context::CPPSource:
            return {CPPSourceKey, false};
        case EncryptionKeyContext::Context::Datalog:
            return {DatalogKey, true};
        case EncryptionKeyContext::Context::LastKey: return {};
        }
        return {};
    }

    union iv_union_type {
        std::array<uint8_t, 16>           bytes;
        Encryption_AES256CTR::aes_iv_type value;

        // Make sure we don't mess up any of the sizes
        static_assert(sizeof(bytes) == Encryption_AES256CTR::aes_iv_size, "Unexpected size");
        static_assert(sizeof(bytes) == sizeof(value), "Unexpected size");
    };

    iv_union_type generateIV()
    {
        iv_union_type ret;
        ret.bytes = Cryptography::KeyStorage::GenerateIV();
        return ret;
    }


    // Internal data for Encryption_AES256CTR
    // Stores the original IV and the current IV + the AES encryption context
    struct Context_AES256CTR
    {
        Context_AES256CTR(EncryptionKeyContext::Context keyContext)
            : keyContext {keyContext}
            , key {}
            , currentIV {}
            , originalIV {}
            , init {false}
        {
        }

        void setIV(Encryption_AES256CTR::aes_iv_type iv)
        {
            originalIV.value = currentIV.value = iv;

            if (keyContext == EncryptionKeyContext::Context::Global)
                key = Cryptography::KeyStorage::Global();
            else
            {
                auto                 data = keyData(keyContext);
                unsigned_string_view salt {data.saltBytes.data(), data.saltBytes.size()};
                unsigned_string_view info {originalIV.bytes.data(), originalIV.bytes.size()};
                auto                 keyResult = Cryptography::KeyStorage::Get(salt, info, data.trusted);
                if (!keyResult)
                    throw keyResult.error();
                key = *keyResult;
            }
            init = true;
        }

        // If the IV has not been initialized, init it now
        void checkIV()
        {
            if (!init)
                setIV(generateIV().value);
        }

        EncryptionKeyContext::Context keyContext;
        Cryptography::KeyStorage      key;
        iv_union_type                 currentIV, originalIV; // The AES initialization vector + a copy of the original
        bool                          init;
    };
}

namespace stgcore { namespace Encryption {

    Encryption_AES256CTR::Encryption_AES256CTR(EncryptionKeyContext::Context context)
    {
        // Make sure our aligned union is big enough
        static_assert(sizeof(data) >= sizeof(Context_AES256CTR), "Encryption_AES256CTR object must be big enough to fit the encryption context");

        // Placement new into the aligned storage
        new (&data) Context_AES256CTR(context);
    }
    Encryption_AES256CTR::~Encryption_AES256CTR()
    {
        // Placement new doesn't use delete, instead we call the destructor directly
        reinterpret_cast<Context_AES256CTR*>(&data)->~Context_AES256CTR();
    }

    Encryption_AES256CTR::aes_iv_type Encryption_AES256CTR::getIV() const
    {
        Context_AES256CTR const& ctxObj = reinterpret_cast<Context_AES256CTR const&>(data);
        return ctxObj.originalIV.value;
    }

    void Encryption_AES256CTR::setIV(Encryption_AES256CTR::aes_iv_type iv)
    {
        Context_AES256CTR& ctxObj = reinterpret_cast<Context_AES256CTR&>(data);
        ctxObj.setIV(iv);
    }

    void Encryption_AES256CTR::seekIV(Encryption_AES256CTR::aes_iv_type iv)
    {
        Context_AES256CTR& ctxObj = reinterpret_cast<Context_AES256CTR&>(data);
        ctxObj.checkIV();

        auto const& original = ctxObj.originalIV.value;
        auto&       current  = ctxObj.currentIV.value;

        // Uses unsigned __int128 math to add
        current = original + iv;
    }

    // Useful for debugging
    void Encryption_AES256CTR::processIn(const unsigned char* input, size_t inputLength,
                                         unsigned char* output)
    {
        if (inputLength == 0)
            return;
        Context_AES256CTR& ctxObj = reinterpret_cast<Context_AES256CTR&>(data);
        ctxObj.checkIV();
        auto& IV = ctxObj.currentIV;
        ctxObj.key.process(Cryptography::KeyStorage::Direction::Encrypt, IV.bytes, Cryptography::unsigned_string_view {input, inputLength}, output);
    }

    void Encryption_AES256CTR::processOut(const unsigned char* input, size_t inputLength,
                                          unsigned char* output)
    {
        if (inputLength == 0)
            return;
        Context_AES256CTR& ctxObj = reinterpret_cast<Context_AES256CTR&>(data);
        ctxObj.checkIV();
        auto& IV = ctxObj.currentIV;
        ctxObj.key.process(Cryptography::KeyStorage::Direction::Decrypt, IV.bytes, Cryptography::unsigned_string_view {input, inputLength}, output);
    }

    Encryption_AES256CTR::aes_iv_type Encryption_AES256CTR::GenerateIV()
    {
        return generateIV().value;
    }

    namespace Keys {
        void Reset()
        {
            Cryptography::Reset();
        }

        bool ProgramKeyReady()
        {
            return Cryptography::ProgramKeyReady();
        }

        bool TrustedKeyReady()
        {
            return Cryptography::TrustedKeyReady();
        }

        bool HaveKey(EncryptionKeyContext::Context context)
        {
            // Can always use the global context
            if (context == EncryptionKeyContext::Context::Global)
                return true;

            // If we're using a trusted key and either the program key or trusted key are ready
            auto data = keyData(context);
            if (data.trusted && TrustedKeyReady())
                return true;

            return ProgramKeyReady();
        }

        std::string Generate(std::string const& password)
        {
            auto result = Cryptography::Generate(password);
            if (!result)
                throw result.error();
            return result.value();
        }

        void Import(boost::string_view base64)
        {
            auto result = Cryptography::Import(base64);
            if (!result)
                throw result.error();
            auto& importKeyCallbacks = stgcore::Encryption::ImportCallbacks::getInstance();
            if (importKeyCallbacks.ImportCalledCallback)
                importKeyCallbacks.ImportCalledCallback();
        }

        std::string GenerateTrusted()
        {
            auto result = Cryptography::GenerateTrusted();
            if (!result)
                throw result.error();
            return result.value();
        }

        void ImportTrusted(boost::string_view base64)
        {
            auto result = Cryptography::ImportTrusted(base64);
            if (!result)
                throw result.error();
        }

        bool VerifyCredentials(boost::string_view password)
        {
            auto result = Cryptography::Verify(password);
            if (!result)
                throw result.error();
            return result.value() == Cryptography::VerifyResult::Passed;
        }
    }
}}
