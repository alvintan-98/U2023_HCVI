#ifndef CSC_RT
#define CSC_RT

#include "stdint.h"

namespace csc_rt {

    typedef int             STATUS;
    typedef unsigned int   ULONG;
    // 32_to_64_porting
    typedef unsigned int    UINT;
    typedef unsigned char   BYTE;
    typedef int             INT;
    typedef int             DWORD;
    typedef unsigned short  WORD;
    typedef int             BOOL;
    typedef uint64_t        UINT64;
    typedef unsigned char   RT_BIT;
    typedef unsigned short int   reg16;
};

#endif
