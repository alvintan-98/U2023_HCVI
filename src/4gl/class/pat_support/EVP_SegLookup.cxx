 // 
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Mark Deome/Gary Tellgren
// Module: PatternGroupCompile.cxx
// Created: September 27, 2002
// Description:
//
//    This file contains support classes for the EV_SegmentLookup object. This object is
//    used in PatternLV, to convert between time/cycles/vectors.
//
// History:
//   9/17/2002   Mark Deome - original creation of classes.
//
//   9/27/2002   Gary Tellgren - Modified object for PatternLV usage, added
//               comments, change variable names, added incremental support
//               methods and File I/O methods.
//
//   3/30/2010   Gary Tellgren, Modified to use generic patterns, removed
//               CPM/DPM lookup.



#if !defined(STAND_ALONE)
#endif



#include <TIPattern.hxx>
#include <map>
#include <stack>
#include <sstream>
#if !defined(STAND_ALONE)
#include <TestProg_Stage3.hxx>
#include <PatSetup.hxx>
#endif




using namespace std;

#if !defined (STAND_ALONE)

/* ***************************************************************************** */

const char *ev_GetConditionString (EV_BranchConditions igen_cond) {
    switch (igen_cond) {
        case EVm_BrCond_F1:        return "F1";
        case EVm_BrCond_F2:        return "F2";
        case EVm_BrCond_F3:        return "F3";
        case EVm_BrCond_NOT_F1:    return "!F1";
        case EVm_BrCond_NOT_F2:    return "!F2";
        case EVm_BrCond_NOT_F3:    return "!F3";
        case EVm_BrCond_Cpu:       return "CPU";
        case EVm_BrCond_NOT_Cpu:   return "!CPU";
        case EVm_BrCond_NONE:      return "None";
    }
    return "(invalid)";
};

/* ***************************************************************************** */

const char *
ev_GetSegmentLookupErrorString (const EV_SegErrorData &ErrorData)
{
    std::stringstream str{};

    boolean found_error = FALSE;
    if ((ErrorData.DataStatus & EVP_SegError) != 0) {
        PatternLV *patlv = NULL;
        BaseStatusObj *obj = EV_CURTP->GetPatternLV(ErrorData.Pid);
        if (obj != NULL) {
            ev_type etype = obj->GetType();
            if (etype == EV_PATTERN_LV)
            patlv = ((PatternLV *) obj);
        }

        for (int mask=0; mask<32; mask++) {
            EVP_VSegStatus_t error = (EVP_VSegStatus_t)(ErrorData.DataStatus & (1 << mask));
            switch (error) {
                case EVP_CpmStackFull:
                    str << "An overflow condition is detected on JSR stack during simulation of Pattern "
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset << ".\n";
                    found_error = TRUE;
                    break;

                case EVP_CpmConditionalJump:
                    str << "A non deterministic pattern condition was detected in Pattern "
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset 
                        << ". The CJMP, CJSR, CRET, ENDLOOP_CPU, REPEAT_CPU, or CENDLOOPn micro-instruction for condition " 
                        << EV_NS(ev_GetConditionString(ErrorData.IgenCond)) << " can not be simulated by system software.\n";
                    found_error = TRUE;
                    break;

                case EVP_MissingLookup:
                    str << "Lookup missing and not generated for Pattern " 
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << ".\n";
                    found_error = TRUE;
                    break;

                case EVP_CpmBadExternalJump:
                    str << "Invalid attempt to jump to an external pattern from Pattern " 
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset << ".\n";
                    found_error = TRUE;
                    break;

                case EVP_CpmIndirectJump:
                    str << "Unable to handle the indirect jump in Pattern " 
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset << ".\n";
                    found_error = TRUE;
                    break;

                case EVP_UserReset:
                    str << "User reset in Pattern " << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << ".\n";
                    found_error = TRUE;
                    break;

                case EVP_MissingSegment:
                    str << "The requested segment is missing.\n";
                    found_error = TRUE;
                    break;

                case EVP_InvalidTimes:
                    str << "The requested times for the segment vector map are invalid.\n";
                    found_error = TRUE;
                    break;

                case EVP_BeyondEndOfData:
                    str << "The requested time/cycle for the segment lookup is beyond the end of thread.\n";
                    found_error = TRUE;
                    break;

                case EVP_BlockSizeMismatch:
                    str << "Internal Error: The segment vector map data has a size mismatch in size.\n";
                    found_error = TRUE;
                    break;

                case EVP_UnknownExecutionType:
                    str << "Internal Error: Unknown execution type.\n";
                    found_error = TRUE;
                    break;

                case EVP_NoPeriods:
                    str << "Internal Error: Missing period data.\n";
                    found_error = TRUE;
                    break;

                case EVP_InfiniteJump:
                    str << "An infinite loop condition was detected in Pattern "
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset 
                        << ". The JMP micro-instruction can not be simulated by system software.\n";
                    found_error = TRUE;
                    break;

                case EVP_InfiniteCondJump:
                    str << "An infinite loop condition was detected in Pattern "
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset 
                        << ". The CJMP, CJSR, or CRET micro-instruction for condition "
                        << EV_NS(ev_GetConditionString(ErrorData.IgenCond)) << " can not be simulated by system software.\n";
                    found_error = TRUE;
                    break;

                case EVP_LoopCounterStackFull:
                    str << "The maximum number of loop counters was exceeded in Pattern "
                        << (patlv != NULL ? patlv->GetName() : "PatternUnknown") << " at offset " << ErrorData.Offset << ".\n";
                    found_error = TRUE;
                    break;

                default:
                    break;
            }
        }
    }
    if (found_error == FALSE)
        str << "No error condition found.\n";

    return EV_Buffer::Submit (str.str().c_str());
}

#endif // !defined (STAND_ALONE)

/* ***************************************************************************** */
 
/* ***************************************************************************** */

//-------------------------------------------------------------------------------------
// Given the small lookup array (arr), and the lookup_index(ii), get the
// index for the start of the next entry(ii), the number of consecutive vectors that had
// the vectorid/rpt_count represented by the entry (nvecs). The return value is the
// the index in the VecInfo Array that contains the vectorid/rpt_count pair.
//-------------------------------------------------------------------------------------
static int evGetSmallLookupEntry (unsigned8 *info, int &ii, int &vecs)
{
  int vii = info[ii] & 0x1F;
  switch (info[ii] & 0xE0) {
  case 0x00:          /* NOP */
    vecs = 0;
    break;
  case 0xC0:          /* 16 bit repeat */
    vecs = info[++ii] << 8;
    vecs |= info[++ii];
    break;
  case 0xE0:          /* 32 bit repeat */
    vecs = info[++ii] << 24; 
    vecs |= (info[++ii] << 16); 
    vecs |= (info[++ii] << 8); 
    vecs |= info[++ii];
    break;
  default:                    /* inline repeat */
    vecs = (info[ii] >> 5) & 0x7;
    break;
  }
  return vii;
}

//-------------------------------------------------------------------------------------
// Given the medium lookup array (arr), and the lookup_index(ii), get the
// index for the start of the next entry(ii), the number of consecutive vectors that had
// the vectorid/rpt_count represented by the entry (nvecs). The return value is the
// the index in the VecInfo Array that contains the vectorid/rpt_count pair.
//-------------------------------------------------------------------------------------
static int evGetMediumLookupEntry (unsigned16 *info, int &ii, int &vecs)
{
  int vii = info[ii] & 0x1FFF;
  switch (info[ii] & 0xE000) {
  case 0x0000: 		/* NOP */
    vecs = 0;
    break;
  case 0xC000:		/* 16 bit repeat */
    vecs = info[++ii];
    break;
  case 0xE000:		/* 32 bit repeat */
    vecs = info[++ii] << 16; 
    vecs |= info[++ii];
    break;
  default:			/* inline repeat */
    vecs = (info[ii] >> 13) & 0x7;
    break;
  }
  return vii;
}

//-------------------------------------------------------------------------------------
// Given the large lookup array (arr), and the lookup_index(ii), get the
// index for the start of the next entry(ii), the number of consecutive vectors that had
// the vectorid/rpt_count represented by the entry (nvecs). The return value is the
// the index in the VecInfo Array that contains the vectorid/rpt_count pair.
//-------------------------------------------------------------------------------------
static int evGetLargeLookupEntry (unsigned32 *info, int &ii, int &vecs)
{
  int vii = info[ii] & 0xFFFFFF;
  switch (info[ii] & 0xFF000000) {
  case 0x0000: 		/* NOP */
    vecs = 0;
    break;
  case 0xFF000000:		/* 32 bit repeat */
    vecs = info[++ii];
    break;
  default:			/* inline repeat */
    vecs = (info[ii] >> 24) & 0xFF;
    break;
  }
  return vii;
}

//-------------------------------------------------------------------------------------
// Given the specified config, the lookup array (arr), and the lookup_index, get the
// index for the start of the next entry(loc), the number of consecutive vectors that had
// the vectorid/rpt_count represented by the entry (nvecs). The return value is the
// the index in the VecInfo Array that contains the vectorid/rpt_count pair.
//-------------------------------------------------------------------------------------
static int evGetLookupEntry (EV_SegInfoConfig config, int32 *arr, int &loc, int &nvecs)
{
  int vii = -1;
  switch (config) {
  case EV_SegSmallCompile: vii = evGetSmallLookupEntry ((unsigned8 *)arr, loc, nvecs); break;
  case EV_SegMediumCompile: vii = evGetMediumLookupEntry ((unsigned16 *)arr, loc, nvecs); break;
  case EV_SegLargeCompile: vii = evGetLargeLookupEntry ((unsigned32 *)arr, loc, nvecs); break;
  default: nvecs = 0; break;
  }
  return vii;
}

// *****************************************************************************************
// EV_SegLookupArray
//
// This object contains a compressed list of period/rpt_count pairs for a pattern. Each
// entry in the array contains a index to the VecInfo array (which represents the vecid/rpt_count
// pair) and a count which indicates the number of times this pair was repeated in the
// pattern.  The data is stored in an IntSArray and is arranged to minimize the size. 
// Depending on the total number of vectorid/rpt_count pairs used in the pattern (NumMicroIdVecIdPairs)
// the data is stored using 8 bit, 16 bit or 32 bit words (NumMicroIdVecIdPairs < 32 -> 8 bit words; 
// < 8192 -> 16 bit words;  >= 8192 -> 32 bit words). The word size of the array will resize 
// automatically when the NumMicroIdVecIdPairs boundry is crossed (the Promote method does this). 
//
// The Usage values are also compressed based on the number of vectors that had the
// vectorid/rpt_count pair and the word size. 

//   For small words (8 bits)  If the usage is <= 5 the usage and vectorid/rpt_count index 
//   are encoded in one 8 bit word. If the usage is < 65536, the usage and vectorid/rpt_count
//   index use three 8 bit words (word[0] -> rpt_size code and vectorid/rpt_count index, word[1-2] 16 bit
//   usage value. If the usage is > 65536,  five 5 bit words are required (word[0] - rpt_size code and
//   vectorid/rpt_count index, word[1-4] 32 bit usage value.
// 
//   For medium words (16 bits)  If the usage is <= 5 the usage and vectorid/rpt_count index 
//   are encoded in one 16 bit word. If the usage is < 65536, the usage and vectorid/rpt_count
//   index use two 16 bit words (word[0] -> rpt_size code and vectorid/rpt_count index, word[1] 16 bit
//   usage value. If the usage is > 65536,  five 3 bit words are required (word[0] - rpt_size code and
//   vectorid/rpt_count index, word[1-2] 32 bit usage value.
//                       
//   For large words (32 bits)  If the usage is <= 255 the usage and vectorid/rpt_count index 
//   are encoded in one 32 bit word. If the usage is >255, the usage and vectorid/rpt_count
//   index use two 32 bit words (word[0] -> rpt_size code and vectorid/rpt_count index, word[1] 32 bit
//   usage value. 
// *****************************************************************************************




/* ***************************************************************************** */
/* EV_SegmentLookup class.
 * ***************************************************************************** */

#if !defined (STAND_ALONE)
#endif // !defined (STAND_ALONE)

int32 EV_SegmentLookup::ErrorPid = 0;
int32 EV_SegmentLookup::ErrorOffset = 0;
int32 EV_SegmentLookup::ErrorDataStatus = 0;
EV_SegmentLookup::LoopCounterType EV_SegmentLookup::SegLookupLoopCounterType = EV_SegmentLookup::LoopCounterType_A;
EV_BranchConditions EV_SegmentLookup::ErrorActiveCond = EVm_BrCond_NONE;

EV_SegmentLookup::
EV_SegmentLookup (PatternLV *parent) : 
  BaseSharedObject (), 
  SendPipeline(0),
  MatchPipeline(0),
  Parent (), 
  StartStopCache_StartVec(-1),
  StartStopCache_StopVec(-1),
  StartStopCache_Modulo(-1),
  StartStopCache_Dur (0),
  StartStopCache_Cycles(0),
  StartStopCache_Status(-1),
  CachedStartVec(-1),
  CachedEndVec(-1),
  CachedEndCount(-1),
  CachedInhibitedCount(-1),
  CachedEndOffset(-1),
  CachedPatternId(-1),
  CachedStatus(0),
  CachedDuration(0),
  NumVectorIds (0), 
  NumMicroIds (0), 
  NumVectors (0),
  NumMicroIdVecIdPairs(0),
  NumExtRefs(-1),
  ExtRefs (BASE_SHMINFO, 0, (sizeof (EV_SegGenericExtRefs) / sizeof (int)) * 8),
  RefVecId(0),
  RefMicroId(0xFFFFFFFFFFFFFFFFLL),
  NumVecsCompressed(0),
  VecIdInfo (BASE_SHMINFO, 0, (sizeof (EV_SegVecIdInfo) / sizeof (int32)) * 8),
  VecMicroIdInfo (BASE_SHMINFO, 0, (sizeof (VecMicroIdInfo) / sizeof (int32)) * 8),
  VecInfo (BASE_SHMINFO, 0, (sizeof (EV_SegVecIdMicroId) / sizeof (int32)) * 8),
  Lookup(),
  VecIdToWFTNameid(BASE_SHMINFO, -1,10),
  VecInfoCache_StartVec(0),      
  VecInfoCache_NumDups(0),      
  VecInfoCache_Period(0),      
  VecInfoCache_MicroId(0),
  VecInfoCache_LookupIndex(0),
  VecInfoCache_VectorId(0),
  CountMode(EVP_SingleValue),
#if defined (STAND_ALONE)
  ChangesPending(FALSE)
#else
  ChangesPending(FALSE),
  PendingChangeType(BASE_SHMINFO, EVP_NoChange, 8),
  PendingChangeCountMode(BASE_SHMINFO, -1, 8),
  PendingChangeOffset(BASE_SHMINFO, -1, 8),
  PendingChangeValue(BASE_SHMINFO, -1, 8),
  PendingChangeMultiSiteValue(BASE_SHMINFO, -1, 8),
  ValidLocations(BASE_SHMINFO, -1, 8),
  LocationType(BASE_SHMINFO, -1, 8),
  CurrentSite(-1)
#endif


{
    if (parent != NULL)
	Parent = *parent;
}

EV_SegmentLookup::
EV_SegmentLookup (PatternLV *parent, const EV_SegmentLookup &other) : 
  BaseSharedObject (), 
  SendPipeline(0),
  MatchPipeline(0),
  Parent (), 
  StartStopCache_StartVec(-1),
  StartStopCache_StopVec(-1),
  StartStopCache_Modulo(-1),
  StartStopCache_Dur (0),
  CachedStartVec(-1),
  CachedEndVec(-1),
  CachedEndCount(-1),
  CachedInhibitedCount(-1),
  CachedEndOffset(-1),
  CachedPatternId(-1),
  CachedStatus(0),
  CachedDuration(0),

  NumVectorIds (other.NumVectorIds), 
  NumMicroIds (other.NumMicroIds), 
  NumVectors (other.NumVectors),
  NumMicroIdVecIdPairs(other.NumMicroIdVecIdPairs),
  NumExtRefs(other.NumExtRefs),
  ExtRefs (BASE_SHMINFO, 0, (sizeof (EV_SegGenericExtRefs) / sizeof (int)) * 8),
  RefVecId(0),
  RefMicroId(0xFFFFFFFFFFFFFFFFLL),
  NumVecsCompressed(0),
  VecIdInfo (other.VecIdInfo, BASE_SHMINFO),
  VecMicroIdInfo(other.VecMicroIdInfo, BASE_SHMINFO),
  VecInfo(other.VecInfo, BASE_SHMINFO),
  Lookup(other.Lookup),
  VecInfoCache_StartVec(0),      
  VecInfoCache_NumDups(0),      
  VecInfoCache_Period(0),      
  VecInfoCache_MicroId(0),
  VecInfoCache_LookupIndex(0),
  VecInfoCache_VectorId(0),
  CountMode(EVP_SingleValue),
#if defined(STAND_ALONE)
  VecIdToWFTNameid(other.VecIdToWFTNameid,BASE_SHMINFO)
#else
  VecIdToWFTNameid(other.VecIdToWFTNameid,BASE_SHMINFO),
  ChangesPending(FALSE),
  PendingChangeType(BASE_SHMINFO, EVP_NoChange, 8),
  PendingChangeCountMode(BASE_SHMINFO, -1, 8),
  PendingChangeOffset(BASE_SHMINFO, -1, 8),
  PendingChangeValue(BASE_SHMINFO, -1, 8),
  PendingChangeMultiSiteValue(BASE_SHMINFO, -1, 8),
  ValidLocations(BASE_SHMINFO, -1, 8),
  LocationType(BASE_SHMINFO, -1, 8),
  CurrentSite(-1)
#endif

{
}

EV_SegmentLookup::
~EV_SegmentLookup ()
{
}

EV_SegmentLookup &EV_SegmentLookup::
operator = (const EV_SegmentLookup &other)
{
    return *this;
}

PatternLV *EV_SegmentLookup::
GetParent () const
{
    return Parent.dref ();
}


void EV_SegmentLookup::
SetError (int32 pid, int32 offset, int32 status, int32 active_cond) const
{
    ErrorPid = pid;
    ErrorOffset = offset;
    ErrorDataStatus |= status;
    ErrorActiveCond = (EV_BranchConditions)active_cond;
}


int EV_SegmentLookup::
GetSize () const
{
  return nvGetSize ();
}

int EV_SegmentLookup::
nvGetSize () const
{
    return sizeof (EV_SegmentLookup) + (VecIdInfo.GetSize() * sizeof(int)) + (VecMicroIdInfo.GetSize() * sizeof(int)) +
      (ExtRefs.GetSize() * sizeof(int)) + Lookup.GetByteSize () - sizeof (EV_SegLookupArray);
}

void EV_SegmentLookup::
ZapReferenceData()
{
  EV_ReducedMicro *vinfo = (EV_ReducedMicro *) VecMicroIdInfo.GetArray ();
  for (int ii = 0; ii < NumMicroIds; ii++) {
    EV_BranchAction inst =  vinfo[ii].micro.Inst;
    if ((inst >= EVm_EndLoopA && inst <= EVm_CondJumpSub ) ||
       (inst >= EVm_EndCLoopA && inst <= EVm_EndCLoopH)) {
       vinfo[ii].micro.ResData = 0;
    }
  }
}




bool enable_start_stop_cache = true;

#if defined(STAND_ALONE)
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
    EVP_BadCpmPattern         = (EVP_UserReset | EVP_CpmDpmLookupProblem | EVP_CpmBadExternalJump |
				 EVP_CpmStackFull | EVP_CpmIndirectJump | EVP_CpmConditionalJump | EVP_InfiniteJump | 
				 EVP_InfiniteCondJump),
    EVP_LoopCounterStackFull  = 0x100,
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
#endif

int EV_SegmentLookup::
CheckCyclesBetweenVecs (int start_cycle_vec, int end_cycle_vec, int req_cycles, bool includeLastVec) const
{

#if !defined(STAND_ALONE)
  if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
#endif // !defined(STAND_ALONE)
  return nvCheckCyclesBetweenVecs(start_cycle_vec, start_cycle_vec, end_cycle_vec, req_cycles, includeLastVec);
}


int32 EV_SegmentLookup::
GetStartStop (int32 startvec, int32 endvec, int32 &start_ii, int32 &end_ii, unsigned32 &cycles, int64& dur, int modulo) const
{
    // initialize static error values since this method is called before other error generating calls
    ErrorPid = 0;
    ErrorOffset = 0;
    ErrorDataStatus = 0;

    // check to see if the data for this is already cached.
    if (startvec == StartStopCache_StartVec && endvec == StartStopCache_StopVec && modulo == StartStopCache_Modulo && enable_start_stop_cache) {
      dur = StartStopCache_Dur;
      cycles = StartStopCache_Cycles;
      return StartStopCache_Status;
    }

    int patid = 0;
#if !defined(STAND_ALONE)
    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
#endif
    int dum1, dum2 = 0;
    int status = nvGetStartStop (startvec, endvec, dum1, dum2, cycles, dur, patid, EVP_SegLookupGetPatternCount, modulo);
    if ((status & EVP_ErrorBit)== 0) {
        EV_SegmentLookup* non_const_this  = (EV_SegmentLookup*)this;
        // cache the data for these start/end vectors
        non_const_this->StartStopCache_StartVec = startvec;
        non_const_this->StartStopCache_StopVec = endvec;
        non_const_this->StartStopCache_Modulo = modulo;
        non_const_this->StartStopCache_Dur = dur;
        non_const_this->StartStopCache_Cycles = cycles;
        non_const_this->StartStopCache_Status = status;
    }
    return status;
}


const int XSeriesJSRStackDepth = 32;
// In GX there are 8 loop counters in a stack and the mspg has its own 4 counters
const int EVP_NumLoopCounters = 12;
const int UseqLoopCounterStart = 8;

