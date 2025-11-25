/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation.
 *
 *  str_case.c     --  Utility string case routines.
 *
 *  Revision History:
 *  
 *  11-19-91	judd	ANSI Task Force: tolower can only be used on isupper 
 *				characters; similarly for toupper
 *  09-11-91    FLB     Moved routines lower_case and upper_case to here from
 *                          tcos_util and strlib.c
 *                          so that their code could be made common with the TC's.
 */
#include <ctype.h>
#include "include/str_case.h"

/*-h- TEXT *lower_case (str) 
 * 
 *      TEXT    *str        - string to convert 
 * 
 *      Lower_case converts str to lower case and returns a 
 *      pointer to str 
 */ 

TEXT *lower_case 
    (
    TEXT *str 
    )
    { 
    FAST TEXT   *c; 
 
    for (c = str; *c; c++)
	if (isupper(*c))
	    *c = tolower(*c);
    return (str); 
    }



