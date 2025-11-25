///////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// inv_name_filter.hxx  --  
// 
///////////////////////////////////////////////////////////////////////
#ifndef INV_NAME_FILTER_HXX
#define INV_NAME_FILTER_HXX
#include <stdio.h>
#include "ltx_std.h"

extern BOOL move_to_name_filter_table 
                                  ( TEXT *name, 
                                    const char *filter,
                                    WORD pn_pfx,
                                    WORD id,
                                    WORD var_min,
                                    WORD var_max,
                                    VOID **err_queue );

extern BOOL name_filter_in_table 
                                  ( TEXT *name, 
                                    const char *filter,
                                    WORD pn_pfx,
                                    WORD id,
                                    WORD var_min,
                                    WORD var_max);

extern BOOL extm_name_in_table (TEXT *name);
extern BOOL add_board_names_to_board_database ( VOID **err_queue );
extern BOOL read_in_board_names ( TEXT *name_filter_list, VOID **err_queue );
extern VOID dump_name_filter_db ( FILE *output );
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

