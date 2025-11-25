
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : stringfuncs.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 05/13/04 08:08:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.stringfuncs.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  stringfuncs.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/30/02    First implementation of stringfuncs  ***/
/***   dvo  1.2     05/13/04    Use const char* for source string    ***/
/***                                                                 ***/
/***********************************************************************/

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void strcpyupper (char* dest, const char* source);

