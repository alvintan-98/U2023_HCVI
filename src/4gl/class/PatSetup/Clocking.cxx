/*
  Confidential and Proprietary.  Copyright 2007 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file contains the definition for the EV_Clocking class.
  Created:      01/25/07 Niraj Rangwala
  Source:       /vobs/src/4gl/class/PatSetup/Clocking.cxx

*/

#include <PatSetup.hxx>
#include <UNO_WaveformTable.h>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include <stdexcept>
#undef TC // This #define in our builds screws up boost
#include <boost/assign/list_of.hpp>
using namespace boost::assign;
using namespace Clocking;
using namespace std;
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Handy lookup tables
static map <Clock, EV_TS_DataFields> clockToPeriodFieldMap = 
    map_list_of(T0, EV_TS_T0_PERIOD)(C0, EV_TS_C0_PERIOD)(C1, EV_TS_C1_PERIOD)(C2, EV_TS_C2_PERIOD)(C3, EV_TS_C3_PERIOD);
static map <Clock, std::string> clockToNameMap = 
    map_list_of(T0, "T0")(C0, "C0")(C1, "C1")(C2, "C2")(C3, "C3");
static map <Clock, std::string> clockToPeriodExprNameMap = 
    map_list_of(T0, "ActualT0Period")(C0, "ActualC0Period")(C1, "ActualC1Period")(C2, "ActualC2Period")(C3, "ActualC3Period");
static map <Clock, std::string> clockToFrequencyExprNameMap = 
    map_list_of(T0, "ActualT0Frequency")(C0, "ActualC0Frequency")(C1, "ActualC1Frequency")(C2, "ActualC2Frequency")(C3, "ActualC3Frequency");
static map <Clock, std::string> clockToPeriodErrorExprNameMap = 
    map_list_of(T0, "T0PeriodError")(C0, "C0PeriodError")(C1, "C1PeriodError")(C2, "C2PeriodError")(C3, "C3PeriodError");
static map <Clock, std::string> clockToFrequencyErrorExprNameMap = 
    map_list_of(T0, "T0FrequencyError")(C0, "C0FrequencyError")(C1, "C1FrequencyError")(C2, "C2FrequencyError")(C3, "C3FrequencyError");
static vector<Clock> clocks = list_of(T0)(C0)(C1)(C2)(C3);

// ---------------------------------------------------------------------------
// Definition for class EV_TimeSetSubData
// ---------------------------------------------------------------------------

EV_TimeSetSubData::
EV_TimeSetSubData () :
    PrimaryPeriod (false),
    ActualPeriodExpr (),
    ErrorPeriodExpr (),
    ActualFreqExpr (),
    ErrorFreqExpr (),
    DomainPeriodExprs(BASE_SHMINFO)
{
    // Intentionally kept blank
}

EV_TimeSetSubData::
~EV_TimeSetSubData ()
{
    Zap ();
}

EV_TimeSetSubData::
EV_TimeSetSubData (const EV_TimeSetSubData &other) :
    PrimaryPeriod (other.PrimaryPeriod),
    ActualPeriodExpr (), // Do not copy the expression pointer
    ErrorPeriodExpr (), // Do not copy the expression pointer
    ActualFreqExpr (), // Do not copy the expression pointer
    ErrorFreqExpr (), // Do not copy the expression pointer
    DomainPeriodExprs(BASE_SHMINFO) // Do not copy the expression pointers
{
    // Intentionally kept blank
}

EV_TimeSetSubData &EV_TimeSetSubData::
operator= (const EV_TimeSetSubData& other)
{
    Zap ();
    PrimaryPeriod = other.PrimaryPeriod;
    // Do not copy the expression pointers
    // ActualPeriodExpr = other.ActualPeriodExpr;
    // ErrorPeriodExpr = other.ErrorPeriodExpr;
    // ActualFreqExpr = other.ActualFreqExpr;
    // ErrorFreqExpr = other.ErrorFreqExpr;
    return (*this);
}

void EV_TimeSetSubData::
SetPrimaryPeriod (bool pp)
{
    PrimaryPeriod = pp;
}

bool EV_TimeSetSubData::
GetPrimaryPeriod () const
{
    return PrimaryPeriod;
}

void EV_TimeSetSubData::
SetActualPeriodExpr (const Expr *ee)
{
    if (ee)
        ActualPeriodExpr = *ee;
    else
        ActualPeriodExpr.SetNull();
}

Expr *EV_TimeSetSubData::
GetActualPeriodExpr () const
{
    return ActualPeriodExpr.dref ();
}

void EV_TimeSetSubData::
SetErrorPeriodExpr (const Expr *ee)
{
    if (ee)
        ErrorPeriodExpr = *ee;
    else
        ErrorPeriodExpr.SetNull();
}

Expr *EV_TimeSetSubData::
GetErrorPeriodExpr () const
{
    return ErrorPeriodExpr.dref ();
}

void EV_TimeSetSubData::
SetActualFreqExpr (const Expr *ee)
{
    if (ee)
        ActualFreqExpr = *ee;
    else
        ActualFreqExpr.SetNull();
}

Expr *EV_TimeSetSubData::
GetActualFreqExpr () const
{
    return ActualFreqExpr.dref ();
}

void EV_TimeSetSubData::
SetErrorFreqExpr (const Expr *ee)
{
    if (ee)
        ErrorFreqExpr = *ee;
    else
        ErrorFreqExpr.SetNull();
}

Expr *EV_TimeSetSubData::
GetErrorFreqExpr () const
{
    return ErrorFreqExpr.dref ();
}

void EV_TimeSetSubData::
SetNumSlices(int num)
{
    if (num >= 0)
        DomainPeriodExprs.PreSize(num * 2);	// plus 1 for GCD is why we don't reduce this by 1
    else
        DomainPeriodExprs.Zap();
}

void EV_TimeSetSubData::
SetMTDGCDExpr(const Expr *ee)
{
    if (DomainPeriodExprs.GetSize() == 0)
        DomainPeriodExprs.PreSize(0);
    if (ee != NULL)
        DomainPeriodExprs[0] = *ee;
    else
        DomainPeriodExprs.Zap(0);
}

Expr *EV_TimeSetSubData::
GetMTDGCDExpr() const
{
    if (DomainPeriodExprs.GetSize() > 0)
        return DomainPeriodExprs[0].dref();
    return NULL;
}

void EV_TimeSetSubData::
SetMTDPeriodExpr(int slice_index, bool is_actual, const Expr *ee)
{
    if (slice_index >= 0) {
        int loc = (slice_index * 2) + (is_actual ? 2 : 1);	// GCD period is in loc 0
        if (loc >= DomainPeriodExprs.GetSize())
            DomainPeriodExprs.PreSize(loc);
        if (ee != NULL)
            DomainPeriodExprs[loc] = *ee;
        else
	    DomainPeriodExprs.Zap(loc);
    }
}

Expr *EV_TimeSetSubData::
GetMTDPeriodExpr(int slice_index, bool is_actual) const
{
    Expr *ee = NULL;
    if (slice_index >= 0) {
        int loc = (slice_index * 2) + (is_actual ? 2 : 1);	// GCD period is in loc 0
        if ((slice_index == 0) && is_actual && (DomainPeriodExprs.GetSize() == 0))
            ee = GetActualPeriodExpr();
        else if (loc < DomainPeriodExprs.GetSize())
            ee = DomainPeriodExprs[loc].dref();
    }
    return ee;
}

void EV_TimeSetSubData::
Zap ()
{
    PrimaryPeriod = false;
    Expr *actual_per_ee = ActualPeriodExpr.dref ();
    if (actual_per_ee != NULL) {
	delete actual_per_ee;
	ActualPeriodExpr.Zap ();
    }
    Expr *error_per_ee = ErrorPeriodExpr.dref ();
    if (error_per_ee != NULL) {
	delete error_per_ee;
	ErrorPeriodExpr.Zap ();
    }
    Expr *actual_freq_ee = ActualFreqExpr.dref ();
    if (actual_freq_ee != NULL) {
	delete actual_freq_ee;
	ActualFreqExpr.Zap ();
    }
    Expr *error_freq_ee = ErrorFreqExpr.dref ();
    if (error_freq_ee != NULL) {
	delete error_freq_ee;
	ErrorFreqExpr.Zap ();
    }
    for (int ii = 0; ii < DomainPeriodExprs.GetSize(); ii++) {
        Expr *ee = DomainPeriodExprs[ii].dref();
        if (ee != NULL) {
            delete ee;
            DomainPeriodExprs.Zap(ii);
        }
    }
    DomainPeriodExprs.Zap();
}

