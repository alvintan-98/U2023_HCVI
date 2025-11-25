#pragma once

#include "Damage.h"
#include <boost/crc.hpp>
#include <utility>

// The class below provides a value that is checksumed
// This should be integrated with GuardIt to be more useful

#pragma GCC visibility push(hidden)
namespace stgcore { inline namespace Security {
    template <class T, class Unique>
    struct CheckSumValue
    {
        CheckSumValue(CheckSumValue&&)      = delete;
        CheckSumValue(CheckSumValue const&) = delete;
        CheckSumValue(T&& newValue = T())
            // Generate a nonce
            // This will change each run if we link the final exe with -pie
            : nonce {reinterpret_cast<ptrdiff_t>(&value)
                     + reinterpret_cast<ptrdiff_t>(&C1)
                     + reinterpret_cast<ptrdiff_t>(C4)}
            , value {std::move(newValue)}
        {
            C4 = new uint8_t();
            storeCRC();
        }

        void storeCRC()
        {
            // Use boost CRC to generate a 32 bit CRC
            // We CRC both the value and the above generated nonce
            boost::crc_32_type result;
            result.process_bytes(static_cast<void const*>(&value), sizeof(T));
            result.process_bytes(&nonce, sizeof(nonce));
            auto crc32 = result.checksum();
            // Change the nonce by a pseudo random amount
            nonce += 1 + (crc32 % 2);

            // The C variables each store 8 bits of the 32 bit CRC in different locations in memory
            // We split these up into an indexable array
            uint8_t* arr[] = {&C1, &C2, &C3, C4};

            // And then use some math based on the new generated nonce above to distribute the CRC
            // randomly between these 4 locations.
            // The attacker needs to attack all 4 of these and the nonce in order to change the value
            *arr[((nonce + 0) ^ (nonce >> 2)) % 4] = (crc32 & 0xff000000UL) >> 24;
            *arr[((nonce + 1) ^ (nonce >> 2)) % 4] = (crc32 & 0x00ff0000UL) >> 16;
            *arr[((nonce + 2) ^ (nonce >> 2)) % 4] = (crc32 & 0x0000ff00UL) >> 8;
            *arr[((nonce + 3) ^ (nonce >> 2)) % 4] = (crc32 & 0x000000ffUL);
        }

        bool validate() const
        {
            // This does the reverse of the storeCRC function
            uint8_t* arr[] = {&C1, &C2, &C3, C4};

            // Put the CRC back together
            uint32_t regenCrc32 = 0;
            regenCrc32 += *arr[((nonce + 0) ^ (nonce >> 2)) % 4] << 24;
            regenCrc32 += *arr[((nonce + 1) ^ (nonce >> 2)) % 4] << 16;
            regenCrc32 += *arr[((nonce + 2) ^ (nonce >> 2)) % 4] << 8;
            regenCrc32 += *arr[((nonce + 3) ^ (nonce >> 2)) % 4];

            // With the above CRC, regenerate the nonce used to create that CRC
            ptrdiff_t origNonce = nonce - 1 - (regenCrc32 % 2);

            // Regenerate the CRC of the value + nonce
            boost::crc_32_type result;
            result.process_bytes(static_cast<void const*>(&value), sizeof(T));
            result.process_bytes(&origNonce, sizeof(ptrdiff_t));
            auto checkCrc32 = result.checksum();
            // Compare the CRCs, if they were tampered with, damage unison
            if (regenCrc32 != checkCrc32)
                stgcore::DamageUnison_Destroy();

            return regenCrc32 == checkCrc32;
        }
        operator T const &() const
        {
            validate();
            return value;
        }

        CheckSumValue& operator=(CheckSumValue&&) = delete;
        CheckSumValue& operator=(CheckSumValue const&) = delete;

        CheckSumValue& operator=(T&& newValue)
        {
            validate();
            value = std::move(newValue);
            storeCRC();
            return *this;
        }

    private:
        __attribute__((section(".bss"))) static uint8_t      C1;
        __attribute__((section(".gnu.data"))) static uint8_t C2;
        __attribute__((section(".data"))) static uint8_t     C3;
        __attribute__((section(".bss"))) static uint8_t*     C4;

        ptrdiff_t nonce;

        T value;
    };

    template <class T, class Unique>
    uint8_t CheckSumValue<T, Unique>::C1;
    template <class T, class Unique>
    uint8_t CheckSumValue<T, Unique>::C2;
    template <class T, class Unique>
    uint8_t CheckSumValue<T, Unique>::C3;
    template <class T, class Unique>
    uint8_t* CheckSumValue<T, Unique>::C4;
}}
#pragma GCC visibility pop
