/*
  Confidential and Proprietary.  Copyright 2006 by LTX, San Jose, California.
  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
  All Rights Reserved.

  LTX reserves all rights, title and interest with respect to copying,
  modification or the distribution of such software programs and associated
  documentation.

  Description:  This file is the header file for the EV_Clocking class.
  Created:      01/15/07 Niraj Rangwala
  Source:       /vobs/src/4gl/class/PatSetup/Clocking.cxx

*/
#pragma once

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef EVO_TIMESET_HXX
#include <TimeSet.hxx>
#endif

#ifndef POINTER_TYPEDEFS_HXX
#include <pointer_typedefs.hxx>
#endif

#ifndef ARRAY_TYPEDEFS_HXX
#include <array_typedefs.hxx>
#endif

#include "InstrumentRowData.hxx" // for EV_IR_DataFields

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#ifndef DEVICE_HXX
#include <Device.hxx>
#endif

#include "WFTid.hxx"
#include "dev/UTLCommonDigitalSupport.h"

// these names are easy targets for a namespace collision, so protect them
namespace Clocking
{
    enum Clock
    {
        T0,
        C0,
        C1,
        C2,
        C3,
        MaxClock,
        NoClock = -1
    };
    const int A0 = MaxClock; // A0 is different, but sometimes it is useful to include it with the other clocks
}

#define EV_ACTUAL_A0_PERIOD_NAME    "ActualA0Period"
#define EV_ACTUAL_A0_FREQUENCY_NAME "ActualA0Frequency"
#define EV_A0_PERIOD_ERROR_NAME     "A0PeriodError"
#define EV_A0_FREQUENCY_ERROR_NAME  "A0FrequencyError"

#define EV_A0_USER_EXPR_NAME        "A0"
#define EV_A0_PERIOD_EXPR_NAME      "A0Period"
#define EV_A0_FREQUENCY_EXPR_NAME   "A0Frequency"
#define EVt_ACTUAL_BASE_NAME	"ActualBasePeriod"
#define EVt_RESOLVED_BASE_NAME  "ResolvedBasePeriod"
#define EV_LPAR			"("
#define EV_RPAR			")"

enum EVs_BasePeriodModes {
    EVs_PeriodAddrMode,			/* default base value, all period adder */
    EVs_AutoConfigMode,			/* auto compute base period */
    EVs_PrimaryPerMode,			/* primary period */
    EVs_UserBaseMode			/* old style user base period */
};

// ---------------------------------------------------------------------------

class EV_TimeSetSubData {
private:
    bool    PrimaryPeriod;
    ExprPtr ActualPeriodExpr;
    ExprPtr ErrorPeriodExpr;
    ExprPtr ActualFreqExpr;
    ExprPtr ErrorFreqExpr;
    ExprShallowArray DomainPeriodExprs;			// only valid on MTD PatternSetup objects

public:
    EV_TimeSetSubData ();
    ~EV_TimeSetSubData ();
    EV_TimeSetSubData (const EV_TimeSetSubData &other);
    EV_TimeSetSubData &operator= (const EV_TimeSetSubData& other);

    void SetPrimaryPeriod (bool pp);
    bool GetPrimaryPeriod () const;

    void SetActualPeriodExpr (const Expr *ee);
    Expr *GetActualPeriodExpr () const;

    void SetErrorPeriodExpr (const Expr *ee);
    Expr *GetErrorPeriodExpr () const;

    void SetActualFreqExpr (const Expr *ee);
    Expr *GetActualFreqExpr () const;

    void SetErrorFreqExpr (const Expr *ee);
    Expr *GetErrorFreqExpr () const;

    void SetNumSlices(int num);
    void SetMTDGCDExpr(const Expr *ee);
    Expr *GetMTDGCDExpr() const;
    void SetMTDPeriodExpr(int slice_index, bool is_actual, const Expr *ee);
    Expr *GetMTDPeriodExpr(int slice_index, bool is_actual) const;

    void Zap ();
    void DebugDump (FILE *fout = stderr, int indent = 0) const;
};

