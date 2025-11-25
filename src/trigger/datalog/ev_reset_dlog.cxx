/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_reset_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
         This file contains enVision datalog member functions.

        History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_ResetDlog.hxx>

EV_ResetDlog::
EV_ResetDlog()
  : EV_DlogHeaderBase(EV_DLReset)
{
}

EV_ResetDlog::
~EV_ResetDlog()
{
}


boolean EV_ResetDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_ResetDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->Reset(*this, file, immediate);
}

void EV_ResetDlog::
DebugDump()
{
    fprintf(stderr,"\n\nReset:\n");
    EV_DlogHeaderBase::DebugDump();
}