// *****************************************************************************************
// EV_GenericStateMachine class
// This is the base class for the Generic Pattern state machine. This is used to simulate
// the micro-instruction execution for Generic patterns.
// *****************************************************************************************

class EV_GenericStateMachine {
public:
  EV_GenericStateMachine();
  ~EV_GenericStateMachine();
  void Init (PatternLV *Pat, int start, int stop, EVP_StateMachineMode_t state_maching_mode= EVP_SegLookupNormal);
  void Init (PatternLV *Pat, int start, int start_cycle_vec, int end_cycle_vec, int cycles_required);
  void InitFindCycle (PatternLV *Pat, int start, int stop, int32 cycle_required);
  void InitFindTime (PatternLV *Pat, int start, int stop, int64 time_required);
  boolean Done ();
  EVP_NextEntryType ProcessMicro (EV_ReducedMicro &micro, 
				  EV_SegGenericExtRefs *refs, 
				  int SendPipeline,
				  int MatchPipeline,
				  int64 Period,
				  unsigned32& rpt);

  void UpdateStateMachine(unsigned32 countOffset, unsigned64 durationOffset, int locOffset);
  boolean PushStack();
  int PopStack ();
  int CheckCond ();

  // Loop tracking
  int StartLoopSimulation(int lcnt, int loop_count); // start off a loop, returns 0 for pass and -1 for fail
  bool EndLoopSimulation(int lcnt);                  // returns true if loop is done
  void ForceLoopSimulation();                        // force a loop to simulate every iteration
                                                     // returns true if we need to simulate every iteration of a loop
  bool CompleteLoopSimulationRequired(int lcnt, uint32_t endLoopCycle, uint64_t endLoopTime); 
  uint32_t GetEndLoopCycle(int lcnt);                // Get the cycle number for the count at the end of the loop (total loop cycles)
  uint64_t GetEndLoopTime(int lcnt);                 // Get the time for the end of the loop (total loop time)


  void SetLastVector(int last_vec) { LastVec = last_vec; }
  int  GetLastVector() { return LastVec; }

  int        GetLoc() const            { return Loc; }
  void       IncLoc()                  { Loc++; }
  int64      GetDuration() const       { return Duration; }
  unsigned32 GetCount() const          { return Count; }
  unsigned32 GetInhibitedCount() const { return InhibitedCount; }
  int        GetActiveCond() const     { return ActiveCond; }
  boolean    GetStopFound() const      { return StopFound; }
  PatternLV* GetPat() const            { return Pat; }
  int        GetCyclesRequired() const { return CyclesRequired; }
  int        GetScanCycle() const      { return scanCycle; }
  int        GetScanRegister() const   { return scanRegister; }
  boolean    GetInhibitOn() const      { return InhibitOn; }
  int        GetStopLoc() const        { return StopLoc; }
  PatternLV* GetStopPat() const        { return StopPat; }
  int        GetStateMachineError() const { return StateMachineError; }
  int        GetStackPointer() const   { return SP; }
  bool       GetInhibitedFails() const { return InhibitedFailsFlag; }
  void       UpdateScanCycle();
  void       ClearScan()               { scanCycle = 0; }

protected:
  class LoopCounter
  {
  public:
      int Value;         // current value of the loop counter
      uint32_t StartCount;    // simulation cycle count at the entry of the loop
      uint64_t StartDuration; // simulation time at the entry of the loop
      bool SimComplete;  // simulate the loop? Or just sim one iteration and multiple the counts
      bool Decremented;  // last modification of the counter was a decrement vs a load
      LoopCounter() { Init(); }
      void Init(int Value_arg = 0, uint32_t StartCount_arg = -1, uint64_t StartDuration_arg = -1) 
      { 
          Value = Value_arg; 
          StartCount = StartCount_arg; 
          StartDuration = StartDuration_arg; 
          SimComplete = false; 
          Decremented = false; 
      }
  };
  bool TypeA_looping;
  vector<LoopCounter> LoopCounters;
  bool loopIterateFlag;         // true if the last endloop was not the end of the iteration
  stack<LoopCounter> C1Stack;   // XSeries only, loop counter 1 has a stack that gets pushed/popped on subroutines
  stack<int> LoopCountStack;

  int Flags;			/* Flag variables */
  int ActiveCond;		/* Which condition is active right now */
  unsigned32 Count;		/* Cycle count */
  unsigned32 InhibitedCount;    /* number of cycles inhibited by TCI on */
  int64 Duration;             /* total time of simulation */
  int Loc;			/* offset into pattern */
  PatternLV *Pat;		/* Active pattern object */
  int AddStack[XSeriesJSRStackDepth];		/* Stack of address for xJSR */
  PatternLV *PatStack[XSeriesJSRStackDepth];	/* Stack of active pattern object */
  int SP;			/* Stack pointer, 1 - 16 */
  boolean StopFound;		/* Stop or Stop fail encountered */
  PatternLV *StopPat;		/* Pattern to stop on */
  int StopLoc;		        /* Pattern location to stop on */
  bool InhibitedFailsFlag;
  

  EVP_StateMachineMode_t StateMachineMode;         /* will be TRUE when the state machine is being used to check cycles */
  /* between vectors */
  
  int CyclesRequired;         /* number of cycles required bewteen StartCycleVec and StopVec used only */
                              /* in cycle check mode */ 
  int32 TargetCycle;
  int64 TargetTime;
  
  int LastVec;                /* last vector in the current pattern, this is used to stop if the simulation */
  /* goes beyond the last vector of the patten. This can happen when a pattern  */
  /* jmps to a reference pattern and then ends in the reference pattern.        */

  int scanCycle;
  int scanRegister;
  boolean InhibitOn;
  
  
  int check_loop;
  int32 StateMachineError;
  
  std::map<int, std::pair<int,int> > jumpData;  // SP and jump Location 
  std::pair<int, int> jumpLoc;  // jumpLoc = loc and TIPatID
  std::pair<int, std::pair<int, int>  > jumpLoc2;  // jumpLoc = loc and TIPatID

  int CurrentLoopCounter;                           // Current loop counter we are processing

  bool UseqSubRoutine;  // in-useq flag
  int UseqStartCount;   // the count at the start of the sub routine
  int UseqFrameSize;    // frame size argument
};


std::map<int, int> microInstToLoopCounter = {
    { EVm_EndLoopA, 0 },
    { EVm_EndLoopB, 1 },
    { EVm_EndLoopC, 2 },
    { EVm_EndLoopD, 3 },
    { EVm_EndLoopE, 4 },
    { EVm_EndLoopF, 5 },
    { EVm_EndLoopG, 6 },
    { EVm_EndLoopH, 7 },
    { EVm_LoopA, 0 },
    { EVm_LoopB, 1 },
    { EVm_LoopC, 2 },
    { EVm_LoopD, 3 },
    { EVm_CLoopA, 0 },
    { EVm_CLoopB, 1 },
    { EVm_CLoopC, 2 },
    { EVm_CLoopD, 3 },
    { EVm_LoopE, 4 },
    { EVm_LoopF, 5 },
    { EVm_LoopG, 6 },
    { EVm_LoopH, 7 },
    { EVm_CLoopE, 4 },
    { EVm_CLoopF, 5 },
    { EVm_CLoopG, 6 },
    { EVm_CLoopH, 7 },
};

EV_GenericStateMachine::
EV_GenericStateMachine():
  Flags(0),
  ActiveCond(EVm_BrCond_False),
  Count(0),
  InhibitedCount(0),
  Duration(0),
  Loc(0),
  Pat(NULL),
  SP(0),
  StopFound(FALSE),
  StopPat(NULL),
  StopLoc(0),
  StateMachineMode(EVP_SegLookupNormal),
  CyclesRequired(0),
  TargetTime(0),
  TargetCycle(0),
  LastVec(0),
  scanCycle(0),
  scanRegister(0),
  InhibitOn(FALSE),
  CurrentLoopCounter(-1),
  UseqSubRoutine(false),  // in-useq flag
  UseqStartCount(0),   // the count at the start of the sub routine
  UseqFrameSize(0),    // frame size argument
  StateMachineError(0),
  LoopCounters(EVP_NumLoopCounters),
  TypeA_looping(EV_SegmentLookup::GetLoopCounterType() == EV_SegmentLookup::LoopCounterType_A),
  loopIterateFlag(false),
  InhibitedFailsFlag(false)
{
    memset (&AddStack[0], char (0), sizeof(AddStack));
    memset (&PatStack[0], char (0), sizeof(PatStack));
}

EV_GenericStateMachine::
~EV_GenericStateMachine()
{
}



void EV_GenericStateMachine::
Init (PatternLV *pat, int start, int stop, EVP_StateMachineMode_t state_machine_mode)
{
    Pat = pat;
    Loc = start;
    StopPat = pat;
    StopLoc = stop;
    ActiveCond = EVm_BrCond_NONE;
    StateMachineMode = state_machine_mode;
    LastVec = pat->GetPatternSize() -1;
    jumpData.clear();
    check_loop = 0;
    UseqSubRoutine = false;
    UseqStartCount = 0;
    UseqFrameSize = 0;
}

void EV_GenericStateMachine::
Init (PatternLV *pat, int start, int start_cycle_vec, int end_cycle_vec, int cycles_required)
{
  Init(pat, start, end_cycle_vec, EVP_SegLookupCheckCycle);
  CyclesRequired = cycles_required;
  LastVec = pat->GetPatternSize() -1;
}

void EV_GenericStateMachine::
InitFindTime (PatternLV *pat, int start, int stop, int64 time_required)
{
    //  Init(pat, start, stop);
    Init(pat, start, stop, EVP_SegLookupGetPatternCount);
    TargetTime = time_required;
    LastVec = pat->GetPatternSize() -1;
}

void EV_GenericStateMachine::
InitFindCycle (PatternLV *pat, int start, int stop, int target_cycle)
{
    //Init(pat, start, stop);
    Init(pat, start, stop, EVP_SegLookupGetPatternCount);
    TargetCycle = target_cycle;
    LastVec = pat->GetPatternSize() -1;
}


boolean EV_GenericStateMachine::
PushStack ()
{
    if (SP < XSeriesJSRStackDepth-1) {
        AddStack[SP] = Loc;
        PatStack[SP] = Pat;
        if (!TypeA_looping) // only X series has a stack on counter 1
            C1Stack.push(LoopCounters[0]);
	SP++;
        return TRUE;
    }
    return FALSE;

}

int EV_GenericStateMachine::
PopStack ()
{
    if (SP > 0) {
        jumpData.erase(SP);  // remove all saved jump label data
        SP--;
	Loc = AddStack[SP];
	Pat = PatStack[SP];
        if (Pat != NULL) {
            LastVec = Pat->GetPatternSize() -1;
        }

        if (!TypeA_looping) // only X series has a stack on counter 1
        {
            LoopCounters[0] = C1Stack.top();
            C1Stack.pop();
        }
    }
    return Loc + 1;
}

int EV_GenericStateMachine::
CheckCond ()
{
    switch (ActiveCond) {
    case EVm_BrCond_NZC1:
	return (LoopCounters[0].Value > 0) ? TRUE : FALSE;
    case EVm_BrCond_NZC2:
	return (LoopCounters[1].Value > 0) ? TRUE : FALSE;
    case EVm_BrCond_NZC3:
	return (LoopCounters[2].Value > 0) ? TRUE : FALSE;
    case EVm_BrCond_NZC4:
	return (LoopCounters[3].Value > 0) ? TRUE : FALSE;
    case EVm_BrCond_F1:
	return (Flags & EVm_BrFlag_F1) ? TRUE : FALSE;
    case EVm_BrCond_F2:
	return (Flags & EVm_BrFlag_F2) ? TRUE : FALSE;
    case EVm_BrCond_F3:
	return (Flags & EVm_BrFlag_F3) ? TRUE : FALSE;
    case EVm_BrCond_NOT_F1:
	return (Flags & EVm_BrFlag_F1) ? FALSE : TRUE;
    case EVm_BrCond_NOT_F2:
	return (Flags & EVm_BrFlag_F2) ? FALSE : TRUE;
    case EVm_BrCond_NOT_F3:
	return (Flags & EVm_BrFlag_F3) ? FALSE : TRUE;
	
    default:
	return -1;		/* may cause never ending loop, bail */
    }

    return FALSE;
}

//
// Proceesing for entering a loop 
inline int EV_GenericStateMachine::StartLoopSimulation(int loopCounter, int loop_count)
{
    // if this flag is set, then we are iterating a loop that has already been started.
    // clear the flag and exit
    if (loopIterateFlag)
    {
        loopIterateFlag = false;
    }
    else
    {
        //
        // GX doesn't have specific loop counter names, it just has
        // a stack of 8 loop counters. So ignore whatever loop identifier
        // was passed in and allocate one.
        if (TypeA_looping)
        {   // if this is the iteration of a loop, as opposed to enering a new loop
            if (UseqSubRoutine && CurrentLoopCounter < UseqLoopCounterStart) 
                loopCounter = UseqLoopCounterStart;
            else
                loopCounter = CurrentLoopCounter + 1;
        }
        // verify that we didn't run out of counters
        if (loopCounter < 0 || loopCounter >= EVP_NumLoopCounters || (loopCounter >= UseqLoopCounterStart && !UseqSubRoutine))
        {
            StateMachineError = (EVP_LoopCounterStackFull | EVP_ErrorBit); // return an error
            return (-1);
        }
        else
        {
            // Setup the loop counter with its initial values and push it onto the stack
            LoopCountStack.push(loopCounter);
            CurrentLoopCounter = LoopCountStack.top();
            LoopCounters[CurrentLoopCounter].Init(loop_count, Count, Duration);
        }
    }
    return 0;
}

inline bool EV_GenericStateMachine::EndLoopSimulation(int loopCounter)
{
    //
    // GX doesn't have specific loop counter names, it just has
    // a stack of 8 loop counters. So ignore whatever loop identifier
    // was in the code.
    if (TypeA_looping)
        loopCounter = CurrentLoopCounter;

    if (loopCounter < 0) return true;  // should never happen

    LoopCounters[loopCounter].Value--; // decrement the loop count
    //
    // Calculate the time and cycle count of the end of the whole loop
    uint32_t endLoopCycle = GetEndLoopCycle(loopCounter);
    uint64_t endLoopTime = GetEndLoopTime(loopCounter);
    bool simRequired = CompleteLoopSimulationRequired(loopCounter, endLoopCycle, endLoopTime);
    //
    // if we are done looping because either the loop counter reached 0 or we don't need to simulate every iteration
    if (LoopCounters[loopCounter].Value <= 0 || simRequired == false)  
    {        
        if (simRequired == false)
        {   // we don't need to simulate every iteration, just update with the end of the whole loop
            Duration = endLoopTime;
            Count = endLoopCycle;
        }
        if (LoopCountStack.empty()) return true;   // insurance, should never happen
        LoopCounters[LoopCountStack.top()].Init(); // init the loop counter and pop it off the stack
        LoopCountStack.pop();
        CurrentLoopCounter = (LoopCountStack.empty()) ? -1 : LoopCountStack.top();
    }
    else // we are not done looping
    {
        loopIterateFlag = true;
        return false;
    }

    return true;
}

//
// Get the cycle number for the count at the end of the loop (total loop cycles)
inline uint32_t EV_GenericStateMachine::
GetEndLoopCycle(int loopCounter)
{
    uint32_t count_per_loop = Count - LoopCounters[loopCounter].StartCount; 
    uint32_t endLoopCycle =  Count + count_per_loop * LoopCounters[loopCounter].Value;
    return endLoopCycle;
}

//
// Get the time for the end of the loop (total loop cycles)
inline uint64_t EV_GenericStateMachine::
GetEndLoopTime(int loopCounter)
{
    uint64_t duration_per_loop = Duration - LoopCounters[loopCounter].StartDuration;
    uint64_t endLoopTime = Duration + duration_per_loop * LoopCounters[loopCounter].Value;
    return endLoopTime;
}

//
// Set a flag to force every iteration of a loop to be simulated. This gets
// called when we encounter conditional jumps
inline void EV_GenericStateMachine::ForceLoopSimulation()
{
    if (CurrentLoopCounter >= 0 && CurrentLoopCounter < EVP_NumLoopCounters)
	LoopCounters[CurrentLoopCounter].SimComplete = true;
}

//
// Figure out whether we need to simulate every iteration of a loop
inline bool EV_GenericStateMachine::CompleteLoopSimulationRequired(int loopCounter, uint32_t endLoopCycle, uint64_t endLoopTime)
{
    bool req = false; 
   
    if ( // Simulate every iteration through the loop if...
        // Inhibit test counter is on
        (InhibitOn) ||
        // StateMachineMode is normal
        (StateMachineMode != EVP_SegLookupGetPatternCount && StateMachineMode != EVP_SegLookupCheckCycle) ||
        // The flag to force complete simulation is set
        (loopCounter >= 0 && loopCounter < EVP_NumLoopCounters && LoopCounters[loopCounter].SimComplete == true) ||
        // The target cycle falls within the loop
        (TargetCycle > 0 && endLoopCycle >= TargetCycle) ||
        // The target time falls within the loop
        (TargetTime > 0 && endLoopTime >= TargetTime))
        req = true;

    return req;
}

boolean EV_GenericStateMachine::
Done ()
{
  if (StopFound || (((Pat == StopPat && Loc == StopLoc) || (Loc >=  LastVec)) && SP == 0 )) {
      return TRUE;
    }
    return FALSE;
}


void EV_GenericStateMachine::
UpdateStateMachine(unsigned32 countOffset, unsigned64 durationOffset, int locOffset)
{
    Count += countOffset;
    Duration += durationOffset;
    Loc += locOffset;
}


void EV_GenericStateMachine::
UpdateScanCycle()
{
    scanRegister++;
    scanCycle = 1;
}



