/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

    Module: ev_summary_dlog.cxx

    Created: Brijendra Sharma April 28, 1993

    Purpose:
         This file contains enVision datalog member functions.

    History:
      06-17-97  DHJ  LTXtr08015:  Correct the output of the site pass/fail.
      06-24-97  DHJ  LTXtr11688:  Remove the checks on GetDlogFilterBits
                                  from LTXtr06032.  Similiar to LTXtr11266.
      08-19-99  rst  Change exec_fp[xx] to get_execfp(xx) because of possible
                     NULL pointer.
      10-01-99  TSM  Modified output header for LTXtr11010.
      08-14-01  phu  LTXun16940:  Corrected the tester's info in the summary

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>                        // to use getenv()
#include <dlog/EV_SummaryDlog.hxx>
#include <dlog/EV_DlogProgInfo.hxx>

EV_SummaryDlog::
EV_SummaryDlog()
  : EV_DlogHeaderBase (EV_DLSummary),
    BinArray (NULL),
    NumberOfEntries( 0 ),
    SummaryOption (EV_OUTPUT_PARTIAL),
    op_command (0),
    SummaryBySite (FALSE)
{

    NumberOfEntries = 0;
    memset (TotalPass, char (0), sizeof (TotalPass));
    memset (TotalFail, char (0), sizeof (TotalFail));
    memset (TotalPassFinal, char (0), sizeof (TotalPassFinal));
    memset (TotalFailFinal, char (0), sizeof (TotalFailFinal));
}


EV_SummaryDlog::~EV_SummaryDlog ()
{
    if (BinArray)
    {
        for (int index = 0; index < NumberOfEntries; index++)
        {
            if ( BinArray[index].SoftBinName ) 
				free ( BinArray[index].SoftBinName );
            if ( BinArray[index].Description ) 
				free ( BinArray[index].Description );
            if ( BinArray[index].OverFlow ) 
				free ( BinArray[index].OverFlow );
			BinArray[index].SoftBinName = NULL;
			BinArray[index].Description = NULL;
			BinArray[index].OverFlow 	= NULL;
        }
        free(BinArray);
    }
}

/* ***************************************************************************** */

boolean EV_SummaryDlog::
DoUserDlog(unsigned32, boolean)
{
    return TRUE;
}

boolean EV_SummaryDlog::
ForceUserDlog(unsigned32, boolean)
{
    return TRUE;
}

void EV_SummaryDlog::
DoDefaultSummaryFormat()
{
    DefaultSummaryFormat (get_execfp( IO_SUM ));
}


void EV_SummaryDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
        method->Summary(*this, file, immediate);
}

int EV_SummaryDlog::
GetNumberOfEntries ()
{
    return NumberOfEntries;
}

const char * EV_SummaryDlog::
GetSoftBinName (int index)
{
    return (const char *) BinArray[index].SoftBinName;
}

const char * EV_SummaryDlog::
GetDescription (int index)
{
    return (const char *) BinArray[index].Description;
}


int EV_SummaryDlog::
GetSoftBinNumber (int index)
{
    return BinArray[index].SoftBinNumber;
}

int EV_SummaryDlog::
GetHardBinNumber (int index)
{
    return BinArray[index].HardBinNumber;
}

int EV_SummaryDlog::
GetCount (int index, ev_SiteNumber site)
{
    if (ValidSite (site))
        return BinArray[index].Count[site];
    return BinArray[index].Count[0];
}

int EV_SummaryDlog::
GetFinalCount (int index, ev_SiteNumber site)
{
    if (ValidSite (site))
        return BinArray[index].FinalCount[site];
    return BinArray[index].FinalCount[0];
}

int EV_SummaryDlog::
GetTotalPass (ev_SiteNumber site)
{
    if (ValidSite (site))
        return TotalPass[site];
    return TotalPass[0];
}

int EV_SummaryDlog::
GetTotalFail (ev_SiteNumber site)
{
    if (ValidSite (site))
        return TotalFail[site];
    return TotalFail[0];
}

int EV_SummaryDlog::
GetTotalPassFinal (ev_SiteNumber site)
{
    if (ValidSite (site))
        return TotalPassFinal[site];
    return TotalPassFinal[0];
}

int EV_SummaryDlog::
GetTotalFailFinal (ev_SiteNumber site)
{
    if (ValidSite (site))
        return TotalFailFinal[site];
    return TotalFailFinal[0];
}

ev_summary_param1 EV_SummaryDlog::
GetSummaryOption ()
{
    return SummaryOption;
}

