/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1991. All rights reserved.

	Module:  EV_VSegData.cxx
	TASKDIR: 4gl/class/pattern_exec

	Created: Mark Deome 9-16-91

	Purpose: This file has the class functions for the EV_VSegData

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
          04-07-97    -RST-  - Added AutoProfiler.
          04-28-1997  -HFZ-  - Added GetAGenPhysicalAddr member function.  This 
                               function is used for reporting auto generated 
                               pattern load addresses.

 ***************************************************************************/

#include "PatternExec.hxx"
#include "string.h"
#include "UTL_CommonPatExec.h"
#include <TestProg_Stage3.hxx>

/* ***************************************************************************** */

EVe_TestPatternsResult::
EVe_TestPatternsResult () :
    num_ms_result_records (0)
{
}

EVP_TValInfoArray::
EVP_TValInfoArray () : Arr (BASE_SHMINFO,0, 32, 0, 32), Usage (BASE_SHMINFO,0, 32)
{
}

EVP_TValInfoArray::
EVP_TValInfoArray (const EVP_TValInfoArray &other) : Arr (other.Arr), Usage (other.Usage)
{
}

EVP_TValInfoArray::
~EVP_TValInfoArray ()
{
}

EVP_TValInfoArray &EVP_TValInfoArray::
operator = (const EVP_TValInfoArray &other)
{
    Arr = other.Arr;
    Usage = other.Usage;
    return *this;
}

//-------------------------------------------------------------------------------------
// Constructor for EV_VSegData struct.
//-------------------------------------------------------------------------------------
EV_VSegData::
EV_VSegData()
{
    Init();
}

EV_VSegData::
EV_VSegData(const UTLDigitalSlice& digSlice)
{
    Init();
    m_digSlice = digSlice;
}

EV_VSegData::
EV_VSegData(const UTLDigitalSlice& digSlice, const EV_SegData &local_data)
{
    Init();
    m_digSlice = digSlice;
    Set(local_data);
}

EV_VSegData::
~EV_VSegData()
{
}

EV_VSegData &EV_VSegData::
operator = (const EV_VSegData &other)
{
    m_digSlice = other.m_digSlice;
    Pid = other.Pid;
    Offset = other.Offset;
    Count = other.Count;
    dataRatioIndex = other.dataRatioIndex;
    RptNum = other.RptNum;
    TotalRpt = other.TotalRpt;
    StartTic = other.StartTic;
    VectorId = other.VectorId;
    PeriodTic = other.PeriodTic;
    DataStatus = other.DataStatus;
    ScanRegister = other.ScanRegister;
    return *this;
}

//-------------------------------------------------------------------------------------
// Initialize the contents of the EV_VSegData struct.
//-------------------------------------------------------------------------------------
void EV_VSegData::
Init ()
{
    m_digSlice = UTLDigitalSlice();
    Pid = 0;
    Offset = 0;
    Count = 0;
    dataRatioIndex = 0;
    RptNum = 0;
    TotalRpt = 0;
    StartTic = 0;
    VectorId = 0;
    PeriodTic = 0;
    DataStatus = EVP_NoData; 
    ScanRegister = -1;
}

void EV_VSegData::
SetDigitalSlice (const UTLDigitalSlice& digSlice)
{
    Init();
    m_digSlice = digSlice;
}


//-------------------------------------------------------------------------------------
// Add the counts in the EV_VSegData struct.
//-------------------------------------------------------------------------------------
void EV_VSegData::
AddCount (unsigned32 counts)
{
    dataRatioIndex = (dataRatioIndex + counts) % m_digSlice.GetDataRatio();
    Count += counts;
}

//-------------------------------------------------------------------------------------
// Add the time in the EV_VSegData struct.
//-------------------------------------------------------------------------------------
void EV_VSegData::
AddStartTic (int64 start)
{
    StartTic += start;
}

//-------------------------------------------------------------------------------------
// Set the contents of the EV_VSegData struct.
//-------------------------------------------------------------------------------------
void EV_VSegData::
Set (unsigned32 cnt, int32 pid, int32 off, int32 rpt, int32 trpt, int64 start, int64 per)
{
    Count = cnt;
    Pid = pid;
    Offset = off;
    RptNum = rpt;
    TotalRpt = trpt;
    StartTic = start;
    PeriodTic = per;
    DataStatus = (EVP_VSegStatus_t)(DataStatus | EVP_SegDataValid);
}

//-------------------------------------------------------------------------------------
// Set the contents of the EV_VSegData struct from an EV_SegData struct. In the process
// convert to the local data ratio
//-------------------------------------------------------------------------------------
void EV_VSegData::
Set (const EV_SegData &local_data)
{
    int dataRatio = m_digSlice.GetDataRatio();
    Count = local_data.Count * dataRatio - dataRatio + 1; // first count of the 
    Pid = local_data.Pid;                                 // vector in the new data ratio
    Offset = local_data.Offset * dataRatio;
    RptNum = local_data.RptNum;
    TotalRpt = local_data.TotalRpt;
    StartTic = local_data.StartTime;
    PeriodTic = local_data.Period / dataRatio;
    VectorId = local_data.VectorId;
    DataStatus = (EVP_VSegStatus_t)local_data.DataStatus;
    if (local_data.Scan == 1)
    {
        DataStatus = (EVP_VSegStatus_t)(DataStatus | EVP_SegDataScan);
        ScanRegister = local_data.ScanRegister;
    }
    DataStatus = (EVP_VSegStatus_t)(DataStatus | EVP_SegDataValid);
}