EVP_NextEntryType EV_GenericStateMachine::
ProcessMicro (EV_ReducedMicro &micro, 
	      EV_SegGenericExtRefs *extrefs, 
	      int SendPipeline,
	      int MatchPipeline,
	      int64 Period,
	      unsigned32& rpt_count)
{
    rpt_count = 1;
    int ii = 0;
    int condition = 0;
    int loop_cntr = -1;
    scanCycle = 0;
    StateMachineError = 0;
    check_loop++;
    int VectorPerGroup = 1;
    EVP_NextEntryType nextEntryType = EVP_IndexEntry;

    if (check_loop >= 1000)  {  
       check_loop = 0;
#if !defined(STAND_ALONE)
       // don't check it very often
       if (EV_CURTP->GetCaptureHalt()) {
          StateMachineError = -1;
	  return EVP_StateMachineError;
       }
#endif // !defined(STAND_ALONE)

    }
    switch ((micro.micro.Inst & EVP_SegLookInstMask)) {
    	case EVm_Nop:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
		
	    Loc++;
	    break;
    	case EVm_ScanRepeat:
            scanCycle = 1;
	    scanRegister++;
    	case EVm_Repeat:
    	case EVm_MatchVector:
	    {
	        rpt_count =  micro.micro.Data;
		Count += (rpt_count*VectorPerGroup);
		Duration += (Period*VectorPerGroup*rpt_count);
		if (InhibitOn) InhibitedCount += (micro.micro.Data*VectorPerGroup);
		Loc++;
	    }
	  break;

        case EVP_RptMatchPipeline:
	    Count += MatchPipeline;
	    Duration += (Period*VectorPerGroup*MatchPipeline);
	    Loc++;
	    rpt_count = MatchPipeline;
	  break;


        case EVm_RptSendPipeline:
	    Count += SendPipeline*VectorPerGroup;
	    Duration += (Period*VectorPerGroup*SendPipeline);
	    if (InhibitOn) InhibitedCount += (SendPipeline*VectorPerGroup);
	    Loc++;
	    rpt_count = SendPipeline;
	  break;

    	case EVm_Jump:
	    {
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    int TIPatID = 0;
	    Loc = micro.micro.ResData;
	    nextEntryType = EVP_VecEntry;
	    if (Loc & EVP_ExternalRefBit) {		/* external reference */
		int slot = Loc & EVP_ExternalRefMask;
		Loc = extrefs[slot].Vector;
		Pat = extrefs[slot].Pat.dref ();
		if (Pat != NULL) {
		    LastVec = Pat->GetPatternSize() -1;
		    EVO_TIPattern *parent = Pat->GetParentObj();
		    TIPatID = parent->GetTIPatternID();
		}
	    }
	    else {
		EVO_TIPattern *parent = Pat->GetParentObj();
		TIPatID = parent->GetTIPatternID();
	    }
	    unsigned32 count = jumpData.count(SP);  
	    // Have we already visited this jump location? If so we probably are in an 
	    // infinite loop.
	    if (count > 0) {
		pair<map<int,std::pair<int,int> >::iterator, map<int,std::pair<int,int> >::iterator> pos;
		pos = jumpData.equal_range(SP);
		// Loop through range of maps of key for SP value
		for (map<int, std::pair<int,int> >::iterator it = pos.first; it != pos.second; ++it) {
		    if ((((it)->second).first == Loc) && (((it)->second).second == TIPatID)) {
			StateMachineError = (EVP_InfiniteJump | EVP_ErrorBit);	/* We've seen it before */
			nextEntryType = EVP_StateMachineError;
			break;
		    }
		}
		if (StateMachineError != 0) {
		    return nextEntryType;
		}
	    }
	    jumpLoc = make_pair(Loc,TIPatID);
	    jumpLoc2 = make_pair(SP, jumpLoc);
	    jumpData.insert(jumpLoc2);
	    }
	    break;
    	case EVm_CondJump:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    ForceLoopSimulation();
	    condition = CheckCond ();
	    if (condition < 0) {
		StateMachineError = (EVP_InfiniteCondJump | EVP_ErrorBit);  // Need to bail
		return EVP_StateMachineError;
	    }

	    if (condition) {
                int TIPatID = 0;
		Loc = micro.micro.ResData;
		nextEntryType = EVP_VecEntry;
	    	if (Loc & EVP_ExternalRefBit) {		/* external reference */
		    int slot = Loc & EVP_ExternalRefMask;
		    Loc = extrefs[slot].Vector;
		    Pat = extrefs[slot].Pat.dref ();
		    if (Pat != NULL) {
		      LastVec = Pat->GetPatternSize() -1;
                      EVO_TIPattern *parent = Pat->GetParentObj();
                      TIPatID = parent->GetTIPatternID();
                    }
		}
                else {
                   EVO_TIPattern *parent = Pat->GetParentObj();
                   TIPatID = parent->GetTIPatternID();
		}


                unsigned32 count = jumpData.count(SP);
                // Have we already visited this jump location? If so we probably are in an 
                // infinite loop.
                if (count > 0 && (ActiveCond == EVm_BrCond_F1 || ActiveCond == EVm_BrCond_F2 || ActiveCond == EVm_BrCond_F3 ||
				  ActiveCond == EVm_BrCond_NOT_F1 || ActiveCond == EVm_BrCond_NOT_F2 || ActiveCond == EVm_BrCond_NOT_F3 || 
				  ((ActiveCond == EVm_BrCond_NZC1 || ActiveCond == EVm_BrCond_NZC2 || ActiveCond == EVm_BrCond_NZC3 ||ActiveCond == EVm_BrCond_NZC4) && ((LoopCounters[0].Decremented  || LoopCounters[1].Decremented  || LoopCounters[2].Decremented  || LoopCounters[3].Decremented) == false )) ||
				  ActiveCond == EVm_BrCond_GF || ActiveCond == EVm_BrCond_NOT_GF)) {
                   pair<map<int,std::pair<int,int> >::iterator, map<int,std::pair<int,int> >::iterator> pos;
                   pos = jumpData.equal_range(SP);
                   // Loop through range of maps of key 'SP'
                   int returnVal = 0;
                   for (map<int, std::pair<int,int> >::iterator it = pos.first; it != pos.second; ++it) {
                      if ((((it)->second).first == Loc) && (((it)->second).second == TIPatID)) {
		         StateMachineError = (EVP_InfiniteCondJump | EVP_ErrorBit);  // Need to bail
                         break;
                      }
                   }
                   if (StateMachineError != 0) {
                      return EVP_StateMachineError;
                   }
                }

                jumpLoc = make_pair(Loc,TIPatID);
                jumpLoc2 = make_pair(SP, jumpLoc);
                jumpData.insert(jumpLoc2);



	    }
	    else
		Loc++;
	    break;

    	case EVm_EndCLoopA:
    	case EVm_EndCLoopB:
    	case EVm_EndCLoopC:
    	case EVm_EndCLoopD:
    	case EVm_EndCLoopE:
    	case EVm_EndCLoopF:
    	case EVm_EndCLoopG:
    	case EVm_EndCLoopH:
    	case EVm_EndLoopCPU:
    	case EVm_CPU_Repeat:
		StateMachineError = (EVP_CpmConditionalJump | EVP_ErrorBit);	/* Need to bail */
		return EVP_StateMachineError;
	    break;

    	case EVm_EndLoopA:
    	case EVm_EndLoopB:
    	case EVm_EndLoopC:
    	case EVm_EndLoopD:
    	case EVm_EndLoopE:
    	case EVm_EndLoopF:
    	case EVm_EndLoopG:
    	case EVm_EndLoopH:
	  {
              Count += VectorPerGroup;
              Duration += (Period*VectorPerGroup);
              if (InhibitOn) InhibitedCount += VectorPerGroup;
              //
              // returns false if we are not done looping
              loop_cntr  = microInstToLoopCounter[micro.micro.Inst & EVP_SegLookInstMask];
              if (EndLoopSimulation(loop_cntr) == false)
              {
                  Loc = micro.micro.ResData;
                  nextEntryType = EVP_VecEntry;
                  if (Loc & EVP_ExternalRefBit) {		/* external reference */
                      int slot = Loc & EVP_ExternalRefMask;
                      Loc = extrefs[slot].Vector;
                      Pat = extrefs[slot].Pat.dref();
                      if (Pat != NULL)
                          LastVec = Pat->GetPatternSize() -1;
                  }
              }
              else {
                  Loc++;               
              }
          }
          break;
	    

    	case EVm_JumpSub:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    if (PushStack ()) {
		Loc = micro.micro.ResData;
		nextEntryType = EVP_VecEntry;
		if (Loc & EVP_ExternalRefBit) {		/* external reference */
		    int slot = Loc & EVP_ExternalRefMask;
		    Loc = extrefs[slot].Vector;
		    Pat = extrefs[slot].Pat.dref();
                    if (Pat != NULL) {
                        LastVec = Pat->GetPatternSize() -1;
                    }
		}
	    }
	    else {
		StateMachineError = (EVP_CpmStackFull | EVP_ErrorBit); /* error, need to bail */
		return EVP_StateMachineError;
	    }
	    break;
    	case EVm_CondJumpSub:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    ForceLoopSimulation();
	    condition = CheckCond ();
	    if (condition < 0) {
		StateMachineError = (EVP_CpmConditionalJump | EVP_ErrorBit);			/* Need to bail */
		return EVP_StateMachineError;
	    }
	    if (condition) {
	    	if (PushStack ()) {
		    Loc = micro.micro.ResData;
		    nextEntryType = EVP_VecEntry;
		    if (Loc & EVP_ExternalRefBit) {		/* external reference */
			int slot = Loc & EVP_ExternalRefMask;
			Loc = extrefs[slot].Vector;
			Pat = extrefs[slot].Pat.dref();
                        if (Pat != NULL) {
                            LastVec = Pat->GetPatternSize() -1;
                        }
		    }
	    	}
	    	else {
		    StateMachineError = (EVP_CpmStackFull | EVP_ErrorBit); /* error, need to bail */
		    return EVP_StateMachineError;
		}
	    }
	    else
		Loc++;
	    break;

    	case EVm_JumpSubI:
	    StateMachineError = (EVP_CpmIndirectJump | EVP_ErrorBit);	/* Abort, don't know how to simulate this now */
	    return EVP_StateMachineError;
	    break;

    	case EVm_CondJumpSubI:
	    condition = CheckCond ();
	    if (condition < 0) {
		StateMachineError = (EVP_CpmConditionalJump | EVP_ErrorBit);			/* Need to bail */
		return EVP_StateMachineError;
	    }
	    if (condition) {
	    	StateMachineError = (EVP_CpmIndirectJump | EVP_ErrorBit);	/* Abort, don't know how to simulate this now */
		return EVP_StateMachineError;
	    }
	    else {
		Count += VectorPerGroup;
		Duration += (Period*VectorPerGroup);
		if (InhibitOn) InhibitedCount += VectorPerGroup;
		Loc++;
	    }
	    break;

    	case EVm_Return:
        case EVm_UseqEnd:
            {
                rpt_count = 1;
                if (UseqSubRoutine)
                {
                    // clear in-useq flag
                    UseqSubRoutine = false;

                    // UseqCount is the number of cycles we are into the current Useq frame
                    int UseqCount = (Count - UseqStartCount) % UseqFrameSize;

                    // repeat until Useq frame boundary. Note that if UseqCount came up 0, we will
                    // end up repeating UseqFrameSize times, but that's OK because the execution of
                    // this vector would have pushed us into the next frame anyway.
                    rpt_count =  UseqFrameSize - UseqCount;
                }

		Count += (rpt_count * VectorPerGroup);
		Duration += (Period*VectorPerGroup*rpt_count);
		if (InhibitOn) InhibitedCount += (rpt_count * VectorPerGroup);
		Loc = PopStack ();
		nextEntryType = EVP_VecEntry;
            }
	    break;

    	case EVm_CondReturn:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    ForceLoopSimulation();
	    condition = CheckCond ();
	    if (condition < 0) {
		StateMachineError = (EVP_CpmConditionalJump | EVP_ErrorBit);			/* Need to bail */
		return EVP_StateMachineError;
	    }
	    if (condition) {
		Loc = PopStack ();
		nextEntryType = EVP_VecEntry;
	    }
	    else
		Loc++;
	    break;

    	case EVm_Condition:
	    ActiveCond = micro.micro.Data;
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;
    	case EVm_Flag:
            for (ii = EVm_BrFlag_Cpu; ii <= EVm_BrFlag_F3; ii <<= 2) {
                    if (micro.micro.Data & (ii << 1)) {
                        if (micro.micro.Data & ii)      /* Set or ON */
                            Flags |= ii;
                        else
                            Flags &= ~ii;
                    }
                }
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;
    	case EVm_Mode:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;

	    if ((micro.micro.Data & EVm_MdFlag_TciEna) == EVm_MdFlag_TciEna) {
	      if ((micro.micro.Data & EVm_MdFlag_Tci) == EVm_MdFlag_Tci)
		InhibitOn = TRUE;
	      else
		InhibitOn = FALSE;
	    }
	    // If the fails enable bit is set
	    if ((micro.micro.Data & EVm_MdFlag_FailsEna) == EVm_MdFlag_FailsEna)
	        InhibitedFailsFlag = ((micro.micro.Data & EVm_MdFlag_FailsInhibit) == EVm_MdFlag_FailsInhibit);

	    Loc++;
	    break;
    	case EVm_Stop:
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    StopFound = TRUE;
	    break;


    	case EVm_LoadC1:
	    LoopCounters[0].Value = micro.micro.Data;
	    LoopCounters[0].Decremented = false;
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;
    	case EVm_LoadC2:
	    LoopCounters[1].Value = micro.micro.Data;
	    LoopCounters[1].Decremented = false;
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;
    	case EVm_LoadC3:
	    LoopCounters[2].Value = micro.micro.Data;
	    LoopCounters[2].Decremented = false;
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;
    	case EVm_LoadC4:
	    LoopCounters[3].Value = micro.micro.Data;
	    LoopCounters[3].Decremented = false;
	    Count += VectorPerGroup;
	    Duration += (Period*VectorPerGroup);
	    if (InhibitOn) InhibitedCount += VectorPerGroup;
	    Loc++;
	    break;


        case EVm_LoopA: 
        case EVm_LoopB: 
        case EVm_LoopC: 
        case EVm_LoopD: 
        case EVm_CLoopA: 
        case EVm_CLoopB: 
        case EVm_CLoopC: 
        case EVm_CLoopD: 
        case EVm_LoopE: 
        case EVm_LoopF: 
        case EVm_LoopG: 
        case EVm_LoopH: 
        case EVm_CLoopE: 
        case EVm_CLoopF: 
        case EVm_CLoopG: 
        case EVm_CLoopH: 
	  {

        loop_cntr  = microInstToLoopCounter[micro.micro.Inst & EVP_SegLookInstMask];
        if (StartLoopSimulation(loop_cntr, micro.micro.Data) < 0)
            return EVP_StateMachineError;
        Count += VectorPerGroup;
        Duration += (Period * VectorPerGroup);
        if (InhibitOn)
            InhibitedCount += VectorPerGroup;
        Loc++;
    }

	    break;
        case EVm_LoopCPU: 
	  {
	      Count += VectorPerGroup;
	      Duration += (Period*VectorPerGroup);
	      if (InhibitOn) InhibitedCount += VectorPerGroup;
	      Loc++;
          }
            break;

        case EVm_Useq:
          {
              UseqSubRoutine = true;            // set in-useq flag
              UseqStartCount = Count;           // store the count at the start of the sub routine
              UseqFrameSize = micro.micro.Data; // store frame size argument

              // increment count
              Count += VectorPerGroup;
	      Duration += (Period*VectorPerGroup);
              if (InhibitOn) InhibitedCount += VectorPerGroup;
              Loc++;
          }
          break;

	default:
	    break;
    }

    if (micro.micro.DC1) {
            LoopCounters[0].Value--;
	    LoopCounters[0].Decremented = true;
    }
    if (micro.micro.DC2) {
            LoopCounters[1].Value--;
	    LoopCounters[1].Decremented = true;
    }
    if (micro.micro.DC3) {
            LoopCounters[2].Value--;
	    LoopCounters[2].Decremented = true;
    }
    if (micro.micro.DC4) {
            LoopCounters[3].Value--;
	    LoopCounters[3].Decremented = true;
    }





// if (Count < 1000) fprintf (stdout, "Loc %3d, Count %4d\n", Loc, Count);
#if !defined(STAND_ALONE)
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	fprintf (stdout, "Aborting SegmentLookup at Pattern %s, vector %d, count %d\n",
		(Pat != NULL) ? Pat->GetName() : "NULL", Loc, Count);
	StateMachineError = (EVP_UserReset | EVP_ErrorBit);				/* abort on soft reset */
	return EVP_StateMachineError;
    }
#endif // !defined(STAND_ALONE)

    return nextEntryType;
}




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
int32 EV_SegmentLookup::
GetLastCountAndOffset(int32 startvec,
		      int32 endvec,
		      unsigned32& last_vec_count, 
		      unsigned32& inhibited_counts, 
		      int32& last_vec_offset,
		      int64& dur,
		      int&  pattern_id) const
{
   // initialize static error values since this method is called before other error generating calls
    ErrorPid = 0;
    ErrorOffset = 0;
    ErrorDataStatus = 0;
    dur = 0;

#if !defined(STAND_ALONE)
	if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
#endif // !defined(STAND_ALONE)


    // check to see if the data for this is already cached.
    if (CachedStartVec == startvec && CachedEndVec == endvec) {
      last_vec_count  = CachedEndCount;
      inhibited_counts = CachedInhibitedCount;
      last_vec_offset = CachedEndOffset;
      pattern_id = CachedPatternId;
      dur = CachedDuration;
      return CachedStatus;
    }


    int32 inhib = 0;
    int32 status = nvGetStartStop (startvec, endvec, inhib, last_vec_offset, last_vec_count, dur, pattern_id, EVP_SegLookupGetPatternCount);
    inhibited_counts = (unsigned32)inhib;
    if ((status & EVP_ErrorBit)== 0) {
        EV_SegmentLookup* non_const_this  = (EV_SegmentLookup*)this;
        // cache the data for these start/end vectors
        non_const_this->CachedStartVec = startvec;
        non_const_this->CachedEndVec = endvec;
        non_const_this->CachedEndCount = last_vec_count;
        non_const_this->CachedInhibitedCount = inhibited_counts;
        non_const_this->CachedEndOffset = last_vec_offset;
        non_const_this->CachedPatternId = pattern_id;
        non_const_this->CachedStatus = status;
        non_const_this->CachedDuration = dur;
    }
    return status;
 }



 int32 EV_SegmentLookup::nvGetStartStop (int32 startvec, 
					 int32 endvec, 
					 int32 &inhibited_count, 
					 int32& last_exec_vec, 
					 unsigned32 &cycles, 
					 int64 &dur, 
					 int& patid, 
					 EVP_StateMachineMode_t state_machine_mode,
					 int modulo) const
     
     
{
#if !defined(STAND_ALONE)
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }
#endif // !defined(STAND_ALONE)

    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;

    bool periodsValid = PeriodValuesValid();

    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.Init (CurPat, startvec, endvec, state_machine_mode);

    dur = 0;
    cycles = 0;
    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int64 Dur = 0;
    int dindx = 0;
    int64 prev_per = 0; // used to handle '-' period
    int status = 0;

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    EVP_NextEntryType nextEntryType = EVP_VecEntry;

    int32 num_dups = 0;
    int32 lookupIndex = 0;

    while (NotDone && nextEntryType != EVP_Done) {
	if (SM.Done ())
	    NotDone = FALSE;
	int loc = SM.GetLoc();
	int64 Per = 0;
	unsigned64 micro = 0;

	switch (nextEntryType) {
	case EVP_VecEntry:
	    lookupIndex  = LU->GetLookupEntryByVec(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_IndexEntry:
	    lookupIndex  = LU->GetLookupEntryByIndex(lookupIndex , vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_Done:
	    break;
	}

	if (lookupIndex < 0)
	    return -1;

	if (Per == 0)
	    Per = prev_per;

	EV_ReducedMicro rmicro(micro);
	unsigned32 rpt=0;
	nextEntryType = LU->SimLookupEntry(SM, CurPat, micro, Per, extrefs, SendPipeline, MatchPipeline, num_dups, rpt);
	if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	    status = SM.GetStateMachineError();
	    SetError(CurPat->GetPatternLVID(), loc, status, SM.GetActiveCond());
	    break;
	}
	    
	    
	// record current period select status
	prev_per = Per;
	    
	if (SM.GetStopFound()) {
	    status = EVP_SegEndedInStop;
	    break;
	    }
	if (SM.GetPat() != CurPat) {			/* Jumped to one of our external refs */
	    if (SM.GetPat() == NULL) {
		status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		SetError(CurPat->GetPatternLVID(), loc, status);
		break;
	    }
	    CurPat = SM.GetPat();
	    LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
	    if (LU == NULL) {
		status = (EVP_MissingLookup | EVP_ErrorBit);
		SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		break;
	    }
	    LU -> ResolveRefs ();
	    extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
	    vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
	    microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
	    microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	}
	
    }

    cycles = SM.GetCount();
    dur = (periodsValid) ? SM.GetDuration() : 0;
    last_exec_vec = SM.GetLoc();
    if (SM.GetStopFound() == FALSE)
      last_exec_vec--;
    inhibited_count = SM.GetInhibitedCount();
    PatternLV* active_pat = SM.GetPat();
    if (active_pat != NULL) 
      patid = active_pat->GetPatternLVID();
    else
      // invalid patternlv
      status = -1;
    return status;
}



int EV_SegmentLookup::
nvCheckCyclesBetweenVecs (int start, int start_cycle_vec, int end_cycle_vec, int req_cycles, bool includeEndVec) const
{
#if !defined(STAND_ALONE)
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	return -1; // unable to determine number of cycles between vectors
    }
#endif // !defined(STAND_ALONE)

    ResolveRefs ();
    if (start < 0 || end_cycle_vec < 0) return -1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.Init (CurPat, start, start_cycle_vec, end_cycle_vec, req_cycles);

    bool periodsValid = PeriodValuesValid();

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int status = 0;

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    SegmentVectorGroup seg_vec_group(execmode);
    EVP_NextEntryType nextEntryType = EVP_VecEntry;
    bool lastVec = false;
    bool simLastVecSubr = false;

    while (NotDone) {
	int loc = SM.GetLoc();

	if (SM.Done () && includeEndVec == true && simLastVecSubr == false ) {
	    NotDone = FALSE;
	    lastVec = true;
	}

	int32 vid = 0;
	int64 Per = 0;
	unsigned64 micro = 0;
	int micro_index = -1;
	LU->GetVecInfo(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, vid, Per, micro, micro_index);

	seg_vec_group.AddVector(vid, Per, micro, micro_index);
	if (seg_vec_group.VectorGroupFull()) {

	    micro = seg_vec_group.GetMicroId();
	    int64 period = seg_vec_group.GetPeriod();
	    EV_ReducedMicro rmicro(micro);
	    unsigned32 rpt = 0;
	    nextEntryType = SM.ProcessMicro (rmicro, extrefs, SendPipeline, MatchPipeline, period, rpt);
	    if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	      // unable to determine number of cycles between vectors
	        return -1;
	    }

	    // if we are simulating the last vector and it is a subroutine call, and we are done with the subr, then we are done
	    // with the check 
	    if (simLastVecSubr && ((rmicro.micro.Inst == EVm_Return || rmicro.micro.Inst == EVm_CondReturn) && SM.GetLoc() != loc+1) && SM.GetStackPointer() ==0)
		NotDone = FALSE;
	    
	    if (SM.GetCount() >= SM.GetCyclesRequired())
	      {
		// found enough cycles, stop processing.
		return 1;
	      }
	
	    if (SM.GetStopFound())
	        break;


	    if (SM.GetPat() != CurPat) {			/* Jumped to one of our external refs */
		if (SM.GetPat() == NULL) {
		    status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		    SetError(CurPat->GetPatternLVID(), loc, status);
		    break;
		}
		CurPat = SM.GetPat();
		LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
		if (LU == NULL) {
		    status = (EVP_MissingLookup | EVP_ErrorBit);
		    SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		    break;
		}
		LU -> ResolveRefs ();
		extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
		vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
		microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
		microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	    }


	    // see if last inst to sim is a JSR or CJSR (where the cond is true), if so we need to sim the subroutine also
	    if (lastVec && ((rmicro.micro.Inst == EVm_JumpSub || rmicro.micro.Inst == EVm_CondJumpSub) && SM.GetLoc() != loc+1)) {
		lastVec = false;
		simLastVecSubr = true;
		// finish simulation of the subroutine before we are done.
		NotDone = true;
	    }


	    seg_vec_group.Clear();
	}
	else
	  SM.IncLoc();

	if (SM.Done () && includeEndVec == false)
	    NotDone = FALSE;

    }
    
    if (SM.GetCount() < SM.GetCyclesRequired())
	// did not find enough cycles
	if (SM.GetStopFound() == false)
	    return 0;
	else
	    return -2;  // not enough cycles, ended in stop
    else
	return 1;

    // unable to determine the number of cycles betwen vectors.
    return -1;
}


bool enable_vec_info_cache = true;

