/****************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      EVP_SegLookup.hxx

   Created:
      9/22/2002

   Purpose:
      Decleration of EV_SegmentLookup class used by PatternLV for support of
      FractionalBus software.

   History:
      1/17/2002 - Mark Deome. Original Creation of the classes.
      1/27/2002 - Gary Tellgren. Modified object for PatternLV usage, added
                  comments, change variable names, added incremental support
                  methods and File I/O methods.
      3/30/2010   Gary Tellgren, Modified to use generic patterns, removed
                  CPM/DPM lookup.
 ***************************************************************************/

#ifndef SEG_LOOKUP_HXX
#define SEG_LOOKUP_HXX


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif


#else
// non stand alone files.

#include <PrimitiveArrays.hxx>

#endif

#if !defined(EV_FLEXFILE_HXX)
#include <EV_FlexFile.h>
#endif

#include <array_typedefs.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>


#ifndef EVX_TYPES_HXX
#include <evxa/EVX_Types.hxx>
#endif

#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif

#include <vector>

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif


/* ***************************************************************************** */
#define EV_SEG_BAD_PATTERN		-31542

#define EV_SWCDPM_MASK     0x80000000
#define EV_DPMCNT_MASK     0x7FFFFFFF

class EV_GenericStateMachine;    

enum EVP_NextEntryType {
    EVP_VecEntry,
    EVP_IndexEntry,
    EVP_Done,
    EVP_StateMachineError
};


enum EVP_SegLookupChangeType {
  EVP_NoChange,
  EVP_LoopCountChange,
  EVP_RptCountChange,
  EVP_SegLookupChangeTypeMask = 0x3,
  EVP_SegLookupLoopInst = 0x80000000,
};

enum EVP_SegLookupCountMode {
    EVP_SingleValue,
    EVP_MultiSiteValues,

};

struct EV_SegData {
    unsigned32 Count;		/* Representative cycle count */
    int32 Pid;			/* Pattern ID */
    int32 Offset;		/* Vector Offset into pattern */
    unsigned32 RptNum;		/* Cycle into the repeat */ 
    unsigned32 TotalRpt;	/* Total number repeats on this vector */
    int64 StartTime;		/* Time at beginning of cycle count */
    int64 Period;		/* Period of this cycle */
    int32 DataStatus;           /* Status bit register */
    int32 VectorId; 
    unsigned32 Scan;            /* scan cycle */
    bool  EndedByStop;
    int ScanRegister;         // relative instance for the scan chain.


    EV_SegData();
    void Set (unsigned32 cnt, int32 off, int32 rpt, int32 trpt, int64 start, int64 per);
    void SetDataStatus(int32 status);
    void SetScan () { Scan = 1; }
    void SetScanRegister(int scan_reg) { ScanRegister = scan_reg; }

};


#if !defined (STAND_ALONE)

class EV_SegVMap {
public:
    enum PerCycleFlags // This should match the flags in EV_VSegVectorMap
    {
        FailsInhibitedCycleFlag = 0x00000001 // fails inhibited in this cycle
    };

    int NumCycles;              /* Number of cycles/vectors in the arrays */
                                /* The following arrays will contain flattened
				   vector data for each cycle */
    VIntPtrArray PatData;       /* PatternLV pointers */
    VIntArray    VectorOffset;  /* Vector Offsets */
    VIntArray    VectorId;      /* Vector IDs */
    VIntArray    InhibitOn;     /* Whether this cycle has its test counter inhibited */
    VIntArray    InhibitedCount;/* Cycle count taking into account test count inhibit */
    VDoubleArray PeriodData;    /* Period data for each vector */
    VIntArray    RepeatNum;     /* Repeat count of pattern - used for scan*/
    std::vector<unsigned int> m_perCycleFlags;

    EV_SegVMap();
    EV_SegVMap(const EV_SegVMap&);
    ~EV_SegVMap();
    EV_SegVMap &operator = (const EV_SegVMap&);
    void Init (int num_cycles);

    PatternLV** GetPatDataArray();
};

inline PatternLV** EV_SegVMap::GetPatDataArray() { return (PatternLV**) PatData.GetArray(); }

#endif // !defined (STAND_ALONE)


struct EV_SegVecIdInfo {
    int32 VectorId;		/* Vector Id */
    int64 Per;			/* Period value */
};


enum EV_BranchAction {		/* Generic micro instructions */
    EVm_Nop,       // 0
    EVm_Repeat,    // 1
    EVm_LoopA,     // 2
    EVm_LoopB,     // 3
    EVm_LoopC,     // 4
    EVm_LoopD,     // 5
    EVm_LoopE,     // 6
    EVm_LoopF,     // 7
    EVm_LoopG,     // 8
    EVm_LoopH,     // 9
    EVm_EndLoopA,  // 10
    EVm_EndLoopB,  // 11
    EVm_EndLoopC,  // 12
    EVm_EndLoopD,  // 13
    EVm_EndLoopE,  // 14
    EVm_EndLoopF,  // 15
    EVm_EndLoopG,  // 16
    EVm_EndLoopH,  // 17
    EVm_Jump,      // 18
    EVm_CondJump,  // 19
    EVm_JumpSub,   // 20
    EVm_CondJumpSub, // 21
    EVm_Condition,   // 22
    EVm_Flag,        // 23
    EVm_Stop,        // 24
    EVm_ScanRepeat,  // 25
    EVm_CPU_Repeat,  // 26
    EVm_LoopCPU,     // 27
    EVm_EndLoopCPU,  // 28

