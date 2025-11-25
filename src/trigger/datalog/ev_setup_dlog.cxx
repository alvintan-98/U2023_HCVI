/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

    Module: ev_setup_dlog.cxx

    Created: Ivy Chow    April 27, 1992

    Purpose:
         This file contains enVision datalog member functions.

    History:

      08-19-99  rst  Change exec_fp[xx] to get_execfp(xx) because of possible
                     NULL pointer.
      10-13-99  TSM  Modified output header for LTXtr11010

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <ev_datalog.hxx>

/*************************************
        Setup Datalog Event
 ************************************/

EV_SetupDlog::EV_SetupDlog()
  : EV_DlogHeaderBase(EV_DLSetup)
{
}

EV_SetupDlog::~EV_SetupDlog()
{
}


boolean EV_SetupDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_SetupDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    ev_SiteIterator Iter(GetDLogSiteInfo());
    if(site == Iter.Start() || site == ev_AllSites)
        method->Setup(*this, file, immediate);
}

void
EV_SetupDlog::DebugDump()
{
    fprintf(stderr,"\n\nSetup:\n");
    EV_DlogHeaderBase::DebugDump();
}


///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_SetupDlog::
CheckFileOpenEvent()
{
    // Always open a new dlog file for this event.
    return TRUE;
}

boolean EV_SetupDlog::
CheckFileCloseEvent()
{
    // Never close a dlog file for this event.
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////
