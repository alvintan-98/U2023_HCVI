/*
 *  Revision History:
 *
 *  97-08-19    sherryl SPR 10508: Changed free_ptr to ltx_free_ptr.
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9374).
 *  95-11-01    jfs     Fixed printf argument warning (SPR7722).
 *  06-01-94    alski   Added some checking into init_pl_traversal().
 *  09-19-91    FLB     Added argument 'indent' to recursive call of dump_ptrlist
 *                          in routine dump_ptrlist.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  03-21-90    NDG     Fix next_pl_ptr() to search for non-null entry 
 *                          or break on enpty group since other parts of the 
 *                          package (del_ptrlist() may have alter the contents of
 *                          list.
 *  01-31-90    ajb     changed <ltx_std.h> to "include/ltx_std.h"
 */

#include "ltx_trans_path.h"

#include "include/ptrlist.h"
#include "include/strlib.h"



/*-h-   VOID dump_ptrlist (pl, indent) 
 * 
 *      PTRLIST     *pl         - list to dump 
 *      INT         indent      - number of tab stops to indent
 * 
 *      Dump_ptrlist dumps out a pointer list to standard out 
 */ 
 


VOID dump_ptrlist 
    (
    PTRLIST *pl, 
    INT     indent
    )
    { 
    BYTE    **p; 
    INT     index;
    BOOL    first;

    if (pl == NULL) 
        return;

    printf ("%ssize       = %d\n", tab_text (indent), pl->size); 
    printf ("%slast       = %d\n", tab_text (indent), pl->last); 
    printf ("%sptrs       = ", tab_text (indent)); 
    first = YES;
    for (p = pl->ptrs, index = pl->last; index--; p++) 
        if (*p)
            {
            if (!first) 
                printf ("%s             ", tab_text(indent));
            printf ("%p [%ld]\n", (*p), p-pl->ptrs);
            first = NO;
            } 
 
    if (pl->next) 
        { 
        printf ("\n"); 
        dump_ptrlist (pl->next, indent); 
        } 
    }


