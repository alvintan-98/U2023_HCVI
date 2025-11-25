/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_test_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
         This file contains enVision datalog member functions.

        History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_TestDlog.hxx>

EV_TestDlog::
EV_TestDlog()
  : EV_DlogHeaderBase(EV_DLStartTest)
{
}


boolean EV_TestDlog::
ForceUserDlog(unsigned32 filter_bits, boolean)
{
    // If user has selected the "dlog all device info" (e.g., to get wafer coords for
    // devices that aren't being sampled by the datalogger), we need to force the
    // StartOfTest event to generate the appropriate records...
    if (filter_bits & EV_DLOG_ON_ALL)
       return (EV_CURTP->GetDlogAllDeviceInfo());
    return FALSE;
}

boolean EV_TestDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    // We DON'T want to execute the StartOfTest dlog methods if the filter is
    // set to FailsOnly (NO_ENGR), since this would result in the generation
    // of header records even if no actual tests were dlogged (because all
    // tests failed).
    if (filter_bits & EV_DLOG_ON_ALL)
    {
        return TRUE;
    }
    return FALSE;
}

void EV_TestDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    ev_SiteIterator Iter(GetDLogSiteInfo());
    if(site == Iter.Start() || site == ev_AllSites)
        method->StartOfTest(*this, file, immediate);
}

void EV_TestDlog::
Event(const char* filename, int lineno)
{
    EV_TRIG_BIT_FIELD dlog_bits = EV_CURTP -> CheckEventAndReport(EV_TEST_DLOG);
    if (dlog_bits != EV_DO_NOTHING)
    {
        EV_DlogHeaderBase::ClearGlobalFail ();
        if (EV_CURTP->GetDlogAllDeviceInfo()
            || (((dlog_bits & EV_DLOG_ON_ALL) != 0)
                && (GetDlogSamplingFlag() != FALSE)
                && (EV_CURTP-> CheckEventAndReport(EV_TEST_DLOG) & EV_DLOG_ON_ALL)))
        {
            EV_TestDlog * dlog = new EV_TestDlog;
            dlog->SetFile(filename);
            dlog->SetLine(lineno);
            dlog->DlogForeground(); // Foreground only!
        }
    }
}

void EV_TestDlog::
DebugDump()
{
    fprintf(stderr,"\n\nTest:\n");
    EV_DlogHeaderBase::DebugDump();
}

EV_TestDlog::
~EV_TestDlog()
{
}


///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_TestDlog::
CheckFileOpenEvent()
{
    // Always open a new dlog file for this event if none is open.
    return TRUE;
}

boolean EV_TestDlog::
CheckFileCloseEvent()
{
    // Never close a dlog file for this event.
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////