    EVm_RepeatPass,       // 29
    EVm_JumpSubI,         // 30
    EVm_CondJumpSubI,     // 31
    EVm_Return,           // 32
    EVm_CondReturn,       // 33
    EVm_Mode,             // 34
    EVm_LoadC1,           // 35
    EVm_LoadC2,           // 36
    EVm_LoadC3,           // 37
    EVm_LoadC4,           // 38
    EVm_LoadCR1,          // 39
    EVm_LoadCR2,          // 40
    EVm_LoadCR3,          // 41
    EVm_LoadCR4,          // 42
    EVm_RptSendPipeline,  // 43
    EVP_RptMatchPipeline, // 44
    EVm_CLoopA,    // 45
    EVm_CLoopB,    // 46
    EVm_CLoopC,    // 47
    EVm_CLoopD,    // 48
    EVm_CLoopE,    // 49
    EVm_CLoopF,    // 50
    EVm_CLoopG,    // 51
    EVm_CLoopH,    // 52

    EVm_EndCLoopA, // 53   
    EVm_EndCLoopB, // 54  
    EVm_EndCLoopC, // 55  
    EVm_EndCLoopD, // 56  
    EVm_EndCLoopE, // 57   
    EVm_EndCLoopF, // 58  
    EVm_EndCLoopG, // 59  
    EVm_EndCLoopH, // 60  
    EVm_MatchVector, // 61

    EVm_Useq, // 62
    EVm_UseqEnd, // 63

    EVm_EndSub  = 0x40,   // = 64
    EVm_Invalid = 0x7F    // = 127


};

#define EVP_SegLookInstMask 0x3F

enum EV_BranchSWC {		/* Generic SWC control */
    EVm_BrNoSWC,
    EVm_BrSWCCPM,
    EVm_BrSWCDPM
};



#define EVP_NamedParam 0x80000000
#define EVP_ParamIndexMask 0x7FFFFFFF
#define EVP_ExternalRefBit 0x100000
#define EVP_ExternalRefMask 0xFFFFF

union EV_ReducedMicro {
    unsigned64 Word;
    struct {
      BITFIELD6(
        EV_BranchAction Inst   	: 7,
        unsigned DC1            : 1,
        unsigned DC2            : 1,
        unsigned DC3            : 1,
        unsigned DC4            : 1,
        unsigned ResData        : 21 // contains resolved data, if jmp location > 20 bits, it will point to external ref (so 32 bits can be used.)
      )
        unsigned32 Data;          // repeat count for MSDI paterns. | LoopDataIndex | SubDataIndex | (loop_count | parameter+parm_index)
     } micro;

   struct {
     unsigned32 ts_micro;
     unsigned32 data;  
   } ts_micro;

    EV_ReducedMicro (unsigned64 wrd=0) : Word (wrd)	{ };
    void operator = (unsigned64 wrd)	{ Word = wrd; };
    void SetScanRpt (int32 rptvalue) { micro.Inst = EVm_ScanRepeat; micro.Data = rptvalue; }
    void SetRpt (int32 rptvalue);
    int GetRpt () const;
    bool Valid() { return (Word != (unsigned64)-1); }
};




// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
enum EV_SegInfoConfig {
    EV_SegNotCompiled,
    EV_SegSmallCompile,
    EV_SegMediumCompile,
    EV_SegLargeCompile
};

enum EV_SegIncEditMode {
  EV_SegIncDelete,
  EV_SegIncInsert,
  EV_SegIncChange,
  EV_SegIncCompile
};

enum EV_BranchConditions {	/* Generic branch conditions for use with EV_ReducedMicro */
    EVm_BrCond_F1,
    EVm_BrCond_F2,
    EVm_BrCond_F3,
    EVm_BrCond_NOT_F1,
    EVm_BrCond_NOT_F2,
    EVm_BrCond_NOT_F3,
    EVm_BrCond_Cpu,
    EVm_BrCond_NOT_Cpu,
    EVm_BrCond_True,
    EVm_BrCond_ExtD2,
    EVm_BrCond_Fail,
    EVm_BrCond_Pass,
    EVm_BrCond_NZC1,
    EVm_BrCond_NZC2,
    EVm_BrCond_NZC3,
    EVm_BrCond_NZC4,
    EVm_BrCond_Cont,
    EVm_BrCond_SeqF,
    EVm_BrCond_GF,
    EVm_BrCond_NOT_Fail,
    EVm_BrCond_NOT_NZC1,
    EVm_BrCond_NOT_NZC2,
    EVm_BrCond_NOT_NZC3,
    EVm_BrCond_NOT_NZC4,
    EVm_BrCond_NOT_Cont,
    EVm_BrCond_NOT_SeqF,
    EVm_BrCond_NOT_GF,
    EVm_BrCond_False,
    EVm_BrCond_MBSY,
    EVm_BrCond_NONE
};

