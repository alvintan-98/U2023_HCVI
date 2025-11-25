/*
 *  tmid.c - routines to translates from a textual tm name to a TMID
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *  
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  01-31-90    ajb     changed <ltx_std.h> to "include/ltx_std.h"
 */

#include "include/tmid.h"
#include "include/tm_names.h"

/*-h-   COUNT tmname_to_tmid (tmname)
 *
 *      TEXT    *tmname     - name of tm
 *
 *      Tmname_to_tmid returns the tmid for a given textual
 *      tm name.  Returns 0 if no match.
 */



COUNT tmname_to_tmid 
    (
    TEXT    *tmname
    )
    {
    return (tok_search (tm_names, tm_name_size, tmname));
    }

/*-h-   TEXT *tmid_to_tmname (id)
 *
 *      INT     id      - id of tm whose name is desired
 *
 *      Tmid_to_tmname returns a pointer to the name of the
 *      specified TM.
 */



const char *tmid_to_tmname 
    (
    INT id
    )
    {
    TOK_TAB *tok;
    INT     i;

    for (i = tm_name_size, tok = tm_names; i--; tok++)
        if (tok->typ == id)
            return (&(tok->name[1]));

    return ((TEXT *)"Unknown TM id");
    }