//
// When we convert from wft cycles (which the segment lookup operates on) to the pin cycles
// there will be extra pin cycles. This function adds in the additional cycles.
void EV_VSegData::
SetRemainderCycles (int rem_cycles)
{
    dataRatioIndex = rem_cycles;
    Count += rem_cycles;
    Offset += rem_cycles;
    StartTic += (rem_cycles * PeriodTic);
}

//
// When we convert from wft cycles (which the segment lookup operates on) to the pin cycles
// there will be extra pin cycles. This function adds in the additional cycles.
// round_up is used when the time designates the end of a capture.
void EV_VSegData::
SetRemainderTime (int64 rem_time)
{    
    //
    // the remainder is the number of pin cycles into the wft cycle we are, based on the
    // requested time offset (if provided)
    int dataRatio = m_digSlice.GetDataRatio();
    int rem_cycles = rem_time / PeriodTic;
    rem_cycles = std::min(rem_cycles, dataRatio-1); // don't allow this to place us into the next vector
    SetRemainderCycles (rem_cycles);
}

int EV_VSegData::
GetDataRatioIndex()
{
    return dataRatioIndex;
}

void EV_VSegData::
SetError (int32 pid, int32 status)
{
    DataStatus = (EVP_VSegStatus_t) (DataStatus | status);
}

//-------------------------------------------------------------------------------------
// vector offset into the pattern in WFT terms (divided by dataRatio)
//-------------------------------------------------------------------------------------
int EV_VSegData::
GetWFTVectorOffset() const 
{
    return Offset / m_digSlice.GetDataRatio();
}

//-------------------------------------------------------------------------------------
// Get the Count for current segment
//-------------------------------------------------------------------------------------
unsigned32 EV_VSegData::
GetCount () const
{
    return (Count);
}

unsigned32 EV_VSegData::
GetWFTCount() const // count in wft terms (divided by dataRatio)
{
    return (Count > 0) ? ((Count-1) / m_digSlice.GetDataRatio() + 1) : 0; // count is 1-based
}

//
// period in WFT terms (times dataRatio)
int64 EV_VSegData::
GetWFTPeriod() const     
{
    return (PeriodTic * m_digSlice.GetDataRatio());
}
//-------------------------------------------------------------------------------------
// Get the StartTime for current segment
//-------------------------------------------------------------------------------------
double EV_VSegData::
GetStartTime () const
{
    return EV_CURTP->Stage3()->TicksToTime(StartTic);
}

int64 EV_VSegData::
GetStartTic () const
{
    return (StartTic);
}

int64 EV_VSegData::
GetEndTic () const
{
    return (StartTic + PeriodTic - 1);
}


const char *ev_GetSegmentLookupErrorString (const EV_SegErrorData &ErrorData);

std::string EV_VSegData::
GetErrorString() const
{
    EV_SegErrorData errData;
    errData.DataStatus = DataStatus;
    errData.Pid = Pid;
    errData.Offset = Count;

    return ev_GetSegmentLookupErrorString (errData);
}
//-------------------------------------------------------------------------------------
// Constructor for EV_VSegVectorMap struct.
//-------------------------------------------------------------------------------------
EV_VSegVectorMap::
EV_VSegVectorMap():
  NumCycles(0),
  PatData(BASE_SHMINFO,0, 1),
  VectorOffset(BASE_SHMINFO,-1, 1),
  PeriodData(BASE_SHMINFO,-1, 1),
  CycleCount(BASE_SHMINFO,0, 1),
  CycleTime(BASE_SHMINFO,-1, 1),
  RepeatNum(BASE_SHMINFO,-1, 1),
  DataStatus(EVP_NoData),
  InhibitedCount(BASE_SHMINFO,0, 1),
  DataRatioCount(BASE_SHMINFO,-1, 1),
  m_perCycleFlags(),
  LastDefinedVectorId(-1),
  LastDefinedCycleCount(-1)
{
}

EV_VSegVectorMap::
EV_VSegVectorMap(const EV_VSegVectorMap &other):
  m_digSlice(other.m_digSlice),
  NumCycles(other.NumCycles),
  PatData(other.PatData),
  VectorOffset(other.VectorOffset),
  PeriodData(other.PeriodData),
  CycleCount(other.CycleCount),
  CycleTime(other.CycleTime),
  RepeatNum(other.RepeatNum),
  DataStatus(other.DataStatus),
  InhibitedCount(other.InhibitedCount),
  DataRatioCount(other.DataRatioCount),
  m_perCycleFlags(other.m_perCycleFlags),
  LastDefinedVectorId(other.LastDefinedVectorId),
  LastDefinedCycleCount(other.LastDefinedCycleCount)
{
}


