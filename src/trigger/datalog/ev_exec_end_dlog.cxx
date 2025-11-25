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
#include <dlog/EV_ExecEndDlog.hxx>

EV_ExecEndDlog::
EV_ExecEndDlog()
  : EV_DlogHeaderBase(EV_DLExecEnd)
{
}

EV_ExecEndDlog::~EV_ExecEndDlog()
{
}


boolean EV_ExecEndDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_ExecEndDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
        method->ExecEnd(*this, file, immediate);
}

void EV_ExecEndDlog::
DebugDump()
{
    fprintf(stderr,"\n\nExecEnd:\n");
    EV_DlogHeaderBase::DebugDump();
}


///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_ExecEndDlog::
CheckFileOpenEvent()
{
    // Never open a dlog file for this event.
    return FALSE;
}

boolean EV_ExecEndDlog::
CheckFileCloseEvent()
{
    // Always close any open dlogs file for this event.
    return TRUE;
}

//
///////////////////////////////////////////////////////////////////////////////
