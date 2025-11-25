/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1995. All rights reserved.

    Module: ev_redundancy_dlog.cxx 

    Created: 

    Purpose: Contains member functions for EV_RedundancyDlog class

    History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <dlog/EV_RedundancyDlog.hxx>

/*************************************************
       Test_Redundancy_ADC Datalog Event
 ************************************************/
EV_RedundancyDlog::
EV_RedundancyDlog()
  : EV_DlogParamBase(EV_DLTestRedundancy),
    ptr(NULL)
{
}

void EV_RedundancyDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestRedundancy(*this, file, immediate);
}

void EV_RedundancyDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTEST_REDUNDANCY:\n");
    EV_DlogParamBase::DebugDump();
}


EV_RedundancyDlog::
~EV_RedundancyDlog()
{
}
