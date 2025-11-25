/***************************************************************************
	Copyright (C) LTX 1992-2001. All rights reserved.

	Module: ev_curPSPat_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_CurPSPatDlog class
		
	History:
         8-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_CurPSPatDlog.hxx>


EV_CurPSPatDlog::
EV_CurPSPatDlog()
  : EV_DlogParamBase(EV_DLTestCurrentPSPattern),
    log_msg(NULL)
{
}

void EV_CurPSPatDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestCurrentPSPattern(*this, file, immediate);
}

void EV_CurPSPatDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_CURRENT_PS_PATTERN:\n");
    EV_DlogParamBase::DebugDump();
}

EV_CurPSPatDlog::
~EV_CurPSPatDlog()
{
    delete [] log_msg;
}