//-------------------------------------------------------------------------------------
// Get vectorid and repeat count for the current vector.  Used to preserve current
// values when editing part of an HFM vector.  Returns -1 if vector number invalid.
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
GetVecInfo (int32 vec_number, 
	    EV_SegVecIdInfo* vecid_info,
	    EV_SegVecIdMicroId *microid_vecid_pairs,
	    EV_ReducedMicro* microids,
	    int32 &vecid, 
	    int64& period, 
	    unsigned64& microid, 
	    int& micro_index)
{
    micro_index = -1;
    if ((vec_number >= NumVectors) || (vec_number < 0))
        return -1;

    if (vec_number >= VecInfoCache_StartVec && vec_number < VecInfoCache_StartVec + VecInfoCache_NumDups && enable_vec_info_cache)  {
	// use the cached values for this record.
	vecid = VecInfoCache_VectorId;
	period = VecInfoCache_Period;
	microid = VecInfoCache_MicroId;
	return VecInfoCache_LookupIndex;
    }
  
    unsigned8 *Sarr = NULL;
    unsigned16 *Marr = NULL;
    unsigned32 *Larr = NULL;
    EV_SegInfoConfig config = Lookup.GetConfig ();
    int32 vecid_index = -1; 
      
    switch (config) {
        case EV_SegSmallCompile: Sarr = Lookup.GetSmallArray (); break;
        case EV_SegMediumCompile: Marr = Lookup.GetMediumArray (); break;
        case EV_SegLargeCompile: Larr = Lookup.GetLargeArray (); break;
        case EV_SegNotCompiled:
        default:
	return -1;
    }
    int len = Lookup.GetSize ();

    // find the LookupEntry that contains the start vector.
    int micro_vecid_index = 0, vecs = 0, total_vecs = 0;
    int ii = 0;
    int start_index = 0;
    if (vec_number >= VecInfoCache_StartVec + VecInfoCache_NumDups && VecInfoCache_StartVec > 0 && enable_vec_info_cache)  {
      // use the cached index as the starting location
      start_index = VecInfoCache_LookupIndex;
      total_vecs = VecInfoCache_StartVec + VecInfoCache_NumDups;
    }
    
    int startVec = 0;
    for (ii = start_index; ii < len; ii++) {
	startVec = total_vecs;
	// Get the number of vectors contained in the lookup entry
	switch (config) {
	  case EV_SegSmallCompile: micro_vecid_index = evGetSmallLookupEntry (Sarr, ii, vecs); break;
	  case EV_SegMediumCompile: micro_vecid_index = evGetMediumLookupEntry (Marr, ii, vecs); break;
          case EV_SegLargeCompile: micro_vecid_index = evGetLargeLookupEntry (Larr, ii, vecs); break;
	  default: vecs = 0; break;
	}
	if (vecs <= 0)
	    continue;
	total_vecs += vecs;
	    
	// check to see if this lookup entry contains vector
	if (total_vecs > vec_number) {
	    micro_index = microid_vecid_pairs[micro_vecid_index].parts.MicroIdIndex;
	    vecid_index = microid_vecid_pairs[micro_vecid_index].parts.VectorIdIndex;
	    microid = microids[micro_index].Word;
	    vecid = vecid_info[vecid_index].VectorId;
	    period = vecid_info[vecid_index].Per;

	    VecInfoCache_StartVec = startVec;
	    VecInfoCache_NumDups = vecs;
	    VecInfoCache_MicroId = microid;
	    VecInfoCache_Period = period;
	    VecInfoCache_LookupIndex = ++ii;
	    VecInfoCache_VectorId = vecid;

	    break;
	}
    }
    
    return 0;
}



//-------------------------------------------------------------------------------------
// Find the entry which contains the specified vector and return the index for the next entry.
// return data includes period, microid, num_duplicates, adn start_vec at begining of the entry
//-------------------------------------------------------------------------------------
int32 EV_SegmentLookup::
GetLookupEntryByVec(int32 vec_number, 
		    EV_SegVecIdInfo* vecid_info,
		    EV_SegVecIdMicroId *microid_vecid_pairs,
		    EV_ReducedMicro* microids,
		    int64& period, 
		    unsigned64& microid, 
		    int32& num_dups)
{
    int lookupIndex = 0;

    if ((vec_number >= NumVectors) || (vec_number < 0))
        return -1;

    if (vec_number >= VecInfoCache_StartVec && vec_number < VecInfoCache_StartVec + VecInfoCache_NumDups && enable_vec_info_cache)  {
	// use the cached values for this record.
	num_dups = VecInfoCache_NumDups;
	period = VecInfoCache_Period;
	microid = VecInfoCache_MicroId;
	return VecInfoCache_LookupIndex;
    }
  
    unsigned8 *Sarr = NULL;
    unsigned16 *Marr = NULL;
    unsigned32 *Larr = NULL;
    EV_SegInfoConfig config = Lookup.GetConfig ();
    int32 vecid_index = -1; 
      
    switch (config) {
        case EV_SegSmallCompile: Sarr = Lookup.GetSmallArray (); break;
        case EV_SegMediumCompile: Marr = Lookup.GetMediumArray (); break;
        case EV_SegLargeCompile: Larr = Lookup.GetLargeArray (); break;
        case EV_SegNotCompiled:
        default:
	return -1;
    }
    int len = Lookup.GetSize ();

    // find the LookupEntry that contains the start vector.
    int micro_vecid_index = 0, vecs = 0, total_vecs = 0;
    int ii = 0;
    int start_index = 0;
    if (vec_number >= VecInfoCache_StartVec + VecInfoCache_NumDups && VecInfoCache_StartVec > 0 && enable_vec_info_cache)  {
      // use the cached index as the starting location
      start_index = VecInfoCache_LookupIndex;
      total_vecs = VecInfoCache_StartVec+VecInfoCache_NumDups;
    }
    
    int startVec = 0;
    for (ii = start_index; ii < len; ii++) {
	// Get the number of vectors contained in the lookup entry
	startVec = total_vecs;
	switch (config) {
	  case EV_SegSmallCompile: micro_vecid_index = evGetSmallLookupEntry (Sarr, ii, vecs); break;
	  case EV_SegMediumCompile: micro_vecid_index = evGetMediumLookupEntry (Marr, ii, vecs); break;
          case EV_SegLargeCompile: micro_vecid_index = evGetLargeLookupEntry (Larr, ii, vecs); break;
	  default: vecs = 0; break;
	}
	if (vecs <= 0)
	    continue;
	total_vecs += vecs;
	    
	// check to see if this lookup entry contains vector
	if (total_vecs > vec_number) {
	    int micro_index = microid_vecid_pairs[micro_vecid_index].parts.MicroIdIndex;
	    vecid_index = microid_vecid_pairs[micro_vecid_index].parts.VectorIdIndex;
	    microid = microids[micro_index].Word;
	    period = vecid_info[vecid_index].Per;
	    num_dups = total_vecs - vec_number;

	    VecInfoCache_StartVec = startVec;
	    VecInfoCache_NumDups = vecs;
	    VecInfoCache_MicroId = microid;
	    VecInfoCache_Period = period;
	    lookupIndex = ++ii;
	    VecInfoCache_LookupIndex = lookupIndex;
	    break;
	}
    }
    
    return lookupIndex;
}
    
    
  //-------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------
EVP_NextEntryType EV_SegmentLookup::
SimLookupEntry(EV_GenericStateMachine& SM, 
	       PatternLV* CurPat,
	       unsigned64 microid, 
	       int64 period, 
	       EV_SegGenericExtRefs *extrefs, 
	       int SendPipeline, 
	       int MatchPipeline,
	       int32 num_dups,
	       unsigned32& rpt,
	       bool setDoneFlag)
{

    EVP_NextEntryType nextEntryType = EVP_IndexEntry;

    EV_ReducedMicro rmicro(microid);
    unsigned32  instCount =1;
    bool simTheVector = false;
    
    if (rmicro.micro.DC1 || rmicro.micro.DC2 || rmicro.micro.DC3 || rmicro.micro.DC4)
	simTheVector = true;

    if (simTheVector == false) {
	switch ((rmicro.micro.Inst & EVP_SegLookInstMask)) {
	case EVm_Nop:
	case EVm_ScanRepeat:
	case EVm_Repeat:
	case EVm_MatchVector:
	case EVP_RptMatchPipeline:
	case EVm_RptSendPipeline: 
	    {
		switch ((rmicro.micro.Inst & EVP_SegLookInstMask)) {
		case EVm_ScanRepeat:
		case EVm_Repeat:
		case EVm_MatchVector:
		    instCount = rmicro.micro.Data;
		    break;
		case EVP_RptMatchPipeline:
		    instCount = MatchPipeline;
		    break;
		case EVm_RptSendPipeline:
		    instCount = SendPipeline;
		    break;
		}
		// simulate the record and update the StateMachine with new Loc, Duration, Count, etc.
		int num_recs = num_dups;
                if ((SM.GetLoc() + num_dups > SM.GetStopLoc() && CurPat == SM.GetStopPat() && SM.GetStackPointer() == 0) || ((SM.GetLoc() + num_dups) > SM.GetLastVector())) {
                    if ((SM.GetLoc() + num_dups) > SM.GetStopLoc() && CurPat == SM.GetStopPat())
                        num_recs = SM.GetStopLoc() - SM.GetLoc()+1;
                    else
                        num_recs = SM.GetLastVector() - SM.GetLoc()+1;
		    if (setDoneFlag)
			nextEntryType = EVP_Done;
		}
		
		unsigned32 recCount = instCount*num_recs;
		unsigned64 recDuration = instCount*num_recs*period;
		SM.UpdateStateMachine(recCount, recDuration, num_recs);
		if ((rmicro.micro.Inst & EVP_SegLookInstMask) == EVm_ScanRepeat)
		    SM.UpdateScanCycle();
                else
                    SM.ClearScan();
		
		rpt = instCount;
	    }
	    break;
	default: {
	    // need to simulate the vector 
	    simTheVector = true;
	}
	    break;
	}
    }

    if (simTheVector) {
	// simulate the vector 
	nextEntryType = SM.ProcessMicro (rmicro, extrefs, SendPipeline, MatchPipeline, period, rpt);
    }

    return nextEntryType;
}
    
//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
GetLookupEntryByIndex(int32 lookup_index, 
		      EV_SegVecIdInfo* vecid_info,
		      EV_SegVecIdMicroId *microid_vecid_pairs,
		      EV_ReducedMicro* microids,
		      int64& period, 
		      unsigned64& microid, 
		      int32& vecs)
{
    int lookupIndex = lookup_index;

    unsigned8 *Sarr = NULL;
    unsigned16 *Marr = NULL;
    unsigned32 *Larr = NULL;
    EV_SegInfoConfig config = Lookup.GetConfig ();
    int32 vecid_index = -1; 
    int micro_vecid_index = 0;
      
    switch (config) {
        case EV_SegSmallCompile: Sarr = Lookup.GetSmallArray (); break;
        case EV_SegMediumCompile: Marr = Lookup.GetMediumArray (); break;
        case EV_SegLargeCompile: Larr = Lookup.GetLargeArray (); break;
        case EV_SegNotCompiled:
        default:
	return -1;
    }
    int len = Lookup.GetSize ();
    if (lookupIndex < len) {
	switch (config) {
	case EV_SegSmallCompile: micro_vecid_index = evGetSmallLookupEntry (Sarr, lookupIndex, vecs); break;
	case EV_SegMediumCompile: micro_vecid_index = evGetMediumLookupEntry (Marr, lookupIndex, vecs); break;
	case EV_SegLargeCompile: micro_vecid_index = evGetLargeLookupEntry (Larr, lookupIndex, vecs); break;
	default: vecs = 0; break;
	}

	if (vecs != 0) {
	    int micro_index = microid_vecid_pairs[micro_vecid_index].parts.MicroIdIndex;
	    vecid_index = microid_vecid_pairs[micro_vecid_index].parts.VectorIdIndex;
	    microid = microids[micro_index].Word;
	    period = vecid_info[vecid_index].Per;
	    lookupIndex++;

	    VecInfoCache_StartVec = VecInfoCache_StartVec+ VecInfoCache_NumDups;
	    VecInfoCache_NumDups = vecs;
	    VecInfoCache_MicroId = microid;
	    VecInfoCache_Period = period;
	    VecInfoCache_LookupIndex = lookupIndex;

	}
	
    }



    return lookupIndex;
}

void EV_SegmentLookup::
ResolveRefs (int modulo) const
{

    EV_SegmentLookup *Ptr = (EV_SegmentLookup *)this;
    Ptr->VecInfoCache_StartVec =0;
    Ptr->VecInfoCache_NumDups =0;
    Ptr->VecInfoCache_Period =0;
    Ptr->VecInfoCache_MicroId =0;
    Ptr->VecInfoCache_LookupIndex=0;
    PatternLV *CurPat = GetParent ();

  if (NumExtRefs < 0) 
    {
	Ptr -> NumExtRefs = 0;
	Ptr -> ExtRefs.Zap();
	Ptr -> ZapReferenceData();
	PatternLV *pat = GetParent ();
	if (pat != NULL) {
	    const MicroInstRefTable *Refs = pat -> GetMicroInstRefTable ();
	    if (Refs != NULL) {
		int num_refs = Refs -> GetNumRefs ();
		const char *name = NULL;
		int addr = 0, res_addr = 0, ref_type = 0, ref_stat = 0;
		PatternLV *ref_pat = NULL;
		EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();
		EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
		EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
		
		for (int ii = 0; ii < num_refs; ii++) {
		    if (Refs -> GetReferenceData (ii, name, addr, ref_type, 
							ref_pat, res_addr, ref_stat) == 0) {

			// temporary fix to adjust addresses based on modulo
		        int divisor =1;
			if (modulo > 1)
			  divisor = 2;
			// the address stored in the Micro-Instruction Reference data is in 
			// terms of groups (upto 4 vectors per group), thus we only need to 
			// divide by 2 to get the address in terms of the modulo.
			int taddr = addr/divisor;
 
			// The resolved address has already been divided by 2 in the Micro-instruction
			// Reference data ( this is required by the loader)
			int tres_addr = res_addr;
			int32 vid = 0;
			int64 Per = 0;
			unsigned64 micro = 0;
			int micro_index = -1;
			Ptr->GetVecInfo(taddr, vecid_info, microid_vecid_pairs, microids, vid, Per, micro, micro_index);
			  
			int loop_loc = 0;
			boolean loop_ref = (ref_type == EVi_RefLoopA || ref_type == EVi_RefLoopB || ref_type == EVi_RefLoopC 
								|| ref_type == EVi_RefLoopD || ref_type == EVi_RefLoopE
								|| ref_type == EVi_RefLoopF || ref_type == EVi_RefLoopG 
								|| ref_type == EVi_RefLoopH || ref_type == EVi_RefLoopCPU 
								|| ref_type == EVi_RefCLoopA || ref_type == EVi_RefCLoopB
								|| ref_type == EVi_RefCLoopC || ref_type == EVi_RefCLoopD
								|| ref_type == EVi_RefCLoopE || ref_type == EVi_RefCLoopF
								|| ref_type == EVi_RefCLoopG || ref_type == EVi_RefCLoopH
								|| ref_type == EVi_RefEndLoopA || ref_type == EVi_RefEndLoopB 
								|| ref_type == EVi_RefEndLoopC || ref_type == EVi_RefEndLoopD 
								|| ref_type == EVi_RefEndLoopE || ref_type == EVi_RefEndLoopF 
								|| ref_type == EVi_RefEndLoopG || ref_type == EVi_RefEndLoopH 
								|| ref_type == EVi_RefEndLoopCPU
								|| ref_type == EVi_RefCEndLoopA || ref_type == EVi_RefCEndLoopB
								|| ref_type == EVi_RefCEndLoopC || ref_type == EVi_RefCEndLoopD
								|| ref_type == EVi_RefCEndLoopE || ref_type == EVi_RefCEndLoopF
								|| ref_type == EVi_RefCEndLoopG || ref_type == EVi_RefCEndLoopH);
			if (loop_ref) {
			  tres_addr = ((MicroInstRefTable*)Refs)->GetLoopStartLocation(ii, (EVi_RefType)ref_type);
			  ref_pat = pat;
			}
			
			// if the refrence resolves to this pattern and its resolved address fits in the
			// 18 bits available in ResData store the resloved value in ResData. If the reference
			// is to another pattern or it does not fit in 18 bits, store the resolved location in
			// and external ref.
			if (ref_pat == pat && tres_addr < EVP_ExternalRefMask) {		/* Just fix the reference in the micro data */
			  if (taddr < NumVectors){
			        if (microids[micro_index].micro.ResData & EVP_ExternalRefBit) {
				  // This reference already resolves to an external ref, reuse it for the new resolved address.
				    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
				    int n_ext = microids[micro_index].micro.ResData & EVP_ExternalRefMask;
				    if (n_ext < NumExtRefs) {
				        extrefs[n_ext].Pat = *ref_pat;
					extrefs[n_ext].Vector = tres_addr;
				    }
				}
				else  { 
				    if (tres_addr >= 0)
					microids[micro_index].micro.ResData = tres_addr; 
				}
			    }
			}
			else if ((ref_pat != NULL) && (tres_addr < ref_pat->GetPatternSize())) {
							/* Add an entry into the external refs */

                            int numExtRefsNeed= (num_refs-ii);
                            int numExtRefsNeedSize = numExtRefsNeed * (sizeof(EV_SegGenericExtRefs)/sizeof(int));
                            if (numExtRefsNeedSize > Ptr->ExtRefs.GetSize())
                                Ptr -> ExtRefs.PreSize (numExtRefsNeedSize);

			    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
			    int n_ext = microids[micro_index].micro.ResData & EVP_ExternalRefMask;
			    if (!(microids[micro_index].micro.ResData & EVP_ExternalRefBit)) {
			        // and external reference does not already exist, create a new entry for this
			        // refrence.
				extrefs[NumExtRefs].Pat = *ref_pat;
				extrefs[NumExtRefs].Vector = tres_addr;
			        n_ext = NumExtRefs;
				Ptr -> NumExtRefs++;
                                if (ref_pat != CurPat) {
                                    // make sure sub patterns are resolved with correct modulo
                                    EV_SegmentLookup *LU = (EV_SegmentLookup *) ref_pat -> GetSegmentLookup(TRUE);
                                    LU -> ResolveRefs (modulo);
                                }
			    }
			    else {
			        // An external refrence already exists for this reference, update the resolved address.
			        extrefs[n_ext].Pat = *ref_pat;
				extrefs[n_ext].Vector = tres_addr;
			    }
                            if (ref_pat != CurPat) {
                                // make sure sub patterns are resolved with correct modulo
                                EV_SegmentLookup *LU = (EV_SegmentLookup *) ref_pat -> GetSegmentLookup(TRUE);
                                LU -> ResolveRefs (modulo);
                            }
			    microids[micro_index].micro.ResData = n_ext | EVP_ExternalRefBit;	/* tells executive where to get info */
			}
		    }
		}
	    }
	}
    }
}



bool EV_SegmentLookup::
PeriodValuesValid() const
{
    bool valid = true;
    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    for (int ii = 0; ii < NumVectorIds; ii++) {
        if (vecid_info[ii].Per < 0) {
            valid = false;
            vecid_info[ii].Per = 0;
        }
    }
    return valid;
}


#if !defined (STAND_ALONE)

void EV_SegmentLookup::
SetPeriod (int num, double period)
{
    int64 period_tick = EV_CURTP->Stage3()->TimeToTicks(period);
    int64 orig_period_tick = GetPeriodTick(num);
    if (period_tick != orig_period_tick) {
      ClearStartStopCache();
      SetPeriod(num, period_tick);
    }
}

void EV_SegmentLookup::
SetPeriod (int num, int64 period)
{
    nvSetPeriod (num, period);
}

void EV_SegmentLookup::
ResetPeriods ()
{
    ClearStartStopCache();
    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    for (int ii = 0; ii < NumVectorIds; ii++) {
	vecid_info[ii].Per = 0;
    }
}



double EV_SegmentLookup::
GetTotalTime (int32 startvec, int32 endvec, int modulo) const
{

    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    int64 total_ticks = nvGetTotalTime (startvec, endvec, modulo);
	return EV_CURTP->Stage3()->TicksToTime(total_ticks);
    }

int EV_SegmentLookup::
FindTime (double timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo) const
{
    int64 timeoffset_tick = EV_CURTP->Stage3()->TimeToTicks(timeoffset);
    return FindTime (timeoffset_tick, startvec, endvec, Data, modulo);
}

int EV_SegmentLookup::
FindTime (int64 timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo) const
{
    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    return nvFindTime (timeoffset, startvec, endvec, Data, modulo);
}

int EV_SegmentLookup::
FindVec (int32 targetvec, int32 startvec, int32 endvec, EV_SegData &Data, int pid, int modulo) const
{
    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    return nvFindVec (targetvec, startvec, endvec, Data, pid, modulo);
}

int EV_SegmentLookup::
FindCycle (unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo) const
{
    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    return nvFindCycle (cycleoffset, startvec, endvec, Data, modulo);
}

int EV_SegmentLookup::
CycleCallback(unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_CycleCallback callback, int modulo) const
{
    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    return nvCycleCallback (cycleoffset, startvec, endvec, callback, modulo);
}

int EV_SegmentLookup::
GetNumVectorIds () const
{
    return NumVectorIds;
}

int EV_SegmentLookup::
GetVectorId (int vid_index) const
{
    if ((vid_index >= 0) && (vid_index < NumVectorIds)) {
	EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
      	return vecid_info[vid_index].VectorId;
    }
    return 0;
}

int64 EV_SegmentLookup::
GetPeriodTick (int vid_index) const
{
    if ((vid_index >= 0) && (vid_index < NumVectorIds)) {
	EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
      	return vecid_info[vid_index].Per;
    }
    return 0;
}

int64 EV_SegmentLookup::
GetPeriodTickVID (int vid) const
{
    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    for (int vid_index = 0; vid_index < NumVectorIds; vid_index++) {
	if (vecid_info[vid_index].VectorId == vid)
	    return vecid_info[vid_index].Per;
    }
    return 0;
}




int32 EV_SegmentLookup::
GetFlatVectorData (int32 startvec, int32 endvec, int32 start_count, int32 end_count,
	EV_SegVMap& VectorMap, int modulo) const
{

    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    return nvGetFlatVectorData (startvec, endvec, start_count, end_count,
				VectorMap, modulo);
}

int32 EV_SegmentLookup::
GetErrorData (EV_SegErrorData &ErrData) const
{
    return nvGetErrorData(ErrData);
}

