#pragma once
#include <string>
#include <stdexcept>
#include "expected/expected.hpp"

namespace stgcore { namespace Cryptography {

    // We want to avoid throwing anything directly from the security sensitive areas of the code
    // As it's pretty simple to trap on exceptions in c++
    // Instead, we'll be using a gcc4 compatible alternative to boost::outcome / std::expected
    // which is basically like returning a std::pair of an optional and an error but with nicer syntax.
    struct Error : std::runtime_error
    {
        enum class Type
        {
            AES,
            ECDH,
            ECDSA,
            KDF,
            JSON,
            VERIFY,
            USER
        };

        Error(Type type, size_t line, int result, std::string const& str = {});
        ~Error();

        size_t      line;
        Type        type;
        int         result;
        std::string userFriendly;

        static std::string format(Type, size_t, int, std::string const&);
    };

    template <class T>
    using expected = tl::expected<T, Error>;

    template <class... Args>
    auto error(Args&&... args)
    {
        return tl::make_unexpected(Error(std::forward<Args>(args)...));
    }

#define EXPECT_TRY(expr) ({ auto&& x = expr; if (!x) return tl::make_unexpected(x.error()); std::move(*x); })
}}
