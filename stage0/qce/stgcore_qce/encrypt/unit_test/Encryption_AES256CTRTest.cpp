#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;
#include <boost/utility/string_view.hpp>

#include <iostream>
#include <array>
#include <random>

#include "Fixture.h"

#include "encrypt/Encryption_AES256CTR.h"
#include "KeyUipcServer.h"

using namespace std;
using namespace stgcore;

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

    uint8_t getRandomValue()
    {
        static thread_local std::mt19937 gen {std::random_device()()};
        // This is faster if static but not thread local. It does not modify anything on call so should be thread safe
        static std::uniform_int_distribution<uint8_t> dis;
        return dis(gen);
    }
#endif

    unsigned char ipsum[] = R"(Lorem ipsum dolor sit amet, at nulla metus. Nec in ac dui a sollicitudin. Fusce porta a phasellus amet pharetra massa, non ligula elit, dolor urna, magna ligula mauris erat nunc vestibulum. Etiam suscipit metus leo in magna egestas, pellentesque malesuada quam blandit tempor diam. Ultrices libero luctus sapien elementum.

Nullam ut suspendisse sit elit, nulla morbi vivamus laoreet, adipiscing tellus lectus mauris donec, donec pede urna ac ultrices arcu dis. Sed lectus, nibh lobortis orci tellus sem orci aliquam, lacus aliqua, ut phasellus porta. Inceptos mollis amet, etiam non pellentesque eleifend interdum ullamcorper sed, suspendisse libero non, orci elementum mattis eu pharetra. Donec vivamus imperdiet, orci sollicitudin integer perspiciatis sapien mauris, tempor pretium nam, sapien parturient aliquam, maecenas ipsum imperdiet et purus tortor. Cubilia nibh lacus nec fusce, dui urna ac. Tristique ipsum vestibulum, magna ut, enim libero quam, et sodales. Quis non sagittis et, pulvinar sit, rutrum praesent vivamus fermentum maecenas ut, pellentesque vestibulum ac gravida pellentesque pulvinar, aut augue mattis tincidunt in. Dui nunc felis facilisi in sociis, fermentum condimentum eros maecenas metus. Mauris sed egestas a, ligula dui integer id orci, erat tincidunt, non suspendisse sollicitudin non mattis dictum fermentum, eget wisi wisi id.

Turpis elementum odit duis facilisis, donec reiciendis neque pellentesque in, mauris aliquet, vel ac ligula. Nam fusce mattis, est cursus dui, amet integer sapien donec a nulla proin, leo in amet imperdiet arcu. Purus dolor lacus amet integer est aliquam, risus pellentesque natoque eu, penatibus taciti et, velit mi nibh. Suspendisse duis in duis sodales quis, tortor est interdum nunc. Sed quam sed mauris malesuada commodo, eleifend qui quis in praesent tortor accumsan, non molestie wisi in lorem rhoncus id. Mi vel non ut ac eros ante.

Nulla feugiat amet odio sit ut sem, non mollis parturient dolor, consequat sit. Sapien magnis vestibulum nesciunt vel a. Justo quis, et in ipsum, at convallis, erat nibh suspendisse dignissim, id duis elit convallis porta neque. Sit aliquam facilisis pede wisi, ac cum nec turpis. Habitant massa suscipit integer lobortis.)";

}

BOOST_AUTO_TEST_SUITE(Encryption_AES256CTRTest)

