/***************************************************************************
	Copyright (C) LTX 1992-2001. All rights reserved.

	Module: ev_voltagePMU_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_VoltagePMUDlog class
		
	History:
         4-07-99  vas  Revised to handle PPMU datalog in addition to PMU (SPR LTXj21402)
         8-19-99  rst  change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         9-29-99  vas  Added default initialization to PMU (SPR LTXun06657)
         7- 3-01  jfa  Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_VoltagePMUDlog.hxx>

EV_VoltagePMUDlog::
EV_VoltagePMUDlog()
  : EV_DlogParamBase(EV_DLTestVoltagePMU),
    PpmuType(FALSE),
    log_msg(NULL)
{
}

void EV_VoltagePMUDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate) 
{
    method->TestVoltagePMU(*this, file, immediate);
}

void
EV_VoltagePMUDlog::DebugDump()
{
    if (PpmuType)
        fprintf(stderr,"\nTEST_VOLTAGE_PPMU:\n");
    else
        fprintf(stderr,"\nTEST_VOLTAGE_PMU:\n");

    EV_DlogParamBase::DebugDump();
}

EV_VoltagePMUDlog::~EV_VoltagePMUDlog()
{
    delete [] log_msg;
}

void EV_VoltagePMUDlog::
SetLogMsg(const char* name)
{
    delete [] log_msg;
    log_msg = dlog_strcpy(name);
}
