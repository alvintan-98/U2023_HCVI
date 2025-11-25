#include "ImportExport.h"

#include "Versions.h"
#include "Obfuscate.h"

#include "Base64.h"

#include "Error.h"
#include "GlobalKeys.h"
#include "algorithms/AES.h"
#include "algorithms/PKeyHolder.h"

#define RAPIDJSON_HAS_STDSTRING 1
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"

#include <openssl/rand.h>

#include <array>
#include <vector>

using unsigned_string_view = boost::basic_string_view<uint8_t>;

namespace stgcore { namespace Cryptography { namespace details {
    namespace {
        // Used to encrypt the generated JSON in Generate & GenerateTrusted
        // This encrypts with the opposite color order as normal files for some extra complexity vs. attackers
        expected<std::string> ToEncryptedBase64(Bytes<Algorithms::AES256_KEY_SIZE> const& key, boost::string_view str)
        {
            using Algorithms::AES256_IV_SIZE;

            Bytes<AES256_IV_SIZE> iv {};
            RAND_bytes(iv.data(), iv.size());

            std::vector<uint8_t> bytes;
            bytes.resize(str.size() + AES256_IV_SIZE);
            std::copy(iv.begin(), iv.end(), bytes.begin());

            unsigned_string_view strData {reinterpret_cast<const uint8_t*>(str.data()), str.size()};
            // OpenSSL has a default IV increment function which we can make use of here so we don't have to encrypt 16 bytes at a time
            auto result = Algorithms::AES(key, iv, strData, bytes.data() + AES256_IV_SIZE);
            if (!result)
                tl::make_unexpected(result.error());

            return ToBase64(bytes);
        }

        // Used to decrypt the generated JSON in Generate & GenerateTrusted
        // This decrypts with the opposite color order as normal files for some extra complexity vs. attackers
        expected<std::string> FromEncryptedBase64(Bytes<Algorithms::AES256_KEY_SIZE> const& key, boost::string_view str)
        {
            using Algorithms::AES256_IV_SIZE;

            auto strBytes = FromBase64<std::vector<uint8_t>>(str);

            if (strBytes.size() <= AES256_IV_SIZE)            // LCOV_EXCL_BR_LINE
                return error(Error::Type::AES, __LINE__, -1); // LCOV_EXCL_LINE

            Bytes<AES256_IV_SIZE> iv;
            std::copy(strBytes.begin(), strBytes.begin() + AES256_IV_SIZE, iv.begin());

            std::vector<uint8_t> bytes;
            bytes.resize(strBytes.size() - AES256_IV_SIZE);

            unsigned_string_view strData {strBytes.data() + AES256_IV_SIZE, bytes.size()};
            // OpenSSL has a default IV increment function which we can make use of here so we don't have to decrypt 16 bytes at a time
            auto result = Algorithms::AES(key, iv, strData, bytes.data());
            if (!result)
                tl::make_unexpected(result.error());

            return std::string(reinterpret_cast<const char*>(bytes.data()), bytes.size());
        }

        // Obfuscated Key names for JSON data structure
        // This prevents these strings from showing up in the strings table of the lib
        constexpr const auto ProgramDataKeyObf               = Obfuscate("ProgramData");
        constexpr const auto TrustedProgramDataKeyObf        = Obfuscate("TrustedProgramData");
        constexpr const auto EncryptionVersionKeyObf         = Obfuscate("EncryptionVersion");
        constexpr const auto ProgramECDHPublicKeyObf         = Obfuscate("ProgramECDHPublicKey");
        constexpr const auto ProgramSigningPrivateKeyObf     = Obfuscate("ProgramSigningPrivateKey");
        constexpr const auto ProgramSigningPublicKeyObf      = Obfuscate("ProgramSigningPublicKey");
        constexpr const auto TrustedECDHPrivateKeyObf        = Obfuscate("TrustedECDHPrivateKey");
        constexpr const auto TrustedECDHPublicKeyObf         = Obfuscate("TrustedECDHPublicKey");
        constexpr const auto TrustedSigningPrivateKeyObf     = Obfuscate("TrustedSigningPrivateKey");
        constexpr const auto RemoteDebugPasswordSignatureObf = Obfuscate("RemoteDebugPasswordSignature");
    }