enum EV_BranchFlags {		/* Generic flags for use with EV_ReducedMicro */
    EVm_BrFlag_None 	= 0x0,
    EVm_BrFlag_Cpu 	= 0x1,
    EVm_BrFlag_CpuEna 	= 0x2,
    EVm_BrFlag_F1 	= 0x10,
    EVm_BrFlag_F1Ena 	= 0x20,
    EVm_BrFlag_F2 	= 0x40,
    EVm_BrFlag_F2Ena 	= 0x80,
    EVm_BrFlag_F3 	= 0x100,
    EVm_BrFlag_F3Ena 	= 0x200,
    EVm_BrFlag_Cont 	= 0x400,
    EVm_BrFlag_ContEna 	= 0x800,
    EVm_BrFlag_SeqF 	= 0x1000,
    EVm_BrFlag_SeqFEna 	= 0x2000,
    EVm_BrFlag_GF       = 0x4000,
    EVm_BrFlag_GFEna    = 0x8000,
    EVm_BrFlag_MBsy 	= 0x10000,
    EVm_BrFlag_MBsyEna 	= 0x20000
};

enum EVm_ModeFlags {
    EVm_MdFlag_Tci = 0x0010,
    EVm_MdFlag_TciEna = 0x0020,
    EVm_MdFlag_FailsInhibit = 0x0040, // Fails disabled if bit is set, enabled if not set
    EVm_MdFlag_FailsEna = 0x0080 // The instruction had fails enabled or fails disabled if set
};


enum EVP_StateMachineMode_t {
EVP_SegLookupNormal,
EVP_SegLookupCheckCycle,
EVP_SegLookupGetPatternCount
};


class EV_SegErrorData;
class EV_SegmentLookupData;
class PatternLV;
struct EV_SegGenericExtRefs;


// *****************************************************************************************
// EV_SegLookupArray
//
// This object contains a compressed list of period/rpt_count pairs for a pattern. Each
// entry in the array contains a index to the VecInfo array (which represents the vecid/rpt_count
// pair) and a count which indicates the number of times this pair was repeated in the
// pattern.  The data is stored in an IntArray and is arranged to minimize the size. 
// Depending on the total number of vectorid/micro pairs used in the pattern (NumMicroVecIdPairs)
// the data is stored using 8 bit, 16 bit or 32 bit words (NumMicroVecIdPairs < 32 -> 8 bit words; 
// < 8192 -> 16 bit words;  >= 8192 -> 32 bit words). The word size of the array will resize 
// automatically when the NumMicroVecIdPairs boundry is crossed (the Promote method does this). 
//
// The Usage values are also compressed based on the number of vectors that had the
// vectorid/micro pair and the word size. 
//
//   For small words (8 bits)  If the usage is <= 5 the usage and vectorid/micro index 
//   are encoded in one 8 bit word. If the usage is < 65536, the usage and vectorid/micro
//   index use three 8 bit words (word[0] -> rpt_size code and vectorid/micro index, word[1-2] 16 bit
//   usage value. If the usage is > 65536,  five 5 bit words are required (word[0] - rpt_size code and
//   vectorid/micro index, word[1-4] 32 bit usage value.
// 
//   For medium words (16 bits)  If the usage is <= 5 the usage and vectorid/micro index 
//   are encoded in one 16 bit word. If the usage is < 65536, the usage and vectorid/micro
//   index use two 16 bit words (word[0] -> rpt_size code and vectorid/micro index, word[1] 16 bit
//   usage value. If the usage is > 65536,  five 3 bit words are required (word[0] - rpt_size code and
//   vectorid/micro index, word[1-2] 32 bit usage value.
//                       
//   For large words (32 bits)  If the usage is <= 255 the usage and vectorid/micro index 
//   are encoded in one 32 bit word. If the usage is >255, the usage and vectorid/micro
//   index use two 32 bit words (word[0] -> rpt_size code and vectorid/micro index, word[1] 32 bit
//   usage value. 
// *****************************************************************************************

class EV_SegLookupArray : public BaseSharedObject {
public:

  //-------------------------------------------------------------------------------------
  // Default Constructor
  //-------------------------------------------------------------------------------------
  EV_SegLookupArray ();

  //-------------------------------------------------------------------------------------
  // Copy Constructor
  //-------------------------------------------------------------------------------------
  EV_SegLookupArray (const EV_SegLookupArray &);
  
  //-------------------------------------------------------------------------------------
  // Destructor
  //-------------------------------------------------------------------------------------
  ~EV_SegLookupArray ();

  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  EV_SegLookupArray &operator = (const EV_SegLookupArray &);

  //-------------------------------------------------------------------------------------
  // Add an entry to the current EntryIndex location in the LookupArray.
  //-------------------------------------------------------------------------------------
  void AddLookupEntry (int32 vec_info_index, int32 nvecs);

  //-------------------------------------------------------------------------------------
  // Change the VectorId/RptCount info for the specified vector in the Lookup
  // Array. This method has two modes of operation, if vec_number is < 0, it
  // will add a new Lookup Entry for the specified vec_info_index for 1 vector.
  // If the vector number is >= 0, the Lookup Entry that represents that vector
  // is modified. The return value is the original vec_info_index that was
  // in the lookup entry for the vector before the change, or -1 if the usage
  // for the Lookup Entry was modified.
  //-------------------------------------------------------------------------------------
  int32 ModifyLookupEntry (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vec_info_index);
  
  
  //-------------------------------------------------------------------------------------
  // Returns the VecInfoIndex for the lookup entry for the sepecified vector. 
  // This VecInfoIndex is used to lookup the vecid and micro instruction for
  // the specified vector.
  //-------------------------------------------------------------------------------------
  int32 GetLookupEntry (int32 vec_number);

