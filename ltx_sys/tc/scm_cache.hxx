//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// scm_cache.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include "include/ltx_std.h"
#include "evx_include/tc_globals.h"

inline void SetSCMCache (WORD addr_data)
{
    tc_globals -> SCMData[(addr_data >> 8) & 0xFF] = addr_data & 0xFF;
}

inline void SetIndirectAddr (WORD addr_data)
{
    tc_globals -> SCMIndirect = addr_data;
}

inline WORD GetSCMCache ()
{
    return tc_globals -> SCMData[(tc_globals -> SCMIndirect >> 8) & 0xFF];
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

