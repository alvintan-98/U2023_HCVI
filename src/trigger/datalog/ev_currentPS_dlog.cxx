/***************************************************************************
	Copyright (C) LTX 1992-2001. All rights reserved.

	Module: ev_currentPS_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_CurrentPSDlog class

	History:
         8-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_CurrentPSDlog.hxx>

EV_CurrentPSDlog::
EV_CurrentPSDlog()
  : EV_DlogParamBase(EV_DLTestCurrentPS),
    log_msg(NULL)
{
}

void EV_CurrentPSDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestCurrentPS(*this, file, immediate);
}

void EV_CurrentPSDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_CURRENT_PS:\n");
    EV_DlogParamBase::DebugDump();
}

EV_CurrentPSDlog::
~EV_CurrentPSDlog()
{
    delete [] log_msg;
}