void EV_TimeSetSubData::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sPrimaryPeriod = %s\n", EV_NS(BaseSharedObject::Indent (indent)), ((PrimaryPeriod == true) ? "true" : "false"));

    Expr *actual_per_ee = ActualPeriodExpr.dref ();
    if (actual_per_ee != NULL)
	fprintf (fout, "%sActualPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)), 
		 actual_per_ee -> Id (), 
		 actual_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 actual_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sActualPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *actual_freq_ee = ActualFreqExpr.dref ();
    if (actual_freq_ee != NULL)
	fprintf (fout, "%sActualFreqExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)), 
		 actual_freq_ee -> Id (),
		 actual_freq_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 actual_freq_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sActualFreqExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *error_per_ee = ErrorPeriodExpr.dref ();
    if (error_per_ee != NULL)
	fprintf (fout, "%sErrorPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)), 
		 error_per_ee -> Id (),
		 error_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 error_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sErrorPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *error_freq_ee = ErrorFreqExpr.dref ();
    if (error_freq_ee != NULL)
	fprintf (fout, "%sErrorFreqExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)), 
		 error_freq_ee -> Id (),
		 error_freq_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 error_freq_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sErrorFreqExpr = %%Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    for (int ii = 0; ii < DomainPeriodExprs.GetSize(); ii++) {
        Expr *ee = DomainPeriodExprs[ii].dref();
        if (ee != NULL)
            fprintf(fout, "%sDomainPeriodExpr[%d] = %s\n", EV_NS(BaseSharedObject::Indent (indent)), ii, ee -> Id());
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class EV_TimeSetData
// ---------------------------------------------------------------------------
EV_TimeSetData::
EV_TimeSetData (const EV_Clocking *parent) :
    BaseSharedObject (),
    Parent (*parent), 
    DisableCompression(false),
    WFTs(BASE_SHARED_SHMINFO)
{
    // Intentionally kept blank
}

EV_TimeSetData::
~EV_TimeSetData ()
{
    Zap ();
    Parent.Zap ();
}

EV_TimeSetData::
EV_TimeSetData (const EV_TimeSetData &other, const EV_Clocking *parent) :
    BaseSharedObject (),
    Parent (*parent), 
    WFTs(BASE_SHARED_SHMINFO),
    WFTName(other.WFTName)
{
    for (int ii = 0; ii < MaxClock; ii++)
          Data[ii] = other.Data[ii];
    for (int ii = 0; ii < other.WFTs.LargestDefined()+1; ii++)
        WFTs[ii] = other.WFTs[ii];
}

EV_TimeSetData &EV_TimeSetData::
operator= (const EV_TimeSetData &other)
{
    Zap ();
    // Do not copy the parent pointer. Only the constructor sets the parent.
    // Parent = other.Parent;
    for (int ii = 0; ii < MaxClock; ii++)
        Data[ii] = other.Data[ii];
    for (int ii = 0; ii < other.WFTs.LargestDefined()+1; ii++)
         WFTs[ii] = other.WFTs[ii];
    WFTName = other.WFTName;
    return (*this);
}

EV_Clocking *EV_TimeSetData::
GetClocking ()
{
    if (Parent.dref() == NULL)
        throw runtime_error ("EV_TimeSetData::GetClocking () null parent pointer");
    return (Parent.dref ());
}

EVO_PatSetup *EV_TimeSetData::
GetPatSetup () 
{
    return GetClocking()->GetParent(); // note: both of these function are protected from null pointers
}

// return the number of waveform tables on row wf_index
int EV_TimeSetData::GetNumWaveformTables () const
{
    return WFTs.LargestDefined () + 1;
}

// set the waveform table at index table_index, on row wf_index
bool EV_TimeSetData::SetWaveformTable (int table_index, const char *wf_table_name)
{
    UNO_WaveformTable *wft = (UNO_WaveformTable *)TR_FindSymbol (wf_table_name, EV_UWAVEFORM_TABLE);
    if (!wft) // create a new WaveformTable and copy FormatSet/AliasMap from PatSetup
        wft = new (BASE_SHMINFO) UNO_WaveformTable(wf_table_name, GetPatSetup());

    return (wft ? SetWaveformTable (table_index, wft, true) : false);
}

// insert a place holder for a waveform table at table_index on row wf_index
void EV_TimeSetData::InsertWaveformTable (int table_index)
{
    WFTs.Skootch(table_index);
}

// remove the waveform table at table_index on row wf_index
bool EV_TimeSetData::RemoveWaveformTable (int table_index, bool doSqueeze)
{
    UNO_WaveformTable *old = WFTs[table_index].dref ();
    WFTs[table_index].Zap();
    if (doSqueeze)
        WFTs.Squeeze (table_index);

    if (old)
      old->DelAncestor(GetClocking()->GetParent());

    return (old != NULL);
}

//
// remove waveform table by pointer, this get called by SetAncChange in patsetup
bool EV_TimeSetData::RemoveWaveformTable (const UNO_WaveformTable *wfset)
{
    bool rval = false;
    for (int ii = GetNumWaveformTables () - 1; ii >= 0; ii--)
        if (GetWaveformTablePtr (ii) == wfset)
        {
            RemoveWaveformTable (ii, true);
            rval = true;
        }
    return rval;
}

const char *EV_TimeSetData::GetWaveformTable (int table_index) const
{
    const char *rval = NULL;
    const UNO_WaveformTable *tablePtr = GetWaveformTablePtr (table_index);
    if (tablePtr)
        rval = tablePtr->GetName();
    return rval;
}

const char *EV_TimeSetData::GetWaveformTableByPin (EV_Pgid pin) const
{
    const char *rval = NULL;
    int table_index = GetWaveformTableIndex(pin);
    if (table_index >= 0)
    {
        const UNO_WaveformTable *tablePtr = GetWaveformTablePtr (table_index);
        if (tablePtr)
            rval = tablePtr->GetName();
    }
    return rval;
}

//
// get the waveform table index containing a definition for this clock
int EV_TimeSetData::GetWaveformTableIndexForClock (Clock clock) const 
{
    int rval = -1;
    for (int ii = GetNumWaveformTables () - 1; ii >= 0; ii--)
    {
        UNO_WaveformTable *wfset = WFTs[ii].dref();
        if (wfset && wfset->HasPeriodValue(clock))
        {
             rval = ii;
             break;
        }
    }
    return rval;
}

int EV_TimeSetData::GetWaveformTableIndex (EV_Pgid pin) const // get the waveform table index containing this pin
{
    int rval = -1;
    for (int ii = GetNumWaveformTables () - 1; ii >= 0; ii--)
    {
        UNO_WaveformTable *wfset = WFTs[ii].dref();
        if (wfset && wfset->ContainsPgid(pin))
        {
             rval = ii;
             break;
        }
    }
    return rval;
}

// returns the cycle format pointer at location specified
const UNO_WaveformTable *EV_TimeSetData::GetWaveformTablePtr (int table_index) const
{
    const UNO_WaveformTable *rval = NULL;
    if (table_index >= 0 && table_index < GetNumWaveformTables ())
        rval = WFTs[table_index].dref();
    return rval;
}

const UNO_WaveformTable *EV_TimeSetData::GetWaveformTablePtr (EV_Pgid pin) const
{
    return GetWaveformTablePtr (GetWaveformTableIndex (pin));
}

const UNO_WaveformTable *EV_TimeSetData::GetWaveformTablePtrForClock (Clock clock) const
{
    int wf_index = GetWaveformTableIndexForClock (clock);

    return (wf_index != -1) ? GetWaveformTablePtr (wf_index) : NULL;
}


// returns the cycle format pointer at last location
UNO_WaveformTable *EV_TimeSetData::GetLastWaveformTablePtr ()
{
    return const_cast<UNO_WaveformTable *>(GetWaveformTablePtr (GetNumWaveformTables () - 1));
}

//
// If the waveform table list is empty and there exists a waveform table with the same
// name as the waveformRef, then automatically add the waveform table to the list of 
// waveform tables.
bool EV_TimeSetData::AddDefaultWaveformTable()
{
    if (GetNumWaveformTables () == 0)
    {
        const char *waveformRef = GetWaveformRef();
        UNO_WaveformTable *wft = waveformRef ? (UNO_WaveformTable *)TR_FindSymbol (waveformRef, EV_UWAVEFORM_TABLE) : NULL;
        if (wft)
            return SetWaveformTable (0, wft, true);
    }
    return false;
}
// changes the location specified
bool EV_TimeSetData::SetWaveformTable (int table_index, UNO_WaveformTable *wft, bool DoAdd)
{
    if (table_index >= 0) {
         UNO_WaveformTable *old = WFTs[table_index].dref ();
         if (old == wft)
             return false;
         if (old != NULL)
             RemoveWaveformTable (table_index, false);
         if (wft != NULL) {
              WFTs[table_index] = *wft;
              if (DoAdd)
                  wft -> AddAncestor (GetPatSetup());
         }
         return true;
    }  
    return false;
}

bool EV_TimeSetData::
SetDisableCompression(bool mode)
{
    bool ret = (mode == DisableCompression) ? false : true;
    DisableCompression = mode;
    return ret;
}

bool EV_TimeSetData::
GetDisableCompression() const
{
    return DisableCompression;
}

//* ***************************************************************************** */
// get the waveform table reference
const char *EV_TimeSetData::
GetWaveformRef ()
{
    const char *rval = (WFTName.Valid ()) ? WFTName.GetName () : NULL;
    return rval;
}

void EV_TimeSetData::
SetWaveformRef (const char *wf_name) // set WaveformRef, name of this row
{
    WFTName = EV_WFTNameId (wf_name, GetPatSetup()->GetCpgid());
}

/* ***************************************************************************** */
// PAR UDIG - get the WFTNameID for this zipper row
const EV_WFTNameId & EV_TimeSetData::
GetWaveformRefNameID () const   
{
    return WFTName;
}

void EV_TimeSetData::
SetClockPrimaryPeriod (Clock clock, bool pp)
{
    Data[clock].SetPrimaryPeriod (pp);
}

bool EV_TimeSetData::
GetClockPrimaryPeriod (Clock clock) const
{
    return Data[clock].GetPrimaryPeriod();
}

void EV_TimeSetData::
SetClockActualPeriodExpr (Clock clock, const Expr *ee)
{
    Data[clock].SetActualPeriodExpr (ee);

}

Expr *EV_TimeSetData::
GetClockActualPeriodExpr (Clock clock) const
{
    return Data[clock].GetActualPeriodExpr ();
}

void EV_TimeSetData::
SetClockErrorPeriodExpr (Clock clock, const Expr *ee)
{
    Data[clock].SetErrorPeriodExpr (ee);
}

Expr *EV_TimeSetData::
GetClockErrorPeriodExpr (Clock clock) const
{
    return Data[clock].GetErrorPeriodExpr ();
}

void EV_TimeSetData::
SetClockActualFreqExpr (Clock clock, const Expr *ee)
{
    Data[clock].SetActualFreqExpr (ee);
}

Expr *EV_TimeSetData::
GetClockActualFreqExpr (Clock clock) const
{
    return Data[clock].GetActualFreqExpr ();
}

void EV_TimeSetData::
SetClockErrorFreqExpr (Clock clock, const Expr *ee)
{
    Data[clock].SetErrorFreqExpr (ee);
}

Expr *EV_TimeSetData::
GetClockErrorFreqExpr (Clock clock) const
{
    return Data[clock].GetErrorFreqExpr ();
}

void EV_TimeSetData::
SetNumSlices(Clocking::Clock clock, int num)
{
    Data[clock].SetNumSlices(num);
}

void EV_TimeSetData::
SetMTDGCDExpr(Clocking::Clock clock, const Expr *ee)
{
    Data[clock].SetMTDGCDExpr(ee);
}

Expr *EV_TimeSetData::
GetMTDGCDExpr(Clocking::Clock clock) const
{
    return Data[clock].GetMTDGCDExpr();
}

void EV_TimeSetData::
SetMTDPeriodExpr(Clock clock, int slice_index, bool is_actual, const Expr *ee)
{
    Data[clock].SetMTDPeriodExpr(slice_index, is_actual, ee);
}

Expr *EV_TimeSetData::
GetMTDPeriodExpr(Clock clock, int slice_index, bool is_actual) const
{
    return Data[clock].GetMTDPeriodExpr(slice_index, is_actual);
}

Clock EV_TimeSetData::
GetFirstPrimaryPeriod() const // get the first clock which is a primary period
{
    for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
        if (GetClockPrimaryPeriod(*clockItr))
            return *clockItr;

    return NoClock;
}

void  EV_TimeSetData::
Zap ()
{
    for (int ii = 0; ii < MaxClock; ii++)
        Data[ii].Zap ();
    for (int ii = 0; ii < WFTs.LargestDefined()+1; ii++)
        RemoveWaveformTable (ii, false);
}

void EV_TimeSetData::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sDebugDump of EV_TimeSetData %s WFTNameId %s\n", EV_NS(Indent (indent)), EV_NS(Id ()), EV_NS(WFTName.GetName()));
    for (map <Clock, std::string>::const_iterator clockIter = clockToNameMap.begin(); clockIter != clockToNameMap.end(); clockIter++)
    {
        fprintf (fout, "%s%s:\n", EV_NS(Indent (indent + 1)), clockIter->second.c_str());
        Data[clockIter->first].DebugDump (fout, (indent + 2));
    }

    int num = GetNumWaveformTables();
    fprintf(fout, "%sNumWaveformTables = %d\n", EV_NS(Indent(indent + 1)), num);
    for (int idx = 0; idx < num; ++idx) {
        if (!WFTs[idx].IsNull())
          fprintf(fout, "%sWaveformTable[%d]: %s\n", EV_NS(Indent(indent + 2)),
                  idx, WFTs[idx].dref()->Id());
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class EV_HSIO_TimeSetSubData
// ---------------------------------------------------------------------------

EV_HSIO_TimeSetSubData::
EV_HSIO_TimeSetSubData () :
    PrimaryPeriod (false),
    RefClkPeriodExpr (),
    M_N_SubRateExpr (),
    ActualPeriodExpr (),
    ErrorPeriodExpr (),
    ActualFreqExpr (),
    ErrorFreqExpr (),
    RatioPeriodExpr (),
    RatioFreqExpr ()
{
    // Intentionally kept blank
}

EV_HSIO_TimeSetSubData::
~EV_HSIO_TimeSetSubData ()
{
    Zap ();
}

EV_HSIO_TimeSetSubData::
EV_HSIO_TimeSetSubData (const EV_HSIO_TimeSetSubData &other) :
    PrimaryPeriod (other.PrimaryPeriod),
    RefClkPeriodExpr (), // Do not copy the expression pointer
    M_N_SubRateExpr (), // Do not copy the expression pointer
    ActualPeriodExpr (), // Do not copy the expression pointer
    ErrorPeriodExpr (), // Do not copy the expression pointer
    ActualFreqExpr (), // Do not copy the expression pointer
    ErrorFreqExpr (), // Do not copy the expression pointer
    RatioPeriodExpr (), // Do not copy the expression pointer
    RatioFreqExpr () // Do not copy the expression pointer
{
    // Intentionally kept blank
}

EV_HSIO_TimeSetSubData &EV_HSIO_TimeSetSubData::
operator= (const EV_HSIO_TimeSetSubData& other)
{
    Zap ();
    PrimaryPeriod = other.PrimaryPeriod;
    // Do not copy the expression pointers
    // RefClkPeriodExpr = other.RefClkPeriodExpr;
    // M_N_SubRateExpr = other.M_N_SubRateExpr;
    // ActualPeriodExpr = other.ActualPeriodExpr;
    // ErrorPeriodExpr = other.ErrorPeriodExpr;
    // ActualFreqExpr = other.ActualFreqExpr;
    // ErrorFreqExpr = other.ErrorFreqExpr;
    // RatioPeriodExpr = other.RatioPeriodExpr;
    // RatioFreqExpr = other.RatioFreqExpr;
    return (*this);
}

void EV_HSIO_TimeSetSubData::
SetPrimaryPeriod (bool pp)
{
    PrimaryPeriod = pp;
}

bool EV_HSIO_TimeSetSubData::
GetPrimaryPeriod () const
{
    return PrimaryPeriod;
}

bool EV_HSIO_TimeSetSubData::
SetCellExpr (EV_IR_DataFields cell, const Expr *ee)
{
    bool return_value = true;
    switch (cell) {
	case EV_IR_HSIO_REFCLK_PERIOD:    RefClkPeriodExpr = *ee; break;
	case EV_IR_HSIO_M_N_SUBRATE:      M_N_SubRateExpr  = *ee; break;
	case EV_IR_HSIO_T0_RATIO_FREQ:    RatioFreqExpr    = *ee; break;
	case EV_IR_HSIO_T0_RATIO_PERIOD:  RatioPeriodExpr  = *ee; break;
	case EV_IR_T0_ACTUAL_FREQ:        ActualFreqExpr   = *ee; break;
	case EV_IR_T0_ACTUAL_PERIOD:      ActualPeriodExpr = *ee; break;
	case EV_IR_T0_ERROR_FREQ:         ErrorFreqExpr    = *ee; break;
	case EV_IR_T0_ERROR_PERIOD:       ErrorPeriodExpr  = *ee; break;
	default: return_value = false; break;
    }
    return (return_value);
}

Expr *EV_HSIO_TimeSetSubData::
GetCellExpr (EV_IR_DataFields cell) const
{
    Expr *return_value = NULL;
    switch (cell) {
	case EV_IR_HSIO_REFCLK_PERIOD:    return_value = RefClkPeriodExpr.dref (); break;
	case EV_IR_HSIO_M_N_SUBRATE:      return_value = M_N_SubRateExpr.dref ();  break;
	case EV_IR_HSIO_T0_RATIO_FREQ:    return_value = RatioFreqExpr.dref ();    break;
	case EV_IR_HSIO_T0_RATIO_PERIOD:  return_value = RatioPeriodExpr.dref ();  break;
	case EV_IR_T0_ACTUAL_FREQ:        return_value = ActualFreqExpr.dref ();   break;
	case EV_IR_T0_ACTUAL_PERIOD:      return_value = ActualPeriodExpr.dref (); break;
	case EV_IR_T0_ERROR_FREQ:         return_value = ErrorFreqExpr.dref ();    break;
	case EV_IR_T0_ERROR_PERIOD:       return_value = ErrorPeriodExpr.dref ();  break;
	default: break;
    }
    return (return_value);
}

void EV_HSIO_TimeSetSubData::
Zap ()
{
    PrimaryPeriod = false;
    Expr *ref_clk_per_ee = RefClkPeriodExpr.dref ();
    if (ref_clk_per_ee != NULL) {
	delete ref_clk_per_ee;
	RefClkPeriodExpr.Zap ();
    }
    Expr *m_n_subrate_ee = M_N_SubRateExpr.dref ();
    if (m_n_subrate_ee != NULL) {
	delete m_n_subrate_ee;
	M_N_SubRateExpr.Zap ();
    }
    Expr *actual_per_ee = ActualPeriodExpr.dref ();
    if (actual_per_ee != NULL) {
	delete actual_per_ee;
	ActualPeriodExpr.Zap ();
    }
    Expr *error_per_ee = ErrorPeriodExpr.dref ();
    if (error_per_ee != NULL) {
	delete error_per_ee;
	ErrorPeriodExpr.Zap ();
    }
    Expr *actual_freq_ee = ActualFreqExpr.dref ();
    if (actual_freq_ee != NULL) {
	delete actual_freq_ee;
	ActualFreqExpr.Zap ();
    }
    Expr *error_freq_ee = ErrorFreqExpr.dref ();
    if (error_freq_ee != NULL) {
	delete error_freq_ee;
	ErrorFreqExpr.Zap ();
    }
    Expr *ratio_period_ee = RatioPeriodExpr.dref ();
    if (ratio_period_ee != NULL) {
	delete ratio_period_ee;
	RatioPeriodExpr.Zap ();
    }
    Expr *ratio_freq_ee = RatioFreqExpr.dref ();
    if (ratio_freq_ee != NULL) {
	delete ratio_freq_ee;
	RatioFreqExpr.Zap ();
    }
}

void EV_HSIO_TimeSetSubData::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sPrimaryPeriod = %s\n", EV_NS(BaseSharedObject::Indent (indent)), ((PrimaryPeriod == true) ? "true" : "false"));

    Expr *ref_clk_per_ee = RefClkPeriodExpr.dref ();
    if (ref_clk_per_ee != NULL)
	fprintf (fout, "%sRefClkPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 ref_clk_per_ee -> Id (),
		 ref_clk_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 ref_clk_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sRefClkPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *m_n_subrate_ee = M_N_SubRateExpr.dref ();
    if (m_n_subrate_ee != NULL)
	fprintf (fout, "%sM_N_SubRateExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 m_n_subrate_ee -> Id (),
		 m_n_subrate_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 m_n_subrate_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sM_N_SubRateExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *ratio_per_ee = RatioPeriodExpr.dref ();
    if (ratio_per_ee != NULL)
	fprintf (fout, "%sRatioPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 ratio_per_ee -> Id (),
		 ratio_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 ratio_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sRatioPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *ratio_freq_ee = RatioFreqExpr.dref ();
    if (ratio_freq_ee != NULL)
	fprintf (fout, "%sRatioFreqExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 ratio_freq_ee -> Id (),
		 ratio_freq_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 ratio_freq_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sRatioFreqExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *actual_per_ee = ActualPeriodExpr.dref ();
    if (actual_per_ee != NULL)
	fprintf (fout, "%sActualPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 actual_per_ee -> Id (),
		 actual_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 actual_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sActualPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *actual_freq_ee = ActualFreqExpr.dref ();
    if (actual_freq_ee != NULL)
	fprintf (fout, "%sActualFreqExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 actual_freq_ee -> Id (),
		 actual_freq_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 actual_freq_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sActualFreqExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *error_per_ee = ErrorPeriodExpr.dref ();
    if (error_per_ee != NULL)
	fprintf (fout, "%sErrorPeriodExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 error_per_ee -> Id (),
		 error_per_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 error_per_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sErrorPeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    Expr *error_freq_ee = ErrorFreqExpr.dref ();
    if (error_freq_ee != NULL)
	fprintf (fout, "%sErrorFreqExpr = %s, RTV: %s, %s\n", EV_NS(BaseSharedObject::Indent (indent)),
		 error_freq_ee -> Id (),
		 error_freq_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 error_freq_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sErrorFreqExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class EV_InstrumentRowData
// ---------------------------------------------------------------------------
EV_InstrumentRowData::
EV_InstrumentRowData (const EV_DigitalBase *parent, int row_index) :
    BaseSharedObject (),
    Parent (*parent),
    TagName (),
    Pins(),
    T0UserExpr (),
    T0PeriodExpr (),
    T0FrequencyExpr (),
    HsioData (),
    RowIndex (row_index),
    ClkType (EV_InstrumentRowClkType, BASE_SHARED_SHMINFO)
{
    const char *tag = GetUniqueTagName();
    TagName.strcpy(tag, BASE_SHARED_SHMINFO);
    delete []tag;
    GenLocalExpr ();

}


// ---------------------------------------------------------------------------

EV_InstrumentRowData::
~EV_InstrumentRowData ()
{
    TagName.free();
    ClkType.free();
    Expr *ee = Pins.dref();
    if (ee != NULL) {
	delete ee;
	Pins.Zap ();
    }
    Expr *user_value_ee = T0UserExpr.dref ();
    if (user_value_ee != NULL) {
	delete user_value_ee;
	T0UserExpr.Zap ();
    }
    Expr *t0_in_period_ee = T0PeriodExpr.dref ();
    if (t0_in_period_ee != NULL) {
	delete t0_in_period_ee;
	T0PeriodExpr.Zap ();
    }
    Expr *t0_in_frequency_ee = T0FrequencyExpr.dref ();
    if (t0_in_frequency_ee != NULL) {
	delete t0_in_frequency_ee;
	T0FrequencyExpr.Zap ();
    }
    HsioData.Zap ();
    Parent.Zap();
}


// ---------------------------------------------------------------------------

EV_InstrumentRowData::
EV_InstrumentRowData (const EV_InstrumentRowData &other, const EV_DigitalBase *parent) :
    BaseSharedObject (),
    Parent (*parent),
    TagName (other.TagName, BASE_SHARED_SHMINFO),
    Pins (),
    T0UserExpr (),
    T0PeriodExpr (),
    T0FrequencyExpr (),
    HsioData (other.HsioData),
    RowIndex (other.GetRowIndex()),
    ClkType (other.ClkType, BASE_SHARED_SHMINFO)
     
{
    GenLocalExpr();
    SetCell (EV_IR_PINS, other.GetCell (EV_IR_PINS));
    SetCell (EV_IR_T0_USER, other.GetCell (EV_IR_T0_USER));
}


// ---------------------------------------------------------------------------

EV_InstrumentRowData &EV_InstrumentRowData::
operator= (const EV_InstrumentRowData &other)
{
    RowIndex = other.RowIndex;
    TagName.strcpy(other.TagName, BASE_SHARED_SHMINFO);
    ClkType.strcpy(other.ClkType, BASE_SHARED_SHMINFO);

    SetCell (EV_IR_PINS, other.GetCell (EV_IR_PINS));
    SetCell (EV_IR_T0_USER, other.GetCell (EV_IR_T0_USER));
    HsioData = other.HsioData;
    return (*this);
}


// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
GenLocalExpr ()
{
    char buff[16384];
    int row_index = GetRowIndex();
    sprintf (buff, "Instrument.Row%d", row_index);
	    
    Expr *pins = GetCellExpr(EV_IR_PINS);
    if (pins == NULL) {
        pins = CreateNamedExpression (buff, EV_INST_PINS_EXPR_NAME);
        if (pins != NULL) {
            pins -> FixType (EXPR_PIN);
            Pins = *pins;
        }
    }
    Expr *t0_user = GetCellExpr(EV_IR_T0_USER);
    if (t0_user == NULL) {
        t0_user = CreateNamedExpression (buff, EV_INST_USER_EXPR_NAME);
        if (t0_user != NULL) {
            t0_user -> FixType (EXPR_ANY_REAL);
            T0UserExpr = *t0_user;
            t0_user -> Change ("0S"); // default value
            t0_user -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE); // mark the expression set to default value, so it does not get saved
        }
    }
    Expr *t0_period = GetCellExpr(EV_IR_T0_PERIOD);
    if ((t0_period == NULL) && (t0_user != NULL)) {
        t0_period = CreateNamedExpression (buff, EV_INST_PERIOD_EXPR_NAME);
        if (t0_period != NULL) {
            t0_period -> FixType (ExprType("S"));
            EV_String buff1;
            buff1.sprintf ("evConvertToPeriod(%s)", t0_user -> GetName (0, TRUE));
            t0_period -> Change (buff1.getString ());
            T0PeriodExpr = *t0_period;
        }
    }
    Expr *t0_frequency = GetCellExpr(EV_IR_T0_FREQ);
    if ((t0_frequency == NULL) && (t0_user != NULL)) {
        t0_frequency = CreateNamedExpression (buff, EV_INST_FREQUENCY_EXPR_NAME);
        if (t0_frequency != NULL) {
            t0_frequency -> FixType (ExprType("Hz"));
            EV_String buff1;
            buff1.sprintf ("evConvertToFrequency(%s)", t0_user -> GetName (0, TRUE));
            t0_frequency -> Change (buff1.getString ());
            T0FrequencyExpr = *t0_frequency;
        }
    }
}


// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
SetRowIndex (int row_index)
{
    bool return_value = false;
    if (RowIndex != row_index) {
	RowIndex = row_index;
    }
    else {
	return;
    }

    char buff[16384];
    sprintf (buff, "Instrument.Row%d", row_index);
	    
    Expr *pins = GetCellExpr(EV_IR_PINS);
    if (pins != NULL) {
	return_value = RenameNamedExpression (pins, buff, EV_INST_PINS_EXPR_NAME);
    }
    Expr *t0_user = GetCellExpr(EV_IR_T0_USER);
    if (t0_user != NULL) {
	return_value = RenameNamedExpression (t0_user, buff, EV_INST_USER_EXPR_NAME);
    }
    Expr *t0_period = GetCellExpr(EV_IR_T0_PERIOD);
    if ((return_value == true) && (t0_period != NULL) && (t0_user != NULL)) {
        return_value = RenameNamedExpression (t0_period, buff, EV_INST_PERIOD_EXPR_NAME);
        EV_String buff1;
        buff1.sprintf ("evConvertToPeriod(%s)", t0_user -> GetName (0, TRUE));
        t0_period -> Change (buff1.getString ());
    }
    Expr *t0_frequency = GetCellExpr(EV_IR_T0_FREQ);
    if ((return_value == true) && (t0_frequency != NULL) && (t0_user != NULL)) {
        return_value = RenameNamedExpression (t0_frequency, buff, EV_INST_FREQUENCY_EXPR_NAME);
        EV_String buff1;
        buff1.sprintf ("evConvertToFrequency(%s)", t0_user -> GetName (0, TRUE));
        t0_frequency -> Change (buff1.getString ());
    }
    Expr *hsio_refclk_period_expr = GetCellExpr (EV_IR_HSIO_REFCLK_PERIOD);
    if (hsio_refclk_period_expr != NULL) {
	return_value = RenameNamedExpression (hsio_refclk_period_expr, buff, EV_INST_HSIO_REFCLK_NAME);
    }
    Expr *hsio_m_n_subrate_expr = GetCellExpr (EV_IR_HSIO_M_N_SUBRATE);
    if (hsio_m_n_subrate_expr != NULL) {
	return_value = RenameNamedExpression (hsio_m_n_subrate_expr, buff, EV_INST_HSIO_M_N_SUBRATE_NAME);
    }
    Expr *hsio_ratio_period_expr = GetCellExpr (EV_IR_HSIO_T0_RATIO_PERIOD);
    if (hsio_ratio_period_expr != NULL) {
	return_value = RenameNamedExpression (hsio_ratio_period_expr, buff, EV_INST_HSIO_RATIO_PERIOD_NAME);
    }
    Expr *hsio_ratio_freq_expr = GetCellExpr (EV_IR_HSIO_T0_RATIO_FREQ);
    if (hsio_ratio_freq_expr != NULL) {
	return_value = RenameNamedExpression (hsio_ratio_freq_expr, buff, EV_INST_HSIO_RATIO_FREQ_NAME);
    }
    Expr *t0_actual_period_expr = GetCellExpr (EV_IR_T0_ACTUAL_PERIOD);
    if (t0_actual_period_expr != NULL) {
	return_value = RenameNamedExpression (t0_actual_period_expr, buff, EV_ACTUAL_INST_PERIOD_NAME);
    }
    Expr *t0_actual_freq_expr = GetCellExpr (EV_IR_T0_ACTUAL_FREQ);
    if (t0_actual_freq_expr != NULL) {
	return_value = RenameNamedExpression (t0_actual_freq_expr, buff, EV_ACTUAL_INST_FREQUENCY_NAME);
    }
    Expr *t0_error_period_expr = GetCellExpr (EV_IR_T0_ERROR_PERIOD);
    if (t0_error_period_expr != NULL) {
	return_value = RenameNamedExpression (t0_error_period_expr, buff, EV_INST_PERIOD_ERROR_NAME);
    }	
    Expr *t0_error_freq_expr = GetCellExpr (EV_IR_T0_ERROR_FREQ);
    if (t0_error_freq_expr != NULL) {
	return_value = RenameNamedExpression (t0_error_freq_expr, buff, EV_INST_FREQUENCY_ERROR_NAME);
    }
}


// ---------------------------------------------------------------------------

int EV_InstrumentRowData::
GetRowIndex () const
{
    return RowIndex;
}


// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
SetPrimaryPeriod (bool value)
{
    HsioData.SetPrimaryPeriod(value);
}


// ---------------------------------------------------------------------------

bool EV_InstrumentRowData::
GetPrimaryPeriod () const
{
    return HsioData.GetPrimaryPeriod();
}


// ---------------------------------------------------------------------------

const EV_DigitalBase *EV_InstrumentRowData::
GetParent () const
{
    if (Parent.dref() == NULL)
        throw runtime_error ("EV_InstrumentRowData::GetParent () null parent pointer");
    return (Parent.dref ());
}


//----------------------------------------------------------------------------
bool EV_InstrumentRowData::FindTagName(const char *tag)
{
    bool found = false;
    int numInstrs = 0;
    EV_DigitalBase *parent = Parent.dref();
    if (parent) {
        ev_type type = parent->GetType();
        if (type == EV_PAT_SETUP) {
            EVO_PatSetup *psetup = parent->GetPatSetup();
            if (psetup) 
            {
                numInstrs = psetup->GetNumInstrumentRows();
                for (int i = 0; i < numInstrs && !found; i++) {
                    const char *tagName = psetup->GetInstrumentRowCell(i, EV_IR_TAG);
                    if (tagName && strcmp(tagName, tag) == 0) 
                        found = true;
                }
            }
        }
    }
    return found;
}

// ---------------------------------------------------------------------------
char *EV_InstrumentRowData::
GetUniqueTagName(const char *startTagName) 
{
    char tempStr[40];
    char *tag = new char[40];
    int row_index = GetRowIndex();
    int counter = 0;

    if (startTagName && *startTagName != '\0') {
        strcpy(tempStr, startTagName);
    } else {
        sprintf(tempStr, "Row%d", row_index);
    }
    strcpy(tag, tempStr);

    bool found = true;
    while (found) {
        found = FindTagName(tag);
        if (found)
            snprintf(tag, 40, "%s_%d", tempStr, counter++);
    } 
    return tag;
}
// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
SetTagName( const char *name )
{
    char *defaultTagName = GetUniqueTagName(name);
    TagName.strcpy(defaultTagName, BASE_SHARED_SHMINFO);
    delete []defaultTagName;
}

// ---------------------------------------------------------------------------

bool EV_InstrumentRowData::
SetCell (EV_IR_DataFields cell, const char *string)
{
    bool ret = false;
    if (string != NULL) {
	switch (cell) {
        case EV_IR_TAG:
            SetTagName(string);
            ret = true;
            break;
	    case EV_IR_T0_USER: {
		Expr *ee = GetCellExpr (cell);
		if (ee != NULL) {
		    // If user sets cuts the T0_USER expression, it needs to be set to system default value
		    if (*string == '\0') {
			ee -> Change ("0S"); // default value
			ee -> SetStatusFlag (SYSTEM_DEFAULTED_VALUE); // mark the expression set to default value, so it does not get saved
		    } // if (*string == '\0')
		    else {
			ee -> Change (string); // change to the user string
		    } // else part of if (*string == '\0')
		    ret = true;
		} // if (ee != NULL)
		break;
	    } // case EV_IR_T0_USER:
	    case EV_IR_PINS:
	    case EV_IR_T0_FREQ:
	    case EV_IR_T0_PERIOD:
	    case EV_IR_HSIO_REFCLK_PERIOD:
	    case EV_IR_HSIO_M_N_SUBRATE:
	    case EV_IR_HSIO_T0_RATIO_FREQ:
	    case EV_IR_HSIO_T0_RATIO_PERIOD:
	    case EV_IR_T0_ACTUAL_FREQ:
	    case EV_IR_T0_ACTUAL_PERIOD:
	    case EV_IR_T0_ERROR_FREQ:
	    case EV_IR_T0_ERROR_PERIOD: {
		Expr *ee = GetCellExpr (cell);
		if (ee != NULL) {
		    ee -> Change (string);
		    ret = true;
		}
		break;
	    }
	    default:
		ret = false;
		break;
	} // switch (cell)
    } // if (string != NULL)
    return ret;
}


// ---------------------------------------------------------------------------

bool EV_InstrumentRowData::
SetCell (EV_IR_DataFields cell, bool value)
{
    bool ret = false;
    switch (cell) {
	case EV_IR_PRIMARY: HsioData.SetPrimaryPeriod (value); ret = true; break;
	default: break;
    }
    return ret;
}


// ---------------------------------------------------------------------------

const char *EV_InstrumentRowData::
GetCell (EV_IR_DataFields cell) const
{
    const char *ret = NULL;
    switch (cell) {
        case EV_IR_TAG:
            ret = GetTagName();
            break;
        case EV_IR_CLKTYPE:
            ret = GetClkType();
            break;
    	case EV_IR_PINS:
    	case EV_IR_T0_USER:
    	case EV_IR_T0_FREQ:
        case EV_IR_T0_PERIOD:
        case EV_IR_HSIO_REFCLK_PERIOD:
        case EV_IR_HSIO_M_N_SUBRATE:
        case EV_IR_HSIO_T0_RATIO_FREQ:
        case EV_IR_HSIO_T0_RATIO_PERIOD:
        case EV_IR_T0_ACTUAL_FREQ:
        case EV_IR_T0_ACTUAL_PERIOD:
        case EV_IR_T0_ERROR_FREQ:
        case EV_IR_T0_ERROR_PERIOD:
	{
	    const Expr *ee = GetCellExpr (cell);
	    if (ee != NULL)
		ret = ee->GetString();
	    break;
	}
    	default:
    	    break;
    }
    return ret;
}


// ---------------------------------------------------------------------------

bool EV_InstrumentRowData::
GetCellBool (EV_IR_DataFields cell) const
{
    bool ret = false;
    switch (cell) {
	case EV_IR_PRIMARY: ret = HsioData.GetPrimaryPeriod(); break;
	default: break;
    }
    return ret;
}


// ---------------------------------------------------------------------------

Expr *EV_InstrumentRowData::
GetCellExpr (EV_IR_DataFields cell)
{
   Expr *ret = NULL;
    switch (cell) {
    	case EV_IR_PINS:
	    ret = Pins.dref();
    	    break;
    	case EV_IR_T0_USER:
	    ret = T0UserExpr.dref();
    	    break;
    	case EV_IR_T0_FREQ:
	    ret = T0FrequencyExpr.dref();
    	    break;
    	case EV_IR_T0_PERIOD:
	    ret = T0PeriodExpr.dref();
    	    break;
        case EV_IR_HSIO_REFCLK_PERIOD:
        case EV_IR_HSIO_M_N_SUBRATE:
        case EV_IR_HSIO_T0_RATIO_FREQ:
        case EV_IR_HSIO_T0_RATIO_PERIOD:
    	case EV_IR_T0_ACTUAL_FREQ:
    	case EV_IR_T0_ACTUAL_PERIOD:
    	case EV_IR_T0_ERROR_FREQ:
    	case EV_IR_T0_ERROR_PERIOD:
	    ret = HsioData.GetCellExpr (cell);
    	    break;
    	default:
    	    break;
    }
    return ret;
}


// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
SetCellExpr (EV_IR_DataFields cell, const Expr *ee)
{
    HsioData.SetCellExpr (cell, ee);
}


// ---------------------------------------------------------------------------

const Expr *EV_InstrumentRowData::
GetCellExpr (EV_IR_DataFields cell) const
{
    EV_InstrumentRowData *non_const_this = (EV_InstrumentRowData *) this;
    const Expr *ret = non_const_this->GetCellExpr (cell);
    return ret;
}


// ---------------------------------------------------------------------------

void EV_InstrumentRowData::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sDebugDump of EV_InstrumentRowData %s\n", EV_NS(Indent (indent)), EV_NS(Id ()));
    fprintf (fout, "%sRowIndex = %d\n", EV_NS(Indent (indent + 1)), GetRowIndex ());
    fprintf (fout, "%sTagName  = %s\n", EV_NS(Indent (indent + 1)), GetTagName());

    const Expr *ee = GetCellExpr (EV_IR_PINS);
    fprintf (fout, "%sPins = %s\n", EV_NS(Indent (indent + 1)), ((ee != NULL) ? ee -> Id () : "Invalid"));

    const Expr *user_value_ee = GetCellExpr (EV_IR_T0_USER);
    if (user_value_ee != NULL)
	fprintf (fout, "%sT0UserExpr = %s, RTV: %s, %s\n", EV_NS(Indent (indent + 1)), 
		 user_value_ee -> Id (),
		 user_value_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 user_value_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sT0UserExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    const Expr *t0_in_period_ee = GetCellExpr (EV_IR_T0_PERIOD);
    if (t0_in_period_ee)
	fprintf (fout, "%sT0PeriodExpr = %s, RTV: %s, %s\n", EV_NS(Indent (indent + 1)), 
		 t0_in_period_ee -> Id (),
		 t0_in_period_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 t0_in_period_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sT0PeriodExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    const Expr *t0_in_frequency_ee = GetCellExpr (EV_IR_T0_FREQ);
    if (t0_in_frequency_ee)
	fprintf (fout, "%sT0FrequencyExpr = %s, RTV: %s, %s\n", EV_NS(Indent (indent + 1)), 
		 t0_in_frequency_ee -> Id (),
		 t0_in_frequency_ee -> IsRunTimeVariant (FALSE) ? "true" : "false",
		 t0_in_frequency_ee -> IsRunTimeVariant (TRUE) ? "true" : "false");
    else
	fprintf (fout, "%sT0FrequencyExpr = Invalid\n", EV_NS(BaseSharedObject::Indent (indent)));

    fprintf (fout, "%sHsioData:\n", EV_NS(Indent (indent + 1)));
    HsioData.DebugDump (fout, (indent + 2));
}
// ---------------------------------------------------------------------------

Expr *EV_InstrumentRowData::
CreateNamedExpression (const char *name1, const char *name2) const
{
    Expr *return_value = 0;
    const EV_DigitalBase *parent = GetParent();
    if (parent && name1 && name2) {
        const SharedString *Name1SStr = EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), name1);
        const SharedString *Name2SStr = EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), name2);
        return_value = new (BASE_SHARED_SHMINFO) Expr(*parent, Name1SStr, Name2SStr);
    }
    else // create unnamed expression
        return_value = new (BASE_SHARED_SHMINFO) Expr();

    return return_value;
}

// ---------------------------------------------------------------------------

bool EV_InstrumentRowData::
RenameNamedExpression (Expr *expr, const char *name1, const char *name2) const
{
    const EV_DigitalBase *parent = GetParent();
    if (parent && expr && name1 && name2) {
        const SharedString *Name1SStr = EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), name1);
        const SharedString *Name2SStr = EV_CURTP->GetSharedStringTable().Submit(parent->GetType(), name2);
        expr->ReName(*parent, Name1SStr, Name2SStr);
        return true;
    }

    return false;
}


// ---------------------------------------------------------------------------
// Definition for class EV_SyncTimeSetData
// ---------------------------------------------------------------------------
#define EV_NEW_SYNC_TIMESET_NAME "SyncTr"

EV_SyncTimeSetData::
EV_SyncTimeSetData (const EV_Clocking *parent) :
    BaseSharedObject (),
    Parent (*parent),
    SyncTimeSetName (EV_NEW_SYNC_TIMESET_NAME, BASE_SHARED_SHMINFO),
    A0UserExpr (),
    A0PeriodExpr (),
    A0FrequencyExpr (),
    A0Data ()
{
    GenLocalExpr ();
}

EV_SyncTimeSetData::
~EV_SyncTimeSetData ()
{
    const char *sync_timeset_name = SyncTimeSetName.dref ();
    if (sync_timeset_name != NULL) {
	SyncTimeSetName.free ();
	SyncTimeSetName.SetNull ();
    }
    Expr *user_value_ee = A0UserExpr.dref ();
    if (user_value_ee != NULL) {
	delete user_value_ee;
	A0UserExpr.Zap ();
    }
    Expr *a0_in_period_ee = A0PeriodExpr.dref ();
    if (a0_in_period_ee != NULL) {
	delete a0_in_period_ee;
	A0PeriodExpr.Zap ();
    }
    Expr *a0_in_frequency_ee = A0FrequencyExpr.dref ();
    if (a0_in_frequency_ee != NULL) {
	delete a0_in_frequency_ee;
	A0FrequencyExpr.Zap ();
    }
    A0Data.Zap ();
    Parent.Zap ();
}

EV_SyncTimeSetData::
EV_SyncTimeSetData (const EV_SyncTimeSetData &other, const EV_Clocking *parent) :
    BaseSharedObject (),
    Parent (*parent),
    SyncTimeSetName (other.SyncTimeSetName, BASE_SHARED_SHMINFO), // does create new string using strcpy
    A0UserExpr (),
    A0PeriodExpr (),
    A0FrequencyExpr (),
    A0Data (other.A0Data)
{
    GenLocalExpr ();
    SetA0UserExpr (other.GetA0UserString ());
}

EV_SyncTimeSetData& EV_SyncTimeSetData::
operator= (const EV_SyncTimeSetData &other)
{
    // Do not copy the parent pointer. Only the constructor sets the parent.
    // Parent = other.Parent;
    SyncTimeSetName.strcpy (other.SyncTimeSetName.dref (), BASE_SHARED_SHMINFO);
    SetA0UserExpr (other.GetA0UserString ());
    A0Data = other.A0Data;
    return (*this);
}

EV_Clocking *EV_SyncTimeSetData::
GetClocking ()
{
    if (Parent.dref() == NULL)
        throw runtime_error ("EV_SyncTimeSetData::GetClocking () null parent pointer");
    return (Parent.dref ());
}

void EV_SyncTimeSetData::
GenLocalExpr ()
{
    Expr *a0_user = A0UserExpr.dref ();
    if (a0_user == NULL) {
	const EV_Clocking *ClockingPtr = GetClocking ();
	if (ClockingPtr != NULL) {
	    a0_user = ClockingPtr -> CreateNamedExpression (SyncTimeSetName.dref (), EV_A0_USER_EXPR_NAME);
	    if (a0_user != NULL) {
		a0_user -> FixType (EXPR_ANY_REAL);
		A0UserExpr = *a0_user;
	    }
	}
    }
    Expr *a0_period = A0PeriodExpr.dref ();
    if ((a0_period == NULL) && (a0_user != NULL)) {
	const EV_Clocking *ClockingPtr = GetClocking ();
	if (ClockingPtr != NULL) {
	    a0_period = ClockingPtr -> CreateNamedExpression (SyncTimeSetName.dref (), EV_A0_PERIOD_EXPR_NAME);
	    if (a0_period != NULL) {
		a0_period -> FixType (ExprType("S"));
		EV_String buff;
		buff.sprintf ("evConvertToPeriod(%s)", a0_user -> GetName (0, TRUE));
		a0_period -> Change (buff.getString ());
		A0PeriodExpr = *a0_period;
	    }
	}
    }
    Expr *a0_frequency = A0FrequencyExpr.dref ();
    if ((a0_frequency == NULL) && (a0_user != NULL)) {
	const EV_Clocking *ClockingPtr = GetClocking ();
	if (ClockingPtr != NULL) {
	    a0_frequency = ClockingPtr -> CreateNamedExpression (SyncTimeSetName.dref (), EV_A0_FREQUENCY_EXPR_NAME);
	    if (a0_frequency != NULL) {
		a0_frequency -> FixType (ExprType("Hz"));
		EV_String buff;
		buff.sprintf ("evConvertToFrequency(%s)", a0_user -> GetName (0, TRUE));
		a0_frequency -> Change (buff.getString ());
		A0FrequencyExpr = *a0_frequency;
	    }
	}
    }
}

void EV_SyncTimeSetData::
SetSyncTimeSetName (const char *sync_ts_name)
{
    SyncTimeSetName.strcpy (sync_ts_name, BASE_SHARED_SHMINFO);
}

const char *EV_SyncTimeSetData::
GetSyncTimeSetName () const
{
    return SyncTimeSetName.dref ();
}

void EV_SyncTimeSetData::
SetA0UserExpr (const char *str)
{
    Expr *user_value_ee = A0UserExpr.dref ();
    if (user_value_ee != NULL) {
	user_value_ee -> Change (str);
    }
}

const char *EV_SyncTimeSetData::
GetA0UserString () const
{
    const char *return_value = NULL;
    const Expr *user_value_ee = A0UserExpr.dref ();
    if (user_value_ee != NULL) {
	return_value = user_value_ee -> GetString ();
    }
    return (return_value);
}

Expr *EV_SyncTimeSetData::
GetA0UserExpr () const
{
    return A0UserExpr.dref ();
}

Expr *EV_SyncTimeSetData::
GetA0PeriodExpr () const
{
    return A0PeriodExpr.dref ();
}

Expr *EV_SyncTimeSetData::
GetA0FrequencyExpr () const
{
    return A0FrequencyExpr.dref ();
}

void EV_SyncTimeSetData::
SetA0PrimaryPeriod (bool pp)
{
    A0Data.SetPrimaryPeriod (pp);
}

bool EV_SyncTimeSetData::
GetA0PrimaryPeriod () const
{
    return A0Data.GetPrimaryPeriod ();
}

void EV_SyncTimeSetData::
SetA0ActualPeriodExpr (const Expr *ee)
{
    A0Data.SetActualPeriodExpr (ee);
}

Expr *EV_SyncTimeSetData::
GetA0ActualPeriodExpr () const
{
    return A0Data.GetActualPeriodExpr ();
}

void EV_SyncTimeSetData::
SetA0ErrorPeriodExpr (const Expr *ee)
{
    A0Data.SetErrorPeriodExpr (ee);
}

Expr *EV_SyncTimeSetData::
GetA0ErrorPeriodExpr () const
{
    return A0Data.GetErrorPeriodExpr ();
}

void EV_SyncTimeSetData::
SetA0ActualFreqExpr (const Expr *ee)
{
    A0Data.SetActualFreqExpr (ee);
}

Expr *EV_SyncTimeSetData::
GetA0ActualFreqExpr () const
{
    return A0Data.GetActualFreqExpr ();
}

void EV_SyncTimeSetData::
SetA0ErrorFreqExpr (const Expr *ee)
{
    A0Data.SetErrorFreqExpr (ee);
}

Expr *EV_SyncTimeSetData::
GetA0ErrorFreqExpr () const
{
    return A0Data.GetErrorFreqExpr ();
}

void EV_SyncTimeSetData::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sDebugDump of EV_SyncTimeSetData %s\n", EV_NS(Indent (indent)), EV_NS(Id ()));
    const char *sync_timeset_name = GetSyncTimeSetName ();
    fprintf (fout, "%sGetSyncTimeSetName () = %p (%s)\n", EV_NS(Indent (indent + 1)), sync_timeset_name, ((sync_timeset_name != NULL) ? sync_timeset_name : "Invalid"));
    Expr *user_value_ee = A0UserExpr.dref ();
    fprintf (fout, "%sA0UserExpr = %s\n", EV_NS(Indent (indent + 1)), ((user_value_ee != NULL) ? user_value_ee -> Id () : "Invalid"));
    Expr *a0_in_period_ee = A0PeriodExpr.dref ();
    fprintf (fout, "%sA0PeriodExpr = %s\n", EV_NS(Indent (indent + 1)), ((a0_in_period_ee != NULL) ? a0_in_period_ee -> Id () : "Invalid"));
    Expr *a0_in_frequency_ee = A0FrequencyExpr.dref ();
    fprintf (fout, "%sA0FrequencyExpr = %s\n", EV_NS(Indent (indent + 1)), ((a0_in_frequency_ee != NULL) ? a0_in_frequency_ee -> Id () : "Invalid"));
    fprintf (fout, "%sA0:\n", EV_NS(Indent (indent + 1)));
    A0Data.DebugDump (fout, (indent + 2));
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Definition for class EV_Clocking
// ---------------------------------------------------------------------------

EV_Clocking::
EV_Clocking (const EVO_PatSetup *parent) :
    BaseSharedObject (),
    Parent (*parent),
    AutoComputeBasePeriod (false),
    BasePeriodMode (EVs_PeriodAddrMode),
    ActualBasePeriod (),
    ResolvedBasePeriod (),
    BasePeriodParamIndex (-1),
    DisplayModePeriod (false),
    TimeSetDataArray (BASE_SHARED_SHMINFO, 4),
    InstrumentRowDataArray (BASE_SHARED_SHMINFO, 4),
    SyncTimeSetDataArray (BASE_SHARED_SHMINFO, 4),
    SliceInfo(BASE_SHARED_SHMINFO),
    SliceIndex(BASE_SHARED_SHMINFO),
    SliceRatio(BASE_SHARED_SHMINFO),
    SlicePinLookup(BASE_SHARED_SHMINFO, -1),
    RefSliceIndex(0)
{
    // resolve/create the BasePeriod and other expressions
    // NOTE: The two following routines need to be called in this particular order as they cross-reference the same base variable.
    CreateBasePeriodParam ();
    ResolvePeriodExprs ();
    ConfigActualBase (BasePeriodMode, TRUE);
}

// ---------------------------------------------------------------------------

EV_Clocking::
EV_Clocking (const EV_Clocking &other, const EVO_PatSetup *parent) :
    BaseSharedObject (),
    Parent (*parent),
    AutoComputeBasePeriod (other.AutoComputeBasePeriod),
    BasePeriodMode (other.BasePeriodMode),
    ActualBasePeriod (),
    ResolvedBasePeriod (),
    BasePeriodParamIndex (-1),
    DisplayModePeriod (other.DisplayModePeriod),
    TimeSetDataArray (BASE_SHARED_SHMINFO, 4),
    InstrumentRowDataArray (BASE_SHARED_SHMINFO, 4),
    SyncTimeSetDataArray (BASE_SHARED_SHMINFO, 4),
    SliceInfo(BASE_SHARED_SHMINFO),
    SliceIndex(BASE_SHARED_SHMINFO),
    SliceRatio(BASE_SHARED_SHMINFO),
    SlicePinLookup(BASE_SHARED_SHMINFO, -1),
    RefSliceIndex(0)
{
    // Call the assignement operator (as its does the same thing)
    (*this) = other;
}

// ---------------------------------------------------------------------------
EV_Clocking &EV_Clocking::
operator= (const EV_Clocking &other)
{
    // Step 0: copy the simple variables
    AutoComputeBasePeriod = other.AutoComputeBasePeriod;
    BasePeriodMode = other.BasePeriodMode;
    DisplayModePeriod = other.DisplayModePeriod;

    // Before updating TimeSet/InstrumentRow/SyncTimeSet, clear/release existing elements
    ZapArrays();

    // Step 1: copy the TimeSet objects
     int num_other_timesets = other.GetNumWaveformRefs ();
     TimeSetDataArray.PreSize (num_other_timesets);
     for (int other_ts_index = 0; other_ts_index < num_other_timesets; other_ts_index++) {
 	EV_TimeSetData *OtherTSDataPtr = other.GetTimeSetData (other_ts_index);
 	if (OtherTSDataPtr != NULL) {
 	    EV_TimeSetData *TSDataPtr = GetTimeSetData (other_ts_index, TRUE);
 	    *TSDataPtr = *OtherTSDataPtr;
 	}
    }

    // Step 2: copy the InstrumentRow objects
    int numInstrRows = other.GetNumInstrumentRows();
    InstrumentRowDataArray.PreSize(numInstrRows);
    for (int idx = 0; idx < numInstrRows; ++idx) {
        EV_InstrumentRowData *rowData = other.GetInstrumentRowData(idx);
        if (rowData)
            CreateInstrumentRowData(idx, rowData);
    }

    // Step 3: copy the Sync TimeSet objects
    int numSyncTimeSets = other.NumSyncTimeSets ();
    SyncTimeSetDataArray.PreSize(numSyncTimeSets);
    for (int idx = 0; idx < numSyncTimeSets; ++idx) {
        EV_SyncTimeSetData *syncData = other.GetSyncTimeSetData(idx);
        if (syncData)
            CreateSyncTimeSetData(idx, syncData);
    }

    // Step 4: now resolve/create the BasePeriod and other expressions
    SliceInfo.Zap();
    SliceIndex.Zap();
    SliceRatio.Zap();
    RefSliceIndex = 0;
    // NOTE: The two following routines need to be called in this particular order as they cross-reference the same base variable.
    CreateBasePeriodParam ();
    ResolvePeriodExprs ();
    ConfigActualBase (BasePeriodMode, TRUE);
    return (*this);
}

// ---------------------------------------------------------------------------
EV_Clocking::
~EV_Clocking ()
{
    AutoComputeBasePeriod = false;
    BasePeriodMode = EVs_PeriodAddrMode;
    // Unregister ActualBasePeriod, ResolvedBasePeriod pointer (not known at this time, where its submitted)
    Expr *ee = ActualBasePeriod.dref ();
    if (ee != NULL) {
        delete ee;
        ActualBasePeriod.Zap ();
    }
    ee = ResolvedBasePeriod.dref ();
    if (ee != NULL) {
        delete ee;
        ResolvedBasePeriod.Zap ();
    }
    EV_BasePeriodSpec::RemoveParam(BasePeriodParamIndex);
    BasePeriodParamIndex = -1;
    DisplayModePeriod = false;
    ZapArrays();
    Parent.Zap ();
}

// ---------------------------------------------------------------------------
void EV_Clocking::ZapArrays()
{
    for (int idx = GetNumWaveformRefs() - 1; idx >= 0; --idx)
	delete TimeSetDataArray[idx].dref();
    TimeSetDataArray.Zap();

    for (int idx = GetNumInstrumentRows() - 1; idx >= 0; --idx)
	delete InstrumentRowDataArray[idx].dref();
    InstrumentRowDataArray.Zap();

    for (int idx = NumSyncTimeSets() - 1; idx >= 0; --idx)
	delete  SyncTimeSetDataArray[idx].dref();
    SyncTimeSetDataArray.Zap();
}

// ---------------------------------------------------------------------------

EVO_PatSetup *EV_Clocking::
GetParent () const
{
    if (Parent.dref() == NULL)
        throw runtime_error ("EV_Clocking::GetParent() - null parent pointer");
    return (Parent.dref ());
}

// ---------------------------------------------------------------------------
// By default change to AutoComputeBasePeriod should recompute BasePeriod expression
// One can decide not to do that, but passing skip_update = true.
// ---------------------------------------------------------------------------

void EV_Clocking::
SetAutoComputeBasePeriod (bool val, bool skip_update)
{
    if (AutoComputeBasePeriod != val) {
        if ((val == true) && (AutoComputeBasePeriod == false)) {
            ClearAllPrimaryPeriods ();
        } // if ((val == true) && (AutoComputeBasePeriod == false))
        AutoComputeBasePeriod = val;
        if (skip_update == false) {
            ConfigActualBase ((AutoComputeBasePeriod == true) ? EVs_AutoConfigMode : (HasAnyPrimaryPeriodDefined () ? EVs_PrimaryPerMode : EVs_PeriodAddrMode), TRUE);
        } // if (skip_update == false)
    } // if (AutoComputeBasePeriod != val)
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
GetAutoComputeBasePeriod () const
{
    return (AutoComputeBasePeriod);
}

// ---------------------------------------------------------------------------

void EV_Clocking::
SetDisplayMode (bool freq_or_period)
{
    if (DisplayModePeriod != freq_or_period) {
        DisplayModePeriod = freq_or_period;
        // If change in display selection needs something else to happen, code it here
        // PENDING.
    }
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
IsDisplayModeFreq () const
{
    return ((DisplayModePeriod == false) ? true : false);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
IsDisplayModePeriod () const
{
    return ((DisplayModePeriod == true) ? true : false);
}

// returns the number of WaveformRefs in the Clocking object
int EV_Clocking::GetNumWaveformRefs () const 
{
    return (TimeSetDataArray.LargestDefined () + 1);
}

// ---------------------------------------------------------------------------

EV_TimeSetData *EV_Clocking::
GetTimeSetData (int ts_index, bool CreateIfNotFound) const
{
    EV_TimeSetData *return_value = NULL;
    if (ts_index >= 0) {
	int ts_data_array_size = TimeSetDataArray.GetSize ();
	if (ts_index < ts_data_array_size) {
	    return_value = TimeSetDataArray[ts_index].dref ();
	}
	if ((return_value == NULL) && (CreateIfNotFound == true)) {
	    EV_Clocking *non_const_this = (EV_Clocking *) this;
	    // Create new EV_TimeSetData for the ts_index
	    return_value = new (BASE_SHARED_SHMINFO) EV_TimeSetData (this);
	    non_const_this -> TimeSetDataArray[ts_index] = *return_value;
	}
    }
    return (return_value);
}

int EV_Clocking::
GetWaveformRefIndex (const char *wf_name_arg) const
{
    int rval = -1;
    int num_wfrefs = GetNumWaveformRefs ();
    for (int wf_index = 0; wf_index < num_wfrefs; wf_index++) {
	EV_TimeSetData *TSDataPtr = GetTimeSetData (wf_index);
        const char *wf_name = TSDataPtr->GetWaveformRef();
        if (wf_name_arg && wf_name && (strcmp(wf_name_arg, wf_name)) == 0)
        {
            rval = wf_index;
            break;
	}
    }
    return rval;
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
AddWaveformRef (const char *wf_name)
{
    bool rval = false;
    if (GetWaveformRefIndex(wf_name) == -1)
    {
        SetWaveformRef(GetNumWaveformRefs(), wf_name);
        rval = true;
    }
    return (rval);
}

bool EV_Clocking::
InsertWaveformRef (int wf_index)
{
    TimeSetDataArray.Skootch (wf_index);
    return true;
}


// ---------------------------------------------------------------------------

bool EV_Clocking::
RemoveWaveformRef (int wf_index, bool doSqueeze)
{
    bool return_value = false;
    int num_timesets = GetNumWaveformRefs ();
    if ((wf_index >= 0) && (wf_index < num_timesets)) {
        return_value = true;

        EV_TimeSetData *TSDataPtr = GetTimeSetData (wf_index);
        if (TSDataPtr)
	    delete TSDataPtr;

	if ( doSqueeze == true )
            TimeSetDataArray.Squeeze (wf_index);
	else
            TimeSetDataArray[wf_index].SetNull();
	// Check whether there are any instrument rows with PP defined
	if (HasInstTSPrimaryPeriodDefined () == true) {
	    // Any Change in non-instrument PP parameter would need recomputation of instrument Ratio expressions
	    ResolvePeriodExprs ();
	} // if (HasInstTSPrimaryPeriodDefined () == true)
	// Removal of a TimeSet object may affect the base period computation
	EVs_BasePeriodModes base_per_mode = HasAnyPrimaryPeriodDefined() ? EVs_PrimaryPerMode : ((BasePeriodMode == EVs_PrimaryPerMode) ? EVs_PeriodAddrMode : BasePeriodMode);
	ConfigActualBase (base_per_mode, TRUE);
        if (doSqueeze)
            ((EVO_PatSetup *)GetParent())->NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, wf_index, RowRemoved);
    }
    return (return_value);
}


const char *EV_Clocking::
GetWaveformRef (int wf_index)          // PAR UDIG get the waveform table reference 
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset ? timeset->GetWaveformRef() : NULL);
}

const char *EV_Clocking::
GetWaveformTable (int wf_index, int table_index) const // the cycle format at location specified
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset ? timeset->GetWaveformTable (table_index) : NULL);
}

const char *EV_Clocking::
GetWaveformTableByPin (int wf_index, EV_Pgid pin) const // the cycle format at location specified
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset ? timeset->GetWaveformTableByPin (pin) : NULL);
}

const char *EV_Clocking::
GetWaveformTableByClock (int wf_index, Clock clock) const // the cycle format at location specified
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    const UNO_WaveformTable *wf_set = timeset ? timeset->GetWaveformTablePtrForClock (clock) : NULL;
    return (wf_set ? wf_set->GetName() : NULL);
}
// ---------------------------------------------------------------------------

const char *EV_Clocking::
GetLastWaveformTable (int wf_index) const // returns the cycle format pointer at location specified
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    UNO_WaveformTable *wf_set = timeset ? timeset->GetLastWaveformTablePtr() : NULL;
    return (wf_set ? wf_set->GetName() : NULL);
}

// returns the cycle format pointer at location specified
const UNO_WaveformTable *EV_Clocking::
GetWaveformTablePtr (int wf_index, int table_index) const 
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset ? timeset->GetWaveformTablePtr (table_index) : NULL);
}

// returns the cycle format pointer containing the definition for the given pin
const UNO_WaveformTable *EV_Clocking::
GetWaveformTablePtr (int wf_index, EV_Pgid pin) const
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
     return (timeset ? timeset->GetWaveformTablePtr (pin) : NULL);
}

