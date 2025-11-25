
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : debug_goodies.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 10/06/11 11:03:29
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.debug_goodies.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  debug_goodies.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2 dvo 04/27/00    Unique name for SCCS string var      ***/
/***        1.3 dvo 10/07/00    Last major release from LTX          ***/
/***  dvo   1.4     02/19/04    Pulled debug_goodies code from dir   ***/
/***                            /test1/holman/c/lib/1.54 to get a    ***/
/***                            self-consistent, compilable copy     ***/
/***  dvo   1.5     05/08/05    Updated from recent Holman fixes     ***/
/***  dvo   1.6     01/20/07    Add Linux pstack and eliminate the   ***/
/***                            attempt to use C++filt, which does   ***/
/***                            not usually work in production where ***/
/***                            testers do not have C++ compiler     ***/
/***                            installed                            ***/
/***  phb   1.7     10/05/11    Fixed -Wall warnings                 ***/
/***                                                                 ***/
/***********************************************************************/
/*****************************************************************************************

  Copyright (C) LTX Corp. 2003 ALL RIGHTS RESERVED

  Description:
	Functions for debugging.

  Tabs   : 4 places.

  History:
	2003.10.23 - Michael Holman
		-Created: Moved _pstack_ here from debug_goodies.hxx and created
		_print_assert_message_ because of Sun V6 compiler (inlines too large).
	2004.08.17 - Michael Holman
		-Move pretty_print_ptr::print body to cxx (won't expand inline in WS6.2).
		-Simplfy _print_assert_message_ (consolidate prefix/suffix).
*****************************************************************************************/

#include "debug_goodies.hxx"


#include <stdlib.h> 	// for system()
#include <sys/types.h>	// for getpid()
#include <unistd.h> 	// for getpid()
#ifdef _STACK_DUMP_CMD_
#	undef _STACK_DUMP_CMD_
#endif
#ifdef LINUX
#	define _STACK_DUMP_CMD_ "/usr/bin/pstack %d"
#else
#	define _STACK_DUMP_CMD_ "/usr/proc/bin/pstack %d"
#endif
void _pstack_()
{
	char cmd[BUFSIZ];
	sprintf(cmd, _STACK_DUMP_CMD_, static_cast<int>(getpid()));
	system(cmd);
}



void _print_assert_message_(const char* msg, const char* expstr, const char* file, int line)
{
	CERR << msg << ": (" << expstr << ") in " << file << " at " << line << endl;
}



ostream& pretty_print_ptr::print(ostream& os)
{
	char prev_fill = os.fill();
	return os << "0x" << hex << setfill('0') << setw(WIDTH) << ptr << dec << setfill(prev_fill);
}
