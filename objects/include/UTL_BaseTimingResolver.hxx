#pragma once

#include <TimeSet.hxx>
#include <EVO_AliasMap.hxx>
#include <UTLWaveformSupport.h>

// from BaseTimingAllocator
#define EV_TA_PERIOD_DASH_MASK 0x80000000

// // ---------------------------------------------------------------------------
// // ---------------------------------------------------------------------------
// typedef unsigned16 LocalExprId;
// #define EVw_LocalExprName "evTR"
#define TR_NULL_EXPRID    0

// Enum which identifies various dirty flags/status of CompositeCell
enum UTL_CompositeCellStatus {
    EV_AR_Empty            = 0x0,
    EV_AR_Defined          = 0x1,    // implies the alias is registerd by the timing-resolver
    EV_AR_PatternDefined   = 0x2     // implies the alias is used by the pattern system
};

enum EV_CACHE_UPDATE_Fields {   // used to indentify the different fields updated by cadence timing statements
    EV_PS_PERIOD_T0,
    EV_PS_PERIOD_C0
};

enum EV_CACHE_UPDATE_Status {
    EV_CACHE_VALID                 = 0x0000,
    EV_CACHE_INVALID_PINS          = 0x0001,
    EV_CACHE_INVALID_TSNAME        = 0x0002,
    EV_CACHE_UNUSED_DRIVE_TIMING   = 0x0004,
    EV_CACHE_UNUSED_COMPARE_TIMING = 0x0008,
    EV_CACHE_UNUSED_ONOFF_TIMING   = 0x0010,
    EV_CACHE_UNUSED_PRECEDE_TIMING = 0x0020,
    EV_CACHE_UNUSED_DATA_TIMING    = 0x0040,
    EV_CACHE_UNUSED_RETURN_TIMING  = 0x0080,
    EV_CACHE_TIMING_RESOLVER_ERROR = 0x0100,
    EV_CACHE_DIGITAL_FAULT_ERROR   = 0x0200,
    EV_CACHE_ANY_ERROR_BITS        = ( EV_CACHE_INVALID_PINS          |
				       EV_CACHE_INVALID_TSNAME        |
				       EV_CACHE_UNUSED_DRIVE_TIMING   |
				       EV_CACHE_UNUSED_COMPARE_TIMING |
				       EV_CACHE_UNUSED_ONOFF_TIMING   |
				       EV_CACHE_UNUSED_PRECEDE_TIMING |
				       EV_CACHE_UNUSED_DATA_TIMING    |
				       EV_CACHE_UNUSED_RETURN_TIMING  |
				       EV_CACHE_TIMING_RESOLVER_ERROR )
};


// ---------------------------------------------------------------------------
// Class : UTL_CompositeCell
// Notes : CompositeCell for the timing resolver.
// ---------------------------------------------------------------------------
class EVw_TimesetData;
class UTL_CompositeCell
{
public:
    UTL_CompositeCell ();
    UTL_CompositeCell (int gcellid, int groupid, int aliasid, int timingid, int lowspeedid, char alias, int aliasgroupid);
    UTL_CompositeCell (const UTL_CompositeCell &other);
    ~UTL_CompositeCell ();

    UTL_CompositeCell &operator= (const UTL_CompositeCell &other);
    bool operator== (const UTL_CompositeCell &other) const;
    bool operator!= (const UTL_CompositeCell &other) const;

    const char GetAlias() const;
    int GetGCellId () const;
    int GetGroupId () const;
    int GetAliasId () const;
    int GetAliasGroupId() const;
    int GetTimingId () const;
    int GetLowSpeedId () const;
    int64 GetTag() const; // a unique value to identify this cell

    // Status access methods
    void SetObjStatus (UTL_CompositeCellStatus flag);
    void DebugDump (FILE *fout, int indent, int pin) const;
    bool GetTimingInfo (const UNO_AliasMap *aliasMap, EVw_TimesetData *tsdata) const;
    int GetWaveformInfo(const UTL_TableWFType wftype, std::vector<std::pair<UTL_StateType, const Expr *> >& events) const;

private:
    int GCellId;
    int TimingId;
    int LowSpeedId;
    int16 GroupId;
    int16 AliasGroupId;
    int8 AliasId;
    char Alias;
    int16 ObjStatus;
};

// ---------------------------------------------------------------------------
// Class EV_TR_GroupPeriod
// ---------------------------------------------------------------------------
class UTL_TRGroupPeriod {
public:
    UTL_TRGroupPeriod ();
    UTL_TRGroupPeriod (const UTL_TRGroupPeriod &other);
    ~UTL_TRGroupPeriod ();

    UTL_TRGroupPeriod &operator= (const UTL_TRGroupPeriod &other);
    bool operator== (const UTL_TRGroupPeriod &other) const;
    bool operator!= (const UTL_TRGroupPeriod &other) const;

    Expr *GetPeriod (int period) const;
    void SetPeriod (int period, const Expr *period_expr);
    void Zap ();

    // Status access methods
    void SetObjStatus (UTL_CompositeCellStatus flag);

    void DebugDump (FILE *fout, int indent) const;

private:
    ExprShallowArray PeriodExprs;
    int8 OptIndex;
    int8 ObjStatus;
};

// Enum which identifies various timing resolver group types supported
enum EV_TRGroupType { // Simple serial enum, used for array indexing
    EV_TRGT_Invalid,                    // = 0, Not used
    EV_TRGT_HighWaveform_MSD,           // = 1, MSD mode
    EV_TRGT_HighSpeed_4,                // = 2, HS4 mode (4 TCH mux)
    EV_TRGT_ExtendedMarkerRange,        // = 3, EMR mode
    EV_TRGT_HighWaveform_FX2_MSD,       // = 4, FX2 MSD mode
    EV_TRGT_StaticPin,                  // = 5, StaticPin mode
    EV_TRGT_MAX_TIMING_RESOLVER_TYPE
};
