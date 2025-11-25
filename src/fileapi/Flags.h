#pragma once
#include <boost/detail/bitmask.hpp>

#pragma GCC visibility push(default)
namespace stgcore { namespace FileAPI {
    enum class Flags
    {
        NoFlags   = 0,
        Overwrite = 1 << 0,
        Encrypt   = 1 << 1, // Encrypts the input (Even if already encrypted)
        Decrypt   = 1 << 2, // Decrypts the input before writing, can not be used with the Encrypt flag
        Default   = Overwrite
    };
    BOOST_BITMASK(Flags);

    // Provides basic flag check with the enum above
    // Done this way due to the "enum class" not converting to bool
    inline bool TestFlag(Flags flags, Flags flag)
    {
        return (flags & flag) == flag;
    }
}}
#pragma GCC visibility pop
