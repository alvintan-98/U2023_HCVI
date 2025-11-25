#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "../Cryptography.h"
#include "../GlobalKeys.h"

#include <openssl/engine.h>
#include <openssl/hmac.h>
#include <openssl/evp.h>

#include <boost/endian/conversion.hpp>

#include <iostream>
#include <iomanip>
#include <array>
#include <random>
#include <chrono>

namespace {
#if 0 // not used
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
#endif

    uint8_t getRandomValue()
    {
        static thread_local std::mt19937 gen {std::random_device()()};
        // This is faster if static but not thread local. It does not modify anything on call so should be thread safe
        static std::uniform_int_distribution<uint8_t> dis;
        return dis(gen);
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

using namespace stgcore::Cryptography;

BOOST_TEST_DONT_PRINT_LOG_VALUE(VerifyResult)

BOOST_AUTO_TEST_SUITE(TFIT_Test)

BOOST_AUTO_TEST_CASE(Initial)
{
    BOOST_TEST(!Generate("password"));
    BOOST_TEST(!ImportTrusted("asdf"));
    BOOST_TEST(!Import("asdf"));

    std::array<uint8_t, 1> arr {};

    unsigned_string_view keyData {arr.data(), arr.size()};

    BOOST_TEST(!KeyStorage::Get(keyData, keyData, false));

    auto trustedData = GenerateTrusted();
    BOOST_REQUIRE(trustedData.has_value());
    auto programData = Generate("password");
    BOOST_REQUIRE(programData.has_value());

    BOOST_TEST(!ImportTrusted("asdf"));
    BOOST_TEST(!Import("asdf"));

    BOOST_TEST(KeyStorage::Get(keyData, keyData, false).has_value());

    Reset();
    BOOST_TEST(!Generate("password"));
    BOOST_TEST(!KeyStorage::Get(keyData, keyData, false));

    BOOST_TEST(ImportTrusted(*trustedData).has_value());
    BOOST_REQUIRE(Import(*programData).has_value());

    BOOST_TEST(KeyStorage::Get(keyData, keyData, false).has_value());
}

BOOST_AUTO_TEST_CASE(Basic)
{
    auto remoteDebugKey = GenerateTrusted();
    BOOST_REQUIRE(remoteDebugKey.has_value());
    BOOST_REQUIRE(ImportTrusted(*remoteDebugKey).has_value());

    auto json = Generate("password");
    BOOST_REQUIRE(json.has_value());
    BOOST_REQUIRE(Import(*json).has_value());

    std::array<uint8_t, 64> randomBytes1 {
        0x36, 0x63, 0x65, 0x32, 0x36, 0x66, 0x32, 0x61, 0x35, 0x63, 0x65, 0x35,
        0x62, 0x65, 0x36, 0x62, 0x36, 0x61, 0x38, 0x36, 0x62, 0x35, 0x64, 0x36,
        0x61, 0x62, 0x32, 0x33, 0x63, 0x36, 0x66, 0x61, 0x61, 0x37, 0x34, 0x39,
        0x35, 0x36, 0x32, 0x33, 0x30, 0x65, 0x61, 0x32, 0x31, 0x66, 0x38, 0x36,
        0x38, 0x32, 0x63, 0x36, 0x33, 0x37, 0x36, 0x35, 0x32, 0x32, 0x61, 0x38,
        0x64, 0x37, 0x63, 0x32};

    std::array<uint8_t, 64> randomBytes2 {
        0x36, 0x63, 0x65, 0x32, 0x36, 0x66, 0x32, 0x61, 0x35, 0x63, 0x65, 0x35,
        0x62, 0x65, 0x36, 0x62, 0x36, 0x61, 0x38, 0x36, 0x62, 0x35, 0x64, 0x36,
        0x61, 0x62, 0x32, 0x33, 0x63, 0x36, 0x66, 0x61, 0x61, 0x37, 0x34, 0x39,
        0x35, 0x36, 0x32, 0x33, 0x30, 0x65, 0x61, 0x32, 0x31, 0x66, 0x38, 0x36,
        0x38, 0x32, 0x63, 0x36, 0x33, 0x37, 0x36, 0x35, 0x32, 0x32, 0x61, 0x38,
        0x64, 0x37, 0x63, 0x31};
    BOOST_REQUIRE(randomBytes1 != randomBytes2);
    unsigned_string_view randomBytes1Data {randomBytes1.data(), randomBytes1.size()};
    unsigned_string_view randomBytes2Data {randomBytes2.data(), randomBytes2.size()};

    auto keyResult = KeyStorage::Get(randomBytes1Data, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key1 = *keyResult;

    keyResult = KeyStorage::Get(randomBytes1Data, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key2 = *keyResult;

    keyResult = KeyStorage::Get(randomBytes2Data, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key3 = *keyResult;

    auto globalKey = KeyStorage::Global();

    BOOST_TEST(key1.valid());
    BOOST_TEST(key2.valid());
    BOOST_TEST(key3.valid());
    BOOST_TEST(globalKey.valid());

    std::array<uint8_t, 16> startingIV = KeyStorage::GenerateIV();
    auto                    encryptIV  = startingIV;
    auto                    decryptIV  = startingIV;

    std::array<uint8_t, 8> dataToEncrypt;
    for (auto& val : dataToEncrypt)
        val = getRandomValue();

    std::array<uint8_t, 8> cipherText;
    key1.process(KeyStorage::Direction::Encrypt, encryptIV, unsigned_string_view {dataToEncrypt.data(), dataToEncrypt.size()}, cipherText.data());

    std::array<uint8_t, 8> decrypted;
    key2.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText.data(), cipherText.size()}, decrypted.data());

    BOOST_REQUIRE(dataToEncrypt != cipherText);
    BOOST_REQUIRE(dataToEncrypt == decrypted);

    // IV not matching startingIV
    key2.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText.data(), cipherText.size()}, decrypted.data());
    BOOST_REQUIRE(dataToEncrypt != decrypted);

    // key3 is a different key - there is an extremely small chance this key will match key1/2
    decryptIV = startingIV;
    key3.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText.data(), cipherText.size()}, decrypted.data());
    BOOST_REQUIRE(dataToEncrypt != decrypted);

    // globalKey is a different key - there is an extremely small chance this key will match key1/2
    decryptIV = startingIV;
    globalKey.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText.data(), cipherText.size()}, decrypted.data());
    BOOST_REQUIRE(dataToEncrypt != decrypted);
}

