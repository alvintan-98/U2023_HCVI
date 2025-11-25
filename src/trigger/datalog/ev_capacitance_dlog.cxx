/***************************************************************************
	Copyright (C) LTX Corporation 1999-2001. All rights reserved.

	Module: ev_capacitance_dlog.cxx 

	Created: Vincent A. Schomemr

	Purpose: Contains member functions for EV_CapacitanceDlog class.
		 Supports datalog control and output formatting for the
		 capacitance ETIC.

	History:
	  04-07-99  vas  Initial version (SPR LTXj21402)
         8-19-99  rst   Change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
         7- 3-01  jfa   Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_CapacitanceDlog.hxx>

EV_CapacitanceDlog::
EV_CapacitanceDlog()
  : EV_DlogParamBase(EV_DLTestCapacitance),
    log_msg(NULL)
{
}

void EV_CapacitanceDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestCapacitance(*this, file, immediate);
}

void EV_CapacitanceDlog::
DebugDump()
{
    fprintf(stderr,"\nTEST_CAPACITANCE:\n");

    EV_DlogParamBase::DebugDump();
}

EV_CapacitanceDlog::
~EV_CapacitanceDlog()
{
    delete [] log_msg;
}

void EV_CapacitanceDlog::
SetLogMsg(const char* name)
{
    delete [] log_msg;
    log_msg = dlog_strcpy(name);
}