void EV_SummaryDlog::
SetSummaryOption (ev_summary_param1 & option)
{
    SummaryOption = option;
}

boolean EV_SummaryDlog::
GetSummaryType (EVX_SUMMARY_TYPE type)
{
    return SummaryTypes[type];
}

void EV_SummaryDlog::
SetSummaryType (EVX_SUMMARY_TYPE type, boolean value)
{
    SummaryTypes[type] = value;
}

void EV_SummaryDlog::
SetNumberOfEntries (int h)
{
    NumberOfEntries = h;
    BinArray = (BinData *) malloc (h * sizeof (BinData));

    for( int ii = 0; ii < GetNumberOfEntries(); ii++ )
    {
       BinArray[ii].SoftBinName   = NULL;
       BinArray[ii].Description   = NULL;
       BinArray[ii].SoftBinNumber = -1;
       BinArray[ii].HardBinNumber = -1;
       BinArray[ii].MaxCount      = 0;
       BinArray[ii].OverFlow      = NULL;
       for( int jj = 0; jj < ( ev_MaxSite + 1 ); jj++ )
       {
          BinArray[ii].Count[jj] = -1;
          BinArray[ii].FinalCount[jj] = -1;
       }
    }
}

void EV_SummaryDlog::
SetSoftBinName (int index, const char *value)
{
    BinArray[index].SoftBinName = dlog_strcpy (value);
}

void EV_SummaryDlog::
SetDescription (int index, const char *value)
{
    BinArray[index].Description = dlog_strcpy (value);
}

void EV_SummaryDlog::
SetSoftBinNumber (int index, int value)
{
    BinArray[index].SoftBinNumber = value;
}

void EV_SummaryDlog::
SetHardBinNumber (int index, int value)
{
    BinArray[index].HardBinNumber = value;
}

void EV_SummaryDlog::
SetMaxCount (int index, int value)
{
    BinArray[index].MaxCount = value;
}

void EV_SummaryDlog::
SetOverFlow (int index, const char *value)
{
    BinArray[index].OverFlow = dlog_strcpy (value);
}

void EV_SummaryDlog::
SetCount (int index, int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        BinArray[index].Count[site] = value;
    else
        BinArray[index].Count[0] = value;
}

void EV_SummaryDlog::
SetFinalCount (int index, int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        BinArray[index].FinalCount[site] = value;
    else
        BinArray[index].FinalCount[0] = value;
}

void EV_SummaryDlog::
SetTotalPass (int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        TotalPass[site] = value;
    else
        TotalPass[0] = value;
}

void EV_SummaryDlog::
SetTotalFail (int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        TotalFail[site] = value;
    else
        TotalFail[0] = value;
}

void EV_SummaryDlog::
SetTotalPassFinal (int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        TotalPassFinal[site] = value;
    else
        TotalPassFinal[0] = value;
}

void EV_SummaryDlog::
SetTotalFailFinal (int value, ev_SiteNumber site)
{
    if (ValidSite (site))
        TotalFailFinal[site] = value;
    else
        TotalFailFinal[0] = value;
}


void EV_SummaryDlog::
DebugDump ()
{
    fprintf (stderr, "\n\nSummary:\n");
    EV_DlogHeaderBase::DebugDump ();
}

boolean EV_SummaryDlog::
GetSummaryBySite () const
{
    return SummaryBySite;
}

void EV_SummaryDlog::
SetSummaryBySite (boolean sbs)
{
    SummaryBySite = sbs;
}

///////////////////////////////////////////////////////////////////////////////
//
// The following code restores the old default EVX summary format...
//
void EV_SummaryDlog::
DefaultBinFormat (int TotalTested, FILE * fp, int partial, ev_SiteNumber site)
{
    tr_assert (fp != NULL);
    int SIndex =  (ValidSite (site)) ? site : 0;
    if (SIndex)
        dlog_fprintf (fp, "SITE : %3d\n", site);
    else
        dlog_fprintf (fp, "TOTALS :\n");
    if ((SIndex == 0) || (TotalTested > 0)) {
        dlog_fprintf (fp, " P/F   SWBin   HWBin   Bin Name                             Count       Percent\n");
        dlog_fprintf (fp, "-------------------------------------------------------------------------------\n");
        for (int bin = 0; bin < NumberOfEntries; bin++) {
            int BinCount;
            if (partial) { // Partial Summary
               BinCount = GetCount (bin, site);
            }
            else {       // Final Summary
               BinCount = GetFinalCount(bin, site);
            }
            if ((SIndex == 0) || (BinCount > 0))
                dlog_fprintf (fp, "%4s   %5d   %5d   %-34s   %-10d %7.2f%%\n",
                        EV_NS(GetDescription (bin)), GetSoftBinNumber (bin), GetHardBinNumber (bin), EV_NS(GetSoftBinName (bin)),
                        BinCount, (TotalTested > 0) ? double (BinCount * 100) / TotalTested : 0.0);
        }
        dlog_fprintf (fp, "-------------------------------------------------------------------------------\n");
    }
    else
        dlog_fprintf (fp, "\n\n");
}