  //-------------------------------------------------------------------------------------
  // Add a small entry (8 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  unsigned8  *GetSmallArray () const;

  //-------------------------------------------------------------------------------------
  // Add a Medium entry (16 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  unsigned16 *GetMediumArray () const;

  //-------------------------------------------------------------------------------------
  // Add a Large entry (32 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  unsigned32 *GetLargeArray () const;

  //-------------------------------------------------------------------------------------
  // Returns the number of array positions used in the lookup array, in terms of the
  // current word size.
  //-------------------------------------------------------------------------------------
  int GetSize () const;

  //-------------------------------------------------------------------------------------
  // Returns the current configuration of the Lookup array.
  //-------------------------------------------------------------------------------------
  EV_SegInfoConfig GetConfig () const;
  
  //-------------------------------------------------------------------------------------
  // Returns the size of the data contained in the array in bytes.
  //-------------------------------------------------------------------------------------
  int GetByteSize () const;


  friend class EV_SegmentLookupData;


private:
  unsigned LookupSize: 30;	/* size of Lookup array in base elements */
  EV_SegInfoConfig LConfig: 2;	/* 8 bit, 16 bit, or 32 bit version */
  IntArray Arr;		/* Compressed lookup information */

  //-------------------------------------------------------------------------------------
  // Add a small entry (8 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  void AddSmallEntry (unsigned8 val, int32 rpt);

  //-------------------------------------------------------------------------------------
  // Add a Medium entry (16 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  void AddMediumEntry (unsigned16 val, int32 rpt);

  //-------------------------------------------------------------------------------------
  // Add a Large entry (32 bit words) to the end of Lookup array.
  //-------------------------------------------------------------------------------------
  void AddLargeEntry (unsigned32 val, int32 rpt);

  //-------------------------------------------------------------------------------------
  // Change the size of the entries in the Lookup array to the size array specified
  // by the config input parameter.
  //-------------------------------------------------------------------------------------
  void Promote (EV_SegInfoConfig config);

  //-------------------------------------------------------------------------------------
  // PreSize the Array
  //-------------------------------------------------------------------------------------
  void PreSize(int index)	{ Arr.PreSize(index); }

  //-------------------------------------------------------------------------------------
  // Get the contents of the Raw array
  //-------------------------------------------------------------------------------------
  int *GetArray() const	{ return Arr.GetArray(); }

  //-------------------------------------------------------------------------------------
  // Get the last used element in the rap array
  //-------------------------------------------------------------------------------------
  int LargestDefined() const { return Arr.LargestDefined(); }

};



union EV_SegVecIdMicroId {
  unsigned32 Word;
  struct {
    BITFIELD2(
    unsigned32 VectorIdIndex:16,
    unsigned32 MicroIdIndex:16
    )
  } parts;
};



struct EV_SegGenericExtRefs {
    PatternLVPtr Pat;
    int32 Vector;
};


class SegmentVectorGroup {
public:
  SegmentVectorGroup(EVP_ExecutionMode exec_mode);
  ~SegmentVectorGroup();
  
  boolean VectorGroupFull();

  void AddVector(int vectorid, int64 period, unsigned64 microid, int micro_index);
  int64 GetPeriod();
  int64 GetPeriod(int);
  void Clear();
  int32 GetVectorId(int index);
  int GetVectorGroupSize() { return VectorGroupSize; }
  unsigned64 GetMicroId() { return MicroId; }
  int GetVecIndex() { return VecIndex; }
  
private:
  std::vector <int> VectorIds;
  std::vector <int64> Periods;
  unsigned64  MicroId;
  int MicroIndex;
  int VecIndex;
  int VectorGroupSize;
  EVP_ExecutionMode ExecMode;

};




// *****************************************************************************************
// EV_SegmentLookup 
// 
// This object is used to convert between vector number, cycles or time.
// It is used by Datalog, and WFCapture. This is the base class for at
// present two variations, one for Generic patterns and one for Generic HFM.
// *****************************************************************************************

typedef unsigned32 (*EV_CycleCallback)(unsigned32, const EV_SegData &);

class EV_SegmentLookup : public BaseSharedObject {
public:
    static const int64 START_OF_PATTERN = 0; // special value indicating start of pattern
    static const int64 END_OF_PATTERN = -1; // special value indicating end of pattern
    enum LoopCounterType
    {
        LoopCounterType_A, // simple stack of loop counters, the counter id doesn't matter
        LoopCounterType_B    // use the counter id, counter 1 has a stack
    };
  //-------------------------------------------------------------------------------------
  // Default Constructor
  //-------------------------------------------------------------------------------------
  EV_SegmentLookup (PatternLV *parent = NULL);
	
  //-------------------------------------------------------------------------------------
  // Copy Constructor
  //-------------------------------------------------------------------------------------
  EV_SegmentLookup (PatternLV *parent, const EV_SegmentLookup &);
	
  //-------------------------------------------------------------------------------------
  // Destructor
  //-------------------------------------------------------------------------------------
  ~EV_SegmentLookup ();

  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  EV_SegmentLookup &operator = (const EV_SegmentLookup &);


