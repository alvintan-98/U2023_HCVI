//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Ming Hu
// fnlist.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef FNLIST_HXX
#define FNLIST_HXX

#include "include/ltx_std.h"
#include "include/ll.hxx"

/* Filename list structure 
 */
struct FNLIST : public LL_ENTRY
{
    TEXT    *fname;
    FNLIST() { fname = NULL; }
    ~FNLIST() {}
};

DEFINE_LL (FNLIST);

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

