//-----------------------------------------------------------------------------
//
// Implements RAII to temporarily override the umask.
//
//-----------------------------------------------------------------------------

#pragma once

#ifdef __linux__
#include <sys/types.h>
#include <sys/stat.h>


namespace LTXC { namespace Uipc {
    class UMask
    {
    public:
        UMask(mode_t mask)
        {
            old = umask(mask);
        }

        ~UMask()
        {
            umask(old);
        }

    private:
        mode_t old;
    };
}}
#endif
