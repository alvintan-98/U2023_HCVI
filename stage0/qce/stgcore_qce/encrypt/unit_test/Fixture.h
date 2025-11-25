#pragma once
#include "encrypt/Encryption_AES256CTR.h"
#include <limits>
#include <array>
#include <string>

namespace stgcore { inline namespace EncryptionTest {
    using namespace Encryption;

    struct GlobalFixture
    {
        GlobalFixture();
        ~GlobalFixture();

        union IVecType {
            Encryption_AES256CTR::aes_iv_type value;
            char                              bytes[sizeof(value)];
            unsigned char                     ubytes[sizeof(value)];
            uint64_t                          u64[sizeof(value) / 8];
        };
        // AES IV data
        static IVecType ivec;

        union BufferType {
            std::array<uint16_t, std::numeric_limits<uint16_t>::max() + 1> shorts;
            std::array<char, sizeof(shorts)>                               bytes;
            std::array<unsigned char, sizeof(shorts)>                      ubytes;
        };

        // Global array of shorts from 0 to 65536
        static BufferType shortsBuffer;

        static std::string remoteDebugKey;
        static std::string programKey;
    };
}}