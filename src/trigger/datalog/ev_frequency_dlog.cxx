/***************************************************************************
    Copyright (C) LTX 1992-2001. All rights reserved.

    Module: ev_frequency_dlog.cxx 

    Created: David Jung  October, 1996

    Purpose: Contains member functions for EV_FrequencyDlog class
        
    History:
      12- 5-95  JFA  Defined the output as local function.
       3-10-99  vas  Added missing GetValue() member function (LTXun02981)
       3-12-99  vas  Added missing datalog filter checking (LTXun03091)
       8-19-99  rst  change exec_fp[xx] to get_execfp(xx) because of possible NULL pointer.
       7- 3-01  jfa  Add datalog message support.
 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_FrequencyDlog.hxx>

char *dlog_get_float(double d,char *s,int digit);
int EV_GetMaxPinNameLen();

EV_FrequencyDlog::
EV_FrequencyDlog()
  : EV_DlogParamBase(EV_DLTestFrequency),
    log_msg(NULL)
{
}

void EV_FrequencyDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestFrequency(*this, file, immediate);
}

void EV_FrequencyDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_FREQUENCY:\n");
    EV_DlogParamBase::DebugDump();
}

EV_FrequencyDlog::
~EV_FrequencyDlog()
{
    delete [] log_msg;
}