/* ***************************************************************************** */

void EV_SummaryDlog::
DefaultTotalFormat (FILE * fp, int partial, ev_SiteNumber site)
{
    tr_assert (fp != NULL);
    int SIndex =  (ValidSite (site)) ? site : 0;
    int TotalPassed = (partial) ? GetTotalPass (SIndex) : GetTotalPassFinal (SIndex);
    int TotalFailed = (partial) ? GetTotalFail (SIndex) : GetTotalFailFinal (SIndex);
    int TotalTested = TotalPassed + TotalFailed;
    double PassRatio = (TotalTested > 0) ? double (TotalPassed) * 100 / TotalTested : 0.0;
    double FailRatio = (TotalTested > 0) ? double (TotalFailed) * 100 / TotalTested : 0.0;
    DefaultBinFormat (TotalTested, fp, partial, site);
    dlog_fprintf (fp, "                                             Total Passed : %-10d %7.2f%%\n", TotalPassed, PassRatio);
    dlog_fprintf (fp, "                                             Total Failed : %-10d %7.2f%%\n", TotalFailed, FailRatio);
    dlog_fprintf (fp, "                                             Total Tested : %-10d\n\n", TotalTested);
}

/* ***************************************************************************** */

extern "C"
{
int EVs_SWBinSort (const void *ref, const void *to)
{
    struct BinData *Ref = (struct BinData *)ref;
    struct BinData *To = (struct BinData *)to;

    return (Ref -> SoftBinNumber <= To -> SoftBinNumber) ? -1 : 1;
}
} // extern "C"
/* ***************************************************************************** */

void EV_SummaryDlog::
DefaultSummaryDlog (FILE * ffp, int partial)
{
    const char *spaces = " ";
    FILE *fp;
    if (ffp == NULL)
        fp = stderr;
    else
        fp = ffp;

    dlog_fprintf (fp, "\f\n\t\t\t\t\t");
    if (partial)
        dlog_fprintf (fp, "SUBLOT SUMMARY\n\n");
    else
        dlog_fprintf (fp, "LOT SUMMARY\n\n");

                              // Colon positions modified for LTXtr11010.
                              //                            TSM - 10/1/99
    dlog_fprintf (fp, "FILE NAME       : %s\n", EV_NS(EV_DlogProgInfo::GetTestProgFileName()));
    dlog_fprintf (fp, "TEST            : %s\n", EV_NS(TestName));
    dlog_fprintf (fp, "PROGRAM NAME    : %s\n", EV_NS(EV_DlogProgInfo::GetTestProgName()));
    dlog_fprintf (fp, "USER NAME       : %s\n", EV_NS(EV_DlogProgInfo::GetUserName()));
    dlog_fprintf (fp, "DEVICE NAME     : %s\n", EV_NS(EV_DlogProgInfo::GetDeviceName()));
    dlog_fprintf (fp, "LOT ID          : %s\n", EV_NS(EV_DlogProgInfo::GetLotID()));
    dlog_fprintf (fp, "SUBLOT ID       : %s\n", EV_NS(EV_DlogProgInfo::GetSubLotID()));
    dlog_fprintf (fp, "LOT STATUS      : %s\n", EV_NS(EV_DlogProgInfo::GetLotStatus()));
    dlog_fprintf (fp, "LOT TYPE        : %s\n", EV_NS(EV_DlogProgInfo::GetLotType()));
    dlog_fprintf (fp, "LOT DESCRIPTION : %s\n", EV_NS(EV_DlogProgInfo::GetLotDescription()));
    dlog_fprintf (fp, "PRODUCT ID      : %s\n", EV_NS(EV_DlogProgInfo::GetProductID()));
    dlog_fprintf (fp, "WAFER ID        : %s\n", EV_NS(EV_DlogProgInfo::GetWaferID()));
    dlog_fprintf (fp, "FAB ID          : %s\n", EV_NS(EV_DlogProgInfo::GetFabID()));
    dlog_fprintf (fp, "LOT START TIME  : %s\n", EV_NS(EV_CURTP->GetOpTime()));  // LTXtr05142 7/29/96
    dlog_fprintf (fp, "SHIFT           : %s\n", EV_NS(EV_DlogProgInfo::GetShift()));
    dlog_fprintf (fp, "OPERATOR ID     : %s\n", EV_NS(EV_DlogProgInfo::GetOperatorID()));
    // dlog_fprintf (fp, "TESTER NAME     : %s\n", EV_NS(tr_sp->tshost));
    // getenv("LTX_TESTER") instead.    (LTXun16940)
    dlog_fprintf (fp, "TESTER NAME     : %s\n", EV_NS(getenv("LTX_TESTER")));
    dlog_fprintf (fp, "TEST HEAD       : %d\n", EV_DlogProgInfo::GetTestHead());
    dlog_fprintf (fp, "ACTIVE FLOW:    : %s\n", EV_NS(EV_DlogProgInfo::GetActiveFlow()));
    dlog_fprintf (fp, "ACTIVE LOADBOARD: %s\n", EV_NS(EV_DlogProgInfo::GetActiveLoadBoard()));
    dlog_fprintf (fp, "TIME            : %s\n", EV_NS(ev_GetTime (GetTime())));
    dlog_fprintf (fp, "PROBER/HANDLER  : %s\n", EV_NS(EV_DlogProgInfo::GetProberHandler()));
    dlog_fprintf (fp, "HEADER          : %s\n", EV_NS(EV_DlogProgInfo::GetSummaryHeader()));

    dlog_fprintf (fp, "\n");
    dlog_fprintf (fp, "\n");

    if( BinArray )
       qsort (BinArray, NumberOfEntries, sizeof (struct BinData), EVs_SWBinSort);

    if (SummaryBySite) {
        ev_PackedSiteIterator Iter (GetDLogSiteInfo ());
        for (ev_SiteNumber site = Iter.Start (); Iter.Done () == FALSE; site = Iter.Next ())
            DefaultTotalFormat (fp, partial, site);
    }
    DefaultTotalFormat (fp, partial);
    if (partial && EV_CURTP -> GetExtendedDlog()) {
	fprintf(fp, "\n\n    Failing Pattern Summary:\n\n");
	EV_CURTP -> Stage2 () -> FailingPatDisplay(fp, 1);
    }
}

