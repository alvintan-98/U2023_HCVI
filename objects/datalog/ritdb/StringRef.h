#pragma once
#include "RITdbWriters.h"

// Used below to force inlining of wrapper methods
#define GCC_ALWAYS_INLINE __attribute__((always_inline)) inline

namespace UTL
{
    // Class to hold const char *'s without any allocations
    struct RITWriterBase::StringRef
    {
        GCC_ALWAYS_INLINE explicit StringRef(const char * v = nullptr) : str(v), len(v ? strlen(v) : 0) {}
        GCC_ALWAYS_INLINE explicit StringRef(const std::string & v) : str(v.c_str()), len(v.length()) {}
        GCC_ALWAYS_INLINE explicit StringRef(const char * v, size_t len) : str(v), len(len) {}
        GCC_ALWAYS_INLINE explicit StringRef(UTL::StringS const & v) : str(nullptr), len(0)
        {
            if (v.Valid())
            {
                str = v;
                len = v.Length();
            }
        }
        GCC_ALWAYS_INLINE StringRef(const StringRef & v) : str(v.str), len(v.len) {}
        GCC_ALWAYS_INLINE StringRef & operator=(const StringRef & v)
        {
            str = v.str;
            len = v.len;
            return *this;
        }

        const char * str; size_t len;
    };
}
#undef GCC_ALWAYS_INLINE