//-------------------------------------------------------------------------------------
// Destructor for EV_VSegVectorMap struct.
//-------------------------------------------------------------------------------------
EV_VSegVectorMap::
~EV_VSegVectorMap()
{
}

EV_VSegVectorMap &EV_VSegVectorMap::
operator = (const EV_VSegVectorMap &other)
{
    m_digSlice = other.m_digSlice;
    NumCycles = other.NumCycles;
    PatData = other.PatData;
    VectorOffset = other.VectorOffset;
    PeriodData = other.PeriodData;
    CycleCount = other.CycleCount;
    CycleTime = other.CycleTime;
    RepeatNum = other.RepeatNum;
    DataStatus = other.DataStatus;
    InhibitedCount = other.InhibitedCount;
    DataRatioCount = other.DataRatioCount;
    m_perCycleFlags = other.m_perCycleFlags;
    LastDefinedVectorId = other.LastDefinedVectorId;
    LastDefinedCycleCount = other.LastDefinedCycleCount;
    return *this;
}

//-------------------------------------------------------------------------------------
// Clear the contents of the EV_VSegVectorMap struct.
//-------------------------------------------------------------------------------------
void EV_VSegVectorMap::
Zap()
{
    NumCycles = 0;
    PatData.Zap();
    VectorOffset.Zap();
    PeriodData.Zap();
    CycleCount.Zap();
    CycleTime.Zap();
    RepeatNum.Zap();
    DataStatus = EVP_NoData; 
    InhibitedCount.Zap();
    DataRatioCount.Zap();
    m_perCycleFlags.clear();
    LastDefinedVectorId = -1;
    LastDefinedCycleCount = -1;
}

//-------------------------------------------------------------------------------------
// Initialize the contents of the EV_VSegVectorMap struct.
//-------------------------------------------------------------------------------------
void EV_VSegVectorMap::
Init (const UTLDigitalSlice& digSlice, int num_cycles)
{
    Zap();
    m_digSlice = digSlice;
    NumCycles = num_cycles;
    PatData.PreSize(num_cycles);
    VectorOffset.PreSize(num_cycles);
    PeriodData.PreSize(num_cycles);
    CycleCount.PreSize(num_cycles);
    CycleTime.PreSize(num_cycles);
    RepeatNum.PreSize(num_cycles);
    InhibitedCount.PreSize(num_cycles);
    DataRatioCount.PreSize(num_cycles);
    m_perCycleFlags.resize(num_cycles, 0);
    DataStatus = EVP_NoData; 
}

void EV_VSegVectorMap::
SetLastDefinedData (int last_defined_cyclecnt, int last_defined_vectorid)
{
    LastDefinedVectorId = last_defined_vectorid;
    LastDefinedCycleCount = last_defined_cyclecnt;
}

PatternLV** EV_VSegVectorMap::
GetPatDataArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (PatternLV**)NULL;
    return (PatternLV**) &(PatData.GetArray()[index]);
}

int* EV_VSegVectorMap::
GetVectorOffsetArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (int*)NULL;
    return (int*) &(VectorOffset.GetArray()[index]);
}

int64* EV_VSegVectorMap::
GetPeriodDataArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (int64*)NULL;
    return (int64*) &(PeriodData.GetArray()[index]);
}

int* EV_VSegVectorMap::
GetCycleCountArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (int*)NULL;
    return (int*) &(CycleCount.GetArray()[index]);
}

int64* EV_VSegVectorMap::
GetCycleTimeArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (int64*)NULL;
    return (int64*) &(CycleTime.GetArray()[index]);
}

int* EV_VSegVectorMap::
GetRepeatNumArray(int index)
{
    if (index < 0 || index >= NumCycles)
	return (int*)NULL;
    return (int*) &(RepeatNum.GetArray()[index]);
}

int* EV_VSegVectorMap::
GetInhibitedCountArray(int index)
{
    if (index < 0 || index >= NumCycles)
        return (int*)NULL;
    return (int*) &(InhibitedCount.GetArray()[index]);
}

int* EV_VSegVectorMap::
GetDataRatioCountArray(int index)
{
    if (index < 0 || index >= NumCycles)
        return (int*)NULL;
    return (int*) &(DataRatioCount.GetArray()[index]);
}

const unsigned int* EV_VSegVectorMap::
GetPerCycleFlagsArray(int index)
{
    return &(m_perCycleFlags[index]);
}

//-------------------------------------------------------------------------------------
// Constructor for EV_VSegData struct.
//-------------------------------------------------------------------------------------
EV_SegErrorData::
EV_SegErrorData():
    Pid(0),
    Offset(0),
    DataStatus(EVP_NoData),
    IgenCond(EVm_BrCond_NONE)
{
}

EV_SegErrorData::
~EV_SegErrorData()
{
}

void EV_SegErrorData::
Init ()
{
    DataStatus = EVP_NoData;
    IgenCond = EVm_BrCond_NONE;
}
