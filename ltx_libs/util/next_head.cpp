/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1989, LTX Corporation, Westwood, MA.
 */

/*
 *  next_head.c
 *
 *  Revision History:
 *  
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *                      Added include of next_head.h to ensure compatibility
 *                          of usage.
 *  11-10-89    FLB     Changed from using 'head_count' to using 'MAX_HEAD_NUM' so
 *                          that users of this function need not know about how many
 *                          heads there actually are in the system.  This is important
 *                          for TMs since their head sets are always correct unless
 *                          there is a bug in the TC.
 *                          This should also provide a speed improvement since a
 *                          constant is being used rather than a global static variable
 *                          the compiler should be able to better optimize the code.
 *  05-18-89    FLB     Originated file to contain routines dealing with head
 *                          identifications.
 */

#include "include/next_head.h"

/*-h-*/

HEAD_ID_TYPE next_head 
    (
    HEAD_SET_TYPE   in_set,
    HEAD_ID_TYPE    after_head
    )
/*
 * The next head is guaranteed to be within the set of LEGAL heads
 * but greater than the head indicated that it must be after.
 * Zero is returned if there is none.  
 * Use after_head = 0 for the first head in the set.
 */
{
    FAST HEAD_ID_TYPE    hd ;
    FAST HEAD_SET_TYPE   set ;

    if (after_head >= MAX_HEAD_NUM)
    {
        hd = 0 ;
    }
    else
    {
        /* Remove from the set, all illegal heads and all heads to be ignored. */
        set = ( (in_set & ALL_LEGAL_HEADS) & (~Full_Head_Set(after_head)) ) ;

        if (set == 0)
        {
            hd = 0 ;
        }
        else
        {
            if (after_head < 1)
            {
                hd = 1 ;
            }
            else
            {
                hd  = after_head + 1 ;
            }
            while ( (hd <= MAX_HEAD_NUM) && ((set & Head_Set_Of(hd)) == 0) )
            {
                hd ++ ;
            }
            if (hd > MAX_HEAD_NUM)
            {
                hd = 0 ;
            }
        }
    }
    return (hd) ;
}