void
 EV_SummaryDlog::
DefaultSummaryFormat (FILE * ffp)
{
    DefaultSummaryDlog (ffp, 1);
    if (SummaryOption == EV_OUTPUT_FINAL)
        DefaultSummaryDlog (ffp, 0);
}

///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_SummaryDlog::
CheckFileOpenEvent()
{
    // Never open a dlog file on summary event.
    return FALSE;
}

boolean EV_SummaryDlog::
CheckFileCloseEvent()
{
    boolean ret = FALSE;

    ev_SiteNumber site = GetDLogSiteNum();
    if(site == GetDLogSiteInfo().GetMaxSite()
       || site == ev_AllSites)
    {
        // Always generate the closing record sequence on unload...
        if (CheckUnloadEvent())
            ret = TRUE;
        else
        {
            Expr *freqexp = EV_CURTP->GetDlgFileFreq(0 /*GetDlogFormatIndex()*/);
            if (freqexp)
            {
                int filefreq = freqexp->GetIntValue();
                ev_summary_param1 summopt = GetSummaryOption();

                switch (filefreq)
                {
                  case EV_FREQ_LOT:            // Close file on Final Lot Summary
                    if (summopt == EV_OUTPUT_FINAL
                        && GetSummaryType(EVX_ClearFinal))
                        ret = TRUE;
                    break;

                  case EV_FREQ_SUBLOT:     // Close file for any Final Summary
                    if ((summopt == EV_OUTPUT_FINAL
                         && GetSummaryType(EVX_ClearFinal))
                        || (summopt == EV_OUTPUT_PARTIAL
                            && GetSummaryType(EVX_ClearPartial)))
                        ret = TRUE;
                    break;

                  case EV_FREQ_WAFER:
                    if (GetEndOfWaferFlag())  // Only close the file if this Sublot Summary
                    {                // was generated by an EndOfWafer event...
                        if ((summopt == EV_OUTPUT_FINAL
                             && GetSummaryType(EVX_ClearFinal))
                            || (summopt == EV_OUTPUT_PARTIAL
                                && GetSummaryType(EVX_ClearPartial)))
                        {
                            ret = TRUE;
                        }
                    }
                    break;
                }
            }
        }
    }

    return ret;
}

//
///////////////////////////////////////////////////////////////////////////////

