
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : stringfuncs.cxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 05/13/04 08:08:07
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.stringfuncs.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  stringfuncs.cxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     01/30/02    First implementation of stringfuncs  ***/
/***   dvo  1.2     02/16/02    Put terminating NULL in strcpyupper  ***/
/***   dvo  1.3     02/19/02    Put terminating NULL in right pos    ***/
/***   dvo  1.4     05/13/04    Use const char* for source string    ***/
/***                                                                 ***/
/***********************************************************************/

#include "stringfuncs.hxx"

void strcpyupper (char* dest, const char* source)
{     
      const char* ps;
      char* pd;
      const char* sourceend = source+strlen(source);
      for (ps = source, pd=dest; ps < sourceend; ps++, pd++) { *pd = toupper(*ps); }
      *pd = '\0';
}