int64 EV_SegmentLookup::
GetLastDefinedPeriod (unsigned32 cycleoffset, int32 startvec, int32 endvec, int& last_valid_count, int& last_valid_vectorid, int modulo) const
{

    if (((EV_SegmentLookup*)(this))->ApplyPendingChanges() != 0) return -1;
    PatternLV* last_patlv;
    int status = nvFindLatestValidPeriod (cycleoffset, startvec, endvec, &last_patlv, last_valid_count, last_valid_vectorid, modulo);
    if (status >= 0) {
	EV_SegmentLookup *LU = last_patlv->GetSegmentLookup(TRUE);
	return LU->GetPeriodTickVID(last_valid_vectorid);
    }
    return 0;
}


void EV_SegmentLookup::
DebugDump(FILE *file, int indent) const
{
  fprintf (file, "%sDebugDump of Generic SegmentLookup\n", EV_NS(Indent(indent)));
  fprintf (file, "%sSize = %d bytes \n", EV_NS(Indent(indent+1)), GetSize());

  EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
  
  // Dump the contents of the EV_SegVecIdInfo array
  fprintf (file, "%sNumber VectorIds = %d\n", EV_NS(Indent(indent+1)), NumVectorIds);
  int ii = 0;
  for (ii = 0; ii < NumVectorIds; ii++) 
    {
      double per_time = EV_CURTP->Stage3()->TicksToTime(vecid_info[ii].Per);
      fprintf (file, "%sVectorIdData[%d] = VectorId = %d, Per = %g \n", EV_NS(Indent(indent+2)), 
	       ii, vecid_info[ii].VectorId, per_time);
    }
  fprintf (file, "\n");

  // Dump the contents of the EV_ReducedMicro array
  fprintf (file, "%sNumber MicroIds = %d\n", EV_NS(Indent(indent+1)), NumMicroIds);
  EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

  for (ii = 0; ii < NumMicroIds; ii++) 
    {
      fprintf (file, "%sMicroIds[%d] = Inst = %d, Data = %d, ResData = %d \n", EV_NS(Indent(indent+2)), 
	       ii, microids[ii].micro.Inst,  microids[ii].micro.Data,  microids[ii].micro.ResData);
    }
  fprintf (file, "\n");

  EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();

 // Dump the contents of the EV_SegVecIdMicroId array
  fprintf (file, "%sNumber EV_SegVecIdMicroId Pairs = %d \n", EV_NS(Indent(indent+1)), NumMicroIdVecIdPairs);
  for (ii = 0; ii < NumMicroIdVecIdPairs; ii++) 
    {
      fprintf (file, "%sVecId/MicroId[%d] = VectorIdIndex = %d, MicroIdIndex = %d \n", EV_NS(Indent(indent+2)), 
	       ii,  microid_vecid_pairs[ii].parts.VectorIdIndex, microid_vecid_pairs[ii].parts.MicroIdIndex);
    }

  fprintf (file, "\n");

  // Dump the contents of the Lookup array
  int lookup_size = Lookup.GetSize();
  unsigned32 *Arr = Lookup.GetLargeArray ();
  
  fprintf (file, "%sNumber Lookup Entrys = %d\n", EV_NS(Indent(indent+1)), lookup_size);
  for (ii = 0; ii < lookup_size; ii++) {
    int vecs = 0;
    int vec_info_index = 0;
    switch (Lookup.GetConfig ()) {
    case EV_SegSmallCompile: vec_info_index = evGetSmallLookupEntry ((unsigned8*)Arr, ii, vecs); break;
    case EV_SegMediumCompile: vec_info_index = evGetMediumLookupEntry ((unsigned16*)Arr, ii, vecs); break;
    case EV_SegLargeCompile: vec_info_index = evGetLargeLookupEntry (Arr, ii, vecs); break;
    default: vecs = 0; break;
    }
    fprintf (file, "%sLookupEntrys[%d] EV_SegVecIdMicroIdIndex = %d, NumDuplicates = %d \n", EV_NS(Indent(indent+2)), 
	     ii, vec_info_index, vecs);
  }
  fprintf (file, "\n");


  EV_SegGenericExtRefs *extinfo = (EV_SegGenericExtRefs *) ExtRefs.GetArray ();
  fprintf (file, "%sNumber ExternalRefs = %d\n", EV_NS(Indent(indent+1)), NumExtRefs);
  for (ii = 0; ii < NumExtRefs; ii++)
    {
      PatternLV *pat = extinfo[ii].Pat.dref();
      fprintf (file, "%sRef %4d = %30s, vec %d\n", EV_NS(Indent(indent+2)), 
		ii, (pat != NULL) ? pat -> GetName () : "NULL", extinfo[ii].Vector);
    }

  fprintf (file, "\n");

  // Dump the contents of the EV_SegVecInfo array
}

#endif // !defined (STAND_ALONE)

int EV_SegmentLookup::
IncrementalEdit (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vid, unsigned64 micro)
{
#if !defined (STAND_ALONE)
	StartStopCache_StartVec = -1;
	StartStopCache_StopVec = -1;
	StartStopCache_Modulo = -1;
	StartStopCache_Dur = 0;
	StartStopCache_Cycles = 0;  
        StartStopCache_Status = -1;
	CachedStartVec= -1;
	CachedEndVec = -1;
	CachedEndCount = -1;
	CachedInhibitedCount = -1;
	CachedEndOffset = -1;
	CachedPatternId = -1;
	CachedStatus = 0;
	CachedDuration = 0;
    ValidLocations.Zap();
    LocationType.Zap();
#endif
    return nvIncrementalEdit (vec_number, edit_mode, vid, micro);
}


int EV_SegmentLookup::
CompileInProgress () const
{
  return (RefMicroId != 10001777);
}

void EV_SegmentLookup::
IncrementalCompileComplete ()
{
  int vec_info_index= AllocLookup (RefVecId, RefMicroId);
  Lookup.AddLookupEntry (vec_info_index, NumVecsCompressed);

  // this is used by the art program to determine that the incremental compile
  // is complete.
  RefMicroId  = 10001777;
}


#if !defined (STAND_ALONE)

void EV_SegmentLookup::
AddPendingChange(EVP_SegLookupChangeType type, int offset, std::vector<unsigned int> value)
{
    StartStopCache_StartVec = -1;
    StartStopCache_StopVec = -1;
    StartStopCache_Modulo = -1;
    StartStopCache_Dur = 0;
    StartStopCache_Cycles = 0;  
    StartStopCache_Status = -1;
    CachedStartVec= -1;
    CachedEndVec = -1;
    CachedEndCount = -1;
    CachedInhibitedCount = -1;
    CachedEndOffset = -1;
    CachedPatternId = -1;
    CachedStatus = 0;
    CachedDuration = 0;
    ChangesPending = TRUE;
    int change_index = PendingChangeOffset.FindValue(offset);
    if (change_index == -1)
	change_index = PendingChangeType.LargestDefined() +1;
    PendingChangeType[change_index] = type;
    PendingChangeCountMode[change_index] = EVP_MultiSiteValues;
    PendingChangeOffset[change_index] = offset;
    IntArray & mValueChanges = PendingChangeMultiSiteValue[change_index];
    int numSites = value.size();
    mValueChanges.PreSize(numSites -1);
    int* mvalues = mValueChanges.GetArray();
    memcpy(mvalues, value.data(), numSites*sizeof(int));
    CountMode = EVP_MultiSiteValues;
}



//-------------------------------------------------------------------------------------
// Add a change to be processed the next time segment lookup is called. The change types
// are currenly  EVP_LoopCountChange, or  EVP_RptCountChange. This call adds the change
// to a change list, and marks the object dirty so these changes will be applied the
// next time the segement lookup is used.
//-------------------------------------------------------------------------------------
void EV_SegmentLookup::
AddPendingChange(EVP_SegLookupChangeType type, int offset, unsigned int value)
{
    StartStopCache_StartVec = -1;
    StartStopCache_StopVec = -1;
    StartStopCache_Modulo = -1;
    StartStopCache_Dur = 0;
    StartStopCache_Cycles = 0;  
    StartStopCache_Status = -1;
    CachedStartVec= -1;
    CachedEndVec = -1;
    CachedEndCount = -1;
    CachedInhibitedCount = -1;
    CachedEndOffset = -1;
    CachedPatternId = -1;
    CachedStatus = 0;
    CachedDuration = 0;

    ChangesPending = TRUE;
    int change_index = PendingChangeOffset.FindValue(offset);
    if (change_index == -1)
	change_index = PendingChangeType.LargestDefined() +1;
    PendingChangeType[change_index] = type;
    PendingChangeCountMode[change_index] = EVP_SingleValue;
    PendingChangeOffset[change_index] = offset;
    PendingChangeValue[change_index] = value;
}

//-------------------------------------------------------------------------------------
// Returns true if the vector at offset contains the type of instruction (rpt or loop count)
// specified by type.
//-------------------------------------------------------------------------------------
bool EV_SegmentLookup::
ValidChangeLocation(EVP_SegLookupChangeType type, int offset, bool& isLoopInstr)
{
  bool valid_loc = false;
  isLoopInstr = false;
  int loc_index = ValidLocations.FindValue(offset);
  if (loc_index >= 0 && ((LocationType[loc_index]&EVP_SegLookupChangeTypeMask) == type)) {
    valid_loc = true;
    isLoopInstr = (LocationType[loc_index]&EVP_SegLookupLoopInst) ? true : false;
  }
  else {
    EV_ReducedMicro reduced_micro;
    reduced_micro.Word = GetReducedMicro(offset);
    if (reduced_micro.Valid()) {
	if ((type == EVP_RptCountChange) && (reduced_micro.micro.Inst == EVm_Repeat) && (reduced_micro.micro.Data >= 1))
	valid_loc = true;
        else if (type == EVP_LoopCountChange){
            if (reduced_micro.micro.Inst == EVm_LoopA || reduced_micro.micro.Inst == EVm_LoopB || 
                reduced_micro.micro.Inst == EVm_LoopC || reduced_micro.micro.Inst == EVm_LoopD || 
                reduced_micro.micro.Inst == EVm_LoopE || reduced_micro.micro.Inst == EVm_LoopF || 
                reduced_micro.micro.Inst == EVm_LoopG || reduced_micro.micro.Inst == EVm_LoopH || 
	        reduced_micro.micro.Inst == EVm_CLoopA || reduced_micro.micro.Inst == EVm_CLoopB || 
	        reduced_micro.micro.Inst == EVm_CLoopC || reduced_micro.micro.Inst == EVm_CLoopD || 
	        reduced_micro.micro.Inst == EVm_CLoopE || reduced_micro.micro.Inst == EVm_CLoopF || 
                reduced_micro.micro.Inst == EVm_CLoopG || reduced_micro.micro.Inst == EVm_CLoopH) {
                valid_loc = true;
                isLoopInstr = true;
            }
            else if (reduced_micro.micro.Inst == EVm_LoadC1 || reduced_micro.micro.Inst == EVm_LoadC2 ||
                     reduced_micro.micro.Inst == EVm_LoadC3 || reduced_micro.micro.Inst == EVm_LoadC4) {
                valid_loc = true;
            }
        }
    }

    if (valid_loc) {
      ValidLocations[ValidLocations.LargestDefined()+1] = offset;
      LocationType[LocationType.LargestDefined()+1] = (type | ((isLoopInstr)?EVP_SegLookupLoopInst:0));
    }
  }
  return valid_loc;
}


//-------------------------------------------------------------------------------------
// Returns the ReducedMicroInstruction for the specified vector.
//-------------------------------------------------------------------------------------
unsigned64 EV_SegmentLookup::
GetReducedMicro(int vec_offset) const
{
  EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
  EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();
  EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
  int32 vecid;
  int64 period; 
  unsigned64 microid;
  int micro_index;
  int lookup_index = ((EV_SegmentLookup*)(this))->GetVecInfo(vec_offset,vecid_info, microid_vecid_pairs, microids, vecid, period, microid, micro_index);
  if  (lookup_index >= 0) 
    return microid;
  else
    return -1;
}



#endif // !defined (STAND_ALONE)


void EV_ReducedMicro::
SetRpt (int32 repeat_value)
{ 
      micro.Inst = EVm_Repeat;
      micro.Data = repeat_value;
    }

int EV_ReducedMicro::
GetRpt () const
{ 
    return micro.Data;
}

/* ***************************************************************************** */
    //unsigned32 Count;		/* Representative cycle count */
    //unsigned32 InhibitedCount;   /* Number of counts inhibited by tci */
    //bool InhibitOn;             /* TRUE if inhibit is on for this cycle */
    //int32 Pid;			/* Pattern ID */
    //int32 Offset;		/* Vector Offset into pattern */
    //unsigned32 RptNum;		/* Cycle into the repeat */
    //unsigned32 TotalRpt;	/* Total number repeats on this vector */
    //int64 StartTime;		/* Time at beginning of cycle count */
    //int64 Period;		/* Period of this cycle */
    //int32 DataStatus;           /* Status bit register */
    //int32 VectorId;
    //unsigned32 Scan;            /* scan cycle */
    //bool  EndedByStop;
    //int ScanRegister;         // relative instance for the scan chain.

#if !defined (STAND_ALONE)

EV_SegData::
EV_SegData () : 
    Count(0), 
    Pid(0), 
    Offset(0), 
    RptNum(0), 
    TotalRpt(0), 
    StartTime(0), 
    Period(0), 
    DataStatus(EVP_NoData), 
    VectorId(0),
    Scan(0),
    EndedByStop(false),
    ScanRegister(0)
{
}

//-------------------------------------------------------------------------------------
// Set the contents of the EV_SegData struct.
//-------------------------------------------------------------------------------------
void EV_SegData::
Set (unsigned32 cnt, int32 off, int32 rpt, int32 trpt, int64 start, int64 per)
{
  Count = cnt;
  Pid = 0;
  Offset = off;
  RptNum = rpt;
  TotalRpt = trpt;
  StartTime = start;
  Period = per;
  DataStatus |= EVP_SegDataValid;
  VectorId = 0;
  ScanRegister = 0;
}

void EV_SegData::
SetDataStatus (int32 status)
{
  DataStatus |= status;
}



/* ***************************************************************************** */

//-------------------------------------------------------------------------------------
// Constructor for EV_SegVMap struct.
//-------------------------------------------------------------------------------------
EV_SegVMap::
EV_SegVMap():
  NumCycles(0),
  PatData(BASE_SHMINFO,0, 1),
  VectorOffset(BASE_SHMINFO,-1, 1),
  VectorId(BASE_SHMINFO,0, 1),
  InhibitOn(BASE_SHMINFO,0, 1),
  InhibitedCount(BASE_SHMINFO,-1, 1),
  PeriodData(BASE_SHMINFO,-1, 1),
  RepeatNum(BASE_SHMINFO,-1, 1),
  m_perCycleFlags()
{
}

EV_SegVMap::
EV_SegVMap(const EV_SegVMap &other):
  NumCycles(other.NumCycles),
  PatData(other.PatData),
  VectorOffset(other.VectorOffset),
  VectorId(other.VectorId),
  InhibitOn(other.InhibitOn),
  InhibitedCount(other.InhibitedCount),
  PeriodData(other.PeriodData),
  RepeatNum(other.RepeatNum),
  m_perCycleFlags(other.m_perCycleFlags)
{
}


//-------------------------------------------------------------------------------------
// Destructor for EV_VSegVectorMap struct.
//-------------------------------------------------------------------------------------
EV_SegVMap::
~EV_SegVMap()
{
}

EV_SegVMap &EV_SegVMap::
operator = (const EV_SegVMap &other)
{
    NumCycles = other.NumCycles;
    PatData = other.PatData;
    VectorOffset = other.VectorOffset;
    VectorId = other.VectorId;
    InhibitedCount = other.InhibitedCount;
    InhibitOn = other.InhibitOn;
    PeriodData = other.PeriodData;
    RepeatNum = other.RepeatNum;
    m_perCycleFlags = other.m_perCycleFlags;

    return *this;
}

//-------------------------------------------------------------------------------------
// Initialize the contents of the EV_SegVMap struct.
//-------------------------------------------------------------------------------------
void EV_SegVMap::
Init (int num_cycles)
{
    NumCycles = num_cycles;
    PatData.PreSize(num_cycles);
    VectorOffset.PreSize(num_cycles);
    VectorId.PreSize(num_cycles);
    InhibitedCount.PreSize(num_cycles);
    InhibitOn.PreSize(num_cycles);
    PeriodData.PreSize(num_cycles);
    RepeatNum.PreSize(num_cycles);
    m_perCycleFlags.resize(num_cycles, 0);
}

#endif // !defined (STAND_ALONE)


//-------------------------------------------------------------------------------------
// Default Constructor
//-------------------------------------------------------------------------------------
EV_SegLookupArray::
EV_SegLookupArray () : BaseSharedObject (), LookupSize (0), LConfig (EV_SegNotCompiled), Arr (BASE_SHMINFO, 0, 128)
{
}

//-------------------------------------------------------------------------------------
// Copy Constructor
//-------------------------------------------------------------------------------------
EV_SegLookupArray::
EV_SegLookupArray (const EV_SegLookupArray &other) : BaseSharedObject (), LookupSize (other.LookupSize), 
LConfig (other.LConfig), Arr (other.Arr, BASE_SHMINFO)
{
}

//-------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------
EV_SegLookupArray::
~EV_SegLookupArray ()
{
}

//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
EV_SegLookupArray &EV_SegLookupArray::
operator = (const EV_SegLookupArray &other)
{
  LookupSize = other.LookupSize;
  LConfig = other.LConfig;
  Arr = other.Arr;
  return *this;
}

//-------------------------------------------------------------------------------------
// Change the VectorId/MicroId info for the specified vector in the Lookup
// Array. This method has two modes of operation, if vec_number is < 0, it
// will add a new Lookup Entry for the specified vec_info_index for 1 vector.
// If the vector number is >= 0, the Lookup Entry that represents that vector
// is modified. The edit mode determines how the entry is modified (insert, delete
// or change). The return value is the original vec_info_index that was
// in the lookup entry for the vector before the change, or -1 if the usage
// for the Lookup Entry was modified.
//-------------------------------------------------------------------------------------
int32 EV_SegLookupArray::
ModifyLookupEntry (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vec_info_index)
{
  // alway add to the end of vec_number < 0
  if (vec_number < 0) {
    if (LookupSize > 0) {
      int nvecs = 0;
      int32 *arr = Arr.GetArray ();

      // find the last entry in the LookupArray to see if it uses
      // the same VectorId/MicroId .
      int start_ii = 0, end_vec_info_index = 0;
      for (int ii = 0; ii < LookupSize; ii++) {
	start_ii = ii;
	end_vec_info_index = evGetLookupEntry (LConfig, arr, ii, nvecs);
      }

      // If the entry we are adding has the same VectorId/MicroId
      // update the LookupEntry to increase the number of consecutive
      // occurrences of this combination
      if (end_vec_info_index == vec_info_index) {
	LookupSize = start_ii;
	AddLookupEntry (vec_info_index, nvecs + 1);
	return -1;
      }
    }

    // Vector/RptCount not the same as the Last LookupEntry, add a
    // new entry to the end of the lookup.
    AddLookupEntry (vec_info_index, 1);
    return -1;
  }
  else {

    // Vector Number is in the range of the vectors contained in the
    // lookup, modify the contents for the Lookup Entry which contains
    // vec_number with the new VectorId/RptCount.

    int total_vecs = 0;
    int nvecs = 0;
    int32 *arr = Arr.GetArray ();
    int start_ii = 0, end_vec_info_index = 0;
    int orig_usage = LookupSize;
    EV_SegInfoConfig orig_config = LConfig;

    // find the LookupEntry which contains the specified user vec_number
    for (int ii = 0; ii < orig_usage; ii++) {
      start_ii = ii;
      end_vec_info_index = evGetLookupEntry (orig_config, arr, ii, nvecs);
      total_vecs += nvecs;
      if (total_vecs > vec_number) {
	// Found the LookupEntry with vec_number

	if ((vec_info_index != end_vec_info_index) || 
	    (edit_mode == EV_SegIncInsert || edit_mode == EV_SegIncDelete)) {

	  // Need to modify the contents of the Lookup Entry (note: if edit_mode
	  // is change and the old and new vec_info_index is the same, nothing
	  // needs to be done.

	  // Vectorid/RptCount not the same as the existing entry
#if defined (STAND_ALONE)
	  VIntArray Cache(BASE_SHMINFO);
#else
	  VIntArray Cache;
#endif

	  int word_size = sizeof (unsigned8);
	  switch (orig_config) {
	  case EV_SegMediumCompile:
	    word_size = sizeof (unsigned16);
	    break;
	  case EV_SegLargeCompile:
	    word_size = sizeof (unsigned32);
	    break;
	  default:
	    break;
	  }
	  Cache.PreSize (LookupSize);
	  memcpy (Cache.GetArray (), arr, LookupSize * word_size);
	  LookupSize = start_ii;
	  if (nvecs > 1) {
	    if ((edit_mode  == EV_SegIncChange) || 
		(edit_mode == EV_SegIncInsert && vec_info_index != end_vec_info_index ))
	      {
		// need to split up the entry into two or three entrys
		int after = total_vecs - (vec_number + 1);
		int before = nvecs - (after + 1);

		if (edit_mode == EV_SegIncInsert)
		  after++;

		if (before > 0)
		  AddLookupEntry (end_vec_info_index, before);
		AddLookupEntry (vec_info_index, 1);
		if (after > 0)
		  AddLookupEntry (end_vec_info_index, after);
	      }
	    else
	      {
		//edit mode is Delete or Insert with the same vec_info_index
		//modify the Lookup Entry with a new usage
		int usage_inc = -1;
		if (edit_mode == EV_SegIncInsert)
		  usage_inc = 1;

		AddLookupEntry (end_vec_info_index, nvecs + usage_inc);
	      }
	  }
	  else
	    {
	      // Entry represents one vector, modify the contents of this vector if mode
	      // is change, if insert add new entry and current entry, if delete don't
	      // add entry.

	      switch (edit_mode) {
		case EV_SegIncInsert:
		  {
		    if (vec_info_index != end_vec_info_index )
		      {
			// add the new entry record for the inserted vector
			AddLookupEntry (vec_info_index, 1);
			
			// add the new entry record for the old vector
			AddLookupEntry (end_vec_info_index, 1);
		      }
		    else
		      {
			// modify the usage for the existing Lookup Entry
			AddLookupEntry (end_vec_info_index, 2);
		      }
		  }
		  
		  break; 
		case EV_SegIncChange:
		  // modify the Lookup Entry to contain the new vec_info_index
		  AddLookupEntry (vec_info_index, 1);
		  break;
		  
		case EV_SegIncDelete:
		  // do not write out the old entry
		  break;
	      }
	    }
	  arr = Cache.GetArray ();
	  ii++;

	  // now add all the remaining Lookup Entrys from the Cached lookup array
	  for (; ii < orig_usage; ii++) {
	    int temp_vec_info_index = evGetLookupEntry (orig_config, arr, ii, nvecs);
	    AddLookupEntry (temp_vec_info_index, nvecs);
	  }
	}
	return end_vec_info_index;
      }
    }
  }
  return -1;
}


