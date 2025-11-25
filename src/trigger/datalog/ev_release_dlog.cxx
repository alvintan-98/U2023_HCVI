/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_release_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
         This file contains enVision datalog member functions.

        History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_ReleaseDlog.hxx>

EV_ReleaseDlog::
EV_ReleaseDlog()
  : EV_DlogHeaderBase(EV_DLRelease)
{
}

EV_ReleaseDlog::
~EV_ReleaseDlog()
{
}

void EV_ReleaseDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    SetDlogUnloading();
    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
        method->Release(*this, file, immediate);
}

void EV_ReleaseDlog::
DebugDump()
{
    fprintf(stderr,"\n\nRelease:\n");
    EV_DlogHeaderBase::DebugDump();
}

