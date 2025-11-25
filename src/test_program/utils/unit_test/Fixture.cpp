#include "encryption/EncryptionInterface.h"
#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "encryption/EncryptionInterface.h"
#include "test_program/utils/EncryptContext.h"

#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <boost/utility/string_view.hpp>

using namespace stgcore;
#include <iostream>

namespace {
    std::string FromBase64(boost::string_view data)
    {
        using namespace boost::archive::iterators;
        typedef boost::string_view::const_iterator                           key_iterator_type;
        typedef transform_width<binary_from_base64<key_iterator_type>, 8, 6> transform_iterator_type;

        std::string ret;
        std::copy(
            transform_iterator_type(data.begin()),
            transform_iterator_type(data.end()),
            std::back_inserter(ret));

        return ret;
    }

    std::string ToBase64(std::string const& data)
    {
        using namespace boost::archive::iterators;
        std::string ret;

        typedef typename std::string::const_iterator                         key_iterator_type;
        typedef base64_from_binary<transform_width<key_iterator_type, 6, 8>> transform_iterator_type;

        std::copy(
            transform_iterator_type(data.begin()),
            transform_iterator_type(data.end()),
            std::back_inserter(ret));

        return ret;
    }

    std::string FakeToBase64(std::string const& str, Encryption::StreamKey)
    {
        return ToBase64(str);
    }

    std::string FakeFromBase64(std::string const& str, Encryption::StreamKey)
    {
        return FromBase64(str);
    }

    struct GlobalFixture
    {
        GlobalFixture()
        {
            TestProgram::SetEncryptContext({.toBase64   = &FakeToBase64,
                                            .fromBase64 = &FakeFromBase64});
        }
    };

    BOOST_GLOBAL_FIXTURE(GlobalFixture);
}