//-------------------------------------------------------------------------------------
// Returns the VecInfoIndex for the lookup entry for the sepecified vector. 
// This VecInfoIndex is used to lookup the vecid and micro instruction for
// the specified vector.
//-------------------------------------------------------------------------------------
int32 EV_SegLookupArray::
GetLookupEntry (int32 vec_number)
{
  // Vector Number is in the range of the vectors contained in the
  // lookup, modify the contents for the Lookup Entry which contains
  // vec_number with the new VectorId/RptCount.
  
  int total_vecs = 0;
  int nvecs = 0;
  int32 *arr = Arr.GetArray ();
  int /*start_ii = 0,*/ end_vec_info_index = 0;
  int orig_usage = LookupSize;
  EV_SegInfoConfig orig_config = LConfig;

  // find the LookupEntry which contains the specified user vec_number
  for (int ii = 0; ii < orig_usage; ii++) {
    //start_ii = ii;
    end_vec_info_index = evGetLookupEntry (orig_config, arr, ii, nvecs);
    total_vecs += nvecs;
    if (total_vecs > vec_number) {
      break;
    }
  }
  return end_vec_info_index;
}

//-------------------------------------------------------------------------------------
// Add an entry to the current EntryIndex location in the LookupArray.
//-------------------------------------------------------------------------------------
void EV_SegLookupArray::
AddLookupEntry (int32 val, int nvecs)
{
  switch (LConfig) {
  case EV_SegSmallCompile:
    if (val < (1 << 5))
      AddSmallEntry ((unsigned8) val, nvecs);
    else if (val < (1 << 13)) {
      Promote (EV_SegMediumCompile);
      AddMediumEntry ((unsigned16) val, nvecs);
    }
    else {
      Promote (EV_SegLargeCompile);
      AddLargeEntry ((unsigned32) val, nvecs);
    }
    break;
  case EV_SegMediumCompile:
    if (val < (1 << 13))
      AddMediumEntry ((unsigned16) val, nvecs);
    else {
      Promote (EV_SegLargeCompile);
      AddLargeEntry ((unsigned32) val, nvecs);
    }
    break;
  case EV_SegLargeCompile:
    AddLargeEntry ((unsigned32) val, nvecs);
    break;
  case EV_SegNotCompiled:
  default:
    if (LookupSize > 0) {	/* This is an error condition, so I'm blasting it! */
      Arr.Zap ();
      LookupSize = 0;
    }
    if (val < (1 << 5)) {
      LConfig = EV_SegSmallCompile;
      AddSmallEntry ((unsigned8) val, nvecs);
    }
    else if (val < (1 << 13)) {
      LConfig = EV_SegMediumCompile;
      AddMediumEntry ((unsigned16) val, nvecs);
    }
    else {
      LConfig = EV_SegLargeCompile;
      AddLargeEntry ((unsigned32) val, nvecs);
    }
    break;
  }
}

//-------------------------------------------------------------------------------------
// Add a small entry (8 bit words) to the end of Lookup array.
//-------------------------------------------------------------------------------------
void EV_SegLookupArray::
AddSmallEntry (unsigned8 vec_info_index, int32 nvecs)
{
  if (nvecs >= (1 << 16)) {		/* 32 bit repeat */
    Arr.PreSize ((LookupSize + sizeof (unsigned32)) / (sizeof (int32) / sizeof (unsigned8)));
    unsigned8 *arr = (unsigned8 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | 0xE0);
    arr[LookupSize++] = (nvecs >> 24) & 0xFF;
    arr[LookupSize++] = (nvecs >> 16) & 0xFF;
    arr[LookupSize++] = (nvecs >> 8) & 0xFF;
    arr[LookupSize++] = nvecs & 0xFF;
  }
  else if (nvecs > 5) {		/* 16 bit repeat */
    Arr.PreSize ((LookupSize + sizeof (unsigned16)) / (sizeof (int32) / sizeof (unsigned8)));
    unsigned8 *arr = (unsigned8 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | 0xC0);
    arr[LookupSize++] = (nvecs >> 8) & 0xFF;
    arr[LookupSize++] = nvecs & 0xFF;
  }
  else {				/* inline repeat */
    Arr.PreSize (LookupSize / (sizeof (int32) / sizeof (unsigned8)));
    unsigned8 *arr = (unsigned8 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | (nvecs << 5));
  }
}

//-------------------------------------------------------------------------------------
// Add a Medium entry (16 bit words) to the end of Lookup array.
//-------------------------------------------------------------------------------------
void EV_SegLookupArray::
AddMediumEntry (unsigned16 vec_info_index, int32 nvecs)
{
  if (nvecs >= (1 << 16)) {		/* 32 bit repeat */
    Arr.PreSize ((LookupSize + sizeof (unsigned32)) / (sizeof (int32) / sizeof (unsigned16)));
    unsigned16 *arr = (unsigned16 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | 0xE000);
    arr[LookupSize++] = (nvecs >> 16) & 0xFFFF;
    arr[LookupSize++] = nvecs & 0xFFFF;
  }
  else if (nvecs > 5) {		/* 16 bit repeat */
    Arr.PreSize ((LookupSize + sizeof (unsigned16)) / (sizeof (int32) / sizeof (unsigned16)));
    unsigned16 *arr = (unsigned16 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | 0xC000);
    arr[LookupSize++] = nvecs & 0xFFFF;
  }
  else {				/* inline repeat */
    Arr.PreSize (LookupSize / (sizeof (int32) / sizeof (unsigned16)));
    unsigned16 *arr = (unsigned16 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | (nvecs << 13));
  }
}

//-------------------------------------------------------------------------------------
// Add a Large entry (32 bit words) to the end of Lookup array.
//-------------------------------------------------------------------------------------
void EV_SegLookupArray::
AddLargeEntry (unsigned32 vec_info_index, int32 nvecs)
{
  if (nvecs >= ((1 << 8) - 1)) {	/* 32 bit repeat */
    Arr.PreSize ((LookupSize + sizeof (unsigned32)));
    unsigned32 *arr = (unsigned32 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | 0xFF000000);
    arr[LookupSize++] = nvecs;
  }
  else {				/* inline repeat */
    Arr.PreSize (LookupSize);
    unsigned32 *arr = (unsigned32 *)Arr.GetArray ();
    arr[LookupSize++] = (vec_info_index | (nvecs << 24));
  }
}

//-------------------------------------------------------------------------------------
// Change the size of the entries in the Lookup array to the size array specified
// by the config input parameter.
//-------------------------------------------------------------------------------------
void EV_SegLookupArray::
Promote (EV_SegInfoConfig config)
{
  if (LConfig != config) {

#if defined (STAND_ALONE)
    VIntArray Cache(BASE_SHMINFO);
#else
    VIntArray Cache;
#endif

    int save_usage;
    switch (LConfig) {
    case EV_SegSmallCompile:
      save_usage = LookupSize;
      if (LookupSize > 0) {
	Cache.PreSize (LookupSize / sizeof (int32));
	unsigned8 *to = (unsigned8 *) Cache.GetArray ();
	unsigned8 *from = (unsigned8 *) Arr.GetArray ();
	memcpy (to, from, LookupSize);
      }
      Arr.Zap ();
      LookupSize = 0;
      LConfig = config;
      if (save_usage > 0) {
	int nvecs;
	unsigned8 *arr = (unsigned8 *) Cache.GetArray ();
	for (int ii = 0; ii < save_usage; ii++) {
	  int vii = evGetSmallLookupEntry (arr, ii, nvecs);
	  if (nvecs > 0)
	    AddLookupEntry (vii, nvecs);
	}
      }
      break;
    case EV_SegMediumCompile:
      save_usage = LookupSize;
      if (LookupSize > 0) {
	Cache.PreSize (LookupSize / sizeof (int16));
	unsigned16 *to = (unsigned16 *) Cache.GetArray ();
	unsigned16 *from = (unsigned16 *) Arr.GetArray ();
	memcpy (to, from, LookupSize * sizeof (int16));
      }
      Arr.Zap ();
      LookupSize = 0;
      LConfig = config;
      if (save_usage > 0) {
	int nvecs;
	unsigned16 *arr = (unsigned16 *) Cache.GetArray ();
	for (int ii = 0; ii < save_usage; ii++) {
	  int vii = evGetMediumLookupEntry (arr, ii, nvecs);
	  if (nvecs > 0)
	    AddLookupEntry (vii, nvecs);
	}
      }
      break;
    case EV_SegLargeCompile:
      save_usage = LookupSize;
      if (LookupSize > 0) {
	Cache.PreSize (LookupSize);
	unsigned32 *to = (unsigned32 *) Cache.GetArray ();
	unsigned32 *from = (unsigned32 *) Arr.GetArray ();
	memcpy (to, from, LookupSize * sizeof (int32));
      }
      Arr.Zap ();
      LookupSize = 0;
      LConfig = config;
      if (save_usage > 0) {
	int nvecs;
	unsigned32 *arr = (unsigned32 *) Cache.GetArray ();
	for (int ii = 0; ii < save_usage; ii++) {
	  int vii = evGetLargeLookupEntry (arr, ii, nvecs);
	  if (nvecs > 0)
	    AddLookupEntry (vii, nvecs);
	}
      }
      break;
    case EV_SegNotCompiled:
    default:
      Arr.Zap ();
      LookupSize = 0;
      LConfig = config;
      break;
    }
  }
}

//-------------------------------------------------------------------------------------
// Returns the lookup array in terms of 8 bit integers.
//-------------------------------------------------------------------------------------
unsigned8  *EV_SegLookupArray::
GetSmallArray () const
{
  return (unsigned8 *) Arr.GetArray ();
}

//-------------------------------------------------------------------------------------
// Returns the lookup array in terms of 16 bit integers.
//-------------------------------------------------------------------------------------
unsigned16 *EV_SegLookupArray::
GetMediumArray () const
{
  return (unsigned16 *) Arr.GetArray ();
}

//-------------------------------------------------------------------------------------
// Returns the lookup array in terms of 32 bit integers.
//-------------------------------------------------------------------------------------
unsigned32 *EV_SegLookupArray::
GetLargeArray () const
{
  return (unsigned32 *) Arr.GetArray ();
}

//-------------------------------------------------------------------------------------
// Returns the number of array positions used in the lookup array, in terms of the
// current word size.
//-------------------------------------------------------------------------------------
int EV_SegLookupArray::
GetSize () const
{
  return LookupSize;
}

//-------------------------------------------------------------------------------------
// Returns the current configuration of the Lookup array.
//-------------------------------------------------------------------------------------
EV_SegInfoConfig EV_SegLookupArray::
GetConfig () const
{
  return LConfig;
}

//-------------------------------------------------------------------------------------
// Returns the size of the data contained in the array in bytes.
//-------------------------------------------------------------------------------------
int EV_SegLookupArray::
GetByteSize () const
{
  int word_size = 0;
  switch (LConfig) {
  case EV_SegSmallCompile:
    word_size = sizeof (unsigned8);
    break;
  case EV_SegMediumCompile:
    word_size = sizeof (unsigned16);
    break;
  case EV_SegLargeCompile:
    word_size = sizeof (unsigned32);
    break;
  }
  return sizeof (EV_SegLookupArray) + (LookupSize * word_size);
}





SegmentVectorGroup::
SegmentVectorGroup(EVP_ExecutionMode exec_mode)
{
  VectorGroupSize = GetNumUserCycles(exec_mode);
  VectorIds.resize(VectorGroupSize);
  Periods.resize(VectorGroupSize);
  MicroId = 0;
  MicroIndex = -1;
  ExecMode = exec_mode;
  VecIndex = 0;
}


SegmentVectorGroup::
~SegmentVectorGroup()
  
{
}

boolean SegmentVectorGroup::
VectorGroupFull()
  
{
  return (VecIndex == VectorGroupSize);
}

void SegmentVectorGroup::
AddVector(int vectorid, int64 period, unsigned64 microid, int micro_index)
  
{
  VectorIds[VecIndex] = vectorid;
  Periods[VecIndex] = period;
  if (VecIndex == 0) {
    MicroIndex = micro_index;
    MicroId = microid;
  }
  
  VecIndex++;
}

int64 SegmentVectorGroup::
GetPeriod()
  
{
  int64 period = 0;
  for (int index = 0; index < VecIndex; index++)
    period += Periods[index];
  return period;
}

int64 SegmentVectorGroup::
GetPeriod(int index)
  
{
  return Periods[index];
}

void SegmentVectorGroup::
Clear()
  
{
  VecIndex = 0;
  MicroIndex = -1;
}
  

int32 SegmentVectorGroup::
GetVectorId(int index)
{
  return VectorIds[index];
}






//-------------------------------------------------------------------------------------
// Returns the index in the VecInfo array which contains the specified
// vectorid/microid pair. If the pair is not found -1 is returned.
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
FindLookup (int vid, unsigned64 microid) const
{
  EV_ReducedMicro rmicro(microid);
  EV_SegVecIdInfo* vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
  EV_SegVecIdMicroId* microid_vecid_pairs = (EV_SegVecIdMicroId*) VecInfo.GetArray ();
  EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();
  for (int ii = 0; ii < NumMicroIdVecIdPairs; ii++) {
      if (microid_vecid_pairs[ii].parts.MicroIdIndex < NumMicroIds) {
    EV_ReducedMicro smicro = microids[microid_vecid_pairs[ii].parts.MicroIdIndex];
	  if ((smicro.micro.Inst == rmicro.micro.Inst) && (smicro.micro.Data == rmicro.micro.Data) && 
	      (smicro.micro.DC1 == rmicro.micro.DC1 && smicro.micro.DC2 == rmicro.micro.DC2 &&
	       smicro.micro.DC3 == rmicro.micro.DC3 && smicro.micro.DC4 == rmicro.micro.DC4)) {

	      if (microid_vecid_pairs[ii].parts.VectorIdIndex < NumVectorIds) {
#if defined(STAND_ALONE)
      EVP_VectorID target_vid(vid, EVP_ID_VectorID);
      EVP_VectorID test_vid (vecid_info[microid_vecid_pairs[ii].parts.VectorIdIndex].VectorId, EVP_ID_VectorID);      
#else
      EVP_VectorID target_vid(vid);
      EVP_VectorID test_vid (vecid_info[microid_vecid_pairs[ii].parts.VectorIdIndex].VectorId);      
#endif // defined(STAND_ALONE)

		  if (test_vid.GetWFTNameId() == target_vid.GetWFTNameId())
	return ii;
    }
  }
      }
  }
  return -1;
}


//-------------------------------------------------------------------------------------
// Creates an entry in the VecInfo array if the  vectorid/repeat_count pair does not
// already exist in the array. The return value is the index into the VecInfo array
// where the entry was found/created.
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
AllocLookup (int vid, unsigned64 microid)
{
  EV_ReducedMicro rmicro(microid);
  int loc = -1;
  // if the micro instruction contains a reference (jmp, endloop) it needs to have
  // its own microid entry so the reference can be resolved correctly.
  if ( ((rmicro.micro.Inst < EVm_EndLoopA || rmicro.micro.Inst > EVm_CondJumpSub) && 
	(rmicro.micro.Inst < EVm_EndCLoopA || rmicro.micro.Inst > EVm_EndCLoopH))
     ) 
    loc = FindLookup (vid, microid);
  if (loc >= 0 )
    return loc;
  int vectorid_index = -1;
  int index = 0;
  EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
  for (int index = 0; index < NumVectorIds; index++) {
#if defined(STAND_ALONE)
    EVP_VectorID target_vid(vid, EVP_ID_VectorID);
    EVP_VectorID test_vid (vecid_info[index].VectorId, EVP_ID_VectorID);
#else
    EVP_VectorID target_vid(vid);
    EVP_VectorID test_vid (vecid_info[index].VectorId);
#endif // defined(STAND_ALONE)
    if (test_vid.GetWFTNameId() == target_vid.GetWFTNameId()) {
      vectorid_index = index;
      break;
    }
  }
  if (vectorid_index < 0) {
    // create new entry in the vectorids list
    (void) VecIdInfo[NumVectorIds * (sizeof (EV_SegVecIdInfo) / sizeof (int32))];
    vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    vecid_info[NumVectorIds].VectorId = vid;
    vecid_info[NumVectorIds].Per = 0LL;
    vectorid_index = NumVectorIds;
    NumVectorIds++;
  }

  EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();
  int microid_index = -1;
  // if the micro instruction cotains a reference (jmp, endloop, jsr) it needs to have
  // its own microid entry so the reference can be resolved correctly.
  if (rmicro.micro.Inst < EVm_EndLoopA || rmicro.micro.Inst > EVm_CondJumpSub) {
    for (index = 0; index < NumMicroIds; index++) {
      if (microids[index].Word == microid) {
	microid_index = index;
	break;
      }
    }
  }
  
  if (microid_index < 0) {
    // create a new entry in the microids list
    (void) VecMicroIdInfo[NumMicroIds * (sizeof (EV_ReducedMicro) / sizeof (int32))];
    microids = (EV_ReducedMicro *) VecMicroIdInfo.GetArray ();
    microids[NumMicroIds].Word = microid;
    microid_index = NumMicroIds;
    NumMicroIds++;
  }

  (void) VecInfo[NumMicroIdVecIdPairs * (sizeof (EV_SegVecIdMicroId) / sizeof (int32))];
  EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
  microid_vecid_pairs[NumMicroIdVecIdPairs].parts.VectorIdIndex = vectorid_index;
  microid_vecid_pairs[NumMicroIdVecIdPairs].parts.MicroIdIndex = microid_index;
  NumMicroIdVecIdPairs++;
  return NumMicroIdVecIdPairs - 1;
}




int EV_SegmentLookup::
nvIncrementalEdit (int32 vec_number, EV_SegIncEditMode edit_mode, int32 vid, unsigned64 micro)
{

  if (edit_mode == EV_SegIncCompile) {
    IncrementalCompile (vid, micro);
    return 0;
  }

  if ((vec_number == NumVectors) || (vec_number < 0)) {
    int vec_info_index = AllocLookup (vid, micro);
    int old_vec_info_index = Lookup.ModifyLookupEntry (-1, edit_mode, vec_info_index);		/* add to end */
    NumVectors++;
    return 0;
  }
  else if (vec_number < NumVectors) {
    int vec_info_index = -1;
    if (edit_mode != EV_SegIncDelete)
      vec_info_index = AllocLookup (vid, micro);

    int old_vec_info_index = Lookup.ModifyLookupEntry (vec_number, edit_mode, vec_info_index);
    if (vec_info_index != old_vec_info_index || edit_mode == EV_SegIncDelete || edit_mode == EV_SegIncInsert) 
      {
	if (old_vec_info_index >= 0 && edit_mode != EV_SegIncInsert)
	  {
	    NumVectors--;
	  }
	
	if (edit_mode != EV_SegIncDelete)
	  {
	    NumVectors++;
	  }
      }
    NumExtRefs = -1;			/* Causes external refs to be re-resolved */
    return 0;
  }
  return -1;

}

