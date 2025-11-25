#pragma once

#include "Error.h"

#include "Common.h"
#include "Obfuscate.h"
#include "Versions.h"

#include "algorithms/AES.h"
#include "algorithms/PKeyHolder.h"

#include <string>
#include <boost/optional.hpp>
#include <boost/utility/string_view.hpp>

namespace stgcore { namespace Cryptography { namespace details {

    // Used from the untrusted environment
    struct ProgramData
    {
        VersionData                                     version;
        Holder<Algorithms::AES256_KEY_SIZE, 0x3b098336> programKey;                   // AES256 key for KDF
        Holder<Algorithms::AES256_KEY_SIZE, 0x1938b3f1> trustedKey;                   // AES256 key for KDF for files to decrypt in a trusted env (like datalog)
        Holder<Algorithms::PUBPRI_KEY_SIZE, 0x2ba2e755> programECDHPublicKey;         // Program X25519 public key
        Holder<Algorithms::PUBPRI_KEY_SIZE, 0x2e7b95f2> programSigningPublicKey;      // Program ED25519 public key
        Holder<Algorithms::SIGNATURE_SIZE, 0x4dc0a666>  remoteDebugPasswordSignature; // Ed25519 signature
        Holder<Algorithms::PUBPRI_KEY_SIZE, 0x686c6586> trustedECDHPublicKey;         // Trusted ECDH key for deriving a common secret for datalog etc.
    };

    expected<bool> VerifySignature(ProgramData const&, boost::string_view password);

    // Used in a trusted environment
    struct TrustedData
    {
        std::string                                     json;
        Algorithms::PKeyHolder                          ecdh;
        Algorithms::PKeyHolder                          sign;
        Holder<Algorithms::AES256_KEY_SIZE, 0x11cb62b8> trustedKey; // AES256 key for KDF for files to decrypt in a trusted env (like datalog)
    };

    expected<std::string> Generate(boost::string_view password, TrustedData const& trustedKeys);

    expected<TrustedData> ImportTrusted(boost::string_view data);

    expected<TrustedData> GenerateTrusted();

    // May be used from a trusted or untrusted environment
    expected<ProgramData> Import(boost::string_view data, boost::optional<TrustedData> const& trustedKeysData);
}}}