BOOST_AUTO_TEST_CASE(UnsupportedTrustedKey)
{
    // This is a trusted key generated from Arxan
    boost::string_view key    = "nfnmsaE4vYZikkb/fuusGpOpG5qwTZQqsSaOMu20K0AM/ZikjbZ8Crtw93KRqn534DVYZeisJvc7QadkJbznLE4PtYIzx3JfXtcsGWeXVCB87KUfCFiUIbW0BbpOkV+QaYFTtYaqQGZj1+7RVmrilOg7GwF7hdRjcO+1D+Yh/NaeZEkUsVKJoigjpfszceEbsCjm6BOmLUN8rUGEIiDNOscbABfpSu5Bnk3JcKAMYNkQcaObxxJJ62tXGx1iDZCMNWy/zh8+jcnyp7C6PYNXhM+3Az2LwBgn1EaWv7OqNhW8V91V6ZyKrd7fz5QWx/81Vv8A99iv//SJ/421ChmnIL+QpMg57O/ouwZRCXS57Mxc6sZ6YOBzIgk8JpxkieQhG0LTEu8G86lscVFwtn+7f7SIsH+vzczx6wnrai3z6L8STz5X66mIEBQaI0G1LEH7quhLbTcMaPYP7CShcj9nwTxybt+LwWnlSZ+TPqUXxYhLMg3lJ5HDw0FJZnDrzKjAULc6c61tW6eCEzSWczz2PO+6EiqPjwiXvlMoJoi7EmeptRFs7crAr9TCbXjWmBnosYGAwrcDzrvhAFawaTPfkOPfLp934NE3AujbtiUz0FiWV4najMse0HtpTzfW4Q";
    auto               result = ImportTrusted(key);
    BOOST_REQUIRE(!result);
    BOOST_REQUIRE(result.error().userFriendly == "Failed to parse trusted key, possibly unsupported encryption version");
}

