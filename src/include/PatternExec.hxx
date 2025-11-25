#ifndef PATTERNEXEC_HXX
#define PATTERNEXEC_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: EVP_PatternExec.hxx

	Created: Mark Deome 7-16-91

	Purpose: Class definition for the EVP_PatternExec object that is used to
		store pattern execute infomation for a pattern sequence.

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
          
          04-29-1997  HFZ  - Added definition for the GetAGenPhysicalAddr member
                             function.

 ***************************************************************************/

#include <tr_typedefs.h>
#include <symtab.hxx>
#include <StoredState.hxx>
#include <FlatArray.hxx>
#include <EV_Attr.hxx>
#include <stage_dependencies.h>

#ifndef EVP_IDLOOKUP_HXX
#include <EVP_IdLookup.hxx>
#endif
#ifndef VFLATARRAY_HXX
#include <VFlatArray.hxx>
#endif
#include <array_typedefs.hxx>

#ifndef EVX_TYPES_HXX
#include <evxa/EVX_Types.hxx>
#endif

#ifndef SEG_LOOKUP_HXX
#include <EVP_SegLookup.hxx>
#endif

#include <PatternLV.hxx>

/* ***************************************************************************** */

class MicroInstRefTable;
class EVe_TestPatternsStruct;
class EVe_TestPatternsResult;
class EV_HeaderId;
class EV_WFTNameId;

class EV_Gwid;


struct ev_pattern_label_t;

#define EVp_CPM_TYPE 1
#define EVp_DPM_TYPE 0
#define EVp_EXEC_REALLOC	8
#define	EVp_NUM_DSP_TYPES	2
// Use some unused arbit number for EVp_KAP_ROW_INDEX
#define EVp_KAP_ROW_INDEX	-2

#define EXEC_BACKGROUND_MASK  0xFFF00000 
#define EXEC_SCAN_COUNT_MASK  0x000FFFFF
#define EXEC_BACKGROUND_SHIFT  20

typedef enum evE_auto_get_rule {
  EVE_NORMAL_RULES,
  EVE_OPTIMIZE_RULES
} evE_auto_get_rule;

/* Moved enum evE_execution_type to stage_dependencies.h (DVO 9/23/93) */



/* ***************************************************************************** */

enum EVP_VSegStatus_t {
    EVP_NoData                = 0x0,
    EVP_UserReset             = 0x1,
    EVP_CpmDpmLookupProblem   = 0x2,
    EVP_CpmBadExternalJump    = 0x4,
    EVP_CpmStackFull          = 0x8,
    EVP_CpmIndirectJump       = 0x10,
    EVP_CpmConditionalJump    = 0x20,
    EVP_InfiniteJump          = 0x40, 
    EVP_InfiniteCondJump      = 0x80, 
    EVP_LoopCounterStackFull  = 0x100,
    EVP_BadCpmPattern         = (EVP_UserReset | EVP_CpmDpmLookupProblem | EVP_CpmBadExternalJump | EVP_LoopCounterStackFull |
				 EVP_CpmStackFull | EVP_CpmIndirectJump | EVP_CpmConditionalJump | EVP_InfiniteJump | 
				 EVP_InfiniteCondJump),
    EVP_BeyondEndOfData       = 0x200,
    EVP_BlockSizeMismatch     = 0x400,
    EVP_UnknownExecutionType  = 0x800,
    EVP_InvalidTimes          = 0x1000,
    EVP_MissingSegment        = 0x2000,
    EVP_MissingLookup         = 0x4000,
    EVP_NoPeriods             = 0x8000,

    EVP_SegFatalError         = (EVP_BadCpmPattern | EVP_BlockSizeMismatch |
 				 EVP_UnknownExecutionType | EVP_InvalidTimes | EVP_MissingSegment |
				 EVP_MissingLookup | EVP_NoPeriods),
    EVP_SegError              = (EVP_SegFatalError | EVP_BeyondEndOfData),

