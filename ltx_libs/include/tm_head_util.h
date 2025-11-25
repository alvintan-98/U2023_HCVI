#ifndef TM_HEAD_UTIL_H
#define TM_HEAD_UTIL_H

/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 *
 *  tm_head_util.h -- head utilities for TMs
 *
 *  Assumes:
 *          "include/head_util.h"
 *
 *  Revision History:
 *  
 *  11/06/91    pk      include head_util to get proto for next_head() through
 *                          its include of next_head.h, add ifndef wrapper to keep
 *                          this file from being multiply processed
 *  09-24-91    SKIP    Added new macro Is_TM_Muxed, which is a boolean value returning
 *                      true if the TM is muxed.
 *  11-06-89    FLB     Originated file to contain routines dealing with head
 *                          identifications within TMs.
 *
 * The following imports are automatically made since none of the macros defined here
 * will function without them.
 */

#include "include/ltx_std.h"
#include <util/ltx_trans_path.h>
#include "include/head_util.h"

/*
 *  Note that it is assumed that a TM may only be assigned to a maximum of two heads.
 *  The first head (HEAD_A) is considered to be the first odd numbered
 *  head while the second (HEAD_B) is considered to be the first even numbered head.
 *  Since there may not be an even or odd head assigned to a particular head, HEAD_A
 *  and/or HEAD_B may actually be NO_HEAD.  Therefore the macros Is_Head_A and
 *  Is_Head_B are provided to ensure that this does not cause an error.
 */

#define HEAD_A  ( next_head ((assigned_heads & ALL_ODD_HEADS), 0) )
#define HEAD_B  ( next_head ((assigned_heads & ALL_EVEN_HEADS), 0) )

/* Note that since HEAD_A or HEAD_B may be NO_HEAD, the booleans below prevent
 * a match with NO_HEAD.  It should never be assumed:
 *          if (Is_Head_A(hd))
 *              then head_A
 *              else head_B <<< wrong!!!
 * Both boolean tests should always be made to ensure proper execution.  There should
 * be no problem with this since these tests should never be made at run time, but only
 * during head swaps and initialization sequences.
 */

#define Is_Head_A(hd)   ( ((hd) != NO_HEAD) && ((hd) == HEAD_A) )
#define Is_Head_B(hd)   ( ((hd) != NO_HEAD) && ((hd) == HEAD_B) )


#define Is_Valid_TM_Head(hd)  ( ((hd) != NO_HEAD) && (Head_Set_Of(hd) & assigned_heads) )

#define Is_TM_Muxed  ( (assigned_heads & ALL_EVEN_HEADS) && (assigned_heads & ALL_ODD_HEADS) )
        
#endif /* TM_HEAD_UTIL_H */