BOOST_AUTO_TEST_CASE(UnsupportedProgramData)
{
    // This is a program key encrypted with Arxan
    boost::string_view data   = "FGeXUGPJEuZf6glzSbyd9eSi46z+DRvzYEEYD5CbS3T0uf0dHnUm5yIAKps1CQmkoYjnR5EcWNy5D4C/oSjV6Rt59mKxNWeFULyzfIkYrrWQvo/vwXy1bKcdXMBXkjslc/Q5TLW3aiy+q9nZ/67jlzen2ZiOOYBPNFpOnRxSl0o3WECLLNCprX9QxV9DO+MzKfgQj3+fAdpvDO27PIVK9II9lUNjz4V+OMy71rtwJVpC6ftRYSH/CRImZ99IVgqifHy+i0FnnzvDvqS7PCt2v88l5zqSWCqEYK8+NOBvUtxHVz2J0fE/CIIJZnDuua5viaZ2AwkvDCMBw30wDRLlYP7JUzqsGfspJSZacRjZvIqRRsx6B0FOwNZZl1gm5uE8pJtyjFxcnSf4l9YPNn3mp1FcW93Ei4pjtleuwhdXHjDPkQpC01GpPV7zdRS4d2VYNshRXdKmS9UfMlMGWaxPZ+ymbNqy4vZONeIi9Ot6euBuIBnKZyTnNxrEjBA5jG7WkUmJMN2n+SU9o/uzpE0PZahZpSU64Kl/FGOSkRS0kXj0Y2nyzbsgusOYC4C9eOrziWbx6ya46g2DDmH8M9EAPR4u3Ci50qzCtjr401cv0f2p/Po";
    auto               result = Import(data);
    BOOST_REQUIRE(!result);
    BOOST_REQUIRE(result.error().userFriendly == "Unsupported encryption version");
}

BOOST_AUTO_TEST_CASE(Keys)
{
    // std::cout << GenerateTrusted().value() << '\n';
    boost::string_view rdKey = "00EqsmEKfxbSXeVkEGdHAvExuiGufmK1u9nxrw6xR8E6bAfnbOURQz5kBj5hZQ+fHLxl+ngIHq5f2aLf0TdG60HvOTEyDEo2KEUoGUCx0LeoZ2PI6XCNeaBrSBR1bQMYzO1a/wMvb9IwoLeESe0UE7RxGliS0qWQ/Ow1BHwCr1Z3WlLcGQzVU5aby/jCVEt+3hEeHjGdLRyxyJHZH1cT939XDBM+yxvNTfkED5jhWTNou+QdmrFula/Ec+B0TNF0DuOQPCvQMF3W5ZrJNA";
    BOOST_REQUIRE(ImportTrusted(rdKey).has_value());

    auto firstProgramKey = Generate("password");
    BOOST_REQUIRE(firstProgramKey.has_value());

    std::array<uint8_t, 1> arr {};
    unsigned_string_view   keyData {arr.data(), arr.size()};

    // Generates one key with the above program key
    auto keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key1 = *keyResult;

    std::array<uint8_t, 16> startingIV = KeyStorage::GenerateIV();
    auto                    encryptIV  = startingIV;
    auto                    decryptIV  = startingIV;

    std::array<uint8_t, 8> dataToEncrypt;
    for (auto& val : dataToEncrypt)
        val = getRandomValue();

    // Encrypt something with key1
    std::array<uint8_t, 8> cipherText1;
    key1.process(KeyStorage::Direction::Encrypt, encryptIV, unsigned_string_view {dataToEncrypt.data(), dataToEncrypt.size()}, cipherText1.data());

    std::array<uint8_t, 8> decrypted;
    key1.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText1.data(), cipherText1.size()}, decrypted.data());

    BOOST_REQUIRE(dataToEncrypt != cipherText1);
    BOOST_REQUIRE(dataToEncrypt == decrypted);

    // Generate a new key - extremely unlikely to match the above
    auto secondProgramKey = Generate("password");
    BOOST_REQUIRE(secondProgramKey.has_value());
    BOOST_REQUIRE(firstProgramKey.value() != secondProgramKey.value());

    keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key2 = *keyResult;

    encryptIV = startingIV;
    decryptIV = startingIV;

    std::array<uint8_t, 8> cipherText2;
    key2.process(KeyStorage::Direction::Encrypt, encryptIV, unsigned_string_view {dataToEncrypt.data(), dataToEncrypt.size()}, cipherText2.data());
    key2.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText2.data(), cipherText2.size()}, decrypted.data());

    BOOST_REQUIRE(dataToEncrypt != cipherText2);
    BOOST_REQUIRE(cipherText1 != cipherText2);
    BOOST_REQUIRE(dataToEncrypt == decrypted);

    // Import the 1st key
    BOOST_REQUIRE(Import(firstProgramKey.value()).has_value());

    // Regenerate the encryption key
    keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key3 = *keyResult;

    // Encrypt/decrypt and verify it matches the first time we generated this key
    encryptIV = startingIV;
    decryptIV = startingIV;
    std::array<uint8_t, 8> cipherText3;
    key3.process(KeyStorage::Direction::Encrypt, encryptIV, unsigned_string_view {dataToEncrypt.data(), dataToEncrypt.size()}, cipherText3.data());
    key3.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText3.data(), cipherText3.size()}, decrypted.data());
    BOOST_REQUIRE(dataToEncrypt != cipherText3);
    BOOST_REQUIRE(cipherText1 == cipherText3);
    BOOST_REQUIRE(dataToEncrypt == decrypted);

    // Import the 2nd key
    BOOST_REQUIRE(Import(secondProgramKey.value()).has_value());

    // Regenerate the encryption key
    keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage key4 = *keyResult;

    // Encrypt/decrypt and verify it matches the first time we generated this key
    encryptIV = startingIV;
    decryptIV = startingIV;
    std::array<uint8_t, 8> cipherText4;
    key4.process(KeyStorage::Direction::Encrypt, encryptIV, unsigned_string_view {dataToEncrypt.data(), dataToEncrypt.size()}, cipherText4.data());
    key4.process(KeyStorage::Direction::Decrypt, decryptIV, unsigned_string_view {cipherText4.data(), cipherText4.size()}, decrypted.data());
    BOOST_REQUIRE(dataToEncrypt != cipherText4);
    BOOST_REQUIRE(cipherText2 == cipherText4);
    BOOST_REQUIRE(dataToEncrypt == decrypted);
}

