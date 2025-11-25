/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_exec_start_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
         This file contains enVision datalog member functions.

        History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_ExecStartDlog.hxx>

EV_ExecStartDlog::
EV_ExecStartDlog()
  : EV_DlogHeaderBase(EV_DLExecStart)
{
}

EV_ExecStartDlog::
~EV_ExecStartDlog()
{
}


boolean EV_ExecStartDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_ExecStartDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    ev_SiteIterator Iter(GetDLogSiteInfo());
    if(site == Iter.Start() || site == ev_AllSites)
        method->ExecStart(*this, file, immediate);
}

void EV_ExecStartDlog::
DebugDump()
{
    fprintf(stderr,"\n\nExecStart:\n");
    EV_DlogHeaderBase::DebugDump();
}