bool EV_Clocking::
SetWaveformTable (int wf_index, int table_index, const char *wf_table_name) // insert a place holder for a waveform table at table_index on row wf_index
{
    bool rval = false;
    const char *old_last = GetLastWaveformTable(wf_index);
    EV_TimeSetData *timeset = GetTimeSetData(wf_index, true);
    if (timeset)
        rval = timeset->SetWaveformTable(table_index, wf_table_name);

    ResolvePeriodExprs ();
    return rval;
}

bool EV_Clocking::
AddDefaultWaveformTable(int wf_index)
{
    bool rval = false;
    EV_TimeSetData *timeset = GetTimeSetData(wf_index, true);
    if (timeset)
        rval = timeset->AddDefaultWaveformTable();
    return rval;
}

void EV_Clocking::
InsertWaveformTable (int wf_index, int table_index) // insert a place holder for a waveform table at table_index on row wf_index
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index, true);
    if (timeset)
        timeset->InsertWaveformTable(table_index);
}

bool EV_Clocking::
RemoveWaveformTable (int wf_index, int table_index, bool doSqueeze) // remove the waveform table at table_index on row wf_index
{
    bool rval = true;
    UNO_WaveformTable *wfset = const_cast<UNO_WaveformTable *>(GetWaveformTablePtr (wf_index, table_index));
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    rval = timeset ? timeset->RemoveWaveformTable(table_index, doSqueeze) : false;
    // see if the last waveform table has changed, if so we need to resolve the period expressions
    if (rval)
    {
        ResolvePeriodExprs ();

	EVO_PatSetup *parent = GetParent();
	if (parent)
            parent->NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, wf_index, RowAdded);
    }
    return rval;
}

