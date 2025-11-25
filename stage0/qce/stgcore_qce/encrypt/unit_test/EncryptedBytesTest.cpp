#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/transform_width.hpp>

#include <iostream>
#include "Fixture.h"

#include "encrypt/Encryption_AES256CTR.h"
#include "encrypt/EncryptedBytes.h"

using namespace std;
using namespace stgcore;

BOOST_AUTO_TEST_SUITE(EncryptedBytesTest)

BOOST_AUTO_TEST_CASE(EncryptDecryptByteString)
{
    union CRCToBytes {
        std::array<char, sizeof(int32_t)> bytes;
        int32_t                           value;
    };

    // CRCToBytes crc;
    // crc.value = 0; // all 0s can be bad for strings, so check it
    // Set of bytes, including a null byte
    std::vector<char>  data {'1', '2', '3', '\0', '5'};
    boost::string_view dataStr {data.data(), data.size()};
    BOOST_REQUIRE(dataStr.size() == data.size());
    std::string b64 = Encryption::ToBase64(dataStr);
    std::cout << "Encrypted base64 data = " << b64 << std::endl;

    // make sure we actually did something in the encryption
    // and didn't just unpack the data...so we pack it and compare
    // against original
    std::vector<char> ciphertext;
    using namespace boost::archive::iterators;
    typedef transform_width<binary_from_base64<std::string::iterator>, 8, 6> transform_iterator_type;

    std::copy(
        transform_iterator_type(b64.begin()),
        transform_iterator_type(b64.end()),
        std::back_inserter(ciphertext));

    auto afterIVIt = ciphertext.begin() + stgcore::Encryption_AES256CTR::aes_iv_size;
    BOOST_REQUIRE(ciphertext.size() - stgcore::Encryption_AES256CTR::aes_iv_size == data.size());
    BOOST_REQUIRE(!std::equal(afterIVIt, ciphertext.end(), data.begin()));

    std::string decryptedBytes = Encryption::FromBase64(b64);
    BOOST_REQUIRE(decryptedBytes.size() == dataStr.size());
    BOOST_REQUIRE(decryptedBytes == dataStr);
}

BOOST_AUTO_TEST_CASE(DecryptByteStringError)
{
    std::string b64 = "tooshort"; // too short for AES IV
    BOOST_CHECK_THROW(Encryption::FromBase64(b64), std::runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()