  //-------------------------------------------------------------------------------------
  // Create lists of unique vectorid/microid pairs, and create the Lookup array by adding
  // vectorid/microid pairs as each vector is compiled.  These data structures can then
  // be used to get number of cycles an duration of vector blocks.
  //-------------------------------------------------------------------------------------
  void IncrementalCompile(int32 vid, int64 micro);  

  //-------------------------------------------------------------------------------------
  // GetStartStop:
  //
  // Given the a block of vectors specified by the start vector and the end vector, this
  // method returns the index in the Lookup table that contains the start vector (start_ii),
  // the index in the Lookup table that contains the end vector(end_ii), the number of cycles in
  // the block, and the total duration of the block (from the begining of the start vector
  // to the end of the end vector). The return value has the following meanings: if > 0, there 
  // was an error, if == 0, the start vector was at the start of the lookup element, if < 0, 
  // the start vector was in the middle of the lookup element. The absolute value of this is 
  // the number of vectors into the Lookup element where the start vector is located.
  //-------------------------------------------------------------------------------------
  int32 GetStartStop (int32 startvec, int32 endvec, int32 &start_ii, int32 &end_ii, unsigned32 &cycles, int64 &dur, int modulo = 1) const;

  //-------------------------------------------------------------------------------------
  // This method returns 1 if there are at least num_cycles between the start_cycle_vec
  // and the end_cycle_vec. It returns 0 if there are not at least req_cycles between
  // the vectors and it returns -1 if it cannot be determined how many cycles are between
  // the start and stop vectors (this will occur if there are jmps/jsr/jsri or cjmps which
  // use any COND other than counters). This method is to check that the pipeline is filled
  // before a DspSend strobe (next/hold) is done. 
  //-------------------------------------------------------------------------------------
  int CheckCyclesBetweenVecs (int start_cycle_vec, int end_cycle_vec, int req_cycles, bool include_end_vec) const;


  //-------------------------------------------------------------------------------------
  // GetLastCountAndOffset
  //
  // Returns the vector offset of the last vector in the pattern that will be executed.
  // Also returns the count of this vector, the patternid and the number of counts
  // that would be inhibbited by TCI micro-instructions. If the pattern contains and endless loop
  // or a cpu loop a bad status will be returned and the count and offset will not
  // be valid.  The duration is also returned, it will be valid if the periods were 
  // setup in the SegLookup object before this is called, otherwise duration will be 0.
  //-------------------------------------------------------------------------------------
  

  int32 GetLastCountAndOffset(int32 startvec,
			      int32 endvec,
			      unsigned32& last_vec_count, 
			      unsigned32& inhibitted_count,
			      int32& last_vec_offset,
			      int64& duration,
			      int& patid) const;

  void SetError (int32 pid, int32 offset, int32 status, int32 active_cond = EVm_BrCond_NONE) const;

  //-------------------------------------------------------------------------------------
  // Returns the number size in bytes of the EV_SegmentLookup object.
  //-------------------------------------------------------------------------------------
  int GetSize () const;

  //-------------------------------------------------------------------------------------
  // Returns the number of array positions used in the lookup array, in terms of the
  // current word size.
  //-------------------------------------------------------------------------------------
  int GetLookupSize() { return Lookup.GetSize(); }

  //-------------------------------------------------------------------------------------
  // Returns the number of array positions used in the lookup array, in terms of the
  // current word size.
  //-------------------------------------------------------------------------------------
  unsigned32 GetLookupByteSize() { return Lookup.GetByteSize(); }

  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  EVP_SegLookupCountMode GetCountMode() { return CountMode; }

#if !defined (STAND_ALONE)

  void SetAltError (int32) const;

  //-------------------------------------------------------------------------------------
  // Sets the period value for the specified vectorid.
  //-------------------------------------------------------------------------------------
  void SetPeriodForVectorId (int vid, double period);
  void SetPeriodForVectorId (int vid, int64 period);

  //-------------------------------------------------------------------------------------
  // Sets the period value for the vectorid at the specified index in the
  // VecIdInfo array.
  //-------------------------------------------------------------------------------------
  void SetPeriod (int num, double period);
  void SetPeriod (int num, int64 period);

  //-------------------------------------------------------------------------------------
  // Resets the number of periods to 0.
  //-------------------------------------------------------------------------------------
  void ResetPeriods ();	

  //-------------------------------------------------------------------------------------
  // Returns the total duration of from the begining of the start vector to the 
  // end of the end vector. Passing a negative one will default to start at the
  // zero offset and end at the end of the pattern. If the periods are not valid, 
  // zero is returned.
  //-------------------------------------------------------------------------------------
  double GetTotalTime (int32 startvec = -1, int32 endvec = -1, int modulo = 1) const;
  
  //-------------------------------------------------------------------------------------
  // Returns the data associated with the block bounded by the start vector and 
  // the  sepecifed time offset from the start vector. The time/cycle/offset data
  // returned is from the begining of the start vector up to the begining of the 
  // cycle (target_cycle) which contains the specified time. The Period, TotalRpt, 
  // and RptNum values refer to the target cycle. If the time is not in the range of 
  // the start/end block an non zero error value will be returned. If the time is 
  // valid the return value will be 0.
  //-------------------------------------------------------------------------------------
  int FindTime (double timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo = 1) const;
  int FindTime (int64 timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo = 1) const;