    static expected<ProgramData> ParseProgramJson(boost::string_view json, VersionData const& encryptionVersionData)
    {
        // If the data was encrypted with a different, unsupported key, the json won't start with a {
        if (json.empty() || json[0] != '{')
            return error(Error::Type::USER, __LINE__, -1, NoStringTable("Unsupported encryption version"));

        using namespace rapidjson;
        Document    doc;
        ParseResult ok = doc.Parse(json.data(), json.size());
        if (!ok)                                                                                                   // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, ok.Code(), NoStringTable("Unsupported encryption version")); // LCOV_EXCL_LINE

        if (!doc.IsObject())                                                                                // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1, NoStringTable("Unsupported encryption version")); // LCOV_EXCL_LINE

        // Things we're importing:
        // 1. The program ECDH public key used to generate the shared secret for key derivation
        const auto programECDHPublicKeyJsonValue = ObfuscatedJsonString(ProgramECDHPublicKeyObf);
        // 2. The program signing public key used to verify the password
        const auto programSigningPublicKeyObfJsonValue = ObfuscatedJsonString(ProgramSigningPublicKeyObf);
        // 3. The remote debug password signature used to verify the password
        const auto remoteDebugPasswordSignatureObfJsonValue = ObfuscatedJsonString(RemoteDebugPasswordSignatureObf);
        // 4. The trusted ECDH public key for deriving datalog keys
        const auto trustedECDHPublicKeyObfJsonValue = ObfuscatedJsonString(TrustedECDHPublicKeyObf);

        auto obj = doc.GetObject();

        // 1. programECDHPublicKeyJsonValue
        auto member = obj.FindMember(programECDHPublicKeyJsonValue);
        if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

        unsigned_string_view programECDHPublicKeyData {
            reinterpret_cast<const uint8_t*>(member->value.GetString()),
            member->value.GetStringLength()};

        Bytes<Algorithms::PUBPRI_KEY_SIZE> programECDHPublicKey;
        std::copy(programECDHPublicKeyData.begin(), programECDHPublicKeyData.end(), programECDHPublicKey.begin());

        // 2. programSigningPublicKeyObfJsonValue
        member = obj.FindMember(programSigningPublicKeyObfJsonValue);
        if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

        unsigned_string_view programSigningPublicKeyData {
            reinterpret_cast<const uint8_t*>(member->value.GetString()),
            member->value.GetStringLength()};

        Bytes<Algorithms::PUBPRI_KEY_SIZE> programSigningPublicKey;
        std::copy(programSigningPublicKeyData.begin(), programSigningPublicKeyData.end(), programSigningPublicKey.begin());

        // 3. remoteDebugPasswordSignatureObfJsonValue
        member = obj.FindMember(remoteDebugPasswordSignatureObfJsonValue);
        if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

        unsigned_string_view remoteDebugPasswordSignatureData {
            reinterpret_cast<const uint8_t*>(member->value.GetString()),
            member->value.GetStringLength()};

        Bytes<Algorithms::SIGNATURE_SIZE> remoteDebugPasswordSignature;
        std::copy(remoteDebugPasswordSignatureData.begin(), remoteDebugPasswordSignatureData.end(), remoteDebugPasswordSignature.begin());

        // 4. trustedECDHPublicKeyObfJsonValue
        member = obj.FindMember(trustedECDHPublicKeyObfJsonValue);
        if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

        unsigned_string_view trustedECDHPublicKeyData {
            reinterpret_cast<const uint8_t*>(member->value.GetString()),
            member->value.GetStringLength()};

        Bytes<Algorithms::PUBPRI_KEY_SIZE> trustedECDHPublicKey;
        std::copy(trustedECDHPublicKeyData.begin(), trustedECDHPublicKeyData.end(), trustedECDHPublicKey.begin());


        // Now we need to generate the program derivation key by combining the encryption version private key
        // and the program public key using the ECDH compute shared secret mechanism
        auto encryptionVersionPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPrivate(EVP_PKEY_X25519, encryptionVersionData.priKey()));
        auto programECDHPublicPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_X25519, programECDHPublicKeyData));
        auto programSharedSecret   = EXPECT_TRY(encryptionVersionPKey.deriveSecret(programECDHPublicPKey));

