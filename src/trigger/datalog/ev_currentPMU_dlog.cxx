/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: ev_currentPMU_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_CurrentPMUDlog class
		
	History:
	     4-07-99  vas  Revised to handle PPMU datalog in addition to PMU (SPR LTXj21402)
         8-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         9-29-99  vas  Added default initialization to PMU (SPR LTXun06657)
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/


#include <stdio.h>
#include <string.h>
#include <dlog/EV_CurrentPMUDlog.hxx>

EV_CurrentPMUDlog::
EV_CurrentPMUDlog()
  : EV_DlogParamBase(EV_DLTestCurrentPMU),
    PpmuType(FALSE),
    log_msg(NULL)
{
}

void EV_CurrentPMUDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestCurrentPMU(*this, file, immediate);
}

void EV_CurrentPMUDlog::
DebugDump()
{
    if (PpmuType)
        fprintf(stderr,"\n\nTEST_CURRENT_PPMU:\n");
    else
        fprintf(stderr,"\n\nTEST_CURRENT_PMU:\n");

    EV_DlogParamBase::DebugDump();
}

EV_CurrentPMUDlog::
~EV_CurrentPMUDlog()
{
    delete [] log_msg;
}

void EV_CurrentPMUDlog::
SetLogMsg(const char* name)
{
    delete [] log_msg;
    log_msg = dlog_strcpy(name);
}
