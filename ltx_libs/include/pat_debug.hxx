/* 
 *  pat_debug.hxx  --  pattern compiler debug declarations 
 */ 
 
#ifndef INDENT_STRM_HXX 
#   include "include/indent_strm.hxx" 
#endif

#ifndef PAT_DEBUG_HXX 
#define PAT_DEBUG_HXX

extern INDENT_STRM  *dbg_strm; 
extern BOOL         dbg_cmp_buff;
extern BOOL         debug_pat_buff;
extern BOOL         debug_recompile;
 
#endif