  //-------------------------------------------------------------------------------------
  // Returns the data associated with the block bounded from the start vector 
  // to the begining of the cycle for the sepecifed vector (vec). The time/cycle/offset 
  // data returned is from the begining of the start vector up to the begining of the 
  // specified vector (target_cycle). The Period, TotalRpt, and RptNum values refer to 
  // the target cycle. If the vec is  not in the  range of the start/end block an non 
  // zero error value will be returned. If the  time is valid the return value will be 0.
  //-------------------------------------------------------------------------------------
  int FindVec (int32 targetvec, int32 startvec, int32 endvec, EV_SegData &Data, int pid = 0, int modulo = 1) const;

  //-------------------------------------------------------------------------------------
  // Returns the data associated with the block bounded from the start vector 
  // to the begining of the cycle for the start vector plus the sepecifed number 
  // of cycles (cycle). The time/cycle/offset data returned is from the begining 
  // of the start vector up to the begining of the specified cycle (target_cycle). 
  // The Period, TotalRpt, and RptNum values refer to  the target cycle. If the 
  // cycle is not in the  range of the start/end block an non zero error value will
  // be returned.  If the  cycle is valid the return value will be 0.
  //-------------------------------------------------------------------------------------
  int FindCycle (unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo = 1) const;

  //-------------------------------------------------------------------------------------
  // Will call callback function when specified cycle is reached with the target cycle
  // and the EV_SegData representing the cycle. The callback function should return 
  // the next cycle to callback at, etc. If the callback returns cycle zero (0) it 
  // tells the method to exit. If the method reaches the specified endvec or a STOP 
  // instruction the method  will also callback the function and the EndedByStop 
  // bit will be set telling the caller that this simulation is finished. If there 
  // is any errors the method will return with a non zero status.
  int CycleCallback(unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_CycleCallback callback, int modulo = 1) const;

  /* access methods for reading the Vector id info */

  //-------------------------------------------------------------------------------------
  // Returns the number of unique vector ids that are used by the Pattern.
  //-------------------------------------------------------------------------------------
  int GetNumVectorIds () const;

  //-------------------------------------------------------------------------------------
  // Returns the VectorID given the index into the VecIdInfo array. If the index is not
  // valid -1 is returned.
  //-------------------------------------------------------------------------------------
  int GetVectorId (int vid_index) const;

  //-------------------------------------------------------------------------------------
  // Returns the period of the VectorID at specified index in the VecIdInfo array. 
  // If the index is not valid 0 is returned.
  //-------------------------------------------------------------------------------------
  int64 GetPeriodTick (int vid_index) const;

  //-------------------------------------------------------------------------------------
  // Returns the period of the specified VectorID.
  //-------------------------------------------------------------------------------------
  int64 GetPeriodTickVID(int vid) const;

  //-------------------------------------------------------------------------------------
  // clears the values from the start/stop cache, and forces the next call to GetStartStop
  // to get the information by simulating the pattern again.
  //-------------------------------------------------------------------------------------
  void ClearStartStopCache() { StartStopCache_StartVec = -1; StartStopCache_StopVec = -1; StartStopCache_Modulo = -1;}

  //-------------------------------------------------------------------------------------
  // GetFlatVectorData:
  //
  // Retrieve arrays of data that map the vector data in a specified count range. The
  // user provides the start and end vector range as well as the start and end count values,
  // within that range.  The method returns arrays of data for each cycle in the range.  The
  // return value is number of cycles returned in the arrays.
  //-------------------------------------------------------------------------------------
  int32 GetFlatVectorData (int32 startvec, int32 endvec, int32 start_count, int32 end_count,
	    EV_SegVMap& VectorMap, int modulo = 1) const;

  int32 GetErrorData (EV_SegErrorData&) const;

  //-------------------------------------------------------------------------------------
  // GetLastDefinedPeriod
  //
  // Find the latest non dash period in the pattern. The return value is the period. or 0
  // for an error condition.
  //-------------------------------------------------------------------------------------
  int64 GetLastDefinedPeriod (unsigned32 cycleoffset, int32 startvec, int32 endvec, int& last_valid_count, int& last_valid_vectorid, int modulo = 1) const;

  //-------------------------------------------------------------------------------------
  // Dump the contents of the object
  //-------------------------------------------------------------------------------------
  void DebugDump(FILE *fp = stderr, int indent =0) const;

  //-------------------------------------------------------------------------------------
  // Add a change to be processed the next time segment lookup is called. The change types
  // are currenly  EVP_LoopCountChange, or  EVP_RptCountChange. This call adds the change
  // to a change list, and marks the object dirty so these changes will be applied the
  // next time the segement lookup is used.
  //-------------------------------------------------------------------------------------
  void AddPendingChange(EVP_SegLookupChangeType type, int offset, unsigned int value);
  void AddPendingChange(EVP_SegLookupChangeType type, int offset, std::vector<unsigned int> value);

  //-------------------------------------------------------------------------------------
  // Returns the ReducedMicroInstruction for the specified vector.
  //-------------------------------------------------------------------------------------
  unsigned64 GetReducedMicro(int offset) const;

  //-------------------------------------------------------------------------------------
  // Returns true if the vector at offset contains the type of instruction (rpt or loop count)
  // specified by type.
  //-------------------------------------------------------------------------------------
    bool ValidChangeLocation(EVP_SegLookupChangeType type, int offset, bool& isLoopInstr);





#endif // !defined (STAND_ALONE)