// ---------------------------------------------------------------------------
class UNO_WaveformTable;
class EV_TimeSetData : public BaseSharedObject {
public:
private:
    EV_ClockingPtr    Parent;
    EV_TimeSetSubData Data[Clocking::MaxClock];
    UNO_WaveformTableArray  WFTs; // Array of waveform tables
    EV_WFTNameId WFTName;   // WFTNameId representing this ZipperRow
    bool DisableCompression;

public:
    EV_TimeSetData (const EV_Clocking *parent);
    ~EV_TimeSetData ();
    EV_TimeSetData (const EV_TimeSetData &other, const EV_Clocking *parent);
    EV_TimeSetData &operator= (const EV_TimeSetData &other);

    EV_Clocking *GetClocking ();
    EVO_PatSetup *GetPatSetup ();

    const char *GetWaveformRef (); // get WaveformRef, name of this row
    const EV_WFTNameId &GetWaveformRefNameID () const;
    void SetWaveformRef (const char *wf_name); // set WaveformRef, name of this row
    //
    int GetNumWaveformTables () const; // return the number of waveform tables on row wf_index
    bool SetWaveformTable (int table_index, const char *wf_table_name); // set the waveform table at index table_index, on row wf_index
    void InsertWaveformTable (int table_index); // insert a place holder for a waveform table at table_index on row wf_index
    bool RemoveWaveformTable (int table_index, bool doSqueeze = TRUE); // remove the waveform table at table_index on row wf_index
    bool RemoveWaveformTable (const UNO_WaveformTable*); // remove waveform table by name
    const char *GetWaveformTable (int table_index) const;
    const char *GetWaveformTableByPin (EV_Pgid pin) const;
    int GetWaveformTableIndex (EV_Pgid pin) const; // get the waveform table index containing this pin
    int GetWaveformTableIndexForClock (Clocking::Clock clock) const; // get the waveform table index containing this clock definition
    const UNO_WaveformTable *GetWaveformTablePtr (int table_index) const; // returns the cycle format pointer at location specified
    const UNO_WaveformTable *GetWaveformTablePtrForClock(Clocking::Clock clock) const;
    UNO_WaveformTable *GetLastWaveformTablePtr (); // returns the cycle format pointer at location specified
    const UNO_WaveformTable *GetWaveformTablePtr (EV_Pgid pin) const; // get the waveform table pointer containing this clock definition
    bool AddDefaultWaveformTable();
    bool SetWaveformTable (int table_index, UNO_WaveformTable *wft, bool DoAdd = true); 	// changes the location specified

    void SetClockPrimaryPeriod (Clocking::Clock clock, bool pp);
    bool GetClockPrimaryPeriod (Clocking::Clock clock) const;
    void SetClockActualPeriodExpr (Clocking::Clock clock, const Expr *ee);
    Expr *GetClockActualPeriodExpr (Clocking::Clock clock) const;
    void SetClockErrorPeriodExpr (Clocking::Clock clock, const Expr *ee);
    Expr *GetClockErrorPeriodExpr (Clocking::Clock clock) const;
    void SetClockActualFreqExpr (Clocking::Clock clock, const Expr *ee);
    Expr *GetClockActualFreqExpr (Clocking::Clock clock) const;
    void SetClockErrorFreqExpr (Clocking::Clock clock, const Expr *ee);
    Expr *GetClockErrorFreqExpr (Clocking::Clock clock) const;

    void SetNumSlices(Clocking::Clock clock, int num);
    void SetMTDGCDExpr(Clocking::Clock clock, const Expr *ee);
    Expr *GetMTDGCDExpr(Clocking::Clock clock) const;
    void SetMTDPeriodExpr(Clocking::Clock, int slice_index, bool is_actual, const Expr *ee);
    Expr *GetMTDPeriodExpr(Clocking::Clock, int slice_index, bool is_actual) const;

    Clocking::Clock GetFirstPrimaryPeriod() const; // get the first clock which is a primary period

    bool SetDisableCompression(bool mode);
    bool GetDisableCompression() const;

    void Zap ();
    void DebugDump (FILE *fout = stderr, int indent = 0) const;
};

// ---------------------------------------------------------------------------

class EV_SyncTimeSetData : public BaseSharedObject {
private:
    EV_ClockingPtr    Parent;
    sm_chrptr         SyncTimeSetName;
    ExprPtr           A0UserExpr;
    ExprPtr           A0PeriodExpr;
    ExprPtr           A0FrequencyExpr;
    EV_TimeSetSubData A0Data;

