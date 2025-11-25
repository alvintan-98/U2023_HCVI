#pragma once

#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <boost/utility/string_view.hpp>

namespace stgcore {
    template <class T>
    inline T FromBase64(boost::string_view data)
    {
        using namespace boost::archive::iterators;
        typedef boost::string_view::const_iterator                           key_iterator_type;
        typedef transform_width<binary_from_base64<key_iterator_type>, 8, 6> transform_iterator_type;

        T ret;
        std::copy(
            transform_iterator_type(data.begin()),
            transform_iterator_type(data.end()),
            std::back_inserter(ret));

        return ret;
    }

    template <class T>
    inline std::string ToBase64(T const& data)
    {
        using namespace boost::archive::iterators;
        std::string ret;

        typedef typename T::const_iterator                                   key_iterator_type;
        typedef base64_from_binary<transform_width<key_iterator_type, 6, 8>> transform_iterator_type;

        std::copy(
            transform_iterator_type(data.begin()),
            transform_iterator_type(data.end()),
            std::back_inserter(ret));

        return ret;
    }
}
