//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jerry Rubino
// debug_calls.cxx  --  Function calls made from registers
// 
//////////////////////////////////////////////////////////////////////

#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/rfmp.h"
#include "include/tm_reg_classes.hxx"
#include "rfmp_local.hxx"
#include "rfmp_debug_calls.hxx"

// All non-private functions should be of the form:
// VOID foo(VOID *, LTX_REGISTER *, REG_DATA_TYPE)

/*-h- VOID dbg_rd_reg (VOID *rd_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
 * 
 *       *rd_data - The pointer to fill in with data.  We do nothing.
 *       *reg_ptr - The pointer to the register
 *       type     - The type of register, which we don't use.
 *
 *  This function dumps out the contents of a register when it is read.
 */
VOID dbg_rd_reg (LTX_REGISTER *reg_ptr, REG_DATA_TYPE type)
    {
    // Keep the compiler happy
    LTX_REGISTER *junk1;
    REG_DATA_TYPE a;
    a       = type;
    junk1   = reg_ptr;

    // Do something useful
    RFMP_DEBUG_REGISTER_( printf ( "Reading " ); ) // prefix to dump_short string
    RFMP_DEBUG_REGISTER_( reg_ptr->dump_short(); )
    }

/*-h- VOID dbg_wr_reg (VOID *wr_data, LTX_REGISTER *reg_ptr, REG_DATA_TYPE type) 
 * 
 *       *wr_data - The pointer to the data we are writing
 *       *reg_ptr - The pointer to the register
 *       type     - The type of register, which we don't use.
 */
VOID dbg_wr_reg (LTX_REGISTER *reg_ptr, REG_DATA_TYPE type)
    {
    // Keep the compiler happy
    REG_DATA_TYPE a;
    LTX_REGISTER *junk1;
    a       = type;
    junk1   = reg_ptr;

    // Do something useful
    RFMP_DEBUG_REGISTER_( printf ( "Writing " ); ) // prefix to dump_short string
    RFMP_DEBUG_REGISTER_( reg_ptr->dump_short(); )
    }