BOOST_AUTO_TEST_CASE(EncryptDecrypt)
{
    Encryption_AES256CTR enc(EncryptionKeyContext::Context::Default);
    enc.seekIV(0); // This should generate an IV if one is not set yet
    Encryption_AES256CTR dec(EncryptionKeyContext::Context::Default);
    dec.setIV(enc.getIV());
    // int128 doesn't work with BOOST_TEST
    BOOST_CHECK(enc.getIV() == dec.getIV());

    unsigned char cipherText[sizeof(ipsum)];

    enc.processIn(ipsum, sizeof(ipsum), cipherText); // IV 0 -> 1
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));

    // Decode in-line (Should work without valgrind issues)
    dec.processOut(cipherText, sizeof(cipherText), cipherText); // IV 0 -> 1
    BOOST_TEST_REQUIRE(std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));
    // Doing it again will fail as the IV won't match
    dec.processOut(cipherText, sizeof(cipherText), cipherText); // IV 1 -> 2
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));

    // Encode with one key
    enc.seekIV(0);                                   // IV 0
    enc.processIn(ipsum, sizeof(ipsum), cipherText); // IV 0 -> 1

    // // Set a new key
    // {
    //     // TODO: generating a new key and exporting the old one has become more complex
    //     Encryption_AES256CTR::SetKey(newKey);
    //     BOOST_TEST_REQUIRE(Encryption_AES256CTR::GetKey() == newKey);
    // }
    // // Decode should pass but not create the same text
    // dec.seekIV(0);
    // dec.processOut(cipherText, sizeof(cipherText), plainText); // IV 0 -> 1
    // BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), plainText));
    // Encryption_AES256CTR::SetKey(GlobalFixture::aesKey);

    // Again, with the correct key
    unsigned char plainText[sizeof(ipsum)];
    dec.seekIV(0); // IV 0
    dec.processOut(cipherText, sizeof(cipherText), plainText);
    BOOST_TEST_REQUIRE(std::equal(ipsum, ipsum + sizeof(ipsum), plainText));

    // Encode with a IV counter auto-incremented by 1:
    enc.processIn(ipsum, sizeof(ipsum), cipherText); // IV 1 -> 2
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));
    // Decrement with an IV counter auto-incremented by 1 as well:
    dec.processOut(cipherText, sizeof(cipherText), plainText); // IV 1 -> 2
    BOOST_TEST_REQUIRE(std::equal(ipsum, ipsum + sizeof(ipsum), plainText));

    // Seek to a new IV
    enc.seekIV(42);                                  // IV 42
    dec.seekIV(42);                                  // IV 42
    enc.processIn(ipsum, sizeof(ipsum), cipherText); // IV 42 -> 43
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));
    dec.processOut(cipherText, sizeof(cipherText), plainText); // IV 42 -> 43
    BOOST_TEST_REQUIRE(std::equal(ipsum, ipsum + sizeof(ipsum), plainText));
}

BOOST_AUTO_TEST_CASE(KeysTest)
{
    // This test encrypts with the same IV but different keys to ensure they output different cipher texts
    // And that the original keys and IV will still decrypt the original ciphertext

    // Encrypt with the GlobalFixture keys
    Encryption_AES256CTR enc1(EncryptionKeyContext::Context::Default);
    enc1.seekIV(0); // This should generate an IV if one is not set yet

    unsigned char cipherText[sizeof(ipsum)];

    enc1.processIn(ipsum, sizeof(ipsum), cipherText); // IV 0 -> 1
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));

    BOOST_REQUIRE(Keys::ProgramKeyReady());

    Keys::Reset();

    BOOST_REQUIRE(!Keys::ProgramKeyReady());

    // Generate a new set of keys
    Keys::GenerateTrusted();
    Keys::Generate("password");

    BOOST_REQUIRE(Keys::ProgramKeyReady());

    Encryption_AES256CTR enc2(EncryptionKeyContext::Context::Default);
    enc2.setIV(enc1.getIV());

    unsigned char cipherText2[sizeof(ipsum)];

    enc2.processIn(ipsum, sizeof(ipsum), cipherText2); // IV 0 -> 1
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText2));

    Keys::Reset();

    BOOST_REQUIRE(!Keys::ProgramKeyReady());

    // Restore the global fixture keys
    Keys::ImportTrusted(GlobalFixture::remoteDebugKey);
    Keys::Import(GlobalFixture::programKey);
    BOOST_REQUIRE(Keys::ProgramKeyReady());

    Encryption_AES256CTR dec(EncryptionKeyContext::Context::Default);
    dec.setIV(enc1.getIV());
    BOOST_CHECK(enc1.getIV() == dec.getIV());

    dec.processOut(cipherText, sizeof(cipherText), cipherText); // IV 0 -> 1
    BOOST_TEST_REQUIRE(std::equal(ipsum, ipsum + sizeof(ipsum), cipherText));

    enc1.seekIV(0);
    dec.setIV(enc1.getIV());

    dec.processOut(cipherText2, sizeof(cipherText2), cipherText2); // IV 1 -> 2
    BOOST_TEST_REQUIRE(!std::equal(ipsum, ipsum + sizeof(ipsum), cipherText2));
}

BOOST_AUTO_TEST_SUITE_END()
