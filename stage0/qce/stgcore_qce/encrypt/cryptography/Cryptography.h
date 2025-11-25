#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <stdexcept>
#include <boost/utility/string_view.hpp>

#include "Error.h"
#include "Common.h"
#include "algorithms/AES.h"

namespace stgcore { namespace Cryptography {
    // Returns true if encryption is ready. ie. a key has been imported
    bool ProgramKeyReady();
    // Returns true if encryption is ready. ie. a key has been imported
    bool TrustedKeyReady();
    // Imports the base64 data from the manifest
    expected<void> Import(boost::string_view base64);
    // Generates new keys and outputs the base64 data for the manifest
    expected<std::string> Generate(boost::string_view password);

    // For decryption/use at a trusted site, imports the remote debug base64 data
    expected<void>        ImportTrusted(boost::string_view base64);
    expected<std::string> GenerateTrusted();

    // Clears the imported keys
    // Existing DynamicStorage instances will continue to work but new ones can not be made
    void Reset();

    enum class VerifyResult
    {
        Passed,        // Everying validated
        WrongPassword, // Incorrect password
    };

    // Verifies the remote debug password and optionally a code (pass in -1 if unused)
    expected<VerifyResult> Verify(boost::string_view password);

    // Key storage
    struct KeyStorage
    {
        KeyStorage();
        KeyStorage(KeyStorage const&);
        KeyStorage& operator=(KeyStorage const&);

        static expected<KeyStorage> Get(unsigned_string_view salt, unsigned_string_view info, bool trusted);

        // Gets the AES256CTR key storage for the UnisonGlobal key. This key never changes.
        static KeyStorage Global();

        // The KeyStorage is valid if data is not empty (ie. no TFIT APIs failed)
        bool valid() const { return isValid; }

        enum class Direction
        {
            Encrypt,
            Decrypt
        };

        // Uses OpenSSL RAND_bytes to randomly generate 16 bytes
        static Bytes<Algorithms::AES256_IV_SIZE> GenerateIV();

        // Output pointer must have enough space for input.size() bytes to be set in it
        // Note that the IV must be different for each 16 byte block of encrypted data.
        // Post condition: Increments iv by the block count (16 byte blocks) or 1 if less than a full block in size
        expected<void> process(Direction, Bytes<Algorithms::AES256_IV_SIZE>& iv, unsigned_string_view input, unsigned char* output) const;

    private:
        Bytes<Algorithms::AES256_KEY_SIZE> data;
        bool                               isValid;
    };

}}