BOOST_AUTO_TEST_CASE(Encryption)
{
    BOOST_REQUIRE(GenerateTrusted().has_value());
    BOOST_REQUIRE(Generate("password").has_value());

    // Generate a random key
    std::array<uint8_t, 16> keyDataBytes {};
    for (auto& val : keyDataBytes)
        val = getRandomValue();

    unsigned_string_view keyData {keyDataBytes.data(), keyDataBytes.size()};

    auto keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage storage1 = *keyResult;

    keyResult = KeyStorage::Get(keyData, {}, false);
    BOOST_REQUIRE(keyResult.has_value());
    KeyStorage storage2 = *keyResult;

    auto storage3 = KeyStorage::Global();
    auto storage4 = KeyStorage::Global();

    // Generate a random encryption IV
    std::array<uint8_t, 16> encryptIV {}, decryptIV {}, startingIV {};
    for (auto& val : encryptIV)
        val = getRandomValue();
    startingIV = decryptIV = encryptIV;

    // Generate a random IV using the API. No way to test these are valid given they are random.
    auto globalEncryptIV = KeyStorage::GenerateIV();
    auto globalDecryptIV = globalEncryptIV;

    // Generate a random set of data
    std::array<uint8_t, 1024> input {}, ciphertext {}, decrypted {}, globalCiphertext {}, globalDecrypted {};
    for (auto& val : input)
        val = getRandomValue();

    const size_t BlockSize = input.size() / 2;

    // Split the input into 2 blocks and encrypt them using the generated KeyStorage
    unsigned_string_view inputStr1 {input.data(), BlockSize};
    unsigned_string_view inputStr2 {input.data() + BlockSize, BlockSize};
    storage1.process(KeyStorage::Direction::Encrypt, encryptIV, inputStr1, ciphertext.data());
    BOOST_REQUIRE(encryptIV != startingIV);
    // Verify how the counter works, where it increments every 16 bytes
    auto encryptIVVal  = reinterpret_cast<unsigned __int128&>(encryptIV[0]);
    auto startingIVVal = reinterpret_cast<unsigned __int128&>(startingIV[0]);
    startingIVVal += BlockSize / 16;
    BOOST_REQUIRE(encryptIVVal == startingIVVal);

    storage1.process(KeyStorage::Direction::Encrypt, encryptIV, inputStr2, ciphertext.data() + BlockSize);

    // Encrypt with global key and a generated IV
    storage3.process(KeyStorage::Direction::Encrypt, globalEncryptIV, inputStr1, globalCiphertext.data());
    storage3.process(KeyStorage::Direction::Encrypt, globalEncryptIV, inputStr2, globalCiphertext.data() + BlockSize);

    // Split the ciphertext into 2 blocks and decrypt them using the copied KeyStorage
    unsigned_string_view cipherBlock1 {ciphertext.data(), BlockSize};
    unsigned_string_view cipherBlock2 {ciphertext.data() + BlockSize, BlockSize};
    storage2.process(KeyStorage::Direction::Decrypt, decryptIV, cipherBlock1, decrypted.data());
    storage2.process(KeyStorage::Direction::Decrypt, decryptIV, cipherBlock2, decrypted.data() + BlockSize);

    // Decrypt with global key
    unsigned_string_view globalCipherBlock1 {globalCiphertext.data(), BlockSize};
    unsigned_string_view globalCipherBlock2 {globalCiphertext.data() + BlockSize, BlockSize};
    storage4.process(KeyStorage::Direction::Decrypt, globalDecryptIV, globalCipherBlock1, globalDecrypted.data());
    storage4.process(KeyStorage::Direction::Decrypt, globalDecryptIV, globalCipherBlock2, globalDecrypted.data() + BlockSize);

    // Verify the decryption worked
    BOOST_REQUIRE(decrypted == input);
    BOOST_REQUIRE(globalDecrypted == input);
    BOOST_REQUIRE(globalCiphertext != ciphertext);
}