    EVP_SegMainSourceDpm      = 0x10000, /* Bit set when Pid, Offset refer to DPM */
    EVP_SegAltSourceDpm       = 0x20000, /* Bit set when AltPid, AltOffset refer to DPM */
    EVP_SegAltValid           = 0x40000, /* Bit set when Alt values are valid */
    EVP_SegDataValid          = 0x80000, /* Bit set when data is valid */
    EVP_SegDataScan           = 0x100000, /* Bit set when data is scan*/
    EVP_SegEndedInStop        = 0x200000, /* pattern segment lookup ended by STOP instruction */

    EVP_ErrorBit              = 0x80000000,  /* used to make the return code negative for trapping */
    EVP_ErrorMask             = 0x2FFFFFFF
};

/* ***************************************************************************** */

enum EVP_ValidatePatternsServices {
    EVP_Validate_LDA_Above_80MHz = 1,
    EVP_Validate_LC1_After_JSR,
    EVP_Validate_DPM_Refresh
};

/* ***************************************************************************** */
//  This class holds info about a cycle's execution within a pattern burst
// The Count is in terms of the digital slice's data ratio, i.e. if the pattern
// has executed one cycle, and the dataRatio is 8, then the Count will be 8.
class EV_VSegData
{
  public:
    UTLDigitalSlice m_digSlice;
    unsigned32 Count;		/* Representative cycle count */
    int32 Pid;			/* Pattern ID */
    int32 Offset;		/* Vector Offset into pattern */
    int dataRatioIndex;         // index into the dataRatio pin cycles of this cycle
    unsigned16 RptNum;		/* Cycle into the repeat */ 
    unsigned16 TotalRpt;	/* Total number repeats on this vector */
    int64 PeriodTic;            /* Tic count representing period */
    int64 StartTic;             /* Tic count at beginning of cycle count */
    int32 VectorId;             /* vectorid for the target vector, used to get perid timeset */
    EVP_VSegStatus_t DataStatus;/* Status of data or error code */
    int ScanRegister;           /* scan vector instance number */

    EV_VSegData();
    EV_VSegData(const UTLDigitalSlice& digSlice);
    EV_VSegData(const UTLDigitalSlice& digSlice, const EV_SegData &local_data);
    ~EV_VSegData();
    EV_VSegData &operator = (const EV_VSegData&);
    void Init ();
    void SetDigitalSlice (const UTLDigitalSlice& digSlice);
    void AddCount (unsigned32 count);
    void AddStartTic (int64 start);
    void Set (const EV_SegData &local_data);
    void Set (unsigned32 cnt, int32 pid, int32 off, int32 rpt, int32 trpt, int64 start, int64 per);
    void SetRemainderCycles (int rem_cycles);
    void SetRemainderTime (int64 rem_time);
    int GetDataRatioIndex();
    void SetError (int32 pid, int32 status);
    void SetDataStatus (int32 status) {DataStatus = (EVP_VSegStatus_t)(DataStatus | status);}
    std::string GetErrorString() const;
    int GetWFTVectorOffset() const; // vector offset into the pattern in WFT terms (divided by dataRatio)
    unsigned32 GetCount () const; // cycle count in pin terms
    unsigned32 GetWFTCount() const; // count in wft terms (divided by dataRatio)
    int64 GetWFTPeriod() const;     // period in WFT terms (times dataRatio)
    double GetStartTime () const;
    int64 GetStartTic () const;
    int64 GetEndTic () const;
};

inline std::ostream &operator<< (std::ostream &out, const EV_VSegData& data)
{
    out << "UTLDigitalSlice(" << data.m_digSlice.GetDomainId() << ", " << data.m_digSlice.GetDataRatio() << ")"
        << " Count=" << data.Count << ", Pid=" << data.Pid 
        << ",  Offset=" << data.Offset << " dataRatioIndex=" << data.dataRatioIndex << ", RptNum=" << data.RptNum 
        << ", TotalRpt=" << data.TotalRpt << ", PeriodTic=" << data.PeriodTic << ", StartTic=" << data.StartTic 
        << ", VectorId=" << data.VectorId << ", DataStatus=" << hex << data.DataStatus << dec << ", ScanRegister=" << data.ScanRegister;
    return out;
}
/* ***************************************************************************** */

