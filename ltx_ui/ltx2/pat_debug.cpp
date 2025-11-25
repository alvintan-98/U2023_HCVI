/* 
 *  pat_debug.cxx  --  debug routines for the new pattern compiler 
 */ 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h" 
#include "include/pat_debug.hxx" 
#include "include/indent_strm.hxx"
 
INDENT_STRM *dbg_strm = &indent_stdout; 

BOOL    dbg_cmp_buff = NO;      // YES when creating dumps for compare buffs, 
                                // used by print routines to eliminate print 
                                // of data that won't be constant
