/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  include/rrt_conv.h  -- Conversion macros for rrt device entries.
 *  
 *  assumes:
 *          include/busses.h
 *          include/rrt.h
 *          include/tm_types.h
 *          include/cctm_conv.h
 *          include/head_util.h
 *          and that the tc resources[] are resident.
 *
 *  Revision History:
 *  
 *  01-06-92    FLB     Altered macro CCTM_To_TM_Base(cctm) to overcome MRI compiler bug.
 *  11-19-91    FLB     Added multiple inclusion protection.
 *  11-15-91    FLB     Changed CCTM_To_TM_Base to use the new 'bptr' member of the 
 *                          base field union.
 *  05-16-89    FLB     Added comments to explain the format of a CCTM word
 *                          as well as those to explain the new format used for
 *                          Test Head crates.
 *                      Added new macros Is_In_Test_Head, Head_Number, Clock_Line,
 *                          and Enable_Line.
 *  05-11-89    FLB     Originated file by extracting code from routines
 *                          located in fixrrt.c.  This was done to improve
 *                          performance by making these operations in-line 
 *                          code rather than routine calls.
 *                              base_to_cc   became TM_Base_To_CC
 *                              base_to_tmen became TM_Base_To_TM_En
 *                              base_to_cctm became TM_Base_To_CCTM
 *                              cctm_to_base became CCTM_To_TM_Base
 *                              cc_addr      became Crate_To_CC_Addr
 *                              cc_reg_addr  became CC_Reg_Ptr
 */
#ifndef RRT_CONV_H
#define RRT_CONV_H

#include "include/ltx_std.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */

extern BOOL using_sim;

#include "include/tc_resources.ph"

    
#define HD1_NO_PH         (using_sim ? (0xC0DE1000) : ( pVmeOffset + 0x00DE1000 ))
#define HD2_NO_PH         (using_sim ? (0xC0DE2000) : ( pVmeOffset + 0x00DE2000 ))


/******************************************************************
 *
 *  The following macros return information having to do with tm base addresses.
 *  
 *  A tm base address has the following format:
 *
 *      0000 0001 1100 0CCC CCCT TTT0 0000 0000
 *
 *      where:  bits [13:18]    C = crate number
 *              bits [9:12]     T = tm enable number
 *              
 *  A cctm (crate controller/tm enable) contains only the C and T bits of the
 *  TM's base address shifted down into a single word.  There are now two
 *  formats for this depending upon where the particular tm resides (in the head
 *  or in a tc addressable crate).  The file cctm_conv.h has been created to
 *  handle conversions requiring the knowledge of the different cctm formats.
 */

/********************************************************************************
 *                                                                              *
 * The TM base address for a head based TM does not contain enough information  *
 * to decode it into its different parts.  The base address of the PH control   *
 * for that head must also be provided.  The first set of macros only deal with *
 * local TMs rather than head resident TMs.  It is not expected that this first *
 * set will need to be duplicated for head resident TMs, but the head number or *
 * PH control base address will be as an additional argument.  There is no easy *
 * method of determining that a particular base address is for a head resident. *
 *                                                                              *
 ********************************************************************************/
/*
 *  Return the crate number given the TM base address.
 */
#define TM_Base_To_CC(tm_base) ((( (uintptr_t) tm_base - lbif_regs[TM_BASE] ) >> CC_NO_SHIFT) & 0x3f)

/*
 *  Return the tm enable number given the TM base address.
 */
#define TM_Base_To_TM_En(tm_base) ((WORD)((( (LWORD) tm_base - lbif_regs[TM_BASE] ) >> TM_NO_SHIFT) & 0xf))

/*
 *  Return the crate number/tm enable given the TM base address.
 */
#define TM_Base_To_CCTM(tm_base) ((WORD)((( (LWORD) tm_base - lbif_regs[TM_BASE] ) >> TM_NO_SHIFT) & 0x3ff))

/*
 *  Return the crate controller address for the specified crate.
 */
#define Crate_To_CC_Addr(cr) ((WORD *)(lbif_regs[CC_BASE] + (cr << CC_NO_SHIFT)))

/*
 *  Return the address of a crate controller register at the specified offset.
 */
#define CC_Reg_Ptr(cr, offset) ((WORD *)(lbif_regs[CC_BASE] + (cr << CC_NO_SHIFT) + offset))

/********************************************************************************
 *                                                                              *
 * The remainder of these macros deal generically with both types of TMs        *
 *                                                                              *
 ********************************************************************************/

#define TH_TM_PH_OFFSET     0x180   /*********************************
                                     * Should be in busses.h or else *
                                     * CC_NO_SHIFT and TM_NO_SHIFT   *
                                     * should be here.               *
                                     *********************************/

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* RRT_CONV_H */