//-------------------------------------------------------------------------------------
// Create lists of unique vectorid/microid pairs, and create the Lookup array by adding
// vectorid/microid pairs as each vector is compiled.  These data structures can then
// be used to get number of cycles an duration of vector blocks.
//-------------------------------------------------------------------------------------
void EV_SegmentLookup::
IncrementalCompile (int32 vid, int64 microid)
{
  if (RefMicroId == 0xFFFFFFFFFFFFFFFFLL) {
    RefMicroId = microid;
    RefVecId = vid;
  }

#if defined(STAND_ALONE)
  if (VecIdToWFTNameid[vid] == -1) {
    EVP_VectorID target_vid(vid, EVP_ID_VectorID);
    VecIdToWFTNameid[vid] = (int)target_vid.GetWFTNameId();
  }

  EV_ReducedMicro rmicro(microid);
  // if the micro instruction contains a reference (jmp, endloop) it needs to have
  // its own microid entry so the reference can be resolved correctly.
  if (((VecIdToWFTNameid[vid] != VecIdToWFTNameid[RefVecId]) || (microid != RefMicroId)) ||
      ((rmicro.micro.Inst >= EVm_EndLoopA && rmicro.micro.Inst < EVm_Condition) || (rmicro.micro.Inst  >= EVm_EndCLoopA && rmicro.micro.Inst  > EVm_EndSub))) {
#else
    EVP_VectorID target_vid(vid);
    EVP_VectorID test_vid (RefVecId);
    if (test_vid.GetWFTNameId() != target_vid.GetWFTNameId() || (microid != RefMicroId)) {
#endif

    int vec_info_index = AllocLookup (RefVecId, RefMicroId);
    Lookup.AddLookupEntry (vec_info_index, NumVecsCompressed);
    RefVecId = vid;
    RefMicroId = microid;
    NumVecsCompressed = 0;
  }

  NumVectors++;
  NumVecsCompressed++;
}


#if !defined (STAND_ALONE)



//-------------------------------------------------------------------------------------
// Applys any pending changes to the object and clears out the changes and the dirty
// flag if any changes were pending. The return status will be 0 if the change was ok
// and non zero if there was an error.
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
ApplyPendingChanges()
{
  int status = 0;
  int site = EV_CURTP->GetDisplayableSite ();

  if (ChangesPending || (CountMode == EVP_MultiSiteValues && CurrentSite != site)) {

    // force segment lookup to be run again, if there was a change pending or a 
    // different site is being run.
    CachedStartVec= -1;
    CachedEndVec = -1;

    // remove the duplicates, then apply the changes. Keep the latest entry 
    // for each unique vector offset.
    int index = 0;
    while (index < PendingChangeOffset.LargestDefined()) {
      boolean squezze = TRUE;
      while (squezze) {
	int offset = PendingChangeOffset[index];
	int found_index = PendingChangeOffset.FindValue(offset, 2);
	if (found_index > 0) {
	  // only process the last pending change for this location
	  PendingChangeOffset.Squeeze(index);
	  PendingChangeType.Squeeze(index);
	  PendingChangeCountMode.Squeeze(index);
	  if (CountMode == EVP_SingleValue)
	  PendingChangeValue.Squeeze(index);
	  else
	      PendingChangeMultiSiteValue.Squeeze(index);
	}
	else {
	  // value is not found more than once move on to the next value
	  squezze = FALSE;
	  index++;
	}
      }
    }


    // process the changes by loop through them and calling 
    
    ChangesPending = FALSE;
    int num_changes = PendingChangeOffset.LargestDefined() +1;
    for (int cindex = 0; cindex < num_changes && status == 0; cindex++) {

      int vec_offset = PendingChangeOffset[cindex];
      if (vec_offset < NumVectors) {
	  int vec_info_index = Lookup.GetLookupEntry (vec_offset);

	  EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
	  int vectorid_index = microid_vecid_pairs[vec_info_index].parts.VectorIdIndex;
	  int microid_index = microid_vecid_pairs[vec_info_index].parts.MicroIdIndex;

	  EV_ReducedMicro orig_micro;
	  EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();
	  if (microids != NULL) 
	    orig_micro.Word = microids[microid_index].Word;
	  else {
	    status = -1;
	    break;
	  }
	  
	  int32 orig_vid;
	  EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
	  if (vecid_info != NULL)
	    orig_vid =  vecid_info[vectorid_index].VectorId;
	  else {
	    status = -1;
	    break;
	  }
	  
	  EVP_SegLookupChangeType change_type = (EVP_SegLookupChangeType)PendingChangeType[cindex];
	  EVP_SegLookupCountMode changeCountMode = (EVP_SegLookupCountMode)PendingChangeCountMode[cindex];
	  EV_ReducedMicro micro_inst = orig_micro.Word;

	  if (change_type == EVP_LoopCountChange) {
	    if (micro_inst.micro.Inst == EVm_LoopA || micro_inst.micro.Inst == EVm_LoopB || 
	        micro_inst.micro.Inst == EVm_LoopC || micro_inst.micro.Inst == EVm_LoopD || 
                micro_inst.micro.Inst == EVm_LoopE || micro_inst.micro.Inst == EVm_LoopF ||
                micro_inst.micro.Inst == EVm_LoopG || micro_inst.micro.Inst == EVm_LoopH ||
	        micro_inst.micro.Inst == EVm_CLoopA || micro_inst.micro.Inst == EVm_CLoopB || 
                micro_inst.micro.Inst == EVm_CLoopC || micro_inst.micro.Inst == EVm_CLoopD ||
                micro_inst.micro.Inst == EVm_CLoopE || micro_inst.micro.Inst == EVm_CLoopF ||
                micro_inst.micro.Inst == EVm_CLoopG || micro_inst.micro.Inst == EVm_CLoopH ||
                micro_inst.micro.Inst == EVm_LoadC1 || micro_inst.micro.Inst == EVm_LoadC2 ||
                micro_inst.micro.Inst == EVm_LoadC3 || micro_inst.micro.Inst == EVm_LoadC4) {
		if (changeCountMode == EVP_SingleValue)
		    micro_inst.micro.Data = PendingChangeValue[cindex];
		else
		    micro_inst.micro.Data = PendingChangeMultiSiteValue[cindex][site];
	    }
	    else
	      status = -1; // can only change a loop count value, orig micro is not Loop instruction
	  }
	  else if (change_type == EVP_RptCountChange) {
	    if (micro_inst.micro.Inst == EVm_Repeat) {

		if (changeCountMode == EVP_SingleValue)
		    micro_inst.micro.Data = PendingChangeValue[cindex];
		else
		    micro_inst.micro.Data = PendingChangeMultiSiteValue[cindex][site];
	    }
	    else
	      status = -1; // can only change a repeat count value, orig micro is not rpt
	  }

	  status = IncrementalEdit (vec_offset, EV_SegIncChange, orig_vid, micro_inst.Word);

	  if (changeCountMode == EVP_SingleValue) {
	      PendingChangeOffset.Squeeze(cindex);
	      PendingChangeType.Squeeze(cindex);
	      PendingChangeCountMode.Squeeze(cindex);
	      PendingChangeValue.Squeeze(cindex);
	      // because we are squeezing the array the cindex for the next element is
	      // the same, but there is a cindex++ in the for loop than increments it.
	      // for the case when doing squeeze, we need to do cindex-- here.
	      cindex--;
	      num_changes = PendingChangeOffset.LargestDefined() +1;
	  }
      }
    }

    // if singleValue mode clear out the pending changes they have been processed. If mutliValue mode
    // need to keep the pending changes because different sites can be different values.
    if (CountMode == EVP_SingleValue) {
    PendingChangeOffset.Zap();
    PendingChangeType.Zap();
	PendingChangeCountMode.Zap();
    PendingChangeValue.Zap();
    }

  }
  return status;
}




void EV_SegmentLookup::
nvSetPeriod (int num, int64 period)
{

    if ((num >= 0) && (num < NumVectorIds)) {
	EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
	  // temporary default values for periods.
	  if (period == 0) period = (num+1)*100;
      	vecid_info[num].Per = period;
    }
}


int64 EV_SegmentLookup::
nvGetTotalTime (int32 startvec, int32 endvec, int modulo) const
{
    unsigned32 cycles = 0;
    int64 dur = 0;
    int dum1, dum2, patid = 0;
    if (nvGetStartStop (startvec, endvec, dum1, dum2, cycles, dur, patid, EVP_SegLookupGetPatternCount, modulo) >= 0)
	return dur;
    return 0;
}

int EV_SegmentLookup::
nvFindTime (int64 timeoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo) const
{
    bool endOfPattern = (timeoffset == END_OF_PATTERN); // we're just looking for the pattern length, no specific time
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	Data.SetDataStatus(status);
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    bool periodsValid = PeriodValuesValid();
    if (periodsValid == false) {
        int status = EVP_ErrorBit | EVP_InvalidTimes; 
	Data.SetDataStatus(status);
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }


    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    timeoffset++;
    SM.InitFindTime (CurPat, startvec, endvec, timeoffset);

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int64 Dur = 0;
    int64 Per = 0;
    int dindx = 0;
    int status = -1;
    int64 prev_per = 0; // used to handle '-' period

    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;

    SegmentVectorGroup seg_vec_group(execmode);
    EVP_NextEntryType nextEntryType = EVP_VecEntry;

    int32 num_dups = 0;
    int32 lookupIndex = 0;
    unsigned32 oldRpt = 0;

    while (NotDone && nextEntryType != EVP_Done) {
	if (SM.Done ())
	    NotDone = FALSE;
	
	int oldLoc = SM.GetLoc();
	unsigned32 oldCount = SM.GetCount();
	Dur = SM.GetDuration();
	
	Per = 0;
	unsigned64 micro = 0;
	
	switch (nextEntryType) {
	case EVP_VecEntry:
	    lookupIndex  = LU->GetLookupEntryByVec(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_IndexEntry:
	    lookupIndex  = LU->GetLookupEntryByIndex(lookupIndex , vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_Done:
	    break;
	}
	
    if (lookupIndex < 0)
        return -1;

	if (Per == 0)
	    Per = prev_per;
	
	EV_ReducedMicro rmicro(micro);
	unsigned32 rpt = 0;
	nextEntryType = LU->SimLookupEntry(SM, CurPat, micro, Per, extrefs, SendPipeline, MatchPipeline, num_dups, rpt);
	if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	    status = SM.GetStateMachineError();
	    Data.SetDataStatus(status); 
	    SetError(CurPat->GetPatternLVID(), oldLoc, status, SM.GetActiveCond());
	    break;
	}
	
	
	if (!endOfPattern && (SM.GetDuration() >= timeoffset)) {	
	        // find the number of cycles that we are into this LookupEntry, first calcuate the number
	        // of full periods we are into the lookup entry

	    // find the number of cycles into this cycle where the target cycle is found.
	    int64 extra_time = SM.GetDuration() - timeoffset;
	    int64 extra_cyc = 0;
	    int extra_vecs = 0;
	    if (extra_time > 0) {
		extra_cyc = extra_time / Per;
		extra_vecs = extra_cyc / rpt;
	    }

	    int vec_location = (num_dups > 1) ? SM.GetLoc() - extra_vecs -1 : oldLoc;
	    unsigned32 count = SM.GetCount() - extra_cyc;
	    int ncyc = (timeoffset - SM.GetDuration() + rpt*(extra_vecs+1)*Per) / Per +1;
            Dur = SM.GetDuration() - (extra_cyc+1)*Per;
	    Data.Set (count, vec_location, ncyc, rpt, Dur, Per);
	   
	    return 0;
	}
	prev_per = Per;
	
	if (SM.GetStopFound()) {
	    Data.EndedByStop = true;
	    break;
	}
	if (SM.GetPat() != CurPat) {                 /* Jumped to one of our external refs */
	    if (SM.GetPat() == NULL) {
		status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), oldLoc, status);
		break;
	    }
	    CurPat = SM.GetPat();
	    LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
	    if (LU == NULL) {
		status = EVP_MissingLookup | EVP_ErrorBit;
		Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		break;
	    }
	    LU -> ResolveRefs ();
	    extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
	    vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
	    microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
	    microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	}
    }
    
    if (status == -1) {
	Data.Set (SM.GetCount(), SM.GetLoc(), 1, 1, SM.GetDuration(), Per);
	Data.SetDataStatus(EVP_BeyondEndOfData);
    }
    return status;
}

int EV_SegmentLookup::
nvFindVec (int32 targetvec, int32 startvec, int32 endvec, EV_SegData &Data, int pid, int modulo) const
{
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	Data.SetDataStatus(status);
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    bool periodsValid = PeriodValuesValid();

    PatternLV *CurPat = GetParent ();
    int status = -1;
    if ((targetvec < 0 || targetvec >= NumVectors) && CurPat->GetPatternLVID() == pid)
	return status;

    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    int curPid = 0;
    curPid = (CurPat != NULL) ? CurPat -> GetPatternLVID () : 0;
    SM.Init (CurPat, startvec, endvec, EVP_SegLookupGetPatternCount);

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int64 Dur = 0;
    int64 Per = 0;
    int dindx = 0;
    int64 prev_per = 0; // used to handle '-' period

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;

    EVP_NextEntryType nextEntryType = EVP_VecEntry;
    int32 num_dups = 0;
    int32 lookupIndex = 0;
    unsigned32 oldRpt = 0;

    if (targetvec < startvec || targetvec > endvec)
	NotDone = false;

    while (NotDone && nextEntryType != EVP_Done) {
	if (SM.Done ())
	    NotDone = FALSE;
	int oldLoc = SM.GetLoc();
	int oldCount = SM.GetCount();
	Dur = SM.GetDuration();
	int32 oldNumDups = VecInfoCache_NumDups;      // num dups of previous record
	int32 oldStartVec = VecInfoCache_StartVec;  // start vec of previous record.

	Per = 0;
	unsigned64 micro = 0;

	switch (nextEntryType) {
	case EVP_VecEntry:
	    lookupIndex  = LU->GetLookupEntryByVec(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_IndexEntry:
	    lookupIndex  = LU->GetLookupEntryByIndex(lookupIndex , vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_Done:
	    break;
	}

    if (lookupIndex < 0)
        return -1;

	if (Per == 0)
	    Per = prev_per;

	EV_ReducedMicro rmicro(micro);
	unsigned32 rpt = 0;
	bool setDoneFlag = true;
	if (lookupIndex >= LU->GetLookupSize()) 
	    // this is the last entry in the lookup, we need to get the Vec and count and period for this entry.
	    // setting the done flag finishes the sim before we have the updated the loc, and count.
	    setDoneFlag = false;

	nextEntryType = LU->SimLookupEntry(SM, CurPat, micro, Per, extrefs, SendPipeline, MatchPipeline, num_dups, rpt, setDoneFlag);
	if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	    status = SM.GetStateMachineError();
	    Data.SetDataStatus(status); 
	    SetError(CurPat->GetPatternLVID(), oldLoc, status, SM.GetActiveCond());
	    break;
	}

	// record current period select status
	if (targetvec == oldLoc || (oldLoc > targetvec && oldNumDups > 1 && oldStartVec <= targetvec && oldStartVec + oldNumDups > targetvec) && ((pid == 0) || (pid == curPid))) {
	    
	    // this is the required vector

 	    unsigned32 extra_cycles = 0;
	    int64 extra_time = 0;
	    int32 extra_vecs = 0;
 	    if (oldLoc > targetvec && oldNumDups > 1) {
 		// need to adjust the count and Duration for the extra Vectors
		rpt = oldRpt;
		Per = prev_per;
 	        extra_vecs = (oldLoc - targetvec);
		extra_cycles = extra_vecs*rpt;
		extra_time = extra_cycles*Per;
 	    }

	    Data.Set (oldCount - extra_cycles + 1, oldLoc-extra_vecs, 1, rpt, (periodsValid) ? (Dur- extra_time) : 0, Per);

	    //	    Data.Set (SM.GetCount()-extra_cycles-rpt+1, SM.GetLoc()-extra_vecs, 1, SM.GetDuration()-extra_time,  Per);
	    return 0;
	}

	prev_per = Per;
	oldRpt = rpt;
	
	
	if (SM.GetStopFound()) {
	    Data.EndedByStop = true;
	    break;
	}
	
	if (SM.GetPat() != CurPat) {                 /* Jumped to one of our external refs */
	    if (SM.GetPat() == NULL) {
		status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), oldLoc, status);
		break;
	    }
	    CurPat = SM.GetPat();
		curPid = CurPat -> GetPatternLVID ();
	    LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
		if (LU == NULL) {
		    status = EVP_MissingLookup | EVP_ErrorBit;
		    Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		    break;
		}
		LU -> ResolveRefs ();
		extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
		vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
		microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
		microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	    }
    }

    if (status == -1) {
	Data.Set (SM.GetCount(), SM.GetLoc(), 1, 1, (periodsValid) ? Dur : 0, Per);
	Data.SetDataStatus(EVP_BeyondEndOfData);
    }

    return status;
}

int EV_SegmentLookup::
nvFindCycle (unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_SegData &Data, int modulo) const
{
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	Data.SetDataStatus(status);
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }


    int status = -1;
    if (cycleoffset == 0)
	return status;

    bool periodsValid = PeriodValuesValid();


    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.InitFindCycle (CurPat, startvec, endvec, cycleoffset);

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int64 Dur = 0;
    int64 Per = 0;
    int dindx = 0;
    int64 prev_per = 0; // used to handle '-' period

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    EVP_NextEntryType nextEntryType = EVP_VecEntry;
    int32 num_dups = 0;
    int32 lookupIndex = 0;
    unsigned32 oldRpt = 0;

    while (NotDone && nextEntryType != EVP_Done) {
	if (SM.Done ())
	    NotDone = FALSE;

	int oldLoc = SM.GetLoc();
	unsigned32 oldCount = SM.GetCount();
	Dur = SM.GetDuration();
	
	Per = 0;
	unsigned64 micro = 0;
	
	switch (nextEntryType) {
	case EVP_VecEntry:
	    lookupIndex  = LU->GetLookupEntryByVec(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_IndexEntry:
	    lookupIndex  = LU->GetLookupEntryByIndex(lookupIndex , vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
	    break;
	case EVP_Done:
	    break;
	}
	
    if (lookupIndex < 0)
        return -1;
        
	if (Per == 0)
	    Per = prev_per;
	
	EV_ReducedMicro rmicro(micro);
	unsigned32 rpt = 0;
	nextEntryType = LU->SimLookupEntry(SM, CurPat, micro, Per, extrefs, SendPipeline, MatchPipeline, num_dups, rpt);
	if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	    status = SM.GetStateMachineError();
	    Data.SetDataStatus(status); 
	    SetError(CurPat->GetPatternLVID(), oldLoc, status, SM.GetActiveCond());
	    break;
	}
	    
	    
	// record current period select status
	if (SM.GetCount() >= cycleoffset) {
	    
	    // find the number of cycles into this cycle where the target cycle is found.
	    unsigned32 extra_cyc = SM.GetCount() - cycleoffset;
	    int64 extra_time = 0;
	    int extra_vecs = 0;
	    if (extra_cyc > 0) {
		extra_vecs = extra_cyc / rpt;
		extra_time = (extra_cyc)*Per;
	    }
	    
	    int vec_location = (num_dups > 1) ? SM.GetLoc() - extra_vecs-1 : oldLoc;
	    int ncyc = cycleoffset -  SM.GetCount() + rpt*(extra_vecs+1);
            Dur = SM.GetDuration() - extra_time - Per;
	    Data.Set (cycleoffset, vec_location, ncyc, rpt, (periodsValid) ? Dur: 0, Per);
	    if (SM.GetScanCycle() == 1) {
		Data.SetScan();
		Data.SetScanRegister(SM.GetScanRegister());
	    }
	    return 0;
	}
	
	// record current period select status
	prev_per = Per;
	
	if (SM.GetStopFound()) {
	    Data.EndedByStop = true;
	    break;
	}
	if (SM.GetPat() != CurPat) {                 /* Jumped to one of our external refs */
	    if (SM.GetPat() == NULL) {
		status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), oldLoc, status);
		break;
	    }
	    CurPat = SM.GetPat();
	    LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
	    if (LU == NULL) {
		status = EVP_MissingLookup | EVP_ErrorBit;
		Data.SetDataStatus(status); 
		SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		break;
	    }
	    LU -> ResolveRefs ();
	    extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
	    vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
	    microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
	    microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	}
    }

    if (status == -1) {
	Data.Set (SM.GetCount(), SM.GetLoc(), 1, 1, (periodsValid) ? SM.GetDuration() : 0, Per);
	Data.SetDataStatus(EVP_BeyondEndOfData);
    }

    return status;
}

int EV_SegmentLookup::
nvCycleCallback (unsigned32 cycleoffset, int32 startvec, int32 endvec, EV_CycleCallback callback, int modulo) const
{
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
        int status = EVP_UserReset | EVP_ErrorBit;
        SetError(GetParent()->GetPatternLVID(), 0, status);
        return (status);
    }

    int status = 0;
    if (cycleoffset == 0)
        return -1;

    bool periodsValid = PeriodValuesValid();

    ResolveRefs ();
    if (startvec < 0)
        startvec = 0;
    if (endvec < 0)
        endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.InitFindCycle (CurPat, startvec, endvec, cycleoffset);

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    int64 Dur = 0;
    int64 Per = 0;
    int dindx = 0;
    int64 prev_per = 0; // used to handle '-' period

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    EVP_NextEntryType nextEntryType = EVP_VecEntry;
    int32 num_dups = 0;
    int32 lookupIndex = 0;
    unsigned32 oldRpt = 0;
    unsigned32 cycle_match = cycleoffset;
    int terminate_stat = 0, oldLoc;
    unsigned32 rpt = 0;

    while (NotDone && nextEntryType != EVP_Done) {
        if (SM.Done ())
            NotDone = FALSE;

        oldLoc = SM.GetLoc();
        unsigned32 oldCount = SM.GetCount();
        Dur = SM.GetDuration();
        
        Per = 0;
        unsigned64 micro = 0;
        
        switch (nextEntryType) {
        case EVP_VecEntry:
            lookupIndex  = LU->GetLookupEntryByVec(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
            break;
        case EVP_IndexEntry:
            lookupIndex  = LU->GetLookupEntryByIndex(lookupIndex , vecid_info, microid_vecid_pairs, microids, Per, micro, num_dups);
            break;
        case EVP_Done:
            break;
        }
        
        if (lookupIndex < 0)
            return -1;
        
        if (Per == 0)
            Per = prev_per;
        
        EV_ReducedMicro rmicro(micro);
        nextEntryType = LU->SimLookupEntry(SM, CurPat, micro, Per, extrefs, SendPipeline, MatchPipeline, num_dups, rpt);
        if (nextEntryType == EVP_StateMachineError) {   /* Can't handle the service on this pattern */
            status = rpt;
            SetError(CurPat->GetPatternLVID(), oldLoc, status, SM.GetActiveCond());
            break;
        }
        
        while (SM.GetCount() >= cycle_match) {              // multiple callbacks can come from the same cycle
            
            EV_SegData Data;
            
            // find the number of cycles into this cycle where the target cycle is found.
            unsigned32 extra_cyc = SM.GetCount() - cycle_match;
            int64 extra_time = 0;
            int extra_vecs = 0;
            if (extra_cyc > 0) {
                extra_vecs = extra_cyc / rpt;
                extra_time = (extra_cyc)*Per;
            }
            
            int vec_location = (num_dups > 1) ? SM.GetLoc() - extra_vecs-1 : oldLoc;
            int ncyc = cycle_match -  SM.GetCount() + rpt*(extra_vecs+1);
            Dur = SM.GetDuration() - extra_time - Per;
            Data.Set (cycle_match, vec_location, ncyc, rpt, (periodsValid) ? Dur : 0, Per);
            if (SM.GetScanCycle() == 1) {
                Data.SetScan();
                Data.SetScanRegister(SM.GetScanRegister());
            }
            
            Data.Pid = CurPat->GetPatternLVID();
            cycle_match = callback(cycle_match, Data);
            if (cycle_match == 0) {
                NotDone = FALSE;
                terminate_stat |= 1;
                break;
            }
        }
        
        // record current period select status
        prev_per = Per;
        
        if (SM.GetStopFound()) {
            terminate_stat |= 2;
            break;
        }
        if (SM.GetPat() != CurPat) {                 /* Jumped to one of our external refs */
            if (SM.GetPat() == NULL) {
                status = EVP_CpmBadExternalJump | EVP_ErrorBit;
                SetError(CurPat->GetPatternLVID(), oldLoc, status);
                break;
            }
            CurPat = SM.GetPat();
            LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
            if (LU == NULL) {
                status = EVP_MissingLookup | EVP_ErrorBit;
                SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
                break;
            }
            LU -> ResolveRefs ();
            extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
            vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
            microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
            microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
        }
    }
    return status;
}

