
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: ev_voltageADC_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_VoltageAdcDlog class
		

	Example:

	Performance: 

	Bugs:

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.
		

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_VoltageAdcDlog.hxx>

EV_VoltageAdcDlog::
EV_VoltageAdcDlog()
  : EV_DlogParamBase(EV_DLTestVoltageADC)
{
}

void EV_VoltageAdcDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestVoltageADC(*this, file, immediate);
}

void EV_VoltageAdcDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_VOLTAGE_ADC:\n");
    EV_DlogParamBase::DebugDump();
}

EV_VoltageAdcDlog::
~EV_VoltageAdcDlog()
{
}