        auto trustedECDHPublicPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_X25519, trustedECDHPublicKey));
        auto trustedSharedSecret   = EXPECT_TRY(encryptionVersionPKey.deriveSecret(trustedECDHPublicPKey));

        return ProgramData {
            encryptionVersionData,
            programSharedSecret,
            trustedSharedSecret,
            programECDHPublicKey,
            programSigningPublicKey,
            remoteDebugPasswordSignature,
            trustedECDHPublicKey};
    }

    expected<ProgramData> Import(boost::string_view data, boost::optional<TrustedData> const& trustedKeysData)
    {
        auto json = EXPECT_TRY(FromEncryptedBase64(UnisonManifest_AES(), data));

        using namespace rapidjson;
        Document    doc;
        ParseResult ok = doc.Parse(json.data(), json.size());
        if (!ok)                                                                                                   // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, ok.Code(), NoStringTable("Unsupported encryption version")); // LCOV_EXCL_LINE

        if (!doc.IsObject())                                                                                // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1, NoStringTable("Unsupported encryption version")); // LCOV_EXCL_LINE

        auto obj = doc.GetObject();

        // Parse the version data
        const auto encryptionVersionJsonValue = ObfuscatedJsonString(EncryptionVersionKeyObf);
        auto       member                     = obj.FindMember(encryptionVersionJsonValue);
        if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

        boost::string_view encryptionVersionString {member->value.GetString(), member->value.GetStringLength()};
        auto               encryptionVersionData = EXPECT_TRY(FindVersionByName(encryptionVersionString));

        // If trusted data was imported (ie. for decryption), generate the trusted data decryption key and use it:
        if (trustedKeysData)
        {
            // Extract the trusted encrypted program data
            const auto trustedProgramDataJsonValue = ObfuscatedJsonString(TrustedProgramDataKeyObf);
            auto       obj                         = doc.GetObject();
            auto       member                      = obj.FindMember(trustedProgramDataJsonValue);
            if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
                return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

            boost::string_view trustedProgramDataJsonData {member->value.GetString(), member->value.GetStringLength()};

            // Derive the trusted manifest AES key
            auto& trustedKeys                 = *trustedKeysData;
            auto  encryptionVersionPublicPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_X25519, encryptionVersionData.pubKey()));
            auto  manifestKey                 = EXPECT_TRY(trustedKeys.ecdh.deriveSecret(encryptionVersionPublicPKey));

            // Decrypt the program data
            auto programDataJson = EXPECT_TRY(FromEncryptedBase64(manifestKey, trustedProgramDataJsonData));

            // Parse the program data JSON
            return ParseProgramJson(programDataJson, encryptionVersionData);
        }
        else
        {
            // Extract the program encrypted program data
            const auto programDataJsonValue = ObfuscatedJsonString(ProgramDataKeyObf);
            auto       obj                  = doc.GetObject();
            auto       member               = obj.FindMember(programDataJsonValue);
            if (member == obj.MemberEnd() || !member->value.IsString()) // LCOV_EXCL_BR_LINE
                return error(Error::Type::JSON, __LINE__, -1);          // LCOV_EXCL_LINE

            boost::string_view programDataJsonData {member->value.GetString(), member->value.GetStringLength()};

            // Decrypt the program data
            auto programDataJson = EXPECT_TRY(FromEncryptedBase64(UnisonProgram_AES(), programDataJsonData));

            // Parse the program data JSON
            return ParseProgramJson(programDataJson, encryptionVersionData);
        }
    }

    expected<std::string> Generate(boost::string_view password, TrustedData const& trustedKeys)
    {
        // Use the latest Unison Encryption Version for new programs
        VersionData encryptionVersionData = DefaultVersion;

        // Generate the program public key - it can be ephemeral (ie. we don't need the private portion)
        auto programECDHPKey      = EXPECT_TRY(Algorithms::PKeyHolder::generateNew(EVP_PKEY_X25519));
        auto programECDHPublicKey = EXPECT_TRY(programECDHPKey.publicKey());

        auto programSigningPKey           = EXPECT_TRY(Algorithms::PKeyHolder::generateNew(EVP_PKEY_ED25519));
        auto programSigningPublicKeyBytes = EXPECT_TRY(programSigningPKey.publicKey());

        // Generate the signature tag for the password
        unsigned_string_view passwordBytes {
            reinterpret_cast<uint8_t const*>(password.data()),
            password.size()};

        auto remoteDebugPasswordSignature = EXPECT_TRY(programSigningPKey.sign(passwordBytes));

        // Get the trusted public ECDH key
        auto trustedECDHPublicKey = EXPECT_TRY(trustedKeys.ecdh.publicKey());

        using namespace rapidjson;

        std::string programData;
        std::string trustedProgramData;

        {
            StringBuffer         buff;
            Writer<StringBuffer> writer(buff);

            writer.StartObject();

            writer.Key(ProgramECDHPublicKeyObf.data(), ProgramECDHPublicKeyObf.size());
            writer.String(reinterpret_cast<const char*>(programECDHPublicKey.data()), programECDHPublicKey.size());

            writer.Key(ProgramSigningPublicKeyObf.data(), ProgramSigningPublicKeyObf.size());
            writer.String(reinterpret_cast<const char*>(programSigningPublicKeyBytes.data()), programSigningPublicKeyBytes.size());

            writer.Key(RemoteDebugPasswordSignatureObf.data(), RemoteDebugPasswordSignatureObf.size());
            writer.String(reinterpret_cast<const char*>(remoteDebugPasswordSignature.data()), remoteDebugPasswordSignature.size());

            writer.Key(TrustedECDHPublicKeyObf.data(), TrustedECDHPublicKeyObf.size());
            writer.String(reinterpret_cast<const char*>(trustedECDHPublicKey.data()), trustedECDHPublicKey.size());

            writer.EndObject();

            boost::string_view jsonStr(buff.GetString(), buff.GetSize());

            programData = EXPECT_TRY(ToEncryptedBase64(UnisonProgram_AES(), jsonStr));

            // Derive the trusted manifest AES key
            auto encryptionVersionPublicPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_X25519, encryptionVersionData.pubKey()));
            auto manifestKey                 = EXPECT_TRY(trustedKeys.ecdh.deriveSecret(encryptionVersionPublicPKey));

            trustedProgramData = EXPECT_TRY(ToEncryptedBase64(manifestKey, jsonStr));
        }

        StringBuffer         buff;
        Writer<StringBuffer> writer(buff);

        writer.StartObject();
        writer.Key(EncryptionVersionKeyObf.data(), EncryptionVersionKeyObf.size());
        writer.String(encryptionVersionData.name.data(), encryptionVersionData.name.size());
        writer.Key(ProgramDataKeyObf.data(), ProgramDataKeyObf.size());
        writer.String(programData);
        writer.Key(TrustedProgramDataKeyObf.data(), TrustedProgramDataKeyObf.size());
        writer.String(trustedProgramData);

        writer.EndObject();

        boost::string_view jsonStr(buff.GetString(), buff.GetSize());

        return ToEncryptedBase64(UnisonManifest_AES(), jsonStr);
    }

    expected<TrustedData> ImportTrusted(boost::string_view data)
    {
        auto json = EXPECT_TRY(FromEncryptedBase64(UnisonTrusted_AES(), data));
        // If the data was encrypted with a different, unsupported key, the json won't start with a {
        if (json.empty() || json[0] != '{')
            return error(Error::Type::USER, __LINE__, -1, NoStringTable("Failed to parse trusted key, possibly unsupported encryption version"));

        using namespace rapidjson;
        Document    doc;
        ParseResult ok = doc.Parse(json.data(), json.size());
        if (!ok)                                                  // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, ok.Code()); // LCOV_EXCL_LINE

        if (!doc.IsObject())                               // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1); // LCOV_EXCL_LINE

        auto obj = doc.GetObject();

        // Extract ECDH key
        const auto trustedECDHPrivateKeyObfJsonValue  = ObfuscatedJsonString(TrustedECDHPrivateKeyObf);
        auto       trustedECDHPrivateKeyObfJsonMember = obj.FindMember(trustedECDHPrivateKeyObfJsonValue);
        if (trustedECDHPrivateKeyObfJsonMember == obj.MemberEnd() || !trustedECDHPrivateKeyObfJsonMember->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);                                                                  // LCOV_EXCL_LINE

        unsigned_string_view trustedECDHPrivateKeyData {
            reinterpret_cast<const uint8_t*>(trustedECDHPrivateKeyObfJsonMember->value.GetString()),
            trustedECDHPrivateKeyObfJsonMember->value.GetStringLength()};

        auto trustedECDHPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPrivate(EVP_PKEY_X25519, trustedECDHPrivateKeyData));

        // Extract signing key
        const auto trustedSigningPrivateKeyObfJsonValue  = ObfuscatedJsonString(TrustedSigningPrivateKeyObf);
        auto       trustedSigningPrivateKeyObfJsonMember = obj.FindMember(trustedSigningPrivateKeyObfJsonValue);
        if (trustedSigningPrivateKeyObfJsonMember == obj.MemberEnd() || !trustedECDHPrivateKeyObfJsonMember->value.IsString()) // LCOV_EXCL_BR_LINE
            return error(Error::Type::JSON, __LINE__, -1);                                                                     // LCOV_EXCL_LINE

        unsigned_string_view trustedSigningPrivateKeyData {
            reinterpret_cast<const uint8_t*>(trustedSigningPrivateKeyObfJsonMember->value.GetString()),
            trustedSigningPrivateKeyObfJsonMember->value.GetStringLength()};

        auto trustedSigningPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPrivate(EVP_PKEY_ED25519, trustedSigningPrivateKeyData));

        // TODO maybe someday - this should really be generated from the input file in case there are multiple versions of files being opened etc.
        // For now we only support V2.
        VersionData encryptionVersionData = DefaultVersion;

        auto encryptionVersionPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_X25519, encryptionVersionData.pubKey()));
        auto trustedSharedSecret   = EXPECT_TRY(trustedECDHPKey.deriveSecret(encryptionVersionPKey));

        return TrustedData {{}, trustedECDHPKey, trustedSigningPKey, trustedSharedSecret};
    }

    expected<TrustedData> GenerateTrusted()
    {
        // Generate an X25519 ECDH keypair
        auto X25519Key = EXPECT_TRY(Algorithms::PKeyHolder::generateNew(EVP_PKEY_X25519));

        // Extract the private key bytes
        auto X25519KeyPrivateKey = EXPECT_TRY(X25519Key.privateKey());

        // Generate an ED25519 keypair
        auto ED25519Key = EXPECT_TRY(Algorithms::PKeyHolder::generateNew(EVP_PKEY_ED25519));

        // Extract the private key bytes
        auto ED25519KeyPrivateKey = EXPECT_TRY(ED25519Key.privateKey());

        using namespace rapidjson;

        StringBuffer         buff;
        Writer<StringBuffer> writer(buff);

        writer.StartObject();

        writer.Key(EncryptionVersionKeyObf.data(), EncryptionVersionKeyObf.size());
        writer.String(DefaultVersion.name.data(), DefaultVersion.name.size());

        writer.Key(TrustedECDHPrivateKeyObf.data(), TrustedECDHPrivateKeyObf.size());
        writer.String(reinterpret_cast<const char*>(X25519KeyPrivateKey.data()), X25519KeyPrivateKey.size());

        writer.Key(TrustedSigningPrivateKeyObf.data(), TrustedSigningPrivateKeyObf.size());
        writer.String(reinterpret_cast<const char*>(ED25519KeyPrivateKey.data()), ED25519KeyPrivateKey.size());

        writer.EndObject();

        boost::string_view jsonStr(buff.GetString(), buff.GetSize());
        auto               json = EXPECT_TRY(ToEncryptedBase64(UnisonTrusted_AES(), jsonStr));

        return TrustedData {json, X25519Key, ED25519Key};
    }

    expected<bool> VerifySignature(ProgramData const& program, boost::string_view password)
    {
        auto programSigningPKey = EXPECT_TRY(Algorithms::PKeyHolder::fromPublic(EVP_PKEY_ED25519, program.programSigningPublicKey()));

        unsigned_string_view strData {reinterpret_cast<const uint8_t*>(password.data()), password.size()};
        return programSigningPKey.verify(program.remoteDebugPasswordSignature(), strData);
    }

}}}