bool EV_Clocking::
RemoveWaveformTable (UNO_WaveformTable *wfset)
{
    bool rval = false;
    for (int ii = 0; ii < GetNumWaveformRefs(); ii++)
    {
        EV_TimeSetData *timeset = GetTimeSetData(ii);
        bool removed = timeset ? timeset->RemoveWaveformTable (wfset) : false;
        if (removed)
        {
            ResolvePeriodExprs ();
            rval = true;

            EVO_PatSetup *parent = GetParent();
            if (parent)
                parent->NotifyTestOfChange(PSETUP_TIMESET_TABLE_CHANGED, ii, RowAdded);
        }
    }
    return rval;
}

// returns the number of cycle formats (-1 is all wf_indexs)
int EV_Clocking::
GetNumWaveformTables (int wf_index) const  
{
    int rval = 0;
    if (wf_index == -1)
    {
        for (int ii = 0; ii < GetNumWaveformRefs(); ii++)
        {
            EV_TimeSetData *timeset = GetTimeSetData(ii);
            if (timeset)
                rval += timeset->GetNumWaveformTables();
        }
        return rval;
    }
    else
    {
        EV_TimeSetData *timeset = GetTimeSetData(wf_index);
        return (timeset ? timeset->GetNumWaveformTables() : -1);
    }
}

const EV_WFTNameId EV_Clocking::
GetWaveformRefNameID (int wf_index) const
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset ? timeset->GetWaveformRefNameID() : EV_WFTNameId());
}

// search for the index containing the WFTRef
int EV_Clocking::
GetWaveformIndex (EV_WFTNameId id) const
{
    int rval = -1;
    for (int ii = 0; ii < GetNumWaveformRefs(); ii++)
    {
        if (id == GetWaveformRefNameID (ii))
        {
            rval = ii;
            break;
        }
    }
    return rval;
}

void EV_Clocking::
SetWaveformRef (int wf_index, const char *wf_name)  // set the WaveformTableNameID for this zipper wf_index
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index, true);
    if (timeset)
        timeset->SetWaveformRef (wf_name);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
SetDisableCompression (int wf_index, bool mode)
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index, true);
    if (timeset)
        return timeset -> SetDisableCompression(mode);
    return false;
}

bool EV_Clocking::
GetDisableCompression (int wf_index) const
{
    EV_TimeSetData *timeset = GetTimeSetData(wf_index);
    return (timeset != NULL) ? timeset -> GetDisableCompression() : false;
}