BOOST_AUTO_TEST_CASE(TrustedEncryption)
{
    auto trustedKey = GenerateTrusted();
    BOOST_REQUIRE(trustedKey.has_value());
    BOOST_REQUIRE(ImportTrusted(*trustedKey).has_value());

    auto programKey = Generate("password");
    BOOST_REQUIRE(programKey.has_value());
    BOOST_REQUIRE(Import(*programKey).has_value());

    // Randomly generated with openssl rand
    Bytes<32>            saltArr {0x86, 0x80, 0x75, 0xa7, 0x98, 0x10, 0x94, 0xf4, 0xdd, 0xee, 0x6c, 0x07,
                       0xf2, 0xc3, 0xaf, 0x74, 0x77, 0x3e, 0x07, 0x79, 0x45, 0x5e, 0x9c, 0xed,
                       0x4f, 0x33, 0x01, 0x84, 0x00, 0x53, 0x5c, 0x4b};
    unsigned_string_view salt {saltArr.data(), saltArr.size()};

    Bytes<32>            infoArr {0x4a, 0xcb, 0xfe, 0xbf, 0xc8, 0x56, 0x12, 0x67, 0x9a, 0xd3, 0x9a, 0x02,
                       0x66, 0xa6, 0x54, 0x27, 0x88, 0xa7, 0x4d, 0x70, 0x04, 0xa0, 0xaa, 0x1d,
                       0x84, 0x50, 0x3a, 0xe3, 0xb4, 0x61, 0xaf, 0xd0};
    unsigned_string_view info {infoArr.data(), infoArr.size()};

    Bytes<16> ivec {0x60, 0x2e, 0x2b, 0x59, 0x27, 0xc4, 0xc7, 0x8e, 0x58, 0x08, 0xc6, 0x67,
                    0x56, 0xa6, 0x5f, 0x8b};

    // Some random value that isn't a power of 2
    constexpr const auto BytesLength = 71;
    Bytes<BytesLength>   bytesArr {0x55, 0x41, 0x2d, 0x52, 0x23, 0xfc, 0xe5, 0x17, 0x5d, 0x4f, 0xd3, 0x29,
                                 0x29, 0x42, 0x39, 0xaa, 0xdf, 0x5b, 0x08, 0x28, 0x60, 0xc3, 0x43, 0xf1,
                                 0x6b, 0x3a, 0x10, 0x58, 0xa0, 0x27, 0xba, 0x67, 0x5a, 0x8c, 0x5e, 0xd0,
                                 0x25, 0xd4, 0x2d, 0xb9, 0x82, 0xa7, 0x15, 0xcf, 0xdd, 0xc6, 0x4b, 0x62,
                                 0xfe, 0x86, 0xa6, 0x34, 0xd7, 0x9f, 0x7a, 0xd7, 0x0f, 0x6b, 0x91, 0xb8,
                                 0xff, 0x96, 0xc6, 0x28, 0x63, 0xc3, 0xd0, 0x66, 0x16, 0x99, 0x47};
    unsigned_string_view bytes {bytesArr.data(), bytesArr.size()};

    // Load just the trusted keys and encrypt some data
    Reset();
    BOOST_REQUIRE(ImportTrusted(*trustedKey).has_value());

    Bytes<BytesLength>   cipherText, cipherText2, outputText;
    unsigned_string_view cipherTextBytes {cipherText.data(), cipherText.size()};

    {
        auto encResult = KeyStorage::Get(salt, info, true);
        BOOST_REQUIRE(encResult.has_value());
        auto enc = *encResult;

        auto ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Encrypt, ivecCopy, bytes, cipherText.data());

        ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Decrypt, ivecCopy, cipherTextBytes, outputText.data());

        BOOST_REQUIRE(bytesArr == outputText);
    }

    // Load just the program keys and check that the encrypted bytes with the same ivec matches the previous bytes
    Reset();
    BOOST_REQUIRE(Import(*programKey).has_value());

    {
        auto encResult = KeyStorage::Get(salt, info, true);
        BOOST_REQUIRE(encResult.has_value());
        auto enc = *encResult;

        auto ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Encrypt, ivecCopy, bytes, cipherText2.data());
        BOOST_REQUIRE(cipherText == cipherText2);

        ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Decrypt, ivecCopy, cipherTextBytes, outputText.data());

        BOOST_REQUIRE(bytesArr == outputText);
    }

    // Load both keys and check that the encrypted bytes with the same ivec matches the previous bytes
    Reset();
    BOOST_REQUIRE(ImportTrusted(*trustedKey).has_value());
    BOOST_REQUIRE(Import(*programKey).has_value());

    {
        auto encResult = KeyStorage::Get(salt, info, true);
        BOOST_REQUIRE(encResult.has_value());
        auto enc = *encResult;

        auto ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Encrypt, ivecCopy, bytes, cipherText2.data());
        BOOST_REQUIRE(cipherText == cipherText2);

        ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Decrypt, ivecCopy, cipherTextBytes, outputText.data());

        BOOST_REQUIRE(bytesArr == outputText);
    }

    // Make sure we didn't actually encrypt with the program key:
    {
        auto encResult = KeyStorage::Get(salt, info, false);
        BOOST_REQUIRE(encResult.has_value());
        auto enc = *encResult;

        auto ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Encrypt, ivecCopy, bytes, cipherText2.data());
        BOOST_REQUIRE(cipherText != cipherText2);

        ivecCopy = ivec;
        enc.process(KeyStorage::Direction::Decrypt, ivecCopy, cipherTextBytes, outputText.data());

        BOOST_REQUIRE(bytesArr != outputText);
    }
}

