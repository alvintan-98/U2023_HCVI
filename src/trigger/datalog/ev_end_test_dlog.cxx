/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_test_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
         This file contains enVision datalog member functions.

        History:
          1-6-98  DHJ  LTXtr10201: change SetBinNumber to SetSoftBinNumber &
                       SetHardBinNumber for ev_end_test_dlog.
        08-19-99  rst  change exec_fp[xx] to get_execfp(xx) because of possible
                       NULL pointer.
        10-01-99  TSM  Modified output header for LTXun05811


 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_EndOfTestDlog.hxx>

/*************************************
        End Of Test Datalog Event
 ************************************/

EV_EndOfTestDlog::
EV_EndOfTestDlog()
  : EV_DlogHeaderBase (EV_DLEndTest)
{
    memset (SerialNumbers, char (-1), sizeof (SerialNumbers));
    memset (HardBinNumbers, char (-1), sizeof (HardBinNumbers));
    memset (SoftBinNumbers, char (-1), sizeof (SoftBinNumbers));
    memset (BinNames, char (NULL), sizeof (BinNames));
    memset (PartTexts, char (NULL), sizeof (PartTexts));
    memset (Results, char (FALSE), sizeof (Results));
    memset (TestTimes, 0, sizeof (TestTimes));
    memset (WaferXCoord, 0, sizeof(WaferXCoord));
    memset (WaferYCoord, 0, sizeof(WaferYCoord));
}

EV_EndOfTestDlog::
~EV_EndOfTestDlog()
{
}


boolean EV_EndOfTestDlog::
ForceUserDlog(unsigned32 filter_bits, boolean)
{
    // If user has selected the "dlog all device info" (e.g., to get wafer coords for
    // devices that aren't being sampled by the datalogger), we need to force the
    // EndOfTest event to generate the appropriate records...
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
       return (EV_CURTP->GetDlogAllDeviceInfo());
    return FALSE;
}

boolean EV_EndOfTestDlog::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    if ((filter_bits & EV_DLOG_ON_ALL)
        || (filter_bits & EV_DLOG_NO_ENGR))
    {
        return TRUE;
    }
    return FALSE;
}

void EV_EndOfTestDlog::
Format(evm_BaseDlogMethod* method,  FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
        method->EndOfTest(*this, file, immediate);
}

void EV_EndOfTestDlog::
SetHardBinNumber (int number, ev_SiteNumber site)
{
    if (ValidSite (site))
        HardBinNumbers[site - 1] = number;
}
void EV_EndOfTestDlog::
SetSoftBinNumber (int number, ev_SiteNumber site)
{
    if (ValidSite (site))
        SoftBinNumbers[site - 1] = number;
}

void EV_EndOfTestDlog::
SetResult (boolean stat, ev_SiteNumber site)
{
    if (ValidSite (site))
        Results[site - 1] = stat;
    else
        EV_DlogHeaderBase::SetResult(stat);
}

void EV_EndOfTestDlog::
SetBinName (const char *name, ev_SiteNumber site)
{
    if (ValidSite (site))
       BinNames[site - 1] = name;
}

void EV_EndOfTestDlog::
SetPartText (const char *desc, ev_SiteNumber site)
{
    if (ValidSite (site))
       PartTexts[site - 1] = desc;
}

void EV_EndOfTestDlog::
SetSerialNumber (int number, ev_SiteNumber site)
{
    if (ValidSite (site))
        SerialNumbers[site - 1] =  number;
}

void EV_EndOfTestDlog::
SetTestTime (eVt_time time, ev_SiteNumber site)
{
    if (ValidSite (site))
        TestTimes[site - 1] = time;
}

void EV_EndOfTestDlog::
SetWaferXCoord (int XCoord, ev_SiteNumber site)
{
    if (ValidSite(site))
        WaferXCoord[site-1]  = XCoord;
}

void EV_EndOfTestDlog::
SetWaferYCoord (int YCoord, ev_SiteNumber site)
{
    if (ValidSite(site))
        WaferYCoord[site-1]  = YCoord;
}

void EV_EndOfTestDlog::
DebugDump()
{
    fprintf(stderr,"\n\nEnd Of Test:\n");
    EV_DlogHeaderBase::DebugDump();
    ev_SiteIterator Iter(EV_CURTP->GetSelectedSites());
    for (ev_SiteNumber site = Iter.Start ();
         Iter.Done () == FALSE;
         site = Iter.Next ())
    {
        fprintf (stderr,
                 "site=%d,SerialNumber=%d,HardBinNumber=%d,SoftBinNumber=%d,BinName=%s,Rsult=%s\n",
                 site, SerialNumbers[site],
                 HardBinNumbers[site],
                 SoftBinNumbers[site],
                 EV_NS(BinNames[site]),
                 EV_NS((Results[site]) ? "PASS" : "FAIL"));
    }
    fprintf(stderr,"SerialNumber=%d\n", SerialNumbers[0]);
}