    void GenLocalExpr ();

public:
    EV_SyncTimeSetData (const EV_Clocking *parent);
    ~EV_SyncTimeSetData ();
    EV_SyncTimeSetData (const EV_SyncTimeSetData &other, const EV_Clocking *parent);
    EV_SyncTimeSetData& operator= (const EV_SyncTimeSetData &other);

    EV_Clocking *GetClocking ();

    void SetSyncTimeSetName (const char *sync_ts_name);
    const char *GetSyncTimeSetName () const;

    void SetA0UserExpr (const char *str);
    const char *GetA0UserString () const;
    Expr *GetA0UserExpr () const;

    Expr *GetA0PeriodExpr () const;
    Expr *GetA0FrequencyExpr () const;

    void SetA0PrimaryPeriod (bool pp);
    bool GetA0PrimaryPeriod () const;

    void SetA0ActualPeriodExpr (const Expr *ee);
    Expr *GetA0ActualPeriodExpr () const;

    void SetA0ErrorPeriodExpr (const Expr *ee);
    Expr *GetA0ErrorPeriodExpr () const;

    void SetA0ActualFreqExpr (const Expr *ee);
    Expr *GetA0ActualFreqExpr () const;

    void SetA0ErrorFreqExpr (const Expr *ee);
    Expr *GetA0ErrorFreqExpr () const;

    void DebugDump (FILE *fout = stderr, int indent = 0) const;
};

class UTL_TimingResolver;
// ---------------------------------------------------------------------------
namespace UTL {
    class PatternSetup; // forward declaration
}
class EV_Clocking : public BaseSharedObject
{
public:
    int GetNumSlices() const;
    int FindSliceIndex(int domain_id, int data_ratio) const;
    int FindDomainIndex(int domain_id) const;
    int FindDataRatioIndex(int domain_id, int data_ratio) const;
    UTLDigitalSlice GetDigitalSlice(int slice_index) const;
    int GetDomainId(int slice_index) const;
    int GetDataRatio(int slice_index) const;
    int GetDomainIndex(int slice_index) const;
    int GetDataRatioIndex(int slice_index) const;
    int GetDomainRatio(int slice_index) const;
    int GetPeriodRatio(int slice_index) const;
    int GetFrameSize(int slice_index) const;
    int GetReferenceSliceIndex() const;
    int GetReferenceDomainId() const;
    int GetReferenceDataRatio() const;
    int GetReferenceDomainIndex() const;
    int GetSliceIndexForPin (int pinPgid) const;
    // sbadalya 153519 06-03-2014
    Expr *GetClockActualPeriodExpr (Clocking::Clock clock, int ts_index, int slice_index) const;
    bool HasAnyPrimaryPeriodDefined () const;
    void ConfigActualBase (EVs_BasePeriodModes mode, boolean force_resolve = FALSE);
    void ResolvePeriodExprs ();

private:
    // Public methods
    EV_Clocking (const EVO_PatSetup *parent);
    EV_Clocking (const EV_Clocking &other, const EVO_PatSetup *parent); // Copy constructor
    EV_Clocking &operator= (const EV_Clocking &other); // Assignment operator
    ~EV_Clocking ();

    EVO_PatSetup *GetParent () const;
    void SetAutoComputeBasePeriod (bool val, bool skip_update = false);
    bool GetAutoComputeBasePeriod () const;
    void SetDisplayMode (bool freq_or_period); // Frequency = false (default), Period = true
    bool IsDisplayModeFreq () const;
    bool IsDisplayModePeriod () const;
public:
    EV_TimeSetData *GetTimeSetData (int ts_index, bool CreateIfNotFound = false) const;

    int GetNumWaveformRefs () const; // returns the number of WaveformRefs in the Clocking object
private:
    bool AddWaveformRef (const char *wf_name);
    void SetWaveformRef (int wf_index, const char *wf_name); // set WaveformRef object with name 'wf_name' at 'wf_index' location.
    const EV_WFTNameId GetWaveformRefNameID (int wf_index) const; // get the WaveformTableNameID
    int GetWaveformIndex (EV_WFTNameId id) const;           // search for the index containing the WFTRef
public:
    const char *GetWaveformRef (int wf_index); // get WaveformRef object at 'wf_index' location.
private:
    int GetWaveformRefIndex (const char *wf_name_arg) const;
    bool InsertWaveformRef (int wf_index); // insert a place holder for adding WaveformRef object at 'wf_index'.
    bool RemoveWaveformRef (int wf_index, bool doSqueeze = TRUE); // delete the WaveformRef row at the 'wf_index'.