//-------------------------------------------------------------------------------------
// Returns the latest valid vectorid and count or that vector
//-------------------------------------------------------------------------------------
int EV_SegmentLookup::
nvFindLatestValidPeriod (unsigned32 cycleoffset, int32 startvec, int32 endvec, PatternLV** latest_patlv, int& latest_valid_count, int& latest_valid_vectorid, int modulo) const
{
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    int status = 0;
    if (cycleoffset == 0)
	return -1;

    bool periodsValid = PeriodValuesValid();
    if (periodsValid == false) {
        int status = EVP_ErrorBit | EVP_InvalidTimes; 
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.Init (CurPat, startvec, endvec);

    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    boolean NotDone = TRUE;
    //int64 Dur = 0;
    int dindx = 0;
    latest_valid_count = -1;
    latest_valid_vectorid = -1;
    *latest_patlv = NULL;
    PatternLV* recent_patlv = NULL;

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    SegmentVectorGroup seg_vec_group(execmode);
    EVP_NextEntryType nextEntryType = EVP_VecEntry;

    while (NotDone) {
	if (SM.Done ())
	    NotDone = FALSE;
	int oldLoc = SM.GetLoc();
	int32 vid = 0;
	int64 Per = 0;
	unsigned64 micro = 0;
	int micro_index = -1;
	LU->GetVecInfo(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, vid, Per, micro, micro_index);
	recent_patlv = CurPat;

	seg_vec_group.AddVector(vid, Per, micro, micro_index);
	if (seg_vec_group.VectorGroupFull()) {

	    micro = seg_vec_group.GetMicroId();
	    int64 period = seg_vec_group.GetPeriod();
	    EV_ReducedMicro rmicro(micro);
	    unsigned32 rpt = 0;
	    nextEntryType = SM.ProcessMicro (rmicro, extrefs, SendPipeline, MatchPipeline, period, rpt);
	    if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	        status = SM.GetStateMachineError();
		SetError(CurPat->GetPatternLVID(), oldLoc, status, SM.GetActiveCond());
		break;
	    }
	    
	    /*
	      if (NotDone == FALSE && rpt > 1) {
	      SM.GetCount() -= (rpt - 1); // adjust count because only one will be executed
	      rpt = 1;   // we are at the last vector, set repeat to 1
	      }
	    */
	    
	    // record current period select status
	    
	    
	    if (SM.GetCount() >= cycleoffset) {
	        // requested cycle in this range
	        int ncyc = cycleoffset - SM.GetCount() + rpt;
		int tcyc = ncyc - 1;
		
		// found the correct cycle
		if (Per > 0) {
		    latest_valid_count = cycleoffset;
		    latest_valid_vectorid = vid;
		    *latest_patlv = recent_patlv;
		}
		return 0;
	    }

	    
	    // record current period select status
	    /*Dur =*/ SM.GetDuration();
	    if (Per > 0) {
	        latest_valid_count = SM.GetCount();
		latest_valid_vectorid = vid;
		*latest_patlv = recent_patlv;
	    }
	    
	    
	    if (SM.GetStopFound())
	        break;
	    if (SM.GetPat() != CurPat) {                 /* Jumped to one of our external refs */
	        if (SM.GetPat() == NULL) {
		  status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		  SetError(CurPat->GetPatternLVID(), oldLoc, status);
		  break;
		}
		CurPat = SM.GetPat();
		LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
		if (LU == NULL) {
		    status = EVP_MissingLookup | EVP_ErrorBit;
		    SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		    break;
		}
		LU -> ResolveRefs ();
		extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
		vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
		microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
		microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	    }

	    seg_vec_group.Clear();
	}
	else
	  SM.IncLoc();

    }

    return status;
}


 






int32 EV_SegmentLookup::
nvGetFlatVectorData (int32 startvec, int32 endvec, int32 start_count, int32 end_count,
	EV_SegVMap& VectorMap, int modulo) const
{
    if (tr_sp -> reset_flag != EVs_RUN_MODE) {
	int status = EVP_UserReset | EVP_ErrorBit;
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    if (start_count < 1 || end_count < start_count)
	return -1;

    bool periodsValid = PeriodValuesValid();
    if (periodsValid == false) {
        int status = EVP_ErrorBit | EVP_InvalidTimes; 
	SetError(GetParent()->GetPatternLVID(), 0, status);
	return (status);
    }

    // retrieve working arrays to be filled in.
    PatternLV** pat_data = VectorMap.GetPatDataArray();
    int* vector_offset = VectorMap.VectorOffset.GetArray();
    int64* period_data = (int64*)VectorMap.PeriodData.GetArray();
    int* vector_id = VectorMap.VectorId.GetArray();
    int* inhibited_count = VectorMap.InhibitedCount.GetArray();
    int* inhibit_on = VectorMap.InhibitOn.GetArray();
    int* repeat_num = VectorMap.RepeatNum.GetArray();
    unsigned int* per_cycle_flags = &(VectorMap.m_perCycleFlags.front());


    ResolveRefs ();
    if (startvec < 0)
	startvec = 0;
    if (endvec < 0)
	endvec = NumVectors - 1;
    EV_GenericStateMachine SM;
    PatternLV *CurPat = GetParent ();
    SM.Init (CurPat, startvec, endvec);

    int ccnt = 0;
    int num_cycle = 0;
    int64 prev_per = 0; // used to handle '-' period
    EV_SegVecIdInfo *vecid_info = (EV_SegVecIdInfo *) VecIdInfo.GetArray ();
    EV_SegGenericExtRefs *extrefs = (EV_SegGenericExtRefs *)ExtRefs.GetArray ();
    EV_SegmentLookup *LU = (EV_SegmentLookup *)this;
    EV_SegVecIdMicroId *microid_vecid_pairs = (EV_SegVecIdMicroId *) VecInfo.GetArray ();
    EV_ReducedMicro* microids = (EV_ReducedMicro*)VecMicroIdInfo.GetArray();

    int segmentid = CurPat->GetSegmentId();
    EVO_TIPattern* tipat = CurPat->GetParentObj();
    int SendPipeline = tipat->GetSystemSendPipeline();
    int MatchPipeline = tipat->GetSystemMatchPipeline();

    int segment_index = tipat->GetSegmentIndex(segmentid);
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    SegmentVectorGroup seg_vec_group(execmode);
    EVP_NextEntryType nextEntryType = EVP_VecEntry;

    boolean NotDone = TRUE;
    while (NotDone) {
	if (SM.Done ())
	    NotDone = FALSE;
	int group_start_loc = SM.GetLoc();
	int group_start_cyc = SM.GetCount();
	int status;

	int32 vid = 0;
	int64 Per = 0;
	unsigned64 micro = 0;
	int micro_index = -1;
	LU->GetVecInfo(SM.GetLoc(), vecid_info, microid_vecid_pairs, microids, vid, Per, micro, micro_index);

	seg_vec_group.AddVector(vid, Per, micro, micro_index);
	if (seg_vec_group.VectorGroupFull()) {

            boolean inhibitOn = SM.GetInhibitOn();
	    micro = seg_vec_group.GetMicroId();
	    int64 period = seg_vec_group.GetPeriod();
	    EV_ReducedMicro rmicro(micro);
	    unsigned32 rpt = 0;
	    nextEntryType = SM.ProcessMicro (rmicro, extrefs, SendPipeline, MatchPipeline, period, rpt);
	    if (nextEntryType == EVP_StateMachineError) {  	/* Can't handle the service on this pattern */
	        status = SM.GetStateMachineError();
		SetError(CurPat->GetPatternLVID(), group_start_loc, status, SM.GetActiveCond());
		return status;
	    }
	    
            int inhibitCount = SM.GetInhibitedCount();
	    /*
	      if (NotDone == FALSE && rpt > 1) {
	      SM.GetCount() -= (rpt - 1); // adjust count because only one will be executed
	      rpt = 1;   // we are at the last vector, set repeat to 1
	      }
	    */
	    
	    // record current period select status
	    if (SM.GetCount() >= start_count) {
    	        int internal_group_cycles = 1; 
	        for (int icnt = 1; icnt <= rpt && (ccnt <= (end_count - start_count)); icnt++) {
		    int vec_loc = 0;
		    int vector_group_size = seg_vec_group.GetVectorGroupSize();
		    for (int vgindex = 0; vgindex < vector_group_size; vgindex++) {
		        if (vgindex == 0)
			    vec_loc = group_start_loc-vector_group_size+1;
		      
			int32 internal_vid = seg_vec_group.GetVectorId(vgindex);
			int64 internal_per = seg_vec_group.GetPeriod(vgindex);
			if (internal_per == 0)
			    internal_per = prev_per;
		  
			if (((group_start_cyc + internal_group_cycles) >= start_count) && ((group_start_cyc +internal_group_cycles) <= end_count)) {
			    pat_data[ccnt] = CurPat;
			    vector_offset[ccnt] = vec_loc;
			    period_data[ccnt] = internal_per;
			    vector_id[ccnt] =  internal_vid;
                            inhibited_count[ccnt] = inhibitCount;
                            inhibit_on[ccnt] = inhibitOn;
			    repeat_num[ccnt] = icnt;
                if (SM.GetInhibitedFails())
                    per_cycle_flags[ccnt] |= EV_SegVMap::FailsInhibitedCycleFlag;
                
                ccnt++; 
                            if (inhibitOn == TRUE)
                                inhibitCount++;
			    prev_per = internal_per;
			}
			vec_loc++;
			internal_group_cycles++;
		    }
		}
	    }

	    if ((start_count + ccnt) > end_count) break;  // all cycles have been retrieved
	    
	    if (SM.GetPat() != CurPat) {			/* Jumped to one of our external refs */
	        if (SM.GetPat() == NULL) {
		    status = EVP_CpmBadExternalJump | EVP_ErrorBit;
		    SetError(CurPat->GetPatternLVID(), group_start_loc, status);
		    return status;
		}
		CurPat = SM.GetPat();
		LU = (EV_SegmentLookup *) CurPat -> GetSegmentLookup(TRUE);
		if (LU == NULL) {
		    status = EVP_MissingLookup | EVP_ErrorBit;
		    SetError(CurPat->GetPatternLVID(), SM.GetLoc(), status);
		    return status;
		}
		LU -> ResolveRefs ();
		extrefs = (EV_SegGenericExtRefs *) LU->ExtRefs.GetArray ();
		vecid_info = (EV_SegVecIdInfo *) LU->VecIdInfo.GetArray ();
		microid_vecid_pairs = (EV_SegVecIdMicroId *) LU->VecInfo.GetArray ();
		microids = (EV_ReducedMicro*)LU->VecMicroIdInfo.GetArray();
	    }

	    seg_vec_group.Clear();
	}
	else
	  SM.IncLoc();

    }
    num_cycle = ccnt;
    return num_cycle;
}

int32 EV_SegmentLookup::
nvGetErrorData (EV_SegErrorData &ErrData) const
{
    ErrData.Pid = ErrorPid;
    ErrData.Offset = ErrorOffset;
    ErrData.DataStatus = (EVP_VSegStatus_t) ErrorDataStatus;
    ErrData.IgenCond = ErrorActiveCond;

    return 0;
}

extern void evT_PrintValidatePatternsHeader (int &DisplayValidatePatternsHeader, FILE* fp, unsigned int indent);	// defined in <TESTER>_TimingValidate.cxx




#endif // !defined (STAND_ALONE)












// *****************************************************************************************
//      EV_SegmentLookupData
//	Class to read and write a EV_SegmentLookup object via the flex file
// *****************************************************************************************


  //------------------------------------------------------------------
// Constructor used to Write the EV_SegmentLookup object to the file
// from the stand alone compiler.
//------------------------------------------------------------------
EV_SegmentLookupData::
EV_SegmentLookupData(const EV_SegmentLookup* seglookup):
  EVf_Section(EVf_SegmentLookup_ID),
  SegmentLookup((EV_SegmentLookup*)seglookup),
  LtoGVectorId(NULL)
{
}

  //------------------------------------------------------------------
// Constructor used to Write the EV_SegmentLookup object to the file
// from the envision process. (write local vectorids to the file)
//------------------------------------------------------------------
EV_SegmentLookupData::
EV_SegmentLookupData(const EV_SegmentLookup* seglookup, 
		     const IntArray* vectorid_local_to_global):
  EVf_Section(EVf_SegmentLookup_ID),
  SegmentLookup((EV_SegmentLookup*)seglookup),
  LtoGVectorId((IntArray*)vectorid_local_to_global)
  
{
}
  
  
  //------------------------------------------------------------------
// Constructor used to Read the EV_SegmentLookup object from the file
// (read global vectorids into the object).
//------------------------------------------------------------------
EV_SegmentLookupData::
EV_SegmentLookupData(EV_SegmentLookup* seglookup,		       
		     const IntArray* vectorid_local_to_global):
  EVf_Section(EVf_SegmentLookup_ID),
  SegmentLookup(seglookup),
  LtoGVectorId((IntArray*)vectorid_local_to_global)
  
{
}

//------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------
EV_SegmentLookupData::
~EV_SegmentLookupData()
  
{
}
  
//------------------------------------------------------------------
// Read the EV_SegmentLookup object from the file
//------------------------------------------------------------------

static const int evS_CPM_MagicNum = 0x56781234;

int EV_SegmentLookupData::
FlexRead()
{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header
  if (EVf_Section::GetValue1() == 0) return -1;         // do not support the old file format for segment lookup

  {
       EV_SegmentLookup *Ptr = (EV_SegmentLookup *)SegmentLookup;
       int array_size = 0;
       int num_elements = 0;
       EV_SegInfoConfig config = EV_SegNotCompiled;

       // Read the Lookup Data member from the file
       bytes_read += FLReadInt32(array_size);     // read size of the lookup array in bytes
       bytes_read += FLReadInt32(num_elements);   // read the number of elments in the array
       bytes_read += FLReadInt32((int32&)config);         // read the config of the lookup array
       if (array_size == 0)  // no data - exit
	   return bytes_read;

       Ptr->Lookup.PreSize((array_size-1)/sizeof(int));
       int* data = Ptr->Lookup.GetArray();


       Ptr->Lookup.LookupSize = num_elements;
       Ptr->Lookup.LConfig = config;

      switch (config) {
      case EV_SegSmallCompile: 
	// array contains int8s
	bytes_read += FLReadInt8Array((int8*)data, array_size);              // read the contents 
	break;
      case EV_SegMediumCompile: 
	// array contains int16s
	bytes_read += FLReadInt16Array((int16*)data, num_elements);             // read the contents 
	break;
      case EV_SegLargeCompile: 
	// array contains int32s
	bytes_read += FLReadInt32Array(data, num_elements);             // read the contents 
	break;
      }


      // Read the VecInfo data member from the file
  
       bytes_read += FLReadInt32(array_size);      // read size of the VecInfo array in bytes

       Ptr->NumMicroIdVecIdPairs  = array_size / sizeof (EV_SegVecIdMicroId);
       Ptr->VecInfo.PreSize((array_size-1)/sizeof(int));
       EV_SegVecIdMicroId* vecinfo = (EV_SegVecIdMicroId*)Ptr->VecInfo.GetArray();
       
       for (int index = 0; index < Ptr->NumMicroIdVecIdPairs; index++)
	 {
	   bytes_read += FLReadInt32((int32&)vecinfo[index].Word); // read the contents 
	 }
       
       // Read the VecIdInfo data member from the file.
       int num_vectorids = 0;
       bytes_read += FLReadInt32(num_vectorids);   // read the number of vectorids
       Ptr->VecIdInfo.PreSize(num_vectorids*sizeof (EV_SegVecIdInfo));
       Ptr->NumVectorIds = num_vectorids;

       EV_SegVecIdInfo* vecid_info = (EV_SegVecIdInfo*)Ptr->VecIdInfo.GetArray();
       int* ltog_vectorids = LtoGVectorId->GetArray();
       int index = 0;
       for (index = 0; index < num_vectorids; index++)
         {
           int lvectorid = 0;
	   int vectorid;
           bytes_read += FLReadInt32(lvectorid);  // read local vectorid
	   vectorid = ltog_vectorids[lvectorid];
           vecid_info[index].VectorId = vectorid;
         }


       // Read the VecMicroIdInfo data member from the file.
       int num_microids = 0;
       bytes_read += FLReadInt32(num_microids);   // read the number of microids
       Ptr->VecMicroIdInfo.PreSize(num_microids*sizeof (EV_ReducedMicro));
       Ptr->NumMicroIds = num_microids;

       EV_ReducedMicro* microids = (EV_ReducedMicro*)Ptr->VecMicroIdInfo.GetArray();
       for (index = 0; index < num_microids; index++)
         {
	   int32 inst;
	   int32 data;
           bytes_read += FLReadInt32(inst);  // read local micro inst  instruction
	   microids[index].ts_micro.ts_micro = inst;
           bytes_read += FLReadInt32(data);  // read local micro inst data
	   microids[index].ts_micro.data = data;
	   
	   microids[index].micro.ResData = 0;
         }


       // read remaining data members of EV_GenericegmentLookup
       bytes_read += FLReadInt32((int32&)Ptr->NumVectors);
  }



  return bytes_read;
}
  
//------------------------------------------------------------------
// Write the EV_SegmentLookup object to the file
//------------------------------------------------------------------
int EV_SegmentLookupData::
FlexWrite()

{
  int bytes_written = 0;
  SetValue1(1);                                                 // new format for segment lookup.
  EVf_Section::FlexWrite();					// write the section header

    {
      EV_SegmentLookup *Ptr = (EV_SegmentLookup *)SegmentLookup;
      // Write the Lookup Data member to the file
      int array_size = Ptr->Lookup.GetByteSize() - sizeof (EV_SegLookupArray);
      int num_elements = Ptr->Lookup.GetSize();
      EV_SegInfoConfig config = Ptr->Lookup.GetConfig(); 
      int* data = Ptr->Lookup.GetArray();
      
      bytes_written += FLWriteInt32(array_size);     // write size of the lookup array in bytes
      bytes_written += FLWriteInt32(num_elements);   // write the number of elements
      bytes_written += FLWriteInt32 (config);         // write the config for the lookup array
      if (array_size == 0)  // no data - exit
	  return bytes_written;

      switch (config) {
      case EV_SegSmallCompile: 
	// array contains int8s
	bytes_written += FLWriteInt8Array((int8*) data, num_elements);             // write the contents 
	break;
      case EV_SegMediumCompile: 
	// array contains int16s
	bytes_written += FLWriteInt16Array((int16*) data, num_elements);             // write the contents 
	break;
      case EV_SegLargeCompile: 
	// array contains int32s
	bytes_written += FLWriteInt32Array( data, num_elements);             // write the contents 
	break;
      }


      // write the VecInfo data member to the file.
      array_size = Ptr->NumMicroIdVecIdPairs* sizeof (EV_SegVecIdMicroId);
      EV_SegVecIdMicroId* vecinfo = (EV_SegVecIdMicroId*)Ptr->VecInfo.GetArray();
  
      bytes_written += FLWriteInt32(array_size);     // write size of the VecInfo array in bytes
      for (int index = 0; index < Ptr->NumMicroIdVecIdPairs; index++)
	{
	  bytes_written += FLWriteInt32(vecinfo[index].Word);             // write the contents 
	}


      // write the VecIdInfo data member to the file.
      int num_vectorids = Ptr->NumVectorIds;
      EV_SegVecIdInfo* vecid_info = (EV_SegVecIdInfo*)Ptr->VecIdInfo.GetArray();
  
      bytes_written += FLWriteInt32(num_vectorids);            // write the number of vectorids
      int index = 0;
      for (index = 0; index < num_vectorids; index++)
        {
          int vectorid = vecid_info[index].VectorId;
          int lvectorid  = vectorid;
          if (LtoGVectorId != NULL)
            {
              lvectorid = LtoGVectorId->FindValue(vectorid);
            }

          bytes_written += FLWriteInt32(lvectorid);                     // write local vectorid
        }

 

      // write the VecMicroIdInfo data member to the file.
      int num_microids = Ptr->NumMicroIds;
      EV_ReducedMicro* microids = (EV_ReducedMicro*)Ptr->VecMicroIdInfo.GetArray();
  
      bytes_written += FLWriteInt32(num_microids);            // write the number of microids
      index = 0;
      for (index = 0; index < num_microids; index++)
        {
          bytes_written += FLWriteInt32(microids[index].ts_micro.ts_micro);                     
          bytes_written += FLWriteInt32(microids[index].ts_micro.data);                    
        }


      // write remaining data members of EV_GenericegmentLookup
      bytes_written += FLWriteInt32 (Ptr->NumVectors);

    }


  return bytes_written;
}

void EV_SegmentLookupData::
DebugDump(FILE *, unsigned int) const
{
}

const char* EV_SegmentLookupData::Id() const
{
  return "EV_SegmentLookupData";
}










