///////////////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Amit Vaswani
// check_ltxhome.cxx  -- A function which checks the value of LTXHOME for uic files.  
// 
///////////////////////////////////////////////////////////////////////////////

// Revision History :
//
// 98-03-18  amit Created

#include <limits.h>
#include<stdlib.h>
#include<stdio.h>
#include <stdlib.h>
#include <unistd.h>

//-h- void check_ltxhome(void)
//
// CHeck the value of LTXHOME & "/opt/ltx/ltx_os", if not set, set it to "/ltx" for UIC files.
void check_ltxhome(void)
    {
    if (!getenv("LTXHOME"))
        {
        if(!access("/opt/ltx/ltx_os",F_OK))
            {
            putenv((char *) "LTXHOME=/opt/ltx/ltx_os");
            }
        else
            {
            putenv((char *) "LTXHOME=/ltx");
            }
        }
    }




    




