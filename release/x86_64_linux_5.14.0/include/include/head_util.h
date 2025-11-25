/*  head_util.h -   include file defining Tester-head related macros and
 *                  constants
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986-1991, LTX Corporation, Westwood, MA.
 *                       All rights reserved.
 */
/*
 * Revision History
 *
 *  08-27-93    judd    Wrapping use of pragma HP_ALIGN to avoid warnings.
 *  02-20-91    jfs     Added revision history and HEAD_UTIL_H protection
 */
#ifndef HEAD_UTIL_H
#define HEAD_UTIL_H                         

#include "ltx_std.h"

//those are kept here for driver and evtc <-> driver interface support, when
//all drivers are fixed to support only one head, this file should be removed
#define NO_HEAD         0
#define MAX_HEAD_NUM    2
#define ALL_LEGAL_HEADS Full_Head_Set(MAX_HEAD_NUM)

#define ALL_ODD_HEADS   1   /* could be 0x5555 */
#define ALL_EVEN_HEADS  2   /* could be 0xaaaa */

typedef WORD HEAD_ID_TYPE;
typedef WORD HEAD_SET_TYPE;

/*
 * A head is considered legal if it is within the range 1..MAX_HEAD_NUM
 */
#define Is_Legal_Head(hd)       ( ((hd) > 0) && ((hd) <= MAX_HEAD_NUM) )

/*
 * A head is considered valid if it is within the range 1..head_count
 */
#define Is_Valid_Head(hd)       ( hd == 1 )

/*
 * Is_Sub_Set is a general purpose set manipulation macro which returns true if the
 * first argument is a sub set of the second.  Note that the NULL set is a considered
 * a subset of all sets.
 */
#define Is_Sub_Set(s_set,f_set) ( ((s_set) & ( ~(f_set) )) == 0 )

/*
 * A set is not considered to be a valid head set unless it contains
 * at least one head within the number of heads in the system.
 */
#define Is_Valid_Head_Set(set)  ( ((set) > 0) && Is_Sub_Set ((set),ALL_VALID_HEADS) )

/*
 * A set is considered legal if it contains any head allowed in the system.
 */
#define Is_Legal_Head_Set(set)  ( ((set) > 0) && Is_Sub_Set ((set),ALL_LEGAL_HEADS) )

/*
 * Full_Head_Set returns a set containing all heads up to the maximum specified
 */
#define Full_Head_Set(last_hd)  ( (HEAD_SET_TYPE)(                              \
                                        Is_Legal_Head(last_hd)                  \
                                            ? (~((~0) << (last_hd))) : NO_HEAD  \
                                )                )
/*
 * Head_Set_Of returns a set of heads which contains the indicated head.
 */
#define Head_Set_Of(hd)         ( (HEAD_SET_TYPE)(                          \
                                        Is_Legal_Head(hd)                   \
                                            ? (1 << ((hd) - 1)) : NO_HEAD   \
                                )                )

#endif /* HEAD_UTIL_H */