BOOST_AUTO_TEST_CASE(Password)
{
    auto trustedData = GenerateTrusted();
    BOOST_REQUIRE(trustedData.has_value());

    BOOST_TEST(!Generate(""));

    auto programData = Generate("This is a complex password");
    BOOST_REQUIRE(programData.has_value());
    Reset();
    BOOST_REQUIRE(Import(programData.value()).has_value());


    auto verifyData = Verify("This is a complex password");
    BOOST_REQUIRE(verifyData.has_value());
    BOOST_CHECK(verifyData.value() == VerifyResult::Passed);

    verifyData = Verify("This is a complex passwod");
    BOOST_REQUIRE(verifyData.has_value());
    BOOST_TEST(verifyData.value() == VerifyResult::WrongPassword);

    verifyData = Verify("");
    BOOST_REQUIRE(verifyData.has_value());
    BOOST_TEST(verifyData.value() == VerifyResult::WrongPassword);

    Reset();
    BOOST_REQUIRE(ImportTrusted(trustedData.value()).has_value());
    BOOST_REQUIRE(Import(programData.value()).has_value());

    verifyData = Verify("");
    BOOST_REQUIRE(verifyData.has_value());
    BOOST_TEST(verifyData.value() == VerifyResult::Passed);

    verifyData = Verify("wrong password");
    BOOST_REQUIRE(verifyData.has_value());
    BOOST_TEST(verifyData.value() == VerifyResult::Passed);
}

