#pragma once
#include <array>
#include <cstdint>
#include <vector>
#include <boost/utility/string_view.hpp>
#include "EncryptionKeyContext.h"

namespace stgcore { namespace Encryption {
    using unsigned_string_view = boost::basic_string_view<uint8_t>;

    // Implements AES256 CTR mode
    struct Encryption_AES256CTR
    {
        // AES IV is a unique 16 byte / 128 bit starting value
        // In CTR mode, it is incremented for each block, making each block uniquely
        // encrypted This needs to be different per-buffer/file so common patterns are
        // not easily detected Using __int128 as opposed to an array of bytes for this
        // so passing in a value to seekIV is easier.
        typedef unsigned __int128 aes_iv_type;
        const static size_t       aes_iv_size = sizeof(aes_iv_type);

        Encryption_AES256CTR(EncryptionKeyContext::Context);
        ~Encryption_AES256CTR();

        // Overwrites the IV (Both original and current)
        void setIV(aes_iv_type iv = GenerateIV());

        // Adds the provided counter to the original IV (like seekg)
        // Call this after a seek of the input source
        // Does not change the original IV
        void seekIV(aes_iv_type iv);

        // Gets the original IV constructed with (Or 0 if nothing passed)
        aes_iv_type getIV() const;

        // Suggested inputLength is in 8k byte increments, but this code makes no
        // assumptions of the size and will process whatever is passed to it.
        // Post conditions:
        //   current IV incremented by the number of 16 byte blocks processed (or 1 if less than a full block was processed)

        // Encrypt
        void processIn(const unsigned char* input, size_t inputLength, unsigned char* output);

        // Decrypt
        void processOut(const unsigned char* input, size_t inputLength, unsigned char* output);

        // Signed char convenience wrapper
        inline void processIn(const char* input, size_t inputLength, char* output)
        {
            return processIn(reinterpret_cast<const unsigned char*>(input),
                             inputLength, reinterpret_cast<unsigned char*>(output));
        }

        // Signed char convenience wrapper
        inline void processOut(const char* input, size_t inputLength, char* output)
        {
            return processOut(reinterpret_cast<const unsigned char*>(input),
                              inputLength, reinterpret_cast<unsigned char*>(output));
        }

        // Generates an IV for uses in the AES encryption context below
        // This can be stored without any encryption or obfuscation
        // A block (16 bytes) encrypted with a specific IV must be decrypted with that same IV
        static aes_iv_type GenerateIV();

    private:
        // Hides implementation to reduce dependencies
        // Like pimpl, but avoids an allocation/deallocation
        // May not be necessary over a unique_ptr, but may integrate better with third
        // party protection And not bring along an extra performance hit over the
        // encryption library context init/destroy.
        std::aligned_storage<81>::type data;
    };

    namespace Keys {
        // Generates a new set of keys and returns the base64 encoded data for later import
        // Throws if there is an internal error or no private trusted key is imported
        std::string Generate(std::string const& password);

        // Imports the program keys
        // Throws if there is an internal error, invalid base64, etc.
        void Import(boost::string_view base64);

        // Generates a new private trusted key for remote debug and returns in in base64
        // Throws if there is an internal error
        std::string GenerateTrusted();

        // Imports the private trusted key (in a trusted environment!)
        // Throws if there is an internal error, invalid base64, etc.
        void ImportTrusted(boost::string_view base64);

        // Clears all the keys
        void Reset();

        // Returns true if the program key has been imported
        bool ProgramKeyReady();

        // Returns true if the trusted key has been imported
        bool TrustedKeyReady();

        // Returns true if the key context is usable (ie. Global is always usable, other keys depend on ProgramKeyReady)
        bool HaveKey(EncryptionKeyContext::Context);

        bool VerifyCredentials(boost::string_view password);
    }
}}
