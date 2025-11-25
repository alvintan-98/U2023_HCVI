/*
 *      UNITS.C - Unit modifier output routines
 *
 *      copyright (c) 1986 by LTX Corporation
 *
 *  Revision History:
 *  
 *  96-03-25    shm     Fixed cygnus 95q4 compiler on solaris 2.4  warning,  
 *                      search for "95q4 warning" comment.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  01-31-90    ajb     changed <ltx_std.h> to "include/ltx_std.h"
 */

#include <string.h>
#include "include/unit_tab.h"
#include "include/str_case.h"


/*-h-   UNIT_VAL unit_code (buff)
 *
 *      TEXT   *buff - string to check as a unit
 *
 *      Returns the unit identifier for the given unit text. If the text is
 *      not a unit, the function returns the value U_NONE.
 *
 *      Note: the text is converted to lower case in the source buffer.
 */



UNIT_VAL unit_code 
    (
    const char *buff
    )
    {
    COUNT               tok;
    char                temp[32 +1];

    /* convert buff to lower case, for case-insensitive search */ 

    strcpy (temp, buff);
/* 95q4 warning: added a pair of parentheses to enclose the assignement */
    if ( ( tok = tok_search (unit_tok_tab, nunits, lower_case(temp)) ) )
        return ((UNIT_VAL) tok);
    else
        return (U_NONE);
    }

/*-h-   DOUBLE unit_scale (unit_val)
 *
 *      UNIT_VAL    unit_val    - Value of unit id
 *
 *      Returns the scale factor for the given unit.
 */



DOUBLE unit_scale 
    (
    UNIT_VAL unit_val
    )
    {
    if ((unit_val > U_NONE) && (unit_val <= LAST_UNIT))
        return (unit_info_tab[unit_val-1].scale);
    else
        return (1.0);
    }


/*-h-   TEXT *baseunit_text (unit_val)
 *
 *      UNIT_VAL    unit_val    - Value of unit id
 *
 *      Returns a pointer to the output text for the given base unit.
 */



TEXT *baseunit_text 
    (
    UNIT_VAL unit_val
    )
    {
    if ((unit_val > U_NONE) && (unit_val <= LAST_UNIT))
        return (unit_info_tab[unit_val-1].basename);
    else
        return ((TEXT *)"");
    }

