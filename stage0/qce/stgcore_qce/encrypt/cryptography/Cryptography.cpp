#include <array>
#include <memory>
#include <mutex>
#include <sstream>
#include <iomanip>
#include <chrono>

#include <boost/optional.hpp>

#include <openssl/rand.h>

#include "Cryptography.h"
#include "GlobalKeys.h"
#include "Error.h"

#include "algorithms/AES.h"
#include "algorithms/KDF.h"
#include "algorithms/PKeyHolder.h"

#include "Obfuscate.h"
#include "Versions.h"
#include "ImportExport.h"

#if 0
// Useful debug helpers - don't leave checked in (though it's harmless if it is)
#include <iostream>
#include "TFIT_XLAT_Data_Decode_iXDECgreen.h"
#include "TFIT_XLAT_Data_Decode_iXDECred.h"

namespace {
    int char2int(char input)
    {
        if (input >= '0' && input <= '9')
            return input - '0';
        if (input >= 'A' && input <= 'F')
            return input - 'A' + 10;
        if (input >= 'a' && input <= 'f')
            return input - 'a' + 10;
        throw std::invalid_argument("Invalid input string");
    }

    // convert hex string to byte vector
    std::vector<uint8_t> hex2bin(boost::string_view src)
    {
        std::vector<uint8_t> ret;
        if (src.size() % 2 != 0)
            return ret;

        auto it = src.begin(), end = src.end();
        for (; it != end; ++it)
        {
            char c1 = *it;
            ++it;
            char c2 = *it;
            ret.push_back(char2int(c1) * 16 + char2int(c2));
        }
        return ret;
    }

    // Useful for debugging
    template <class T>
    void print(T const& c, boost::string_view n)
    {
        std::cout << n << '[' << c.size() << ']' << ": ";
        for (auto& v : c)
        {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << unsigned(v);
        }
        std::cout << std::dec << '\n';
    }
}
#endif

namespace stgcore { namespace Cryptography {

    namespace {
        struct Context
        {
            // Everything below this requires a mutex
            std::recursive_mutex mtx;

            // If we're in a trusted environment:
            boost::optional<details::TrustedData> trustedData;

            // Untrusted environment / program load:
            boost::optional<details::ProgramData> programData;

            bool locked = false;
        };

        Context& context()
        {
            static Context* ctx = new Context();
            return *ctx;
        }
    }

