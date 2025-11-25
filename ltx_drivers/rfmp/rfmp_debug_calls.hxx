//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// debug_calls.hxx  --  
// 
//  00-08-04    dlr Created from rfp_debug_calls.hxx
//
//////////////////////////////////////////////////////////////////////
#ifndef DEBUG_CALLS_HXX
#define DEBUG_CALLS_HXX

VOID dbg_rd_reg (LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);
VOID dbg_wr_reg (LTX_REGISTER *reg_ptr, REG_DATA_TYPE type);

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif  // DEBUG_CALLS_HXX