  //-------------------------------------------------------------------------------------
  // Find the entry which contains the specified vector and return the index for the next entry.
  // return data includes period, microid, num_duplicates, adn start_vec at begining of the entry
  //-------------------------------------------------------------------------------------
  int32 GetLookupEntryByVec(int32 vec_number, 
			    EV_SegVecIdInfo* vecid_info,
			    EV_SegVecIdMicroId *microid_vecid_pairs,
			    EV_ReducedMicro* microids,
			    int64& period, 
			    unsigned64& microid, 
			    int32& num_dups);
    
    
  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  EVP_NextEntryType SimLookupEntry(EV_GenericStateMachine& SM, 
				   PatternLV* CurPat,
				   unsigned64 microid, 
				   int64 period, 
				   EV_SegGenericExtRefs *extrefs, 
				   int SendPipeline, 
				   int MatchPipeline,
				   int32 num_dups,
				   unsigned32& rpt,
				   bool SetDoneFlag = true
				   );
    
  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  int GetLookupEntryByIndex(int32 lookup_index, 
			    EV_SegVecIdInfo* vecid_info,
			    EV_SegVecIdMicroId *microid_vecid_pairs,
			    EV_ReducedMicro* microids,
			    int64& period, 
			    unsigned64& microid, 
			    int32& num_dups);


  //-------------------------------------------------------------------------------------
  // Get vectorid and microinstruction for the current vector.  Used to preserve current
  // values when editing part of an HFM vector.  Returns -1 if vector number invalid.
  //-------------------------------------------------------------------------------------
  int GetVecInfo (int32 vec_number, 
		  EV_SegVecIdInfo* vecid_info,
		  EV_SegVecIdMicroId *microid_vecid_pairs,
		  EV_ReducedMicro* microids,
		  int32 &vecid, 
		  int64& period, 
		  unsigned64& microid, 
		  int& micro_index);


  //-------------------------------------------------------------------------------------
  // The method is used when changes are made to the pattern object. This will be called
  // when vectors to be added to the end of an existing pattern,  or when the VectorId or
  // RptCount of a vector is modified.
  //-------------------------------------------------------------------------------------
  int IncrementalEdit (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vid, unsigned64 micro);

  //-------------------------------------------------------------------------------------
  // Returns TRUE in incremental compile is in progress. This is used by the ART
  // program art_seglookup.test.
  //-------------------------------------------------------------------------------------
  int CompileInProgress () const;

  //-------------------------------------------------------------------------------------
  // Create lists of unique vectorid/rpt count pairs, and create the Lookup array by adding
  // vectorid/repeat_count pairs as each vector is compiled.  These data structures can then
  // be used to get number of cycles an duration of vector blocks.
  //-------------------------------------------------------------------------------------
  void IncrementalCompileComplete();


  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  int32 GetSendPipeline() { return SendPipeline; }

  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
  int32 GetMatchPipeline() { return MatchPipeline; }


  PatternLV *GetParent () const;

  static void SetLoopCounterType (LoopCounterType loopCounterType) { SegLookupLoopCounterType = loopCounterType; }
  static LoopCounterType GetLoopCounterType() { return SegLookupLoopCounterType; }

  friend class EVP_SegLookupTest;


private:
  friend class EV_SegmentLookupData;

  static int32 ErrorPid;
  static int32 ErrorOffset;
  static int32 ErrorAltPid;
  static int32 ErrorDataStatus;
  static EV_BranchConditions ErrorActiveCond;   // contains the micro-instruction's condition such as CONT, SEQF

  static LoopCounterType SegLookupLoopCounterType;

  int32      SendPipeline;
  int32      MatchPipeline;

  PatternLVPtr Parent;		/* parent PatternLV */

  int32      StartStopCache_StartVec;
  int32      StartStopCache_StopVec;
  int        StartStopCache_Modulo;
  int64      StartStopCache_Dur;
  unsigned32 StartStopCache_Cycles;
  int32      StartStopCache_Status;

  int32      CachedStartVec;
  int32      CachedEndVec;
  unsigned32 CachedEndCount;
  unsigned32 CachedInhibitedCount;
  int32      CachedEndOffset;
  int        CachedPatternId;
  int        CachedStatus;
  int64      CachedDuration;



  int32      NumVectorIds;
  int32      NumMicroIds;
  int32      NumVectors;
  unsigned32 NumMicroIdVecIdPairs;
  int32      NumExtRefs;	      // number of external references, will be -1 when it needs to be resolved 
  IntArray   ExtRefs;		      // Array of EV_SegGenericExtRefs for the pattern

  int32      RefVecId;                // cached VectorId used by IncrementalCompile method
  unsigned64 RefMicroId;              // cached MicroId used by IncrementalCompile method
  int32      NumVecsCompressed;       // cached count of number consecutive vectors with same VectorId/MicroId

  IntArray VecIdInfo;           // Contains array of unique EV_SegVecIdInfo objects (VectorId and UsageCounts)
  IntArray VecMicroIdInfo;      // Contains array of unique ReducedMicroId objects and Usage counts,
  IntArray VecInfo;		// Contains array of EV_SegVecIdMicro objects  (unique VecId/MicroId in the pattern)
  EV_SegLookupArray Lookup;	// Array of index to VecInfo objects, and number of consecutive vectors which have this VecId/Micro
  IntArray VecIdToWFTNameid;    // lookup between vector id and wftname if to ignore gwid component of the vectorid.