    bool ProgramKeyReady()
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};
        return static_cast<bool>(ctx.programData);
    }

    bool TrustedKeyReady()
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};
        return static_cast<bool>(ctx.trustedData);
    }

    expected<void> Import(boost::string_view data)
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};

        if (ctx.locked && !ctx.trustedData)
            return error(Error::Type::USER, __LINE__, -1, details::NoStringTable("Trusted environment differs from original program trusted environment"));

        auto importData = EXPECT_TRY(details::Import(data, ctx.trustedData));

        ctx.programData = importData;

        return {};
    }

    expected<std::string> Generate(boost::string_view password)
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};

        if (password.empty())
            return error(Error::Type::USER, __LINE__, -1, details::NoStringTable("Password is required"));

        if (!ctx.trustedData)                              // LCOV_EXCL_BR_LINE
            return error(Error::Type::USER, __LINE__, -1); // LCOV_EXCL_LINE

        auto generateStr = EXPECT_TRY(details::Generate(password, *ctx.trustedData));

        // Now import it to set everything up for encryption
        auto importResult = Import(generateStr);
        if (!importResult)                                    // LCOV_EXCL_BR_LINE
            return tl::make_unexpected(importResult.error()); // LCOV_EXCL_LINE

        return generateStr;
    }

    expected<void> ImportTrusted(boost::string_view data)
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};
        // Lock even if we fail to load the trusted data
        ctx.locked = true;

        auto importData = EXPECT_TRY(details::ImportTrusted(data));

        ctx.trustedData = importData;
        return {};
    }

    expected<std::string> GenerateTrusted()
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};

        auto generateData = EXPECT_TRY(details::GenerateTrusted());

        ctx.locked      = true;
        ctx.trustedData = generateData;
        return generateData.json;
    }

    void Reset()
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};
        ctx.trustedData.reset();
        ctx.programData.reset();
        ctx.locked = false;
    }

    // Verifies the remote debug password and optionally a code (pass in -1 if unused)
    // This function is weak to reverse engineering (Though so is the rest of this library)
    expected<VerifyResult> Verify(boost::string_view password)
    {
        auto&                                 ctx = context();
        std::lock_guard<std::recursive_mutex> lock {ctx.mtx};

        if (!ctx.programData)
            return error(Error::Type::VERIFY, __LINE__, -1);

        // If we have trusted data loaded and a program loaded, we're in a trusted environment
        if (ctx.locked && ctx.trustedData)
            return VerifyResult::Passed;

        unsigned_string_view passwordBytes {
            reinterpret_cast<const uint8_t*>(password.data()),
            password.size()};

        auto verifyResult = details::VerifySignature(*ctx.programData, password);
        if (!verifyResult)                                    // LCOV_EXCL_BR_LINE
            return tl::make_unexpected(verifyResult.error()); // LCOV_EXCL_LINE

        VerifyResult result = VerifyResult::WrongPassword;
        if (verifyResult.value())
            result = VerifyResult::Passed;
        return result;
    }

    KeyStorage::KeyStorage()
        : data()
        , isValid {false}
    {
    }

    KeyStorage::KeyStorage(KeyStorage const& ot)
        : data(ot.data)
        , isValid(ot.isValid)
    {
    }

    KeyStorage& KeyStorage::operator=(KeyStorage const& ot)
    {
        data    = ot.data;
        isValid = ot.isValid;
        return *this;
    }

    KeyStorage KeyStorage::Global()
    {
        KeyStorage ret {};
        ret.data    = UnisonGlobal_AES();
        ret.isValid = true;
        return ret;
    }

    expected<KeyStorage> KeyStorage::Get(unsigned_string_view salt, unsigned_string_view info, bool trusted)
    {
        KeyStorage ret {};

        Bytes<Algorithms::AES256_KEY_SIZE> derivationKey;

        {
            auto&                                 ctx = context();
            std::lock_guard<std::recursive_mutex> lock {ctx.mtx};
            if (trusted)
            {
                if (ctx.programData)
                    derivationKey = ctx.programData->trustedKey();
                else if (ctx.trustedData)
                    derivationKey = ctx.trustedData->trustedKey();
                else
                    return error(Error::Type::KDF, __LINE__, -1, details::NoStringTable("Encryption used outside of an encryption context"));
            }
            else if (ctx.programData)
                derivationKey = ctx.programData->programKey();
            else if (!ctx.programData)
                return error(Error::Type::KDF, __LINE__, -1, details::NoStringTable("Encryption used outside of an encryption context")); // LCOV_EXCL_LINE
        }

        ret.data    = EXPECT_TRY(Algorithms::KDF<Algorithms::AES256_KEY_SIZE>(derivationKey, salt, info));
        ret.isValid = true;

        return ret;
    }

    Bytes<Algorithms::AES256_IV_SIZE> KeyStorage::GenerateIV()
    {
        Bytes<Algorithms::AES256_IV_SIZE> ret {};
        // There is a weakness here if the same IV is chosen twice and used for the same key.
        // This is extremely unlikely for the small set of files in a test program and
        // resolving it can be extremely complex.
        RAND_bytes(ret.data(), ret.size());
        return ret;
    }

    expected<void> KeyStorage::process(KeyStorage::Direction d, Bytes<Algorithms::AES256_IV_SIZE>& iv, unsigned_string_view input, unsigned char* output) const
    {
        // Openssl increments the IV in big endian mode (I think anyway - bytes swapped)
        // So we swap the bytes of our IV before continuing to line up with openssl IV incrementing behavior
        auto opensslIV = Algorithms::AES_openssl_IV(iv);
        Algorithms::AES_inc_IV(iv, (input.size() / Algorithms::AES256_IV_SIZE) ?: 1);
        return Algorithms::AES(data, opensslIV, input, output);
    }

}}