    //
    // These are the new APIs that handle the WFTRed / waveform tables per row
    // Note: EVO_TimeSet will be replaced by the new waveform table when it is availble
public:
    int GetNumWaveformTables (int wf_index) const; // return the number of waveform tables on row wf_index
private:
    bool SetWaveformTable (int wf_index, int table_index, const char *wf_table_name); // set the waveform table at index table_index, on row wf_index
    bool AddDefaultWaveformTable(int wf_index);
    void InsertWaveformTable (int wf_index, int table_index); // insert a place holder for a waveform table at table_index on row wf_index
    bool RemoveWaveformTable (int wf_index, int table_index, bool doSqueeze = TRUE); // remove the waveform table at table_index on row wf_index
    bool RemoveWaveformTable (UNO_WaveformTable *wfset); // remove waveform table by pointer
public:
    const char *GetWaveformTable (int wf_index, int table_index) const;
private:
    const char *GetWaveformTableByPin (int wf_index, EV_Pgid pin) const;
    const char *GetWaveformTableByClock (int wf_index, Clocking::Clock clock) const;
    const char *GetLastWaveformTable (int wf_index) const;
    int GetWaveformTableIndex (EV_Pgid pin) const; // get the waveform table index containing this pin
    const UNO_WaveformTable *GetWaveformTablePtr (int wf_index, int table_index) const; // returns the cycle format pointer at location specified
    const UNO_WaveformTable *GetWaveformTablePtr (int wf_index, EV_Pgid pin) const; // returns the cycle format pointer containing the definition for the given pin

    bool SetWaveformTable (int wf_index, int table_index, UNO_WaveformTable *wft, bool DoAdd = true); 	// changes the location specified

    void SetClockPrimaryPeriod (Clocking::Clock clock, int ts_index, bool PP);
    bool GetClockPrimaryPeriod (Clocking::Clock clock, int ts_index) const;

    bool SetDisableCompression (int wf_index, bool mode);
    bool GetDisableCompression (int wf_index) const;

    bool SetClockUserString (Clocking::Clock clock, int ts_index, const char *user_value);
    const char *GetClockUserString (Clocking::Clock clock, int ts_index) const;
    const Expr *GetClockUserExpr (Clocking::Clock clock, int ts_index) const;
    const Expr *GetClockUserPeriodExpr (Clocking::Clock clock, int ts_index) const;
    const Expr *GetClockUserFreqExpr (Clocking::Clock clock, int ts_index) const;

    const Expr *GetClockMCPeriodExpr (Clocking::Clock clock, int ts_index, bool is_MTD) const;

    Expr *GetClockActualPeriodExpr (Clocking::Clock clock, int ts_index) const;
    Expr *GetClockErrorPeriodExpr (Clocking::Clock clock, int ts_index) const;
    Expr *GetClockActualFreqExpr (Clocking::Clock clock, int ts_index) const;
    Expr *GetClockErrorFreqExpr (Clocking::Clock clock, int ts_index) const;