  EVP_SegLookupCountMode  CountMode; 
  boolean    ChangesPending;


  //-------------------------------------------------------------------------------------
  // Returns the index in the VecInfo array which contains the specified
  // vectorid/MicroId pair. If the pair is not found -1 is returned.
  //-------------------------------------------------------------------------------------
  int FindLookup (int vid, unsigned64 microid) const;

  //-------------------------------------------------------------------------------------
  // Creates an entry in the VecInfo array if the  vectorid/repeat_count pair does not
  // already exist in the array. The return value is the index into the VecInfo array
  // where the entry was found/created.
  //-------------------------------------------------------------------------------------
  int AllocLookup (int vid, unsigned64 microid);
  
  void ZapReferenceData();
  void ResolveRefs (int modulo = 1) const;



  // non virtual instances of virtual methods
  int nvIncrementalEdit (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vid, unsigned64 micro);

  int32 nvGetStartStop (int32 startvec, int32 endvec, int32 &inhibitted_count, int32 &end_offset, unsigned32 &cycles, int64 &dur, int& patid, EVP_StateMachineMode_t state_machine_mode = EVP_SegLookupNormal, int modulo = 1) const;
  int nvCycleCallback(unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_CycleCallback callback, int modulo = 1) const;

  int nvGetSize () const;
  int nvCheckCyclesBetweenVecs (int start, int start_cycle_vec, int end_cycle_vec, int req_cycles, bool include_end_vec) const;

  bool PeriodValuesValid() const;

  int32      VecInfoCache_StartVec;      
  int32      VecInfoCache_NumDups;      
  int64      VecInfoCache_Period;
  unsigned64 VecInfoCache_MicroId;
  int32      VecInfoCache_LookupIndex;
  int32      VecInfoCache_VectorId;


#if !defined (STAND_ALONE)

  // the following data members are use for caching the location lookup information to speed up
  // the GetVecInfo method. Instead of always starting at the begining of the lookup entries
  // each time the index at a vector is cached if the lookup vector is greater than the cached_vec
  // the loop will start at the cached vector.

  IntArray   PendingChangeType;
  IntArray   PendingChangeCountMode;
  IntArray   PendingChangeOffset;
  IntArray   PendingChangeValue;
  Int2dArray PendingChangeMultiSiteValue;
  IntArray   ValidLocations;
  IntArray   LocationType;
  int        CurrentSite;

  void nvSetPeriod (int num, int64 period);

  int64 nvGetTotalTime (int32 startvec, int32 endvec = -1, int modulo = 1) const;
  
  int nvFindTime (int64 timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo = 1) const;

  int nvFindVec (int32 targetvec, int32 startvec, int32 endvec, EV_SegData &Data, int pid, int modulo = 1) const;

  int nvFindCycle (unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo = 1) const;

  int nvFindLatestValidPeriod (unsigned32 cycleoffset, int32 startvec, int32 endvec, PatternLV** latest_patlv, int& latest_valid_count, int& latest_valid_vectorid, int modulo = 1) const;


  int32 nvGetFlatVectorData (int32 startvec, int32 endvec, int32 start_count, int32 end_count,
	EV_SegVMap& VectorMap, int modulo = 1) const;
  int32 nvGetErrorData (EV_SegErrorData&) const;
  int   ApplyPendingChanges();


#endif // !defined (STAND_ALONE)
};





// *****************************************************************************************

// *****************************************************************************************
//      EV_SegmentLookupData
//	Class to read and write a EV_SegmentLookup object via the flex file
// *****************************************************************************************
class EV_SegmentLookupData : public EVf_Section {

public:

  //------------------------------------------------------------------
  // Constructor used to Write the EV_SegmentLookup object to the file
  // from the stand alone compiler.
  //------------------------------------------------------------------
  EV_SegmentLookupData(const EV_SegmentLookup* seglookup);

  //------------------------------------------------------------------
  // Constructor used to Write the EV_SegmentLookup object to the file
  // from the envision process. (write local vectorids to the file)
  //------------------------------------------------------------------
  EV_SegmentLookupData(const EV_SegmentLookup* seglookup, 
		       const IntArray* vectorid_local_to_global);
  
  
  //------------------------------------------------------------------
  // Constructor used to Read the EV_SegmentLookup object from the file
  // (read global vectorids into the object).
  //------------------------------------------------------------------
  EV_SegmentLookupData(EV_SegmentLookup* seglookup,
		       const IntArray* vectorid_local_to_global);

  //------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------
  ~EV_SegmentLookupData();
  
  //------------------------------------------------------------------
  // Read the EV_SegmentLookup object from the file
  //------------------------------------------------------------------
  int FlexRead();
  
  //------------------------------------------------------------------
  // Write the EV_SegmentLookup object to the file
  //------------------------------------------------------------------
  int FlexWrite();

  void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
  const char* Id() const;
  
  
private:
  EV_SegmentLookup*	SegmentLookup;
  IntArray*             LtoGVectorId;
  
  
  //------------------------------------------------------------------
  // Disabled methods
  //------------------------------------------------------------------
  EV_SegmentLookupData(const EV_SegmentLookup &obj);
  EV_SegmentLookupData &operator=(const EV_SegmentLookup &obj);
};

#endif			/* SEG_LOOKUP_HXX */