class EV_VSegVectorMap {
public:
    enum PerCycleFlags // This should match the flags in EV_SegVMap
    {
        FailsInhibitedCycleFlag = 0x00000001 // fails inhibited in this cycle
    };

    UTLDigitalSlice m_digSlice;
    int NumCycles;              /* Number of cycles/vectors in the arrays */
                                /* The following arrays will contain flattened
				   vector data for each cycle */
    VIntPtrArray PatData;       /* PatternLV pointers */
    VIntArray    VectorOffset;	/* Vector Offsets */
    VDoubleArray PeriodData;	/* Period data for each vector */
    VIntArray    CycleCount;	/* Cycle Count for each vector */ 
    VIntArray    InhibitedCount;/* Inhibited Count for each vector */
    VIntArray    DataRatioCount;/* Index into the data for dataratio for each vector */ 
    VDoubleArray CycleTime;   	/* Cummulative Cycle Time for start of each vector */
    VIntArray    RepeatNum;     /* Repeat count of pattern */
    vector<unsigned int>  m_perCycleFlags;

    EVP_VSegStatus_t DataStatus;/* Status of data or error code */
    int          LastDefinedVectorId;  /* last defined (non -) vectorid and corresponding count*/
    int          LastDefinedCycleCount;

    EV_VSegVectorMap();
    EV_VSegVectorMap(const EV_VSegVectorMap&);
    ~EV_VSegVectorMap();
    EV_VSegVectorMap &operator = (const EV_VSegVectorMap&);
    void Zap();
    void Init (const UTLDigitalSlice& digSlice, int num_cycles);
    void SetDataStatus (int32 status) {DataStatus = (EVP_VSegStatus_t)(DataStatus | status);}
    void SetLastDefinedData (int last_defined_cyclecnt, int last_defined_vectorid);

    PatternLV** GetPatDataArray(int index = 0);
    int* GetVectorOffsetArray(int index = 0);
    int64* GetPeriodDataArray(int index = 0);
    int* GetCycleCountArray(int index = 0);
    int64* GetCycleTimeArray(int index = 0);
    int* GetRepeatNumArray(int index = 0);
    int* GetInhibitedCountArray(int index = 0);
    int* GetDataRatioCountArray(int index = 0);
    int GetLastDefinedCycleCount () const { return LastDefinedCycleCount; }
    int GetLastDefinedVectorId () const { return LastDefinedVectorId; }
    const unsigned int* GetPerCycleFlagsArray(int index = 0);
};


class EV_SegErrorData
{
  public:
    int32 Pid;			  /* Pattern ID */
    int32 Offset;		  /* Vector Offset into pattern */
    int32 AltPid;                 /* Pattern ID for alternate pattern (DPM from CPM) */
    EVP_VSegStatus_t DataStatus;  /* Status of data or error code */
    EV_BranchConditions IgenCond; /* Igen conditional state */

    EV_SegErrorData();
    ~EV_SegErrorData();
    void Init ();
};

/* ***************************************************************************** */

class EVP_TValInfoArray {
    public:
	EVP_TValInfoArray ();
	EVP_TValInfoArray (const EVP_TValInfoArray &);
	~EVP_TValInfoArray ();

	EVP_TValInfoArray &operator = (const EVP_TValInfoArray &);

    private:
	VInt2dArray Arr;
	VIntArray Usage;
};

/* ***************************************************************************** */
#define SCANAUTO_MAX_GROUP  50

#endif			/* #ifndef PATTERNEXEC_HXX */