void EV_Clocking::
SetClockPrimaryPeriod (Clock clock, int ts_index, bool PP)
{
    int num_timesets = GetNumWaveformRefs ();
    if ((ts_index >= 0) && (ts_index < num_timesets)) {
	EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
	if ((TSDataPtr != NULL) && (TSDataPtr -> GetClockPrimaryPeriod (clock) != PP)) {
	    TSDataPtr -> SetClockPrimaryPeriod (clock, PP);
	    // Check whether there are any instrument rows with PP defined
	    if (HasInstTSPrimaryPeriodDefined () == true) {
		// Any Change in non-instrument PP parameter would need recomputation of instrument Ratio expressions
		ResolvePeriodExprs ();
	    } // if (HasInstTSPrimaryPeriodDefined () == true)
	    if (PP == true) {
		// Reset the BasePeriod (if was set)
		SetAutoComputeBasePeriod (false, true);
		ConfigActualBase (EVs_PrimaryPerMode);
	    }
	    else {
		// Check whether there are any other Primary Period specific
		// If yes, compute the new BasePeriod using remaining Primary Period
		// else compute the new BasePeriod using AutoComputeBasePeriod.
		bool any_more_pp_defined = HasAnyPrimaryPeriodDefined ();
		ConfigActualBase ((any_more_pp_defined == true) ? EVs_PrimaryPerMode : EVs_PeriodAddrMode);
	    }
	}
    }
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
GetClockPrimaryPeriod (Clock clock, int ts_index) const
{
    bool return_value = false;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetClockPrimaryPeriod (clock);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
SetClockUserString (Clock clock, int ts_index, const char *user_value)
{
    bool rval = false;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    // Note: This API can only be used to modify the value of a clock that already has a value.
    // If none of the waveform tables for this WFTRef has the clock programmed, then do nothing.
    UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? const_cast<UNO_WaveformTable *>(TSDataPtr -> GetWaveformTablePtrForClock (clock)) : NULL;

    if (wfPtr)
        rval = wfPtr->SetPeriodValue(clock, user_value);
    return rval;
}

// ---------------------------------------------------------------------------

const char *EV_Clocking::
GetClockUserString (Clock clock, int ts_index) const
{
    const char *rval = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    const UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? TSDataPtr -> GetWaveformTablePtrForClock (clock) : NULL;
    if (wfPtr)
        rval = wfPtr->GetPeriodExprString(clock, UNO_WaveformTable::PeriodInfo::Base);
    return rval;
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetClockUserExpr (Clock clock, int ts_index) const
{
    const Expr* rval = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    const UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? TSDataPtr -> GetWaveformTablePtrForClock(clock) : NULL;
    if (wfPtr)
        rval = wfPtr->GetPeriodExpr(clock, UNO_WaveformTable::PeriodInfo::Base);
    return rval;
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetClockUserPeriodExpr (Clock clock, int ts_index) const
{
    const Expr* rval = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    const UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? TSDataPtr -> GetWaveformTablePtrForClock(clock) : NULL;
    if (wfPtr)
        rval = wfPtr->GetPeriodExpr(clock, UNO_WaveformTable::PeriodInfo::Period);
    return rval;
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetClockMCPeriodExpr (Clock clock, int ts_index, bool is_MTD) const
{
    const Expr* rval = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
        if (is_MTD) {				// get the GCD period value
            rval = TSDataPtr -> GetMTDGCDExpr(clock);
        }
        else {
            const UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? TSDataPtr -> GetWaveformTablePtrForClock(clock) : NULL;
            if (wfPtr)
                rval = wfPtr->GetPeriodExpr(clock, UNO_WaveformTable::PeriodInfo::Period);
        }
    }
    return rval;
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetClockUserFreqExpr (Clock clock, int ts_index) const
{
    const Expr* rval = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    const UNO_WaveformTable *wfPtr = (TSDataPtr != NULL) ? TSDataPtr -> GetWaveformTablePtrForClock(clock) : NULL;
    if (wfPtr)
        rval = wfPtr->GetPeriodExpr(clock, UNO_WaveformTable::PeriodInfo::Freq);
    return rval;
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetClockActualPeriodExpr (Clock clock, int ts_index) const
{
    Expr *return_value = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetClockActualPeriodExpr (clock);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetClockErrorPeriodExpr (Clock clock, int ts_index) const
{
    Expr *return_value = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetClockErrorPeriodExpr (clock);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetClockActualFreqExpr (Clock clock, int ts_index) const
{
    Expr *return_value = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetClockActualFreqExpr (clock);
    }
    return (return_value);
}

/// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetClockErrorFreqExpr (Clock clock, int ts_index) const
{
    Expr *return_value = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetClockErrorFreqExpr (clock);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetClockActualPeriodExpr(Clocking::Clock clock, int ts_index, int slice_index) const
{
    Expr *return_value = NULL;
    EV_TimeSetData *TSDataPtr = GetTimeSetData(ts_index);
    if (TSDataPtr != NULL) {
	return_value = TSDataPtr -> GetMTDPeriodExpr(clock, slice_index, true);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

int EV_Clocking::
GetNumInstrumentRows () const
{
    return (InstrumentRowDataArray.LargestDefined()+1);
}


// ---------------------------------------------------------------------------

EV_InstrumentRowData *EV_Clocking::
GetInstrumentRowData (int row_index, bool CreateIfNotFound) const
{
    EV_InstrumentRowData *data = NULL;
    if (row_index >= 0) {
	int size = InstrumentRowDataArray.GetSize();
	if (row_index < size)
	    data = InstrumentRowDataArray[row_index].dref();
	if ((data == NULL) && (CreateIfNotFound == true))
            data = const_cast<EV_Clocking *>(this)->CreateInstrumentRowData(row_index);
    }
    return (data);
}

// ---------------------------------------------------------------------------
EV_InstrumentRowData *EV_Clocking::CreateInstrumentRowData(int rowIndex, const EV_InstrumentRowData *rowData)
{
    if (rowIndex < 0)
        return 0;

    EVO_PatSetup         *parent = GetParent();
    EV_InstrumentRowData *data   = 0;
    if (rowData) // copy
        data = new (BASE_SHARED_SHMINFO) EV_InstrumentRowData(*rowData, parent);
    else
        data = new (BASE_SHARED_SHMINFO) EV_InstrumentRowData(parent, rowIndex);

    InstrumentRowDataArray[rowIndex] = *data;
    if (parent) {
        parent->DoNotify(EVP_PS_Clocking_Added);

        // Need to mark the TimingResolver dirty for its Period MCL generation
        parent->NotifyInstrumentRowChange(rowIndex, RowAdded);
    }

    return data;
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
InsertInstrumentRow (int row_index)
{
    bool return_value = false;
    if (row_index >= 0) {
	return_value = true;
	InstrumentRowDataArray.Skootch (row_index);
	int num_rows = GetNumInstrumentRows();
	for (int ii=num_rows-1; ii>row_index; ii--) {
	    EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (ii);
	    if (InstrDataPtr != NULL) {
		InstrDataPtr->SetRowIndex(ii);
	    }
	}
	// Any Change in instrument parameter would need recomputation of its ActualPeriodExpr
	ResolvePeriodExprs ();
	// Addition of a Instrument Row may affect the base period computation, leave the BasePeriodMode alone
	ConfigActualBase (BasePeriodMode, TRUE);
	// Need to mark the TimingResolver dirty for its Period MCL generation
	NotifyInstrumentRowChange (row_index, RowInserted);
    }
    return (return_value);
}


// ---------------------------------------------------------------------------

bool EV_Clocking::
RemoveInstrumentRow (int row_index, bool doSqueeze)
{
    bool return_value = false;
    int num_rows = GetNumInstrumentRows();
    if ((row_index >= 0) && (row_index < num_rows)) {
	return_value = true;
	EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index);
	if (InstrDataPtr != NULL) {
	    delete InstrDataPtr;
	}
	if (doSqueeze == true) {
            InstrumentRowDataArray.Squeeze (row_index);
	    num_rows = GetNumInstrumentRows();
	    for (int ii=row_index; ii<num_rows; ii++) {
		EV_InstrumentRowData *InstrDataPtr2 = GetInstrumentRowData (ii);
		if (InstrDataPtr2 != NULL) {
		    InstrDataPtr2->SetRowIndex(ii);
		}
	    }
	}
	else {
            InstrumentRowDataArray[row_index].SetNull();
	}
	// Any Change in instrument parameter would need recomputation of its ActualPeriodExpr
	ResolvePeriodExprs ();
	// Removal of a Instrument Row may affect the base period computation
	EVs_BasePeriodModes base_per_mode = HasAnyPrimaryPeriodDefined() ? EVs_PrimaryPerMode : ((BasePeriodMode == EVs_PrimaryPerMode) ? EVs_PeriodAddrMode : BasePeriodMode);
	ConfigActualBase (base_per_mode, TRUE);
	// Need to mark the TimingResolver dirty for its Period MCL generation
	NotifyInstrumentRowChange (row_index, RowRemoved);
    }
    return (return_value);
}


// ---------------------------------------------------------------------------

bool EV_Clocking::
SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, const char *string)
{
    bool ret = false;
    if (row_index >= 0) {
	EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index, true);
	if (InstrDataPtr != NULL) {
	    const char *current_cell_string = InstrDataPtr -> GetCell (cell);
	    if (((current_cell_string == NULL) && (string != NULL)) ||
		((current_cell_string != NULL) && (string == NULL)) ||
		((current_cell_string != NULL) && (string != NULL) && (strcmp (current_cell_string, string) != 0))) {
		ret = InstrDataPtr -> SetCell (cell, string);
            if (cell != EV_IR_TAG && cell != EV_IR_CLKTYPE) {
	        // Any Change in instrument parameter would need recomputation of its ActualPeriodExpr
	    	ResolvePeriodExprs ();
            }
	    } // if (((current_cell_string == NULL) && ...))
	} // if (InstrDataPtr != NULL)
    } // if (row_index >= 0)
    return ret;
} // EV_Clocking::SetInstrumentRowCell ()


// ---------------------------------------------------------------------------

bool EV_Clocking::
SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, bool value)
{
    bool ret = false;
    if (row_index >= 0) {
	EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index, true);
	if (InstrDataPtr != NULL) {
	    bool cache_val = InstrDataPtr->GetCellBool(cell);
	    ret = InstrDataPtr->SetCell (cell, value);
            if (cell != EV_IR_TAG && cell != EV_IR_CLKTYPE) {
	    // Change in PP selection would need recomputation of its ActualPeriodExpr
	    ResolvePeriodExprs ();
            }
	    if ((cell == EV_IR_PRIMARY) &&  (cache_val != value)) {
		if (value == true) {
		    // Reset the BasePeriod (if was set)
		    SetAutoComputeBasePeriod (false, true);
                    ConfigActualBase (EVs_PrimaryPerMode, TRUE);
		}
		else {
		    // Check whether there are any other Primary Period specific
		    // If yes, compute the new BasePeriod using remaining Primary Period
                    // else compute the new BasePeriod using the default PeriodAdder (only if existing BasePeriodMode is PrimaryPeriod).
                    EVs_BasePeriodModes base_per_mode = HasAnyPrimaryPeriodDefined() ? EVs_PrimaryPerMode : ((BasePeriodMode == EVs_PrimaryPerMode) ? EVs_PeriodAddrMode : BasePeriodMode);
                    ConfigActualBase (base_per_mode, TRUE);
		}
	    }
	}
    }
    return ret;
} // EV_Clocking::SetInstrumentRowCell ()

// ---------------------------------------------------------------------------

const char *EV_Clocking::
GetInstrumentRowCell (int row_index, EV_IR_DataFields cell) const
{
    const char *ret = NULL;
    const EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index);
    if (InstrDataPtr != NULL)
	ret = InstrDataPtr->GetCell (cell);
    return ret;
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
GetInstrumentRowCellBool (int row_index, EV_IR_DataFields cell) const
{
    bool ret = false;
    const EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index);
    if (InstrDataPtr != NULL)
	ret = InstrDataPtr->GetCellBool (cell);
    return ret;
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell) const
{
    const Expr *ret = NULL;
    const EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index);
    if (InstrDataPtr != NULL)
	ret = InstrDataPtr->GetCellExpr (cell);
    return ret;
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
ObtainInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell)
{
    Expr *ret = NULL;
    EV_InstrumentRowData *InstrDataPtr = GetInstrumentRowData (row_index, true);
    if (InstrDataPtr != NULL)
	ret = InstrDataPtr->GetCellExpr (cell);
    return ret;
}

// ---------------------------------------------------------------------------

void EV_Clocking::
NotifyInstrumentRowChange (int row, int type)
{
    EVO_PatSetup *parent = (EVO_PatSetup *)GetParent ();
    if (parent != NULL) {
        parent -> NotifyInstrumentRowChange (row, type);
    } // if (parent != NULL)
} // EV_Clocking::NotifyInstrumentRowChange ()


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

int EV_Clocking::
NumSyncTimeSets () const
{
    return (SyncTimeSetDataArray.LargestDefined () + 1);
}

// ---------------------------------------------------------------------------

EV_SyncTimeSetData *EV_Clocking::
GetSyncTimeSetData (int sync_ts_index, bool CreateIfNotFound) const
{
    EV_SyncTimeSetData *return_value = NULL;
    if (sync_ts_index >= 0) {
	int sync_ts_data_array_size = SyncTimeSetDataArray.GetSize ();
	if (sync_ts_index < sync_ts_data_array_size) {
	    return_value = SyncTimeSetDataArray[sync_ts_index].dref ();
	}
	if ((return_value == NULL) && (CreateIfNotFound == true)) {
	    // Create new EV_SyncTimeSetData for the sync_ts_index
            return_value = const_cast<EV_Clocking *>(this)->CreateSyncTimeSetData(sync_ts_index);
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
EV_SyncTimeSetData *EV_Clocking::CreateSyncTimeSetData(int                       syncIndex,
                                                       const EV_SyncTimeSetData *syncData)
{
    if (syncIndex < 0)
        return 0;

    EV_SyncTimeSetData *data = 0;
    if (syncData) // copy
        data = new (BASE_SHARED_SHMINFO) EV_SyncTimeSetData(*syncData, this);
    else
	data = new (BASE_SHARED_SHMINFO) EV_SyncTimeSetData(this);

    SyncTimeSetDataArray[syncIndex] = *data;
    EVO_PatSetup *parent = GetParent();
    if (parent) {
        parent->DoNotify(EVP_PS_Clocking_Added);
        parent->NotifyTestOfChange(PSETUP_SYNCREF_TABLE_CHANGED, syncIndex, RowAdded);
    }

    return data;
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
AddSyncTimeSet (const char *sync_ts_name)
{
    bool return_value = false;
    if (sync_ts_name != NULL) {
        bool found = false;
        // Find whether we alreay have this synctimeset in the array
        int num_sync_timesets = NumSyncTimeSets ();
        for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++) {
	    EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	    if (SyncTSDataPtr != NULL) {
		const char *oldSyncTSName = SyncTSDataPtr -> GetSyncTimeSetName ();
		if ((oldSyncTSName != NULL) && (strcmp (sync_ts_name, oldSyncTSName) == 0)) {
		    found = true;
		    break; // out of for (int ts_index = 0; ...) loop
		}
	    }
        } // for (int sync_ts_index = 0; ...)
        if (found == false) {
	    // Add the new SyncTimeSet at the end
	    SetSyncTimeSetName (num_sync_timesets, sync_ts_name);
        } // if (found == false)
    } // if (sync_ts_name != NULL)
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
InsertSyncTimeSet (int sync_ts_index)
{
    SyncTimeSetDataArray.Skootch (sync_ts_index);
    return true;
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
SetSyncTimeSetName (int sync_ts_index, const char *new_sync_ts_name)
{
    bool return_value = false;
    bool sync_ts_name_changed = true;
    std::string errorMsg;
    if (EV_CheckNameSyntax(new_sync_ts_name, errorMsg))
    {
        const char *current_sync_ts_name = GetSyncTimeSetName (sync_ts_index);
        if ((new_sync_ts_name != NULL) && (current_sync_ts_name != NULL) && (strcmp (new_sync_ts_name, current_sync_ts_name) == 0)) {
            sync_ts_name_changed = false;
        }
        if ((new_sync_ts_name != NULL) && (sync_ts_index >= 0) && (sync_ts_name_changed == true)) {
            EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index, true);
            if (SyncTSDataPtr != NULL) {
                if ( (new_sync_ts_name != NULL) && (new_sync_ts_name[0] != '\0'))
                    return_value = ChangeSyncTimeSetExpressionNames (sync_ts_index, new_sync_ts_name);
                else 
                    return_value = RemoveSyncTimeSet (sync_ts_index, false);
            }
            // Addition of new SyncTimeSet object would need recomputation of its PeriodExpr
            ResolvePeriodExprs ();
        }
    }
    else 
    {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorMsg.c_str(), 0, __FILE__, __LINE__);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

const char *EV_Clocking::
GetSyncTimeSetName (int sync_ts_index) const
{
    const char *return_value = NULL;
    EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
    if (SyncTSDataPtr != NULL) {
	return_value = SyncTSDataPtr -> GetSyncTimeSetName ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
RemoveSyncTimeSet (int sync_ts_index, bool doSqueeze)
{
    bool return_value = false;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
        return_value = true;
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    delete SyncTSDataPtr;
	}
	if ( doSqueeze == true)
	    SyncTimeSetDataArray.Squeeze (sync_ts_index);
	else
            SyncTimeSetDataArray[sync_ts_index].SetNull();
	// Check whether there are any instrument rows with PP defined
	if (HasInstTSPrimaryPeriodDefined () == true) {
	    // Removal of a SyncReference may affect the instrument period computation
	    ResolvePeriodExprs ();
	} // if (HasInstTSPrimaryPeriodDefined () == true)
	// Removal of a SyncReference may affect the base period computation
	EVs_BasePeriodModes base_per_mode = HasAnyPrimaryPeriodDefined() ? EVs_PrimaryPerMode : ((BasePeriodMode == EVs_PrimaryPerMode) ? EVs_PeriodAddrMode : BasePeriodMode);
	ConfigActualBase (base_per_mode, TRUE);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

int EV_Clocking::
GetSyncTimeSetIndex (const char *sync_ts_name) const
{
    int return_value = -1;
    // Find whether we alreay have this synctimeset in the array
    int num_sync_timesets = NumSyncTimeSets ();
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    const char *oldSyncTSName = SyncTSDataPtr -> GetSyncTimeSetName ();
	    if ((oldSyncTSName != NULL) && (strcmp (sync_ts_name, oldSyncTSName) == 0)) {
		// Found the match, return the sync_ts_index and bail out of the for loop
		return_value = sync_ts_index;
		break; // out of for (int sync_ts_index = 0; ...) loop
	    }
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

void EV_Clocking::
SetA0PrimaryPeriod (int sync_ts_index, bool PP)
{
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if ((SyncTSDataPtr != NULL) && (SyncTSDataPtr -> GetA0PrimaryPeriod () != PP)) {
	    SyncTSDataPtr -> SetA0PrimaryPeriod (PP);
	    if (HasInstTSPrimaryPeriodDefined () == true) {
		// Any Change in non-instrument PP parameter could need recomputation of instrument Ratio expressions
		ResolvePeriodExprs ();
	    } // if (HasInstTSPrimaryPeriodDefined () == true)
	    if (PP == true) {
		// Reset the BasePeriod (if was set)
		SetAutoComputeBasePeriod (false, true);
		ConfigActualBase (EVs_PrimaryPerMode, TRUE);
	    }
	    else {
		// Check whether there are any other Primary Period specific
		// If yes, compute the new BasePeriod using remaining Primary Period
		// else compute the new BasePeriod using the default PeriodAdder (only if existing BasePeriodMode is PrimaryPeriod).
		EVs_BasePeriodModes base_per_mode = HasAnyPrimaryPeriodDefined() ? EVs_PrimaryPerMode : ((BasePeriodMode == EVs_PrimaryPerMode) ? EVs_PeriodAddrMode : BasePeriodMode);
		ConfigActualBase (base_per_mode, TRUE);
	    }
	}
    }
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
GetA0PrimaryPeriod (int sync_ts_index) const
{
    bool return_value = false;
    EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
    if (SyncTSDataPtr != NULL) {
	return_value = SyncTSDataPtr -> GetA0PrimaryPeriod ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
SetA0UserExpr (int sync_ts_index, const char *user_value)
{
    bool return_value = false;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = true;
	    SyncTSDataPtr -> SetA0UserExpr (user_value);
            // HELP: Send notification to parent about Sync TimeSet UserPeriod being changed
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

const Expr *EV_Clocking::
GetA0UserExpr (int sync_ts_index) const
{
    const Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0UserExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetA0PeriodExpr (int sync_ts_index) const
{
    Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0PeriodExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetA0ActualPeriodExpr (int sync_ts_index) const
{
    Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0ActualPeriodExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetA0ErrorPeriodExpr (int sync_ts_index) const
{
    Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0ErrorPeriodExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetA0ActualFreqExpr (int sync_ts_index) const
{
    Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0ActualFreqExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
GetA0ErrorFreqExpr (int sync_ts_index) const
{
    Expr *return_value = NULL;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets)) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = SyncTSDataPtr -> GetA0ErrorFreqExpr ();
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
void EV_Clocking::
DebugDump (FILE *fout, int indent) const
{
    EV_Clocking *non_const_this = (EV_Clocking *) this;
    fprintf (fout, "%sDebugDump of EV_Clocking %s\n", EV_NS(Indent (indent)), EV_NS(Id ()));
    fprintf (fout, "%sAutoComputeBasePeriod = %s\n", EV_NS(Indent (indent + 1)), ((AutoComputeBasePeriod == true) ? "true" : "false"));
    fprintf (fout, "%sActualBasePeriod = %s\n", EV_NS(Indent (indent + 1)), non_const_this -> ObtainActualBasePerExpr () -> Id ());
    fprintf (fout, "%sResolvedBasePeriod = %s\n", EV_NS(Indent (indent + 1)), non_const_this -> ObtainResolvedBasePerExpr () -> Id ());
    fprintf (fout, "%sBasePeriodParamIndex = %d\n", EV_NS(Indent(indent + 1)), BasePeriodParamIndex);
    fprintf (fout, "%sDisplayModePeriod = %s (%s)\n", EV_NS(Indent (indent + 1)), ((DisplayModePeriod == true) ? "true" : "false"), ((DisplayModePeriod == true) ? "Period" : "Frequency"));
    int num_timesets = GetNumWaveformRefs ();
    fprintf (fout, "%sNumWaveformRefs = %d\n", EV_NS(Indent (indent + 1)), num_timesets);
    for (int ts_index = 0; ts_index < num_timesets; ts_index++) {
	EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
	if (TSDataPtr != NULL) {
	    fprintf (fout, "%sTSData[%d]:\n", EV_NS(Indent (indent + 1)), ts_index);
	    TSDataPtr -> DebugDump (fout, (indent + 2));
	}
    }
    int num_rows = GetNumInstrumentRows();
    fprintf (fout, "%sNumInstrumentRows = %d\n", EV_NS(Indent (indent + 1)), num_rows);
    for (int row = 0; row < num_rows; row++) {
	EV_InstrumentRowData *InstrRowPtr = GetInstrumentRowData (row);
	if (InstrRowPtr != NULL) {
	    fprintf (fout, "%sInstrumentRowDataArray[%d]:\n", EV_NS(Indent (indent + 1)), row);
	    InstrRowPtr->DebugDump (fout, (indent + 2));
	}
    }
    int num_sync_timesets = NumSyncTimeSets ();
    fprintf (fout, "%sNumSyncTimeSets = %d\n", EV_NS(Indent (indent + 1)), num_sync_timesets);
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    fprintf (fout, "%sSyncTSData[%d]:\n", EV_NS(Indent (indent + 1)), sync_ts_index);
	    SyncTSDataPtr -> DebugDump (fout, (indent + 2));
	}
    }
    int num_slice = GetNumSlices();
    fprintf(fout, "%sNumSlices = %d\n", EV_NS(Indent(indent+1)), num_slice);
    for (int sl = 0; sl < num_slice; sl++)
        fprintf(fout, "%sSlice[%d]: DomainId %d, DataRatio %d, DomainIndex %d, DataRatioIndex %d\n", EV_NS(Indent(indent+2)), sl, GetDomainId(sl), GetDataRatio(sl), GetDomainIndex(sl), GetDataRatioIndex(sl));

    int num_lookup_pins = SlicePinLookup.LargestDefined()+1;
    fprintf(fout, "%sPgidToSliceMap = {", EV_NS(Indent(indent+1)));
    for (int lp = 0; lp < num_lookup_pins; lp++) {
        if (SlicePinLookup[lp] != -1)
            fprintf (fout, "%d->%d, ", lp, SlicePinLookup[lp]);
    }
    fprintf(fout, "}\n");
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
ObtainResolvedBasePerExpr ()
{
    Expr *return_value = ResolvedBasePeriod.dref ();
    const EVO_PatSetup *parentPtr = GetParent ();
    if ((return_value == NULL) && (parentPtr != NULL)) {
        const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, EVt_RESOLVED_BASE_NAME);
        return_value = new (BASE_SHARED_SHMINFO) Expr (*parentPtr, SStr);
        return_value -> FixType (EXPR_REAL);
        ResolvedBasePeriod = *return_value;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
ObtainActualBasePerExpr ()
{
    Expr *return_value = ActualBasePeriod.dref ();
    const EVO_PatSetup *parentPtr = GetParent ();
    if ((return_value == NULL) && (parentPtr != NULL)) {
        const SharedString *SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, EVt_ACTUAL_BASE_NAME);
        return_value = new (BASE_SHARED_SHMINFO) Expr (*parentPtr, SStr);
        return_value -> FixType (EXPR_REAL);
        ActualBasePeriod = *return_value;
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

void EV_Clocking::
ClearAllPrimaryPeriods ()
{
    int num_timesets = GetNumWaveformRefs ();
    for (int ts_index = 0; ts_index < num_timesets; ts_index++) {
	EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
	if (TSDataPtr != NULL) {
            for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
                TSDataPtr -> SetClockPrimaryPeriod (*clockItr, false);
	}
    }
    int num_sync_timesets = NumSyncTimeSets ();
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    SyncTSDataPtr -> SetA0PrimaryPeriod (false);
	}
    }
    bool changed_instr_pp = false;
    int num_instruments = GetNumInstrumentRows();
    for (int inst_index = 0; inst_index < num_instruments; inst_index++) {
	EV_InstrumentRowData *InstDataPtr = GetInstrumentRowData (inst_index);
	if (InstDataPtr != NULL) {
	    changed_instr_pp = true;
	    InstDataPtr -> SetPrimaryPeriod (false);
	}
    }
    if (changed_instr_pp == true) {
	// Any Change in instrument parameter would need recomputation of its ActualPeriodExpr
	ResolvePeriodExprs ();
    }
}
// ---------------------------------------------------------------------------

int EV_Clocking::GetBasePeriodParamIndex () const
{
    return (BasePeriodParamIndex);
} // GetBasePeriodParamIndex

// ---------------------------------------------------------------------------

void EV_Clocking::CreateBasePeriodParam ()
{
    const EVO_PatSetup *parentPtr = GetParent ();
    if (parentPtr == NULL) return;
    /* Create __<PatSetup>_BasePeriod parameter in the EV_BasePeriodSpec. */
    char paramName[1024];
    sprintf(paramName, "__%s_BasePeriod", parentPtr -> GetFullName ());
    char paramValue[1024];
    sprintf(paramValue, "%s.%s", parentPtr -> GetFullName (), EVt_ACTUAL_BASE_NAME);
    ObtainActualBasePerExpr ();
    BasePeriodParamIndex = EV_BasePeriodSpec::AddParam (paramName, paramValue); 
} // CreateBasePeriodParam

// ---------------------------------------------------------------------------

int EV_Clocking::
GetNumSlices() const
{
    return SliceInfo.GetSize();
}

int EV_Clocking::
FindSliceIndex(int domain_id, int data_ratio) const
{
    int key = ((data_ratio & 0xFFFF) << 16) | (domain_id & 0xFFFF);
    return SliceInfo.FindValue(key);
}

int EV_Clocking::
FindDomainIndex(int domain_id) const
{
    int num_slice = SliceInfo.LargestDefined() + 1;
    for (int sl = 0; sl < num_slice; sl++)
        if ((SliceInfo[sl] & 0xFFFF) == domain_id)
            return SliceIndex[sl] & 0xFFFF;
    return -1;
}

int EV_Clocking::
FindDataRatioIndex(int domain_id, int data_ratio) const
{
    int key = ((data_ratio & 0xFFFF) << 16) | (domain_id & 0xFFFF);
    int loc = SliceInfo.FindValue(key);
    if (loc >= 0)
        return (SliceIndex[loc] >> 16) & 0xFFFF;
    return -1;
}

UTLDigitalSlice EV_Clocking::
GetDigitalSlice(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceInfo.GetSize()))
        return UTLDigitalSlice(SliceInfo[slice_index] & 0xFFFF, (SliceInfo[slice_index] >> 16) & 0xFFFF);
    return UTLDigitalSlice(-1,-1);
}

int EV_Clocking::
GetDomainId(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceInfo.GetSize()))
        return SliceInfo[slice_index] & 0xFFFF;
    return -1;
}

int EV_Clocking::
GetDataRatio(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceInfo.GetSize()))
        return (SliceInfo[slice_index] >> 16) & 0xFFFF;
    return -1;
}

int EV_Clocking::
GetDomainIndex(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceIndex.GetSize()))
        return SliceIndex[slice_index] & 0xFFFF;
    return -1;
}

int EV_Clocking::
GetDataRatioIndex(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceIndex.GetSize()))
        return (SliceIndex[slice_index] >> 16) & 0xFFFF;
    return -1;
}

int EV_Clocking::
GetDomainRatio(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceRatio.GetSize()))
        return SliceRatio[slice_index] & 0xFFFF;
    return -1;
}

int EV_Clocking::
GetPeriodRatio(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < SliceRatio.GetSize()))
        return (SliceRatio[slice_index] >> 16) & 0xFFFF;
    return -1;
}

// Get the frame size for this slice. The frame is the cycle where
// all of the slices align.
int EV_Clocking::
GetFrameSize(int slice_index) const
{
    return (DomainRatioLCM / GetDomainRatio(slice_index) * GetDataRatio(slice_index));
}

int EV_Clocking::
GetReferenceSliceIndex() const
{
    return RefSliceIndex;
}

int EV_Clocking::
GetReferenceDomainId() const
{
    return GetDomainId(RefSliceIndex);
}

int EV_Clocking::
GetReferenceDataRatio() const
{
    return GetDataRatio(RefSliceIndex);
}

int EV_Clocking::
GetReferenceDomainIndex() const
{
    return GetDomainIndex(RefSliceIndex);
}

int EV_Clocking::
GetSliceIndexForPin (int pinPgid) const
{
    if (pinPgid >= 0 && pinPgid <= SlicePinLookup.LargestDefined() && 
        EV_Pgid(pinPgid).Valid() && EV_Pgid(pinPgid).IsPin() && (SlicePinLookup[pinPgid] >= 0))
        return SlicePinLookup[pinPgid];
    else
    {
       // it's possible that the passed in pgid belongs to one of a differential
       // pair that is not in the lookup table because it has no pattern data.
       // In that case return its partner's slice.
       // the tester bus resource item should tell us the partner pin and whether the pin is
       // the primary of the pair or the secondary.
       utl_PinSRec pinRec = UTL_GetPinRecFromPgid(pinPgid, ((UTL::SITE)EV_CURTP->GetDisplayableSite()));
       const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
       const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
       const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
       if (!isPrimaryStringSet.empty() && !partnerPinStringSet.empty())
       {
           bool isPrimary = (*(isPrimaryStringSet.begin()) == "true");
           string partnerPinString = *(partnerPinStringSet.begin());
           bool valid = false;
           if (!isPrimary) // only do this for the secondary pin
           {
               // lookup partner resource by name
               LTXC::Core::Resource partnerResource(partnerPinString, &valid);
               if (valid && !partnerResource.empty())
               {
                   const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
                   // lookup partner pinsrec by resource item
                   const utl_PinSRec& partnerPinRec = utl_PinSRec::Lookup(partnerResourceItem);
                   if (partnerPinRec.Valid())
                   {
                       int partnerPgid = partnerPinRec.GetPgid();
                       if (partnerPgid >= 0 && partnerPgid <= SlicePinLookup.LargestDefined() &&
                           EV_Pgid(partnerPgid).Valid() && EV_Pgid(partnerPgid).IsPin())
                           return SlicePinLookup[partnerPgid];
                   }
               }
           }
       }
    }
    return -1;
}

// calculate greatest common denominator using euclid's algorithm
int gcd(int a, int b) {
    int temp;
    while (b != 0) {
        temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// calculate least common multiple of two numbers
int lcm(int a, int b)
{
    int gcdVal = gcd(a, b);
    return ((gcdVal != 0) ? (abs(a*b) / gcdVal) : 1);
}

bool EV_Clocking::
RebuildSliceInfo()
{
	// The Domain information comes from the PatternGroup which gets it from the Pattern objects. But in that form it
	// is stored as a 2 dimensional array, domains on one axis and an array of data ratios on the other. The Model
	// Support layer looks at this as an array of UTLDigitalSlice objects, each with a DomainId and DataRatio setting.
	// That array has an index which is sometimes referred to as a slice index. The UTL_TimingResolver established
	// that array to have the order for each Domain, add each DataRatio before going to the next Domain. This routine
	// is written to match that order. If the two do not see the same perspective, then the routines in this class that
	// take a slice_index parameter will need to be refactored.
	// Each slice_index contains the following fields:
	// 	DomainId
	// 	DataRatio value
	// 	Domain index in PatternGroup
	// 	DataRatio index within the associated domain index
	// 	Domain ratio
	// 	Period ratio
    const EVO_PatSetup *parentPtr = GetParent ();

    bool ret = false;
    if (parentPtr != NULL) {
        // This function is driven by data from the pattern group object. Just bail if it hasn't been created yet.
        EVP_PatternGroup* pg = parentPtr->GetCpgid().GetPatternGroup();
        if (pg == NULL) return false;

        std::vector<int> slice_info;
        std::vector<int> slice_index;
        std::vector<int> slice_ratio;
        std::map<int, int> slice_pin_lookup;
        int maxPgid = 0;
        int num_slice = SliceInfo.GetSize();
        int num_domains = parentPtr -> GetNumDomains();
        int ref_slice_index = 0;
        int ref_data_ratio = 1; 
        int domain_ratio_lcm = 1;
        for (int ii = 0; ii < num_domains; ii++) {
            int num_dr = parentPtr -> GetNumDataRatio(ii);
            int domain_id = parentPtr -> GetDomainId(ii);
            int domain_ratio = parentPtr -> GetDomainRatio(ii);
            domain_ratio_lcm = lcm(domain_ratio_lcm, domain_ratio);
            int period_ratio = parentPtr -> GetPeriodRatio(ii);
            for (int zz = 0; zz < num_dr; zz++) {
                int sl_index = slice_info.size();
                int data_ratio = parentPtr -> GetDataRatio(ii, zz);
                if ((ii == 0) && (data_ratio > ref_data_ratio)) {
                    ref_data_ratio = data_ratio;
                    ref_slice_index = sl_index;
                }
                int key1 = ((data_ratio & 0xFFFF) << 16) | (domain_id & 0xFFFF);
                slice_info.push_back(key1);
                int key2 = ((zz & 0xFFFF) << 16) | (ii & 0xFFFF);
                slice_index.push_back(key2);
                int key3 = ((period_ratio & 0xFFFF) << 16) | (domain_ratio & 0xFFFF);
                slice_ratio.push_back(key3);

                // build a map of pin pgid -> slice index
                EV_Pgid slicePins = parentPtr->GetPinsForSlice(UTLDigitalSlice(domain_id,data_ratio));
                int size = 0;
                int *pin_array = slicePins.GetPinList (size);
                for (int pinIndex = 0; pinIndex < size; pinIndex++)
                {
                    maxPgid = std::max(maxPgid, pin_array[pinIndex]);
                    slice_pin_lookup.insert(make_pair(pin_array[pinIndex], sl_index));
                }

                if ((sl_index >= num_slice) || (key1 != SliceInfo[sl_index]) || (key2 != SliceIndex[sl_index]) || (key3 != SliceRatio[sl_index]) ||
                    (slice_pin_lookup.size() != SlicePinLookup.LargestDefined()+1))
                    ret = true;
            }
        }
        if (ret) {
            SliceInfo.Zap();
            SliceIndex.Zap();
            SliceRatio.Zap();
            SlicePinLookup.Zap();
            RefSliceIndex = ref_slice_index;
            if (slice_info.size() > 0) {
                SliceInfo.PreSize(slice_info.size() - 1);
                SliceIndex.PreSize(slice_info.size() - 1);
                SliceRatio.PreSize(slice_info.size() - 1);
                for (int ii = 0; ii < slice_info.size(); ii++) {
                    SliceInfo[ii] = slice_info[ii];
                    SliceIndex[ii] = slice_index[ii];
                    SliceRatio[ii] = slice_ratio[ii];
                }
                SlicePinLookup.PreSize(maxPgid);
                for (map<int,int>::iterator slice_pin_lookupIter = slice_pin_lookup.begin(); 
                      slice_pin_lookupIter != slice_pin_lookup.end(); slice_pin_lookupIter++) {
                    SlicePinLookup[slice_pin_lookupIter->first] = slice_pin_lookupIter->second;
                }
                DomainRatioLCM = domain_ratio_lcm;
            }
            else {
                SliceInfo.PreSize(0);
                SliceIndex.PreSize(0);
                SliceRatio.PreSize(0);
                SlicePinLookup.PreSize(0);
                SliceInfo[0] = (1 << 16) | 0;		// DomainId 0, DataRatio 1
                SliceIndex[0] = 0;			// Domain Index 0, DataRatio index 0
                SliceRatio[0] = (1 << 16) | 1;		// Domain Ratio 1, Period Ratio 1
                DomainRatioLCM = 1;
            }
        }
    }
    return ret;
}

// ---------------------------------------------------------------------------

static const char *ev_GetMTDPeriodExprName(bool is_actual, int domain_id, int data_ratio)
{
    static char SliceName[32];
    if (is_actual)
        sprintf(SliceName, "ActualPeriod_%d_%d", domain_id, data_ratio);
    else
        sprintf(SliceName, "UserPeriod_%d_%d", domain_id, data_ratio);
    return SliceName;
}

void EV_Clocking::
ResolveMTDPeriods(int ts_index, Clocking::Clock clock)
{
    const EVO_PatSetup *parentPtr = GetParent ();
    EV_TimeSetData *data_ptr = GetTimeSetData(ts_index, false);
    Expr *mc_ee = ObtainResolvedBasePerExpr();
    if ((parentPtr != NULL) && (data_ptr != NULL) && (mc_ee != NULL)) {
        const Expr *user_per_expr = GetClockUserPeriodExpr(clock, ts_index);
        string user_per_name = (user_per_expr != NULL) ? user_per_expr -> GetName(0, TRUE) : "";
        int num_slice = SliceInfo.GetSize();
        if ((user_per_expr != NULL) && (!user_per_name.empty())) {
            int ii, sl;
            data_ptr -> SetNumSlices(clock, num_slice);

            // The MTD Period and GCD expression refer to one another. Clear out the existing expressions before
            // regenerating them in order to prevent redundant Expr notifications
            for (sl = 0; sl < num_slice; sl++) {
                Expr *ee = data_ptr -> GetMTDPeriodExpr(clock, sl, false);
                if (ee != NULL)
                    ee -> Change("");

                ee = data_ptr -> GetMTDPeriodExpr(clock, sl, true);
                if (ee != NULL)
                    ee -> Change("");
            }
            Expr *ee = data_ptr -> GetMTDGCDExpr(clock);
            if (ee != NULL)
                ee -> Change("");

            ee = ObtainActualBasePerExpr ();
            if (ee)
                ee->Change("");
            // As part of ERT158794 the following behavior was added to the code:
            // 1) In case a WFTRef is used by all domains all their period values affect the base period calculation
            // 2) In case a WFTRef is not used by any domain all their period values affects the base period calculations (resolve all timing mind set)
            // 3) In case a WFTRef is used by some of the domains only those domains affect the base period calculation
            std::vector<bool> valid_wft(true, num_slice);
            int nvalid = num_slice;
            for (sl = 0; sl < num_slice; sl++) {
                const EV_WFTid &wftid = parentPtr -> GetWFTid(data_ptr -> GetWaveformRefNameID(), GetDomainId(sl), GetDataRatio(sl));
                if (wftid == EV_NullWFTid) {
                    valid_wft[sl] = false;
                    nvalid--;
                }
            }
            if (nvalid < 1)
                for (sl = 0; sl < num_slice; sl++)
                    valid_wft[sl] = true;

		// Generate Slice based user periods
            stringstream buff;  
            Expr *up_ee = NULL;
            for (sl = 0; sl < num_slice; sl++) {
                if (valid_wft[sl] == false)
                    continue;
                up_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, false);
                if (up_ee == NULL) {
                    up_ee = CreateNamedExpression(data_ptr -> GetWaveformRef(), clockToPeriodExprNameMap[clock], ev_GetMTDPeriodExprName(false, GetDomainId(sl), GetDataRatio(sl)));
                    data_ptr -> SetMTDPeriodExpr(clock, sl, false, up_ee);
                }
                buff.str("");
                buff << "(" << user_per_name.c_str() << "*" << GetDomainRatio(sl) << ")/(" << GetPeriodRatio(sl) << "*" << GetDataRatio(sl) << ")";
                up_ee -> Change(buff.str().c_str());
            }
		// Generate GCD period
            buff.str("");
            buff << "GCD(";
            bool first_expr = true;
            for (sl = 0; sl < num_slice; sl++) {
                if (valid_wft[sl] == false)
                    continue;
                up_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, false);
                stringstream buff2;
                if (first_expr == true) {
                    buff2 << "MinPer(" << up_ee -> GetName(0, TRUE) << ")";
                    first_expr = false;
                }
                else {
                    buff2 << ",MinPer(" << up_ee -> GetName(0, TRUE) << ")";
                }
                buff << buff2.str();
            }
            buff << ")";

            Expr *gcd_ee = data_ptr -> GetMTDGCDExpr(clock);
            if (gcd_ee == NULL) {
                gcd_ee = CreateNamedExpression(data_ptr -> GetWaveformRef(), clockToPeriodExprNameMap[clock], "PeriodGCD");
                data_ptr -> SetMTDGCDExpr(clock, gcd_ee);
            }
            gcd_ee -> Change(buff.str().c_str());
		// Generate Slice based actual periods
            Expr *act_ee = NULL;
            const char *gcd_name = gcd_ee -> GetName(0, TRUE);
            for (sl = 0; sl < num_slice; sl++) {
                if (valid_wft[sl] == false)
                    continue;
                act_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, true);
                if (act_ee == NULL) {
                    act_ee = CreateNamedExpression(data_ptr -> GetWaveformRef(), clockToPeriodExprNameMap[clock], ev_GetMTDPeriodExprName(true, GetDomainId(sl), GetDataRatio(sl)));
                    data_ptr -> SetMTDPeriodExpr(clock, sl, true, act_ee);
                }
                up_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, false);
                buff.str("");
                buff << "MTDActualPeriod(" << mc_ee -> GetName(0, TRUE) << ", " << gcd_ee -> GetName(0, TRUE) << ", " << up_ee -> GetName(0, TRUE) << ", " << clock << ")";
                act_ee -> Change(buff.str().c_str());
            }
        }
        else {			// clean up the expressions
            for (int sl = 0; sl < num_slice; sl++) {
                Expr *act_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, true);
                if (act_ee == NULL) {
                    data_ptr -> SetMTDPeriodExpr(clock, sl, true, NULL);
                    delete act_ee;
                }
                Expr *gcd_ee = data_ptr -> GetMTDGCDExpr(clock);
                if (gcd_ee != NULL) {
                    data_ptr -> SetMTDGCDExpr(clock, NULL);
                    delete gcd_ee;
                }
                Expr *up_ee = data_ptr -> GetMTDPeriodExpr(clock, sl, false);
                if (up_ee != NULL) {
                    data_ptr -> SetMTDPeriodExpr(clock, sl, false, NULL);
                    delete up_ee;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------

void EV_Clocking::
ResolvePeriodExprs ()
{
    const EVO_PatSetup *parentPtr = GetParent ();
    Expr *resolved_base_period_expr = ObtainResolvedBasePerExpr (); // Ensure that ResolvedBasePeriod expression is created (if not present)
    if ((parentPtr == NULL) || (resolved_base_period_expr == NULL))
        return;

    bool MTD_change = RebuildSliceInfo();		// rebuild all the Domain information
    int num_slice = SliceInfo.GetSize();
    bool need_MTD = ((num_slice > 1) || ((num_slice == 1) && (GetDataRatio(0) > 1)));
    int first_pp_timeset_index = -1;
    //
    // Process all the TimeSet actual period and period error expressions
    int num_timesets = GetNumWaveformRefs ();
    for (int ts_index = 0; ts_index < num_timesets; ts_index++)
    {
        EV_TimeSetData *TSDataPtr = GetTimeSetData(ts_index);
        if (TSDataPtr == NULL) continue;
        if ((first_pp_timeset_index == -1) && (TSDataPtr->GetFirstPrimaryPeriod() != NoClock))
        {
            first_pp_timeset_index = ts_index;
        } // if ((first_pp_timeset_index == -1) && ...)
        //
        // Resolve T0 and sync clock period expressions
        const char *wfTableName = GetWaveformRef (ts_index);
        if (!wfTableName)
            continue;
        for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
        {
            bool jam_actual_expr_bad_value = true, jam_error_expr_bad_value = true;
            const Expr *ts_period_expr = GetClockUserPeriodExpr (*clockItr, ts_index);
            if (need_MTD)
                ResolveMTDPeriods(ts_index, *clockItr);
            if ((ts_period_expr != NULL) && (ts_period_expr -> GetName (0, TRUE) != NULL))
            {
                jam_actual_expr_bad_value = false;
                Expr *actual_per_ee = TSDataPtr -> GetClockActualPeriodExpr (*clockItr);
                if (actual_per_ee == NULL)
                {
                    actual_per_ee = CreateNamedExpression (wfTableName, clockToPeriodExprNameMap[*clockItr]);
                    if (actual_per_ee != NULL)
                    {
                        actual_per_ee -> FixType (ExprType("S"));
                        TSDataPtr -> SetClockActualPeriodExpr (*clockItr, actual_per_ee);
                    }
                }
                if (actual_per_ee != NULL)
                {
                    Expr *actual_freq_ee = TSDataPtr -> GetClockActualFreqExpr (*clockItr);
                    if (actual_freq_ee == NULL)
                    {
                        actual_freq_ee = CreateNamedExpression (wfTableName, clockToFrequencyExprNameMap[*clockItr]);
                        if (actual_freq_ee != NULL)
                        {
                            actual_freq_ee -> FixType (ExprType("Hz"));
                            char buff_actual_freq[8192];
                            sprintf (buff_actual_freq, "evConvertToFrequency(%s)", actual_per_ee -> GetName (0, TRUE));
                            actual_freq_ee -> Change (buff_actual_freq);
                            TSDataPtr -> SetClockActualFreqExpr (*clockItr, actual_freq_ee);
                        }
                    }
                    char buff_actual_period[8192];
                    if (need_MTD) {
			// In MTD the actual period is reverse computed from the first slice as:
			// 	(actual period * data ratio * period ratio) / domain_ratio
                        Expr *first_mtd_act = TSDataPtr -> GetMTDPeriodExpr(*clockItr, 0, true);
                        sprintf(buff_actual_period, "(%s*%d*%d)/%d", first_mtd_act -> GetName(0, TRUE), GetDataRatio(0), GetPeriodRatio(0), GetDomainRatio(0));
                    }
                    else
                    sprintf (buff_actual_period, "ActualPeriod(%s,%s,%d)", resolved_base_period_expr -> GetName (0, TRUE), ts_period_expr -> GetName (0, TRUE), *clockItr);
                    // Update the actual period expression (if needed)
                    boolean PerExprChanged = TRUE;
                    const char *actual_per_ee_string = actual_per_ee -> GetString ();
                    if ((actual_per_ee_string != NULL) && (strcmp (actual_per_ee_string, buff_actual_period) == 0))
                    {
                        PerExprChanged = FALSE;
                    }
                    if (PerExprChanged == TRUE)
                    {
                        actual_per_ee -> Change (buff_actual_period);
                        if (actual_freq_ee != NULL)
                        {
                            actual_freq_ee -> FixType (ExprType("Hz"));
                            char buff_actual_freq[8192];
                            sprintf (buff_actual_freq, "evConvertToFrequency(%s)", actual_per_ee -> GetName (0, TRUE));
                            actual_freq_ee -> Change (buff_actual_freq);
                        }
                    }
                    else if (actual_per_ee -> IsStatusFlagSet (JAMMED))
                    { // if jammed earlier due to error, unjam them
                        actual_per_ee -> UnJam ();
                    }
                    if (actual_freq_ee != NULL)
                    {
                        // UnJam the actual_freq expression (if needed)
                        if (actual_freq_ee -> IsStatusFlagSet (JAMMED))
                        { // if jammed earlier due to error, unjam them
                            actual_freq_ee -> UnJam ();
                        }
                    }
                    Expr *error_per_ee = TSDataPtr -> GetClockErrorPeriodExpr (*clockItr);
                    if (error_per_ee == NULL)
                    {
                        error_per_ee = CreateNamedExpression (wfTableName, clockToPeriodErrorExprNameMap[*clockItr]);
                        if (error_per_ee != NULL)
                        {
                            error_per_ee -> FixType (ExprType("S"));
                            TSDataPtr -> SetClockErrorPeriodExpr (*clockItr, error_per_ee);
                        }
                    }
                    if (error_per_ee != NULL)
                    {
                        Expr *error_freq_ee = TSDataPtr -> GetClockErrorFreqExpr (*clockItr);
                        if (error_freq_ee == NULL)
                        {
                            const Expr *ts_freq_expr = GetClockUserFreqExpr (*clockItr,  ts_index);
                            if ((ts_freq_expr != NULL) && (actual_freq_ee != NULL))
                            {
                                error_freq_ee = CreateNamedExpression (wfTableName, clockToFrequencyErrorExprNameMap[*clockItr]);
                                if (error_freq_ee != NULL)
                                {
                                    error_freq_ee -> FixType (ExprType("Hz"));
                                    char buff_error_freq[8192];
                                    sprintf (buff_error_freq, "%s-%s", actual_freq_ee -> GetName (0, TRUE), ts_freq_expr -> GetName (0, TRUE));
                                    error_freq_ee -> Change (buff_error_freq);
                                    TSDataPtr -> SetClockErrorFreqExpr (*clockItr, error_freq_ee);
                                }
                            }
                        }
                        // Update the period error expression (if needed)
                        const char *actual_per_ee_name = actual_per_ee -> GetName (0, TRUE);
                        if (actual_per_ee_name != NULL)
                        {
                            jam_error_expr_bad_value = false;
                            char buff_error_period[8192];
                            sprintf (buff_error_period, "%s-%s", actual_per_ee_name, ts_period_expr -> GetName (0, TRUE));
                            boolean PErrExprChanged = TRUE;
                            const char *perr_ee_string = error_per_ee -> GetString ();
                            if ((perr_ee_string != NULL) && (strcmp (perr_ee_string, buff_error_period) == 0))
                            {
                                PErrExprChanged = FALSE;
                            }
                            if (PErrExprChanged == TRUE)
                            {
                                error_per_ee -> Change (buff_error_period);
                                Expr *actual_freq_ee2 = TSDataPtr -> GetClockActualFreqExpr (*clockItr);
                                const Expr *ts_freq_expr = GetClockUserFreqExpr (*clockItr,  ts_index);
                                if ((actual_freq_ee2 != NULL) && (ts_freq_expr != NULL))
                                {
                                    char buff_error_freq[8192];
                                    sprintf (buff_error_freq, "%s-%s", 
                                             actual_freq_ee2 -> GetName (0, TRUE), ts_freq_expr -> GetName (0, TRUE));
                                    error_freq_ee -> Change (buff_error_freq);
                                }
                            }
                            else if (error_per_ee -> IsStatusFlagSet (JAMMED))
                            { // if jammed earlier due to error, unjam them
                                error_per_ee -> UnJam ();
                            }
                            if (error_freq_ee != NULL)
                            {
                                // UnJam the error_freq expression (if needed)
                                if (error_freq_ee -> IsStatusFlagSet (JAMMED))
                                { // if jammed earlier due to error, unjam them
                                    error_freq_ee -> UnJam ();
                                }
                            }
                        }
                    }
                }
            } // if ((ts_period_expr != NULL) && ...)
            else
            {
                // clean up any expressions for clocks that may have gone away
                Expr *actual_per_ee = TSDataPtr -> GetClockActualPeriodExpr (*clockItr);
                if (actual_per_ee)
                {
                    TSDataPtr -> SetClockActualPeriodExpr (*clockItr, NULL);
                    delete actual_per_ee;
                }
                Expr *actual_freq_ee = TSDataPtr -> GetClockActualFreqExpr (*clockItr);
                if (actual_freq_ee)
                {
                    TSDataPtr -> SetClockActualFreqExpr (*clockItr, NULL);
                    delete actual_freq_ee;
                }
                Expr *error_per_ee = TSDataPtr->GetClockErrorPeriodExpr(*clockItr); 
                if (error_per_ee)
                {
                    TSDataPtr->SetClockErrorPeriodExpr(*clockItr, NULL); 
                    delete error_per_ee;
                }
                Expr *error_freq_ee = TSDataPtr -> GetClockErrorFreqExpr (*clockItr);
                if (error_freq_ee)
                {
                    TSDataPtr -> SetClockErrorFreqExpr (*clockItr, NULL);
                    delete error_freq_ee;
                }
            }
            if (jam_actual_expr_bad_value == true)
            {
                Expr *actual_per_ee = TSDataPtr -> GetClockActualPeriodExpr (*clockItr);
                if (actual_per_ee != NULL)
                {
                    actual_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *actual_freq_ee = TSDataPtr -> GetClockActualFreqExpr (*clockItr);
                if (actual_freq_ee != NULL)
                {
                    actual_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_actual_expr_bad_value == true)
            if (jam_error_expr_bad_value == true)
            {
                Expr *error_per_ee = TSDataPtr -> GetClockErrorPeriodExpr (*clockItr);
                if (error_per_ee != NULL)
                {
                    error_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *error_freq_ee = TSDataPtr -> GetClockErrorFreqExpr (*clockItr);
                if (error_freq_ee != NULL)
                {
                    error_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_error_expr_bad_value == true)
        }
    } // for (int ts_index = 0; ...)

    //
    // Resolve period expressions for the sync timesets
    int first_pp_sync_timeset_index = -1;
    // Process all the SyncTimeSet actual period and period error expressions
    int num_sync_timesets = NumSyncTimeSets ();
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++)
    {
        EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
        if (SyncTSDataPtr != NULL)
        {
            if ((first_pp_sync_timeset_index == -1) && (SyncTSDataPtr -> GetA0PrimaryPeriod () == true))
            {
                first_pp_sync_timeset_index = sync_ts_index;
            } // if ((first_pp_sync_timeset_index == -1) && ...)
            bool jam_actual_a0_expr_bad_value = true, jam_error_a0_expr_bad_value = true;
            Expr *sync_ts_a0_period_expr = SyncTSDataPtr -> GetA0PeriodExpr ();
            const char *sync_ts_name = SyncTSDataPtr -> GetSyncTimeSetName ();
            if ((sync_ts_a0_period_expr != NULL) && (sync_ts_a0_period_expr -> GetName (0, TRUE) != NULL) && (sync_ts_name != NULL))
            {
                jam_actual_a0_expr_bad_value = false;
                Expr *actual_a0_per_ee = SyncTSDataPtr -> GetA0ActualPeriodExpr ();
                if (actual_a0_per_ee == NULL)
                {
                    actual_a0_per_ee = CreateNamedExpression (sync_ts_name, EV_ACTUAL_A0_PERIOD_NAME);
                    if (actual_a0_per_ee != NULL)
                    {
                        actual_a0_per_ee -> FixType (ExprType("S"));
                        SyncTSDataPtr -> SetA0ActualPeriodExpr (actual_a0_per_ee);
                    }
                }
                if (actual_a0_per_ee != NULL)
                {
                    Expr *actual_a0_freq_ee = SyncTSDataPtr -> GetA0ActualFreqExpr ();
                    if (actual_a0_freq_ee == NULL)
                    {
                        actual_a0_freq_ee = CreateNamedExpression (sync_ts_name, EV_ACTUAL_A0_FREQUENCY_NAME);
                        if (actual_a0_freq_ee != NULL)
                        {
                            actual_a0_freq_ee -> FixType (ExprType("Hz"));
                            char buff_actual_a0_freq[8192];
                            sprintf (buff_actual_a0_freq, "evConvertToFrequency(%s)", actual_a0_per_ee -> GetName (0, TRUE));
                            actual_a0_freq_ee -> Change (buff_actual_a0_freq);
                            SyncTSDataPtr -> SetA0ActualFreqExpr (actual_a0_freq_ee);
                        }
                    }
                    char buff_actual_a0_period[8192];
                    sprintf (buff_actual_a0_period, "ActualPeriod(%s,%s,0)", resolved_base_period_expr -> GetName (0, TRUE), sync_ts_a0_period_expr -> GetName (0, TRUE));
                    // Update the actual period expression (if needed)
                    boolean A0PerExprChanged = TRUE;
                    const char *actual_a0_per_ee_string = actual_a0_per_ee -> GetString ();
                    if ((actual_a0_per_ee_string != NULL) && (strcmp (actual_a0_per_ee_string, buff_actual_a0_period) == 0))
                    {
                        A0PerExprChanged = FALSE;
                    }
                    if (A0PerExprChanged == TRUE)
                    {
                        actual_a0_per_ee -> Change (buff_actual_a0_period);
                    }
                    else if (actual_a0_per_ee -> IsStatusFlagSet (JAMMED))
                    { // if jammed earlier due to error, unjam them
                        actual_a0_per_ee -> UnJam ();
                    }
                    if (actual_a0_freq_ee != NULL)
                    {
                        // UnJam the a0_actual_freq expression (if needed)
                        if (actual_a0_freq_ee -> IsStatusFlagSet (JAMMED))
                        { // if jammed earlier due to error, unjam them
                            actual_a0_freq_ee -> UnJam ();
                        }
                    }
                    Expr *error_a0_per_ee = SyncTSDataPtr -> GetA0ErrorPeriodExpr ();
                    if (error_a0_per_ee == NULL)
                    {
                        error_a0_per_ee = CreateNamedExpression (sync_ts_name, EV_A0_PERIOD_ERROR_NAME);
                        if (error_a0_per_ee != NULL)
                        {
                            error_a0_per_ee -> FixType (ExprType("S"));
                            SyncTSDataPtr -> SetA0ErrorPeriodExpr (error_a0_per_ee);
                        }
                    }
                    if (error_a0_per_ee != NULL)
                    {
                        Expr *error_a0_freq_ee = SyncTSDataPtr -> GetA0ErrorFreqExpr ();
                        if (error_a0_freq_ee == NULL)
                        {
                            Expr *sync_ts_a0_freq_expr = SyncTSDataPtr -> GetA0FrequencyExpr ();
                            if ((sync_ts_a0_freq_expr != NULL) && (actual_a0_freq_ee != NULL))
                            {
                                error_a0_freq_ee = CreateNamedExpression (sync_ts_name, EV_A0_FREQUENCY_ERROR_NAME);
                                if (error_a0_freq_ee != NULL)
                                {
                                    error_a0_freq_ee -> FixType (ExprType("Hz"));
                                    char buff_error_a0_freq[8192];
                                    sprintf (buff_error_a0_freq, "%s-%s", actual_a0_freq_ee -> GetName (0, TRUE), sync_ts_a0_freq_expr -> GetName (0, TRUE));
                                    error_a0_freq_ee -> Change (buff_error_a0_freq);
                                    SyncTSDataPtr -> SetA0ErrorFreqExpr (error_a0_freq_ee);
                                }
                            }
                        }
                        // Update the period error expression (if needed)
                        const char *actual_a0_per_ee_name = actual_a0_per_ee -> GetName (0, TRUE);
                        if (actual_a0_per_ee_name != NULL)
                        {
                            jam_error_a0_expr_bad_value = false;
                            char buff_error_a0_period[8192];
                            sprintf (buff_error_a0_period, "%s-%s", actual_a0_per_ee_name, sync_ts_a0_period_expr -> GetName (0, TRUE));
                            boolean A0PErrExprChanged = TRUE;
                            const char *a0_perr_ee_string = error_a0_per_ee -> GetString ();
                            if ((a0_perr_ee_string != NULL) && (strcmp (a0_perr_ee_string, buff_error_a0_period) == 0))
                            {
                                A0PErrExprChanged = FALSE;
                            }
                            if (A0PErrExprChanged == TRUE)
                            {
                                error_a0_per_ee -> Change (buff_error_a0_period);
                            }
                            else if (error_a0_per_ee -> IsStatusFlagSet (JAMMED))
                            { // if jammed earlier due to error, unjam them
                                error_a0_per_ee -> UnJam ();
                            }
                            if (error_a0_freq_ee != NULL)
                            {
                                // UnJam the a0_error_freq expression (if needed)
                                if (error_a0_freq_ee -> IsStatusFlagSet (JAMMED))
                                { // if jammed earlier due to error, unjam them
                                    error_a0_freq_ee -> UnJam ();
                                }
                            }
                        }
                    }
                }
            } // if ((sync_ts_a0_period_expr != NULL) && ...)
            if (jam_actual_a0_expr_bad_value == true)
            {
                Expr *actual_a0_per_ee = SyncTSDataPtr -> GetA0ActualPeriodExpr ();
                if (actual_a0_per_ee != NULL)
                {
                    actual_a0_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *actual_a0_freq_ee = SyncTSDataPtr -> GetA0ActualFreqExpr ();
                if (actual_a0_freq_ee != NULL)
                {
                    actual_a0_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_actual_a0_expr_bad_value == true)
            if (jam_error_a0_expr_bad_value == true)
            {
                Expr *error_a0_per_ee = SyncTSDataPtr -> GetA0ErrorPeriodExpr ();
                if (error_a0_per_ee != NULL)
                {
                    error_a0_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *error_a0_freq_ee = SyncTSDataPtr -> GetA0ErrorFreqExpr ();
                if (error_a0_freq_ee != NULL)
                {
                    error_a0_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_error_a0_expr_bad_value == true)
        } // if (SyncTSDataPtr != NULL)
    } // for (int sync_ts_index = 0; ...)
    //
    // Process all the Instrument Rows actual period and period error expressions
    bool contains_non_instr_pp = ((first_pp_timeset_index != -1) || (first_pp_sync_timeset_index != -1)) ? true : false;
    // Step 1 : Ensure all the necessary named expressions are created and ready for use
    int num_instruments = GetNumInstrumentRows ();
    EV_InstrumentRowData **InstDataPtrArray = new EV_InstrumentRowData *[num_instruments];
    for (int inst_index = 0; inst_index < num_instruments; inst_index++)
    {
        InstDataPtrArray[inst_index] = NULL;  // defaults to NULL pointer
        EV_InstrumentRowData *InstDataPtr = GetInstrumentRowData (inst_index);
        if (InstDataPtr != NULL)
        {
            InstDataPtrArray[inst_index] = InstDataPtr;  // store the pointer to the inst_index'th element
            char buff[16384];
            sprintf(buff, "Instrument.Row%d", inst_index);
            bool jam_actual_t0_expr_bad_value = true, jam_error_t0_expr_bad_value = true;
            Expr *inst_t0_period_expr = InstDataPtr -> GetCellExpr (EV_IR_T0_PERIOD);
            if ((inst_t0_period_expr != NULL) && (inst_t0_period_expr -> GetName (0, TRUE) != NULL))
            {
                jam_actual_t0_expr_bad_value = false;
                Expr *actual_t0_per_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ACTUAL_PERIOD);
                if (actual_t0_per_ee == NULL)
                {
                    actual_t0_per_ee = CreateNamedExpression (buff, EV_ACTUAL_INST_PERIOD_NAME);
                    if (actual_t0_per_ee != NULL)
                    {
                        actual_t0_per_ee -> FixType (ExprType("S"));
                        InstDataPtr -> SetCellExpr (EV_IR_T0_ACTUAL_PERIOD, actual_t0_per_ee);
                    }
                }
                Expr *hsio_refclk_period_expr = InstDataPtr -> GetCellExpr (EV_IR_HSIO_REFCLK_PERIOD);
                if (hsio_refclk_period_expr == NULL)
                {
                    hsio_refclk_period_expr = CreateNamedExpression (buff, EV_INST_HSIO_REFCLK_NAME);
                    if (hsio_refclk_period_expr != NULL)
                    {
                        hsio_refclk_period_expr -> FixType (ExprType("S"));
                        hsio_refclk_period_expr -> SetRunTimeVariant (); // Make this RTV so it stays in Ev_exec
                        InstDataPtr -> SetCellExpr (EV_IR_HSIO_REFCLK_PERIOD, hsio_refclk_period_expr);
                    }
                }
                Expr *hsio_m_n_subrate_expr = InstDataPtr -> GetCellExpr (EV_IR_HSIO_M_N_SUBRATE);
                if (hsio_m_n_subrate_expr == NULL)
                {
                    hsio_m_n_subrate_expr = CreateNamedExpression (buff, EV_INST_HSIO_M_N_SUBRATE_NAME);
                    if (hsio_m_n_subrate_expr != NULL)
                    {
                        hsio_m_n_subrate_expr -> FixType (EXPR_INTEGER);
                        hsio_m_n_subrate_expr -> SetRunTimeVariant (); // Make this RTV so it stays in Ev_exec
                        InstDataPtr -> SetCellExpr (EV_IR_HSIO_M_N_SUBRATE, hsio_m_n_subrate_expr);
                    }
                }
                // If any non-instrument contains PP selection and HSIO instrument also contains PP selection
                // they need to track each other, hence make sure ratio period/freq expression are created and ready for use
                if ((contains_non_instr_pp == true) && (InstDataPtr -> GetPrimaryPeriod () == true))
                {
                    Expr *hsio_ratio_period_expr = InstDataPtr -> GetCellExpr (EV_IR_HSIO_T0_RATIO_PERIOD);
                    if (hsio_ratio_period_expr == NULL)
                    {
                        hsio_ratio_period_expr = CreateNamedExpression (buff, EV_INST_HSIO_RATIO_PERIOD_NAME);
                        if (hsio_ratio_period_expr != NULL)
                        {
                            hsio_ratio_period_expr -> FixType (ExprType("S"));
                            InstDataPtr -> SetCellExpr (EV_IR_HSIO_T0_RATIO_PERIOD, hsio_ratio_period_expr);
                        }
                    }
                    // const Expr *inst_t0_period_expr = InstDataPtr -> GetCellExpr (EV_IR_T0_PERIOD);
                    if (inst_t0_period_expr != NULL)
                    {
                        if (hsio_ratio_period_expr != NULL)
                        {
                            char buffer_new_hsio_ratio_period_string[2048];
                            buffer_new_hsio_ratio_period_string[0] = '\0';
                            // Find the first non-instrument PP row
                            if (first_pp_timeset_index != -1)
                            {
                                EV_TimeSetData *TSDataPtr = GetTimeSetData (first_pp_timeset_index);
                                Clock ppClock = (TSDataPtr) ? TSDataPtr->GetFirstPrimaryPeriod() : NoClock;
                                if (ppClock != NoClock)
                                {
                                    const Expr *ts_t0_or_c0_period_expr = GetClockUserPeriodExpr (ppClock, first_pp_timeset_index);
                                    Expr *actual_t0_or_c0_per_ee = TSDataPtr -> GetClockActualPeriodExpr (ppClock);
                                    if ((ts_t0_or_c0_period_expr != NULL) && (actual_t0_or_c0_per_ee != NULL))
                                    {
                                        // build the period ratio expression using ts_t0_or_c0_period_expr and actual_t0_or_c0_per_ee
                                        sprintf (buffer_new_hsio_ratio_period_string, "evHsioRatioPeriod(%s,%s,%s)", inst_t0_period_expr -> GetName (0, TRUE), ts_t0_or_c0_period_expr -> GetName (0, TRUE), actual_t0_or_c0_per_ee -> GetName (0, TRUE));
                                    } // if ((ts_t0_or_c0_period_expr != NULL) && ...)
                                }
                            } // if (first_pp_timeset_index != -1)
                            else if (first_pp_sync_timeset_index != -1)
                            {
                                EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (first_pp_sync_timeset_index);
                                if (SyncTSDataPtr != NULL)
                                {
                                    Expr *sync_ts_a0_period_expr = SyncTSDataPtr -> GetA0PeriodExpr ();
                                    Expr *a0_actual_period_expr = SyncTSDataPtr -> GetA0ActualPeriodExpr ();
                                    if ((sync_ts_a0_period_expr != NULL) && (a0_actual_period_expr))
                                    {
                                        // build the period ratio expression using sync_ts_a0_period_expr and a0_actual_period_expr
                                        sprintf (buffer_new_hsio_ratio_period_string, "evHsioRatioPeriod(%s,%s,%s)", inst_t0_period_expr -> GetName (0, TRUE), sync_ts_a0_period_expr -> GetName (0, TRUE), a0_actual_period_expr -> GetName (0, TRUE));
                                    } // if ((sync_ts_a0_period_expr != NULL) && ...)
                                } // if (SyncTSDataPtr != NULL)
                            } // else if (first_pp_sync_timeset_index != -1)
                            // Update the hsio_ratio_period_expr with new expression (if needed)
                            const char *hsio_ratio_period_expr_string = hsio_ratio_period_expr -> GetString ();
                            if ((hsio_ratio_period_expr_string == NULL) || (strcmp (hsio_ratio_period_expr_string, buffer_new_hsio_ratio_period_string) != 0))
                            {
                                hsio_ratio_period_expr -> Change (buffer_new_hsio_ratio_period_string);
                            } // if ((hsio_ratio_period_expr_string == NULL) || ...)
                            Expr *hsio_ratio_freq_expr = InstDataPtr -> GetCellExpr (EV_IR_HSIO_T0_RATIO_FREQ);
                            if (hsio_ratio_freq_expr == NULL)
                            {
                                hsio_ratio_freq_expr = CreateNamedExpression (buff, EV_INST_HSIO_RATIO_FREQ_NAME);
                                if (hsio_ratio_freq_expr != NULL)
                                {
                                    hsio_ratio_freq_expr -> FixType (ExprType("Hz"));
                                    char buff_hsio_freq_expr_string[8192];
                                    sprintf (buff_hsio_freq_expr_string, "evConvertToFrequency(%s)", hsio_ratio_period_expr -> GetName (0, TRUE));
                                    hsio_ratio_freq_expr -> Change (buff_hsio_freq_expr_string);
                                    InstDataPtr -> SetCellExpr (EV_IR_HSIO_T0_RATIO_FREQ, hsio_ratio_freq_expr);
                                } // if (hsio_ratio_freq_expr != NULL)
                            } // if (hsio_ratio_freq_expr == NULL)
                        } // if (hsio_ratio_period_expr != NULL)
                    } // if (inst_t0_period_expr != NULL)
                } // if ((contains_non_instr_pp == true) && ...)
                if ((actual_t0_per_ee != NULL) && (hsio_refclk_period_expr != NULL) && (hsio_m_n_subrate_expr != NULL))
                {
                    Expr *actual_t0_freq_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ACTUAL_FREQ);
                    if (actual_t0_freq_ee == NULL)
                    {
                        actual_t0_freq_ee = CreateNamedExpression (buff, EV_ACTUAL_INST_FREQUENCY_NAME);
                        if (actual_t0_freq_ee != NULL)
                        {
                            actual_t0_freq_ee -> FixType (ExprType("Hz"));
                            char buff_actual_t0_freq[8192];
                            sprintf (buff_actual_t0_freq, "evConvertToFrequency(%s)", actual_t0_per_ee -> GetName (0, TRUE));
                            actual_t0_freq_ee -> Change (buff_actual_t0_freq);
                            InstDataPtr -> SetCellExpr (EV_IR_T0_ACTUAL_FREQ, actual_t0_freq_ee);
                        }
                    }
                    char buff_actual_t0_period[8192];
                    sprintf (buff_actual_t0_period, "evHsioHardwarePeriod(%s,%s)",
                             hsio_refclk_period_expr -> GetName (0, TRUE), hsio_m_n_subrate_expr -> GetName (0, TRUE));
                    // Update the actual period expression (if needed)
                    boolean T0PerExprChanged = TRUE;
                    const char *actual_t0_per_ee_string = actual_t0_per_ee -> GetString ();
                    if ((actual_t0_per_ee_string != NULL) && (strcmp (actual_t0_per_ee_string, buff_actual_t0_period) == 0))
                    {
                        T0PerExprChanged = FALSE;
                    }
                    if (T0PerExprChanged == TRUE)
                    {
                        actual_t0_per_ee -> Change (buff_actual_t0_period);
                    }
                    else if (actual_t0_per_ee -> IsStatusFlagSet (JAMMED))
                    { // if jammed earlier due to error, unjam them
                        actual_t0_per_ee -> UnJam ();
                    }
                    if (actual_t0_freq_ee != NULL)
                    {
                        // UnJam the a0_actual_freq expression (if needed)
                        if (actual_t0_freq_ee -> IsStatusFlagSet (JAMMED))
                        { // if jammed earlier due to error, unjam them
                            actual_t0_freq_ee -> UnJam ();
                        }
                    }
                    Expr *error_t0_per_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ERROR_PERIOD);
                    if (error_t0_per_ee == NULL)
                    {
                        error_t0_per_ee = CreateNamedExpression (buff, EV_INST_PERIOD_ERROR_NAME);
                        if (error_t0_per_ee != NULL)
                        {
                            error_t0_per_ee -> FixType (ExprType("S"));
                            InstDataPtr -> SetCellExpr (EV_IR_T0_ERROR_PERIOD, error_t0_per_ee);
                        }
                    }
                    if (error_t0_per_ee != NULL)
                    {
                        Expr *error_t0_freq_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ERROR_FREQ);
                        if (error_t0_freq_ee == NULL)
                        {
                            Expr *inst_t0_freq_expr = InstDataPtr -> GetCellExpr (EV_IR_T0_FREQ);
                            if ((inst_t0_freq_expr != NULL) && (actual_t0_freq_ee != NULL))
                            {
                                error_t0_freq_ee = CreateNamedExpression (buff, EV_INST_FREQUENCY_ERROR_NAME);
                                if (error_t0_freq_ee != NULL)
                                {
                                    error_t0_freq_ee -> FixType (ExprType("Hz"));
                                    char buff_error_t0_freq[8192];
                                    sprintf (buff_error_t0_freq, "%s-%s", actual_t0_freq_ee -> GetName (0, TRUE), inst_t0_freq_expr -> GetName (0, TRUE));
                                    error_t0_freq_ee -> Change (buff_error_t0_freq);
                                    InstDataPtr -> SetCellExpr (EV_IR_T0_ERROR_FREQ, error_t0_freq_ee);
                                }
                            }
                        }
                        // Update the period error expression (if needed)
                        const char *actual_t0_per_ee_name = actual_t0_per_ee -> GetName (0, TRUE);
                        if (actual_t0_per_ee_name != NULL)
                        {
                            jam_error_t0_expr_bad_value = false;
                            char buff_error_t0_period[8192];
                            sprintf (buff_error_t0_period, "%s-%s", actual_t0_per_ee_name, inst_t0_period_expr -> GetName (0, TRUE));
                            boolean T0PErrExprChanged = TRUE;
                            const char *t0_perr_ee_string = error_t0_per_ee -> GetString ();
                            if ((t0_perr_ee_string != NULL) && (strcmp (t0_perr_ee_string, buff_error_t0_period) == 0))
                            {
                                T0PErrExprChanged = FALSE;
                            }
                            if (T0PErrExprChanged == TRUE)
                            {
                                error_t0_per_ee -> Change (buff_error_t0_period);
                            }
                            else if (error_t0_per_ee -> IsStatusFlagSet (JAMMED))
                            { // if jammed earlier due to error, unjam them
                                error_t0_per_ee -> UnJam ();
                            }
                            if (error_t0_freq_ee != NULL)
                            {
                                // UnJam the a0_error_freq expression (if needed)
                                if (error_t0_freq_ee -> IsStatusFlagSet (JAMMED))
                                { // if jammed earlier due to error, unjam them
                                    error_t0_freq_ee -> UnJam ();
                                }
                            }
                        }
                    }
                }
            } // if ((sync_ts_t0_period_expr != NULL) && ...)
            if (jam_actual_t0_expr_bad_value == true)
            {
                Expr *actual_t0_per_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ACTUAL_PERIOD);
                if (actual_t0_per_ee != NULL)
                {
                    actual_t0_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *actual_t0_freq_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ACTUAL_FREQ);
                if (actual_t0_freq_ee != NULL)
                {
                    actual_t0_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_actual_t0_expr_bad_value == true)
            if (jam_error_t0_expr_bad_value == true)
            {
                Expr *error_t0_per_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ERROR_PERIOD);
                if (error_t0_per_ee != NULL)
                {
                    error_t0_per_ee -> Jam (TR_NO_FLOAT);
                }
                Expr *error_t0_freq_ee = InstDataPtr -> GetCellExpr (EV_IR_T0_ERROR_FREQ);
                if (error_t0_freq_ee != NULL)
                {
                    error_t0_freq_ee -> Jam (TR_NO_FLOAT);
                }
            } // if (jam_error_a0_expr_bad_value == true)
        } // if (InstDataPtr != NULL)
    } // for (int inst_index = 0; ...)

    int relativeIndex(0);
    //
    // Step 2 : Ensure all the instrument expressions have correct expression function call
    for (int outer_inst_index = 0; outer_inst_index < num_instruments; outer_inst_index++)
    {
        EV_InstrumentRowData *OuterInstDataPtr = InstDataPtrArray[outer_inst_index];
        if (OuterInstDataPtr != NULL)
        {
            Expr *outer_hsio_refclk_period_expr = OuterInstDataPtr -> GetCellExpr (EV_IR_HSIO_REFCLK_PERIOD);
            Expr *outer_hsio_m_n_subrate_expr   = OuterInstDataPtr -> GetCellExpr (EV_IR_HSIO_M_N_SUBRATE);
            if ((outer_hsio_refclk_period_expr != NULL) && (outer_hsio_m_n_subrate_expr != NULL))
            {
                char buffer_new_hsio_refclk_period_string[16384];
                char buffer_new_hsio_m_n_subrate_string[16384];
                buffer_new_hsio_refclk_period_string[0] = '\0';
                buffer_new_hsio_m_n_subrate_string[0] = '\0';
                sprintf (buffer_new_hsio_refclk_period_string, "evHsioClkPeriod(%d,", relativeIndex);
                sprintf (buffer_new_hsio_m_n_subrate_string, "evHsioMNSubRate(%d,", relativeIndex);
                bool add_comma = false;
                for (int inner_inst_index = 0; inner_inst_index < num_instruments; inner_inst_index++)
                {
                    EV_InstrumentRowData *InnerInstDataPtr = InstDataPtrArray[inner_inst_index];
                    if (InnerInstDataPtr != NULL)
                    {
                        const Expr *inner_pins_expr = InnerInstDataPtr -> GetCellExpr (EV_IR_PINS);
                        bool use_hsio_ratio_period_expr = false;
                        if ((contains_non_instr_pp == true) && (InnerInstDataPtr -> GetPrimaryPeriod () == true))
                        {
                            use_hsio_ratio_period_expr = true;
                        } // if ((contains_non_instr_pp == true) && ...)
                        const Expr *inner_user_period_value_expr = InnerInstDataPtr -> GetCellExpr ((use_hsio_ratio_period_expr == true) ? EV_IR_HSIO_T0_RATIO_PERIOD : EV_IR_T0_PERIOD);
                        const bool inner_pp = InnerInstDataPtr -> GetPrimaryPeriod ();
                        if ((inner_pins_expr != NULL) && (inner_user_period_value_expr != NULL))
                        {
                            char local_buffer[1024];
                            local_buffer[0] = '\0';
                            sprintf (local_buffer, "%s,%s,%d", inner_pins_expr -> GetName (0, TRUE), inner_user_period_value_expr -> GetName (0, TRUE), (inner_pp == true) ? 1 : 0);
                            if (add_comma == true)
                            {
                                strcat (buffer_new_hsio_refclk_period_string, ",");
                                strcat (buffer_new_hsio_m_n_subrate_string, ",");
                            }
                            strcat (buffer_new_hsio_refclk_period_string, local_buffer);
                            strcat (buffer_new_hsio_m_n_subrate_string, local_buffer);
                            add_comma = true;
                        } // if ((inner_pins_expr != NULL) && ...)
                    } // if (InnerInstDataPtr != NULL)
                } // for (int inner_inst_index = 0; ...)
                strcat (buffer_new_hsio_refclk_period_string, ")");
                strcat (buffer_new_hsio_m_n_subrate_string, ")");
                // Check whether we need to update the expression or not
                const char *outer_hsio_refclk_period_expr_string = outer_hsio_refclk_period_expr -> GetString ();
                if ((outer_hsio_refclk_period_expr_string == NULL) || (strcmp (outer_hsio_refclk_period_expr_string, buffer_new_hsio_refclk_period_string) != 0))
                {
                    outer_hsio_refclk_period_expr -> Change (buffer_new_hsio_refclk_period_string);
                } // if ((outer_hsio_refclk_period_expr_string == NULL) || ...)
                const char *outer_hsio_m_n_subrate_expr_string = outer_hsio_m_n_subrate_expr -> GetString ();
                if ((outer_hsio_m_n_subrate_expr_string == NULL) || (strcmp (outer_hsio_m_n_subrate_expr_string, buffer_new_hsio_m_n_subrate_string) != 0))
                {
                    outer_hsio_m_n_subrate_expr -> Change (buffer_new_hsio_m_n_subrate_string);
                } // if ((outer_hsio_refclk_period_expr == NULL) || ...)
            } // if ((outer_hsio_refclk_period_expr != NULL) && ...)
            ++relativeIndex;
        } // if (InstDataPtr != NULL)
    } // for (int inst_index = 0; ...)
    // No longer need the InstDataPtrArray, delete it
    delete []InstDataPtrArray;
    ConfigActualBase (BasePeriodMode, TRUE);		// Change in Expressiosn can affect the BasePeriod setup
}

// ---------------------------------------------------------------------------

void EV_Clocking::
ConfigActualBase (EVs_BasePeriodModes mode, boolean force_resolve)
{
    // HELP: Send notification to parent about BasePeriod being changed
    const EVO_PatSetup *parentPtr = GetParent ();
    if (parentPtr == NULL) return;
    int num_slice = SliceInfo.GetSize();
    bool need_MTD = ((num_slice > 1) || ((num_slice == 1) && (GetDataRatio(0) > 1)));
    char buff[16384];
    switch (mode)
    {
    case EVs_PrimaryPerMode: { // always redo the primary period rule when called
            const Expr *pers[1024]; // Arbit number
            // Walk the T0PrimaryPeriodArray, C0PrimaryPeriodArray and SyncTSPrimaryPeriodArray
            // and for each PP definition, add a reference to that period expression.
            int n_pers = 0;
            int num_timesets = GetNumWaveformRefs ();
            for (int ts_index = 0; ts_index < num_timesets; ts_index++)
            {
                EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
                if (TSDataPtr == NULL)
                    continue;

                for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
                {
                    if (TSDataPtr -> GetClockPrimaryPeriod (*clockItr) == true)
                    {
                        const Expr *user_period_ee = GetClockMCPeriodExpr (*clockItr, ts_index, need_MTD);
                        if (user_period_ee != NULL)
                        {
                            pers[n_pers] = user_period_ee;
                            n_pers++;
                        }
                    }
                }
            }
            int num_sync_timesets = NumSyncTimeSets ();
            for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++)
            {
                EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
                if (SyncTSDataPtr != NULL)
                {
                    if (SyncTSDataPtr -> GetA0PrimaryPeriod () == true)
                    {
                        const Expr *user_period_ee = SyncTSDataPtr -> GetA0PeriodExpr ();
                        if (user_period_ee != NULL)
                        {
                            pers[n_pers] = user_period_ee;
                            n_pers++;
                        }
                    }
                }
            }
            Expr *act_ee = ObtainActualBasePerExpr ();
            if (act_ee != NULL)
            {
                if (n_pers > 0) {
                    sprintf(buff, "%s%s%s", (need_MTD ? "MTDMasterClock" : "MasterClock"), EV_LPAR, EV_NS(pers[0]->GetName(0,TRUE)));
                    char buff2[8192];
                    for (int ii = 1; ii < n_pers; ii++) {
                        sprintf (buff2, ",%s", EV_NS(pers[ii]->GetName(0,TRUE)));
                        strcat (buff, buff2);
                    }
                    strcat (buff, EV_RPAR);
                    act_ee -> Change (buff);
                    TR_DEBUG2 (PSEQ_SUPPORT, BIT_6, 0, "%s : PrimaryPeriod : %s", EV_NS(parentPtr -> GetFullName ()), buff);
                }
                else {
                    act_ee -> Change ("MasterClock(0s)");
                    TR_DEBUG1(PSEQ_SUPPORT, BIT_6, 0, "%s : PrimaryPeriod : 0s", EV_NS(parentPtr -> GetFullName ()));
                }
            }
        }
        break;
    case EVs_UserBaseMode: // Not supported under DMSD
        break;
    case EVs_PeriodAddrMode: {
            if ((BasePeriodMode != mode) || (force_resolve))
            {
                Expr *act_ee = ObtainActualBasePerExpr ();
                if (act_ee != NULL)
                {
                    act_ee -> Change ("MasterClock(0s)");
                }
                TR_DEBUG1(PSEQ_SUPPORT, BIT_6, 0, "%s : PeriodAdder", EV_NS(parentPtr -> GetFullName ()));
            }
        }
        break;
    case EVs_AutoConfigMode: {
            if ((BasePeriodMode != mode) || (force_resolve))
            {
                const Expr *pers[1024]; // Arbit number
                // Walk each valid TimeSets and SyncTimeSets and get each period to build a big expression.
                int n_pers = 0;
                int num_timesets = GetNumWaveformRefs ();
                for (int ts_index = 0; ts_index < num_timesets; ts_index++)
                {
                    for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
                    {
                        const Expr *user_period_ee =  GetClockMCPeriodExpr (*clockItr, ts_index, need_MTD);
                        if (user_period_ee != NULL)
                        {
                            pers[n_pers] = user_period_ee;
                            n_pers++;
                        }
                    }
                }
                int num_sync_timesets = NumSyncTimeSets ();
                for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++)
                {
                    const EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
                    if (SyncTSDataPtr != NULL)
                    {
                        const char *user_period_string = SyncTSDataPtr -> GetA0UserString ();
                        if ((user_period_string != NULL) && (user_period_string[0] != '\0'))
                        {
                            const Expr *user_period_ee = SyncTSDataPtr -> GetA0PeriodExpr ();
                            if (user_period_ee != NULL)
                            {
                                pers[n_pers] = user_period_ee;
                                n_pers++;
                            }
                        }
                    }
                }
                Expr *act_ee = ObtainActualBasePerExpr ();
                if (act_ee != NULL)
                {
                    if (n_pers > 0)
                    {
                        sprintf(buff, "%s%s%s", (need_MTD ? "MTDMasterClock" : "MasterClock"), EV_LPAR, EV_NS(pers[0]->GetName(0,TRUE)));
                        char buff2[8192];
                        for (int ii = 1; ii < n_pers; ii++)
                        {
                            sprintf (buff2, ",%s", EV_NS(pers[ii]->GetName(0,TRUE)));
                            strcat (buff, buff2);
                        }
                        strcat (buff, EV_RPAR);
                        act_ee -> Change (buff);
                        TR_DEBUG2(PSEQ_SUPPORT, BIT_6, 0, "%s : AutoComputeBasePeriod : %s", EV_NS(parentPtr -> GetFullName ()), buff);
                    }
                    else
                    {
                        act_ee -> Change ("MasterClock(0s)");
                        TR_DEBUG1(PSEQ_SUPPORT, BIT_6, 0, "%s : AutoComputeBasePeriod : 0s", EV_NS(parentPtr -> GetFullName ()));
                    }
                }
            }
        }
        break;
    default: // Unknown base period mode (Not supported under DMSD)
        break;
    }
    // Set the value for ResolveBasePer expression
    Expr *res_ee = ObtainResolvedBasePerExpr ();
    if (res_ee != NULL)
    {
        const char *actual_resolved_base_per_expr_string = res_ee -> GetString ();
        sprintf (buff, "__%s_BasePeriod", parentPtr -> GetFullName ());
        if ((actual_resolved_base_per_expr_string == NULL) || (strcmp (actual_resolved_base_per_expr_string, buff) != 0))
        {
            res_ee -> Change (buff);
            TR_DEBUG1 (PSEQ_SUPPORT, BIT_6, 0, "%s : ResolvedBasePeriod updated", EV_NS(parentPtr -> GetFullName ()));
        }
    }
    BasePeriodMode = mode;
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
CreateNamedExpression (const std::string &name1, const std::string &name2, const std::string &name3) const
{
    Expr *return_value = NULL;
    const EVO_PatSetup *parentPtr = GetParent ();
    if ((parentPtr != NULL) && (!name1.empty())) {
        const SharedString *Name1SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name1.c_str());
        const SharedString *Name2SStr =  name2.empty() ? NULL : EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name2.c_str());
        const SharedString *Name3SStr =  name3.empty() ? NULL : EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name3.c_str());
        Expr *ee = new (BASE_SHARED_SHMINFO) Expr (*parentPtr, Name1SStr, Name2SStr, Name3SStr);
        return_value = ee;
    }
    else {
        return_value = CreateUnnamedExpression ();
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

Expr *EV_Clocking::
CreateUnnamedExpression () const
{
    return new (BASE_SHARED_SHMINFO) Expr ();
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
RenameNamedExpression (Expr *exprPtr, const std::string &name1, const std::string &name2, const std::string &name3) const
{
    bool return_value = false;
    const EVO_PatSetup *parentPtr = GetParent ();
    if ((parentPtr != NULL) && (exprPtr != NULL) && (!name1.empty()) && (!name2.empty())) {
        return_value = true;
        const SharedString *Name1SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name1.c_str());
        const SharedString *Name2SStr =  EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name2.c_str());
        const SharedString *Name3SStr =  name3.empty() ? NULL : EV_CURTP -> GetSharedStringTable ().Submit (EV_PAT_SETUP, name3.c_str());
        exprPtr -> ReName (*parentPtr, Name1SStr, Name2SStr, Name3SStr);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
HasAnyPrimaryPeriodDefined () const
{
    return (((HasTSPrimaryPeriodDefined () == true) || (HasInstTSPrimaryPeriodDefined () == true) || (HasSyncTSPrimaryPeriodDefined () == true)) ? true : false);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
HasTSPrimaryPeriodDefined () const
{
    bool return_value = false;
    int num_timesets = GetNumWaveformRefs ();
    for (int ts_index = 0; ts_index < num_timesets; ts_index++) {
	EV_TimeSetData *TSDataPtr = GetTimeSetData (ts_index);
        if (TSDataPtr == NULL)
            continue;
        for (vector<Clock>::iterator clockItr = clocks.begin(); clockItr != clocks.end(); clockItr++)
        {
            if (TSDataPtr -> GetClockPrimaryPeriod (*clockItr) == true) {
                return_value = true;
                break;
            }
        }
    }
    return(return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
HasSyncTSPrimaryPeriodDefined () const
{
    bool return_value = false;
    int num_sync_timesets = NumSyncTimeSets ();
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    if (SyncTSDataPtr -> GetA0PrimaryPeriod () == true) {
		return_value = true;
		break;
	    }
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
HasInstTSPrimaryPeriodDefined () const
{
    bool return_value = false;
    int num_instruments = GetNumInstrumentRows();
    for (int inst_index = 0; inst_index < num_instruments; inst_index++) {
	EV_InstrumentRowData *InstDataPtr = GetInstrumentRowData (inst_index);
	if (InstDataPtr != NULL) {
	    if (InstDataPtr -> GetPrimaryPeriod () == true) {
		return_value = true;
		break;
	    }
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

bool EV_Clocking::
ChangeSyncTimeSetExpressionNames (int sync_ts_index, const char *new_sync_ts_name)
{
    bool return_value = false;
    int num_sync_timesets = NumSyncTimeSets ();
    if ((sync_ts_index >= 0) && (sync_ts_index < num_sync_timesets) && (new_sync_ts_name != NULL) && (new_sync_ts_name[0] != '\0')) {
	EV_SyncTimeSetData *SyncTSDataPtr = GetSyncTimeSetData (sync_ts_index);
	if (SyncTSDataPtr != NULL) {
	    return_value = true;
	    SyncTSDataPtr -> SetSyncTimeSetName (new_sync_ts_name);
	    Expr *a0_user_expr = SyncTSDataPtr -> GetA0UserExpr ();
	    return_value &= RenameNamedExpression (a0_user_expr, new_sync_ts_name, EV_A0_USER_EXPR_NAME);
	    // After the name of A0UserExpr has been changed, also change expression A0PeriodExpr, A0FrequencyExpr to refer to the new A0UserExpr name.
	    Expr *a0_period_expr = SyncTSDataPtr -> GetA0PeriodExpr ();
	    if ((return_value == true) && (a0_user_expr != NULL) && (a0_period_expr != NULL)) {
		EV_String buff;
		buff.sprintf ("evConvertToPeriod(%s)", a0_user_expr -> GetName (0, TRUE));
		a0_period_expr -> Change (buff.getString ());
	    }
	    return_value &= RenameNamedExpression (a0_period_expr, new_sync_ts_name, EV_A0_PERIOD_EXPR_NAME);
	    Expr *a0_frequency_expr = SyncTSDataPtr -> GetA0FrequencyExpr ();
	    if ((return_value == true) && (a0_user_expr != NULL) && (a0_frequency_expr != NULL)) {
		EV_String buff;
		buff.sprintf ("evConvertToFrequency(%s)", a0_user_expr -> GetName (0, TRUE));
		a0_frequency_expr -> Change (buff.getString ());
	    }
	    return_value &= RenameNamedExpression (a0_frequency_expr, new_sync_ts_name, EV_A0_FREQUENCY_EXPR_NAME);
	    Expr *a0_actual_period_expr = SyncTSDataPtr -> GetA0ActualPeriodExpr ();
	    if (a0_actual_period_expr != NULL) {
		return_value &= RenameNamedExpression (a0_actual_period_expr, new_sync_ts_name, EV_ACTUAL_A0_PERIOD_NAME);
	    }
	    Expr *a0_actual_freq_expr = SyncTSDataPtr -> GetA0ActualFreqExpr ();
	    if (a0_actual_freq_expr != NULL) {
		return_value &= RenameNamedExpression (a0_actual_freq_expr, new_sync_ts_name, EV_ACTUAL_A0_FREQUENCY_NAME);
	    }
	    Expr *a0_error_period_expr = SyncTSDataPtr -> GetA0ErrorPeriodExpr ();
	    if (a0_error_period_expr != NULL) {
		return_value &= RenameNamedExpression (a0_error_period_expr, new_sync_ts_name, EV_A0_PERIOD_ERROR_NAME);
	    }
	    Expr *a0_error_freq_expr = SyncTSDataPtr -> GetA0ErrorFreqExpr ();
	    if (a0_error_freq_expr != NULL) {
		return_value &= RenameNamedExpression (a0_error_freq_expr, new_sync_ts_name, EV_A0_FREQUENCY_ERROR_NAME);
	    }
	}
    }
    return (return_value);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
