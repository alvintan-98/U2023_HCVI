/***************************************************************************
	Copyright (C) LTX 1992. All rights reserved.

	Module: ev_pats_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_PatsDlog class
		
	History:
         8-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_PatsDlog.hxx>

EV_PatsDlog::
EV_PatsDlog()
  : EV_DlogFuncBase(EV_DLTestPatterns),
    log_msg(NULL)
{
}

void EV_PatsDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestPatterns(*this, file, immediate);
}

void EV_PatsDlog::
DebugDump()
{
    fprintf(stderr,"\nTEST_PATTERNS:\n");
    EV_DlogFuncBase::DebugDump();
}

EV_PatsDlog::
~EV_PatsDlog()
{
    delete [] log_msg;
}

