#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "encrypt/Encryption_AES256CTR.h"
#include "encrypt/EncryptionKeyContext.h"

#include <future>
#include <iostream>

using namespace std;
using namespace stgcore;
using namespace stgcore::Encryption;

BOOST_AUTO_TEST_SUITE(EncryptionKeyContextTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    unsigned char text[] = "This is an encryption test";
    unsigned char cipherText[sizeof(text)];

    BOOST_REQUIRE(EncryptionKeyContext::CurrentThreadContext() == EncryptionKeyContext::Context::Default);
    BOOST_REQUIRE(EncryptionKeyContext::CurrentThreadContext() == EncryptionKeyContext::Context::Program);

    Encryption_AES256CTR enc(EncryptionKeyContext::Context::Default);
    enc.seekIV(0);
    Encryption_AES256CTR enc2(EncryptionKeyContext::Context::Default); // Used in another thread
    enc2.setIV(enc.getIV());

    // Encrypt with default key
    enc.seekIV(0);
    enc.processIn(text, sizeof(text), cipherText);
    BOOST_TEST_REQUIRE(!std::equal(text, text + sizeof(text), cipherText));

    // Verify decrypt works
    enc.seekIV(0);
    enc.processOut(cipherText, sizeof(cipherText), cipherText);
    BOOST_TEST_REQUIRE(std::equal(text, text + sizeof(text), cipherText));

    // Encrypt with default key again
    enc.seekIV(0);
    enc.processIn(text, sizeof(text), cipherText);
    BOOST_TEST_REQUIRE(!std::equal(text, text + sizeof(text), cipherText));

    {
        Encryption_AES256CTR enc(EncryptionKeyContext::Context::Global);
        enc.setIV(enc2.getIV());
        unsigned char cipherTextCopy[sizeof(text)];
        std::copy(std::begin(cipherText), std::end(cipherText), std::begin(cipherTextCopy));

        // Change to the global key
        auto ctx = EncryptionKeyContext(EncryptionKeyContext::Context::Global);
        BOOST_REQUIRE(EncryptionKeyContext::CurrentThreadContext() == EncryptionKeyContext::Context::Global);
        // Decrypt should fail for this thread
        enc.seekIV(0);
        enc.processOut(cipherText, sizeof(cipherText), cipherText);
        BOOST_TEST_REQUIRE(!std::equal(text, text + sizeof(text), cipherText));

        // Do the decrypt in another thread which will have the default context
        auto future = std::async(std::launch::async, [&]() {
            if (EncryptionKeyContext::CurrentThreadContext() != EncryptionKeyContext::Context::Default)
                return false;
            enc2.seekIV(0);
            enc2.processOut(cipherTextCopy, sizeof(cipherTextCopy), cipherTextCopy);
            return std::equal(text, text + sizeof(text), cipherTextCopy);
        });
        future.wait();
        // Verify the result of the thread
        BOOST_REQUIRE(future.get());
    }
    BOOST_REQUIRE(EncryptionKeyContext::CurrentThreadContext() == EncryptionKeyContext::Context::Program);
}

BOOST_AUTO_TEST_SUITE_END()