    public:
    int GetNumInstrumentRows () const;
    EV_InstrumentRowData *GetInstrumentRowData (int row_index, bool CreateIfNotFound = false) const;
    private:
    bool InsertInstrumentRow (int row_index);
    bool RemoveInstrumentRow (int row_index, bool doSqueeze);
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, const char *string);
    bool SetInstrumentRowCell (int row_index, EV_IR_DataFields cell, bool value);
    const char *GetInstrumentRowCell     (int row_index, EV_IR_DataFields cell) const;
    bool        GetInstrumentRowCellBool (int row_index, EV_IR_DataFields cell) const;
    const Expr *GetInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell) const;
    Expr *ObtainInstrumentRowCellExpr (int row_index, EV_IR_DataFields cell);
    void NotifyInstrumentRowChange (int row, int type);

    public:
    int NumSyncTimeSets () const;
    EV_SyncTimeSetData *GetSyncTimeSetData (int sync_ts_index, bool CreateIfNotFound = false) const;
    private:

    bool AddSyncTimeSet (const char *sync_ts_name);
    bool InsertSyncTimeSet (int sync_ts_index);
    bool SetSyncTimeSetName (int sync_ts_index, const char *new_sync_ts_name);
    const char *GetSyncTimeSetName (int sync_ts_index) const;
    bool RemoveSyncTimeSet (int sync_ts_index, bool squeezed = FALSE);
    int GetSyncTimeSetIndex (const char *sync_ts_name) const;

    void SetA0PrimaryPeriod (int sync_ts_index, bool PP);
    bool GetA0PrimaryPeriod (int sync_ts_index) const;

    bool SetA0UserExpr (int sync_ts_index, const char *user_value);
    const Expr *GetA0UserExpr (int sync_ts_index) const;
    Expr *GetA0PeriodExpr (int sync_ts_index) const;

    Expr *GetA0ActualPeriodExpr (int sync_ts_index) const;
    Expr *GetA0ErrorPeriodExpr (int sync_ts_index) const;
    Expr *GetA0ActualFreqExpr (int sync_ts_index) const;
    Expr *GetA0ErrorFreqExpr (int sync_ts_index) const;

    Expr *ObtainActualBasePerExpr ();
    Expr *ObtainResolvedBasePerExpr ();
    int GetBasePeriodParamIndex () const;

    void Save (FILE *file, int indent);
    void DebugDump (FILE *fout = stderr, int indent = 0) const;

private:
    // Private methods
    Expr *CreateNamedExpression (const std::string &name1, const std::string &name2, const std::string &name3 = "") const;
    Expr *CreateUnnamedExpression () const;
    bool RenameNamedExpression (Expr *exprPtr, const std::string &name1, const std::string &name2, const std::string &name3 = "") const;
    void ClearAllPrimaryPeriods ();
    bool HasTSPrimaryPeriodDefined () const;
    bool HasInstTSPrimaryPeriodDefined () const;
    bool HasSyncTSPrimaryPeriodDefined () const;
    bool ChangeSyncTimeSetExpressionNames (int sync_ts_index, const char *new_sync_ts_name);
    EVs_BasePeriodModes GetBasePeriodMode() const;
    void CreateBasePeriodParam ();

    void ZapArrays();
    EV_InstrumentRowData *CreateInstrumentRowData(int rowIndex, const EV_InstrumentRowData *rowData = 0);
    EV_SyncTimeSetData   *CreateSyncTimeSetData(int syncIndex, const EV_SyncTimeSetData *syncData = 0);
private:
    // Private member data
    EVO_PatSetupPtr           Parent;
public:
    bool                      AutoComputeBasePeriod;
private:
    EVs_BasePeriodModes       BasePeriodMode;
    ExprPtr                   ActualBasePeriod;
    int                       BasePeriodParamIndex;
    ExprPtr                   ResolvedBasePeriod;
public:
    bool                      DisplayModePeriod;      /* false - Frequency (default value), true - Period */
private:
    IntArray                  SliceInfo;              // DomainId / DataRatio combinations for each Slice
    IntArray                  SliceIndex;             // Domain index / DataRatio sub index for each Slice
    IntArray                  SliceRatio;             // DomainRatio / PeriodRatio for each Slice
    IntArray                  SlicePinLookup;	      // Array of SliceIndex indexed by Pin
    int                       RefSliceIndex;          // Slice index of Reference Domain and DataRatio
    int                       DomainRatioLCM;         // least common multiple of domain ratios
    // TimeSet related members (indexed by test_index)
    EV_TimeSetDataArray       TimeSetDataArray;

    // Instrument Row related members
    EV_InstrumentRowDataArray InstrumentRowDataArray;

    // SyncTimeSet related members (indexed by sync_ts_index)
    EV_SyncTimeSetDataArray   SyncTimeSetDataArray;

    bool RebuildSliceInfo();			// returns true when a change is determined
    void ResolveMTDPeriods(int ts_index, Clocking::Clock clock);

    friend class EV_SyncTimeSetData;
    friend class EV_InstrumentRowData;
    friend class EVO_PatSetup;
    friend class UT_ClockingTest;
    friend class EV_TimeSetData;
    friend class UTL_TRGroup;
    friend class UTL_TimingResolver;
    friend class UTL::PatternSetup;
    friend class UTLWFCGroupSupport;
    friend class EVA_PatSetup;
};

inline EVs_BasePeriodModes EV_Clocking::GetBasePeriodMode() const { return BasePeriodMode; }

// ---------------------------------------------------------------------------

