#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "EncryptionInterface.h"

using namespace stgcore;
using namespace stgcore::Encryption;

BOOST_AUTO_TEST_SUITE(BasicTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    BOOST_REQUIRE(!IsProtectedProgram());
    BOOST_REQUIRE(!IsRemoteDebug());
}

BOOST_AUTO_TEST_CASE(Base64)
{
    std::vector<StreamKey> keys {
        StreamKey::Global,
        StreamKey::Program,
        StreamKey::UserData,
        StreamKey::CPPSource,
        StreamKey::Datalog
    };

    for (auto key : keys)
    {
        auto encb64 = ToBase64("test123", key);
        auto decb64 = FromBase64(encb64, key);
        BOOST_TEST(encb64 != "test123");
        BOOST_TEST(decb64 == "test123");        
    }
    
    auto encb64 = ToBase64("test123", StreamKey::Global);
    auto decb64 = FromBase64(encb64, StreamKey::Program);
    BOOST_TEST(encb64 != "test123");
    BOOST_TEST(decb64 != "test123");
}

BOOST_AUTO_TEST_SUITE_END()