BOOST_AUTO_TEST_CASE(KeyHolderTest)
{
    // Global AES-256-CTR key - used for any Global encryption context (user files, log files, etc)
    constexpr const Bytes<32> UnisonGlobal_AES {{0x9d, 0x7e, 0x32, 0xb3, 0x1e, 0xff, 0x37, 0x48, 0xe9, 0x22, 0x08, 0xdf,
                                                 0x23, 0xac, 0x74, 0x69, 0x2d, 0xd0, 0x56, 0xaa, 0x53, 0x94, 0x7f, 0x47,
                                                 0xbe, 0x5c, 0x3a, 0xf0, 0xe3, 0x56, 0x9f, 0x66}};

    // Trusted AES-256-CTR key - used for trusted_key bin file data
    constexpr const Bytes<32> UnisonTrusted_AES {{0x15, 0x8d, 0xe9, 0xaa, 0xe4, 0xbe, 0xcf, 0xd0, 0x56, 0x4c, 0x92, 0x13,
                                                  0x5a, 0x9a, 0xe9, 0xf5, 0xbe, 0xf7, 0xe2, 0x64, 0x83, 0x34, 0x15, 0x33,
                                                  0x5d, 0x85, 0xc8, 0xcc, 0x79, 0xdc, 0x5a, 0xf3}};

    // Program AES-256-CTR key - used for decrypting the program keys for non-trusted loading
    constexpr const Bytes<32> UnisonProgram_AES {{0x3b, 0xc6, 0xc0, 0x65, 0xe0, 0x89, 0x55, 0x96, 0x88, 0xf3, 0x8f, 0x28,
                                                  0x95, 0xa4, 0x8a, 0x95, 0x34, 0xc0, 0x60, 0x08, 0x7a, 0xc5, 0x63, 0xaa,
                                                  0x97, 0xbf, 0x9e, 0x05, 0x53, 0xbf, 0x28, 0x70}};

    // Manifest AES-256-CTR key - used for decrypting the manifest data
    constexpr const Bytes<32> UnisonManifest_AES {{0x66, 0x66, 0x2f, 0x05, 0x88, 0x9c, 0x19, 0xab, 0x0e, 0x9b, 0x54, 0xd8,
                                                   0x22, 0xb9, 0x4f, 0x99, 0xcb, 0xfd, 0x17, 0xbf, 0x8b, 0x31, 0xc6, 0xc9,
                                                   0xd9, 0x93, 0xd5, 0x90, 0x0d, 0x0c, 0x33, 0xf2}};

    // X25519 DH private key - generated with openssl, see PKeyHolder for details
    constexpr const Bytes<32> UnisonVersion_V2_PR {{0xc8, 0x7c, 0x3, 0xc0, 0xf0, 0x25, 0x20, 0xe3, 0x7a, 0xb5, 0x3c, 0x87, 0x24, 0xd2, 0xf1, 0xb0, 0xed, 0x2c, 0x97, 0x44, 0xac, 0x29, 0xe8, 0xed, 0x9b, 0x77, 0x1a, 0x27, 0xcc, 0x5e, 0xa8, 0x66}};

    // X25519 DH public key
    constexpr const Bytes<32> UnisonVersion_V2_PU {{0x92, 0x2c, 0xd6, 0x8d, 0x17, 0x2b, 0x40, 0xaa, 0x8c, 0x90, 0x4f, 0x83, 0x73, 0xf, 0xae, 0x93, 0x53, 0xec, 0xe5, 0xda, 0xcc, 0x22, 0x2f, 0x26, 0xb6, 0xde, 0x11, 0x86, 0xf7, 0x11, 0x94, 0x15}};

    BOOST_REQUIRE(stgcore::Cryptography::UnisonGlobal_AES() == UnisonGlobal_AES);
    BOOST_REQUIRE(stgcore::Cryptography::UnisonTrusted_AES() == UnisonTrusted_AES);
    BOOST_REQUIRE(stgcore::Cryptography::UnisonProgram_AES() == UnisonProgram_AES);
    BOOST_REQUIRE(stgcore::Cryptography::UnisonManifest_AES() == UnisonManifest_AES);
    BOOST_REQUIRE(stgcore::Cryptography::UnisonVersion_V2_PR() == UnisonVersion_V2_PR);
    BOOST_REQUIRE(stgcore::Cryptography::UnisonVersion_V2_PU() == UnisonVersion_V2_PU);
}

BOOST_AUTO_TEST_SUITE_END()
