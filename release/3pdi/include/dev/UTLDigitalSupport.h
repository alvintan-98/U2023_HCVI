/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once



// **************************************************************

#include "dev/UTLProperty.h" // for Property types
#include "cosmlib/time/CpuTickTime.h" // for CpuTickTime
#include "dev/UTLCommonPatTypes.h" // UTL_PatternTrigger
#include "dev/UnisonGDTSupport.h" // for UTL_GDT_Instrument
#include "dev/UTLCommonDigitalSupport.h" // for UTLDigitalSlice and UTLDigitalFailArray
#include "dev/UTLCommonBurstTypes.h" // for UTL_StoredStateType
#include "dev/UTLFocusCalSupport.h" // for focus calibration structures
#include <math.h>
#include <cmath>

// **************************************************************
// Calibration support

enum UTL_CAL_EVENT_TYPE {
    UTL_CAL_ALLOC,
    UTL_CAL_DEALLOC,
    UTL_CAL_COMPOSITE
};

struct UTL_CalEventStruct : public UTL_GENERIC_STRUCT {
    UTL_CalEventStruct(UTL_CAL_EVENT_TYPE event, int id) : Event(event), Id(id), CompIds() { }
    UTL_CalEventStruct(UTL_CAL_EVENT_TYPE event, int id, const std::vector<int> &comp_ids) : Event(event), Id(id), CompIds(comp_ids) { }

    UTL_CAL_EVENT_TYPE Event;
    int Id;
    std::vector<int> CompIds;
};

// **************************************************************
// constants for level overall constraints
#define UTL_DIGITAL_LEVEL_MIN_CONSTRAINT -1.0e6
#define UTL_DIGITAL_LEVEL_MAX_CONSTRAINT 1.0e6

struct UTL_ModCounterStruct : public UTL_GENERIC_STRUCT {

    UTL_ModCounterStruct(UTL::IntS &task, int patternid, int labelId, const UTL::UnsignedM& value = UTL::UTL_VOID) 
                          : Task(task), PatternId(patternid), LabelId(labelId),  Value(value)  { }

    UTL::IntS &Task;
    int   PatternId;
    int   LabelId;
    const UTL::UnsignedM &Value;
};

//****************************************************************************
// Structure for use with UTL::Pattern Bursts
struct UTL_DT_RD_KAP_RESULT_STRUCT {

    bool Result;
};

struct UTL_RD_KAP_RESULT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_KAP_RESULT_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};

struct UTL_DT_RD_PAT_RESULT_STRUCT {

    UTL::TMResultM Result;
};

struct UTL_RD_PAT_RESULT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_PAT_RESULT_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};

struct UTL_DT_RD_PAT_STATUS_STRUCT {
    UTL::ArrayOfDigitalPatternStatusM Status;
};

struct UTL_RD_PAT_STATUS_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_PAT_STATUS_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};


struct UTL_WFCaptureProgressCalcPerDriverStruct
{
    UTL_WFCaptureProgressCalcPerDriverStruct() : numResponseIterations(0), numScopeIterations(0) {}

    int numResponseIterations;
    int numScopeIterations;
};

struct UTL_WFCaptureProgressCalcStruct  : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_WFCaptureProgressCalcPerDriverStruct>
{
    UTL_WFCaptureProgressCalcStruct( int wfCaptureId_arg) : 
        wfCaptureId(wfCaptureId_arg) {}

    int wfCaptureId;
};

struct UTL_WFCaptureStruct : public UTL_GENERIC_STRUCT
{
public:
    UTL_WFCaptureStruct (int objectId_arg, int iteration_arg) : objectId(objectId_arg), iteration(iteration_arg), captureNotComplete(false) {}

    int objectId;
    int iteration;
    bool captureNotComplete;
};

struct UTL_BOOL_RESULTS_STRUCT {
private:
    bool Result;

public:
    UTL_BOOL_RESULTS_STRUCT() : Result(true) { }
    bool GetResult() const { return Result; }
    void SetResult (bool value) { Result = value; }
};

// ******************************************************************
struct UTL_PinFailCountStruct : public UTL_GENERIC_STRUCT
{
  UTL_PinFailCountStruct(const UTL::PinML &pins, UTL::UnsignedM1D &result) :  Pins(pins), Result(result) { }

  const UTL::PinML &Pins;
  UTL::UnsignedM1D &Result;
};


// ******************************************************************
struct UTL_DigitalPwrModeStruct : public UTL_GENERIC_STRUCT
{
    UTL_DigitalPwrModeStruct (const UTL::StringM1D& modes):
        Mode(UTL::UTL_VOID), RValue(UTL::UTL_VOID), Value(modes) { } 

    UTL_DigitalPwrModeStruct (const UTL::StringS& mode, UTL::StringM1D& rValue):
        Mode(mode), RValue(rValue), Value(UTL::UTL_VOID) { } 

    const UTL::StringS& Mode;
    UTL::StringM1D& RValue;
    const UTL::StringM1D& Value;
};

// ******************************************************************
// Structure for reading LJC mode support register for GX instrument

struct UTL_DigitalLJCModeStruct : public UTL_GENERIC_STRUCT
{
    // Constructor for GetProperty
    UTL_DigitalLJCModeStruct ( UTL::FloatM1D& rValueDDS,UTL::UnsignedM1D& rValueDiv, UTL::BoolM1D& rValueConnect):
        RValueDDS(rValueDDS), RValueDiv(rValueDiv), RValueConnect(rValueConnect) { } 

    // Returned DDS (Direct Digital Synthesizer) value programmed for LJC generation
    UTL::FloatM1D& RValueDDS;
    // Returned per pin divisor programmed for LJC generation
    UTL::UnsignedM1D& RValueDiv;
    // Returned per pin LJC enable(connected) / disable (disconnected) setting
    UTL::BoolM1D& RValueConnect;
};


// ******************************************************************


struct UTL_DigitalFlagStruct : public UTL_GENERIC_STRUCT
{
  UTL_DigitalFlagStruct(const UTL::DigitalCounterS &counter, UTL::UnsignedM &value) :
                          Counter(counter), Flag(UTL::UTL_VOID), Pins(UTL::UTL_VOID), ValueM(value), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  UTL_DigitalFlagStruct(const UTL::PinML &pins, const UTL::DigitalCounterS &counter, UTL::UnsignedM1D &value) :
                          Counter(counter), Flag(UTL::UTL_VOID), Pins(pins), ValueM(UTL::UTL_VOID), ValueM1D(value), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, UTL::BoolM& value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(value), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, const UTL::BoolM& value, UTL::BoolM& rvalue) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(rvalue), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(value){ }
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, const UTL::BoolM& value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(value){ }
  UTL_DigitalFlagStruct(const UTL::PinML &pins, const UTL::DigitalFlagS &flag, UTL::BoolM1D &value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(pins), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(value), DataBoolM(UTL::UTL_VOID){ }

  const UTL::DigitalCounterS &Counter;
  const UTL::DigitalFlagS &Flag;
  const UTL::PinML &Pins;
  UTL::UnsignedM &ValueM;
  UTL::UnsignedM1D &ValueM1D;
  UTL::BoolM &ValueBoolM;
  UTL::BoolM1D &ValueBoolM1D;
  const UTL::BoolM DataBoolM;
};

struct UTL_DT_RD_FLAG_STRUCT {
public:

    UTL::BoolM Value;

    UTL_DT_RD_FLAG_STRUCT() :
        Value(false)
    { /* Intentionally left blank */ }
        
    friend class UTL_FLAG_STRUCT;
};

struct UTL_FLAG_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_FLAG_STRUCT>
{
private:
    UTL_DigitalFlagStruct& parent;

    UTL_FLAG_STRUCT(const UTL_FLAG_STRUCT& other); // Not implemented
    UTL_FLAG_STRUCT& operator= (const UTL_FLAG_STRUCT& other); // Not implemented
public:
    UTL_FLAG_STRUCT(UTL_DigitalFlagStruct& st) :
        parent(st)
    {}

    UTL::DigitalFlagS GetFlag() const { return (parent.Flag); }

    UTL::BoolM        GetData() const { return (parent.DataBoolM); }
};

struct UTL_RD_COUNTER_STRUCT : public UTL_GENERIC_STRUCT {

    const UTL::DigitalCounterS &Counter;

    UTL::UnsignedM &ValueM;

    UTL_RD_COUNTER_STRUCT(const UTL::DigitalCounterS &counter, UTL::UnsignedM &value) :
        Counter(counter), ValueM(value)
    { /* Intentionally left blank */ }
};

struct UTL_DT_WAIT_FLAG_STRUCT {
    UTL::BoolM Result;
    UTL_DT_WAIT_FLAG_STRUCT() : Result(false) { /* Intentionally left blank */ }
};

struct UTL_WAIT_FLAG_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_WAIT_FLAG_STRUCT>
{
private:
    LTXC::Cosmos::CpuTickTime StartTime;
    const UTL_DigitalFlagStruct& St;
public:
    UTL_WAIT_FLAG_STRUCT(const UTL_DigitalFlagStruct& st) :
        St(st)
    { /* Intentionally left blank */ }

    UTL::DigitalFlagS GetFlag() const { return (St.Flag); }

    const UTL::BoolM& GetFlagData() const { return (St.DataBoolM); }

    LTXC::Cosmos::CpuTickTime GetStartTime() const { return (StartTime); }
};

// ******************************************************************
// Structure for use with DIGITAL_PR_DT_PB_WAIT_DONE property call
struct UTL_WAIT_FOR_BURST_DONE_STRUCT: public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_BOOL_RESULTS_STRUCT>
{
private:
    LTXC::Cosmos::CpuTickTime StartTime;
public:

    UTL_WAIT_FOR_BURST_DONE_STRUCT()
    { /* Intentionally left blank */ }

    bool BurstDone()
    {
        bool CompositeResult = true;    // Defaults to true for current property
        std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>& resmap = GetResultStructMap();
        for (std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>::iterator miter = resmap.begin();
                miter != resmap.end(); ++miter)
        {
            CompositeResult &= miter->second.GetResult();
        }
        return (CompositeResult); 
    }

    LTXC::Cosmos::CpuTickTime GetStartTime() const { return (StartTime); }
};

// ******************************************************************
struct UTL_CaptureFailsStruct : public UTL_GENERIC_STRUCT
{
public:
    UTL_CaptureFailsStruct (int task, 
                            const UTL::PinML &pins,
                            unsigned int burstId,
			    UTL::DigitalPackedFailsStructArray &data,
                            const UTL::UnsignedS &maxExec,
                            const UTL::UnsignedS &maxFails,
                            const UTL::UnsignedS &startCycle,
                            const UTL::DigitalPackModeS &pack) : Task(task), BurstId(burstId), Pins(pins), 
                            MaxExec(maxExec), MaxFails(maxFails), StartCycle(startCycle), Pack(pack), Data(data)
    {
    }

    ~UTL_CaptureFailsStruct ()
    {
    }

    int Task;
    unsigned int BurstId;
    const UTL::PinML &Pins;
    const UTL::UnsignedS &MaxExec;
    const UTL::UnsignedS &MaxFails;
    const UTL::UnsignedS &StartCycle;
    const UTL::DigitalPackModeS &Pack;
    UTL::DigitalPackedFailsStructArray &Data;
};

// ***************************************************************************** 
// Structures for use between global_ and type_ drivers for CaptureFailCycles and CaptureAllCycles

struct UTL_DTCaptureFailsResStruct {
    utl_IPinML Pins;				// Filtered pins
    std::vector<unsigned int> StartCycle;	// Starting cycle per PatSetup slice
    std::vector<unsigned int> TotalCycles;	// Total cycles executed, needed for CaptureAllFails
    UTLDigitalFailArray *Fails;			// UTL_DigitalFailRecord by slice, by site, by ascending fail index
    bool Done;					// Indicates driver is done collecting
    bool HasError;				// Indicates driver processed an exception / error condition

    UTL_DTCaptureFailsResStruct() : Pins(), StartCycle(), Fails(NULL), Done(true), HasError(false) { }
};

struct UTL_DTCaptureFailsStruct : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DTCaptureFailsResStruct>
{
public:
    UTL_DTCaptureFailsStruct (int task, unsigned int burstId, const UTL::PinML &userPins, unsigned int maxFails) :
 	Task(task), BurstId(burstId), Phase(0), UserPins(userPins), MaxFails(maxFails), ValidSlice(), Slice()
    {
    }
    ~UTL_DTCaptureFailsStruct ()
    {
    }

    int Task;				// DigitalFailTask::DigitalFailTask
    unsigned int BurstId;		// Id of UTLBurstExecSupport class
    int Phase;				// will be incremented by global driver for each loop of the pattern execution. Phase 0 means setup before first burst.
    const UTL::PinML &UserPins;		// User pins that can be used to compute other UTL::PinMLs
    unsigned int MaxFails;              // Maximum fail cycles to collect / capture
    std::vector<bool> ValidSlice;	// Indexed by slice index, will be true if the pins are part of the slice
    std::vector<UTLDigitalSlice> Slice;	// Slice identifier by index
};

// ******************************************************************
// Structure for type driver Moon Alignment

enum UTL_MOON_PHASE
{
    UTL_MOON_COLLECT_PER,   // Collect Moon Period
    UTL_MOON_PRE_MSYNC,     // Pre Msync
    UTL_MOON_POST_MSYNC,    // Post Msync
    UTL_MOON_CONNECT,       // Connect
    UTL_MOON_DISCONNECT,    // Disconnect
    UTL_MOON_PIPE_ALIGN,    // Pipe Align
    UTL_MOON_MARKER_UPDATE  // Marker Update
};

struct UTL_DTMoonAlignStruct : public UTL_GENERIC_STRUCT_PER_DRIVER<int>
{
public:
    UTL_DTMoonAlignStruct(UTL_MOON_PHASE phase = UTL_MOON_COLLECT_PER) : Phase(phase), MoonPeriod(0)
    {
    }
    ~UTL_DTMoonAlignStruct()
    {
    }

    UTL_MOON_PHASE Phase;               // There are six phases: 1) Collect Moon Period, 2) Pre Msync, 3) Post Msync, 4) Connect, 5) Disconnect, 6) Pipe Align (MP1)
    int MoonPeriod;			// Moon period going back to phase Pre and Post Msync phases
};

// ******************************************************************
struct UTL_DigitalPSendStruct : public UTL_GENERIC_STRUCT {
	public:
    UTL_DigitalPSendStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, 
                           const UTL::StringS &sendRef, const UTL::StringS &groupName, const UTL::UnsignedS &wordCount )
                     : Task(task), Pins(pins), Name(name), SendRef(sendRef), GroupName(groupName), 
		       WordCount(wordCount){}

    UTL_DigitalPSendStruct(UTL::IntS task,  
                       const UTL::StringS &name = UTL::UTL_VOID,
                       const UTL::UnsignedS &wordCount = UTL::UTL_VOID)
                     : Task(task), Pins(UTL::UTL_VOID), Name(name), SendRef(UTL::UTL_VOID), GroupName(UTL::UTL_VOID),
		       WordCount(wordCount){}
 
    public:
    enum ParallelSendTaskType {
        PSend_NoRef = 0,
        PSend_WRef,
        PSend_Clear,
        PSend_ClearAll,
        PSend_Error
    };

    public:
    bool CheckData()    {return ((PSend_NoRef <= Task) && (Task <PSend_Error));}

    public:
    UTL::IntS Task;
    const UTL::PinML   &Pins;
    const UTL::StringS &Name;
    const UTL::StringS &SendRef;
    const UTL::StringS &GroupName;
    const UTL::UnsignedS &WordCount;
};

struct UTL_DigitalSSendStruct  : public UTL_GENERIC_STRUCT {
    
    public:
    UTL_DigitalSSendStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, const UTL::StringS &sendRef,
                           const UTL::StringS &groupName, const UTL::UnsignedS &wordCount, const UTL::UnsignedS &wordSize,
                           const UTL::WordOrientationS &wordOrientation)
                     : Task(task), Pins(pins), Name(name), SendRef(sendRef), GroupName(groupName),
                       WordCount(wordCount), WordSize(wordSize), Orient(wordOrientation){}
 
    enum SerialSendTaskType {
        SSend_NoRef = 0,
        SSend_WRef,
        SSend_Error
    };

    public:
    bool CheckData()    {return ((SSend_NoRef <= Task) && (Task <SSend_Error));}

    public:
    UTL::IntS Task;
    const UTL::PinML   &Pins;
    const UTL::StringS &Name;
    const UTL::StringS & SendRef;
    const UTL::StringS & GroupName;
    const UTL::UnsignedS &WordCount;
    const UTL::UnsignedS &WordSize;
    const UTL::WordOrientationS &Orient;
};

struct UTL_DigitalSDataStruct : public UTL_GENERIC_STRUCT  {
    /* define static members so that the const reference data members can have a
        concrete instance to refer to when they are defaulted. */
    static UTL::UnsignedM OffsetDefaultValue;    // = 0, defined in digital.cpp
    static UTL::UnsignedM WordCountDefaultValue; // = 0, defined in digital.cpp
    static UTL::UnsignedM RatioDefaultValue;     // = 1, defined in digital.cpp


    UTL_DigitalSDataStruct(UTL::IntS task, const UTL::StringS &name, const UTL::UnsignedM1D &data)
                     : Task(task), Name(name), Data(data),
                       Offset(OffsetDefaultValue), WordCount(WordCountDefaultValue), Ratio(RatioDefaultValue){}

    UTL_DigitalSDataStruct(UTL::IntS task, const UTL::StringS &name, const UTL::UnsignedM1D &data,
                           const UTL::UnsignedM &offset, const UTL::UnsignedM &wordCount, const UTL::UnsignedM &ratio = UTL::UnsignedM(1))
                     : Task(task), Name(name), Data(data),
                       Offset(offset), WordCount(wordCount), Ratio(ratio){}

    public:
    enum SDataTaskType {
        SData_NoOffSet = 0,
        SData_WOffSet,
        SData_Ratio,
        SData_Error
    };

    public:
    bool CheckData()    {return ((SData_NoOffSet <= Task) && (Task <SData_Error));}

    public:
    UTL::IntS Task;
    const UTL::StringS &Name;
    const UTL::UnsignedM1D &Data;
    const UTL::UnsignedM &Offset;
    const UTL::UnsignedM &WordCount;
    const UTL::UnsignedM &Ratio;
};

struct UTL_DigitalSStartStruct : public UTL_GENERIC_STRUCT  {

    UTL_DigitalSStartStruct(UTL::IntS task, const UTL::StringS1D &names, 
			    const UTL::UnsignedM1D &offset = UTL::UnsignedM1D(0), 
                            const UTL::UnsignedM1D &wordCount = UTL::UnsignedM1D(0), 
                            const UTL::DigitalSendSwitchModeS &mode = UTL::DIGITAL_SEND_SWITCH_MODE(UTL::DIGITAL_SEND_SWITCH_START))
	: Task(task), Names(names), Offset(offset), WordCount(wordCount), Mode(mode), Result(false){}

    public:
    enum SStartTaskType {
        SStart_NoSwitchMode = 0,
        SStart_WSwitchMode,
        SStart_WPatRunning,
        SStart_Error
    };

    public:
    bool CheckData()    {return ((SStart_NoSwitchMode <= Task) && (Task <SStart_Error));}

    public:
    UTL::IntS Task;
    const UTL::StringS1D &Names;
    const UTL::UnsignedM1D &Offset;
    const UTL::UnsignedM1D &WordCount;
    const UTL::DigitalSendSwitchModeS &Mode;
    UTL::BoolS Result;
};

struct SStartSendInfo {

    SStartSendInfo(UTL::StringS &name, unsigned int selectNum )
	: Name(name), SelectNum(selectNum) {}

    SStartSendInfo &operator=(const SStartSendInfo &rhs )
    { Name = rhs.Name; SelectNum = rhs.SelectNum; return *this;}

    public:
    UTL::StringS Name;
    unsigned int SelectNum;
};

struct UTL_Digital_DT_SStartStruct : public UTL_GENERIC_STRUCT  {

    UTL_Digital_DT_SStartStruct(const UTL_DigitalSStartStruct &parent, 
				const std::vector<SStartSendInfo> &sendList)
	: Parent(parent), SendList(sendList){}

    public:
    const UTL_DigitalSStartStruct &Parent;

    const std::vector<SStartSendInfo> &SendList;
};

struct UTL_DigitalPCaptStruct : public UTL_GENERIC_STRUCT {
	public:
    UTL_DigitalPCaptStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, 
                           const UTL::StringS &captureRef, const UTL::UnsignedS &maxWords )
                     : Task(task), Pins(pins), Name(name), CaptureRef(captureRef), MaxWords(maxWords){}

    UTL_DigitalPCaptStruct(UTL::IntS task,  
                       const UTL::StringS &name = UTL::StringS(UTL::UTL_VOID),
                       const UTL::UnsignedS &maxWords = UTL::UnsignedS(UTL::UTL_VOID))
                     : Task(task), Pins(UTL::UTL_VOID), Name(name), CaptureRef(UTL::UTL_VOID), MaxWords(maxWords){}
 
    public:
    enum ParallelCaptureTaskType {
        PCapture_NoRef = 0,
        PCapture_WRef,
        PCapture_Clear,
        PCapture_ClearAll,
        PCapture_Error
    };

    public:
    bool CheckData()    {return ((PCapture_NoRef <= Task) && (Task <PCapture_Error));}

    public:
    UTL::IntS Task;
    const UTL::PinML   &Pins;
    const UTL::StringS &Name;
    const UTL::StringS &CaptureRef;
    const UTL::UnsignedS &MaxWords;
};

struct UTL_DigitalSCaptStruct  : public UTL_GENERIC_STRUCT {
    
    public:
    UTL_DigitalSCaptStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, const UTL::StringS &captureRef,
                           const UTL::UnsignedS &maxWords, const UTL::UnsignedS &wordSize,
                           const UTL::WordOrientationS &wordOrientation)
                     : Task(task), Pins(pins), Name(name), CaptureRef(captureRef),
                       MaxWords(maxWords), WordSize(wordSize), Orient(wordOrientation){}
 
    enum SerialCaptureTaskType {
        SCapture_NoRef = 0,
        SCapture_WRef,
        SCapture_Error
    };

    public:
    bool CheckData()    {return ((SCapture_NoRef <= Task) && (Task <SCapture_Error));}

    public:
    UTL::IntS Task;
    const UTL::PinML   &Pins;
    const UTL::StringS &Name;
    const UTL::StringS & CaptureRef;
    const UTL::UnsignedS &MaxWords;
    const UTL::UnsignedS &WordSize;
    const UTL::WordOrientationS &Orient;
};

struct UTL_DigitalCReadStruct : public UTL_GENERIC_STRUCT  {
    /* define static members so that the const reference data members can have a
       concrete instance to refer to when they are defaulted. */
    static UTL::UnsignedM OffsetDefaultValue;      // = 0, defined in digital.cpp
    static UTL::UnsignedS WordCountDefaultValue;   // = 0, defined in digital.cpp

    UTL_DigitalCReadStruct(UTL::IntS task, const UTL::StringS &name, UTL::UnsignedM1D &data)
                     : Task(task), Name(name), 
                       Offset(OffsetDefaultValue), WordCount(WordCountDefaultValue), Data(data){}

    UTL_DigitalCReadStruct(UTL::IntS task, const UTL::StringS &name, 
                           const UTL::UnsignedM &offset, const UTL::UnsignedS &wordCount, UTL::UnsignedM1D &data)
                     : Task(task), Name(name), 
                       Offset(offset), WordCount(wordCount), Data(data){}

    public:
    enum CReadTaskType {
        CRead_NoOffSet = 0,
        CRead_WOffSet,
        CRead_Error
    };

    public:
    bool CheckData()    {return ((CRead_NoOffSet <= Task) && (Task <CRead_Error));}

    public:
    UTL::IntS Task;
    const UTL::StringS &Name;
    const UTL::UnsignedM &Offset;
    const UTL::UnsignedS &WordCount;
    UTL::UnsignedM1D &Data;
};

struct UTL_DigitalCStartStruct : public UTL_GENERIC_STRUCT  {

    UTL_DigitalCStartStruct(UTL::IntS task, const UTL::StringS1D &names, 
			    const UTL::UnsignedM1D &offset = UTL::UnsignedM1D(0,0), 
                            const UTL::UnsignedS1D &maxWords = UTL::UnsignedS1D(0, 0))
	: Task(task), Names(names), Offset(offset), MaxWords(maxWords), Result(false){}


    public:
    enum CStartTaskType {
        CStart_NoOffset = 0,
        CStart_WOffset,
        CStart_WPatRunning,
        CStart_Error
    };

    public:
    bool CheckData()    {return ((CStart_NoOffset <= Task) && (Task <CStart_Error));}

    public:
    UTL::IntS Task;
    const UTL::StringS1D &Names;
    const UTL::UnsignedM1D &Offset;
    const UTL::UnsignedS1D &MaxWords;
    UTL::BoolS Result;
};

struct UTL_Digital_DT_CStartStruct : public UTL_GENERIC_STRUCT  {

    UTL_Digital_DT_CStartStruct(const UTL_DigitalCStartStruct &parent, 
				const std::vector<UTL::StringS> &captureList)
	: Parent(parent), CaptureList(captureList){}

    public:
    const UTL_DigitalCStartStruct &Parent;
    const std::vector<UTL::StringS> &CaptureList;
};

struct UTL_DigitalCWaitStruct : public UTL_GENERIC_STRUCT  {

    UTL_DigitalCWaitStruct(const UTL::StringS &name , UTL::BoolM &timeout)
	: Name(name), TimeOut(timeout){}

    public:
    const UTL::StringS &Name;
    UTL::BoolM &TimeOut;
};

struct UTL_DigitalCWordCountStruct : public UTL_GENERIC_STRUCT  {

    UTL_DigitalCWordCountStruct(const UTL::StringS &name , UTL::UnsignedM &wordCount)
	: Name(name), WordCount(wordCount){}

    public:
    const UTL::StringS &Name;
    UTL::UnsignedM &WordCount;
};

// ******************************************************************
// Structure for use with Sync Reference Services
enum SyncRefTaskType {
        SBTask_NOUSED,
        SBTask_ConSyncRefs,
        SBTask_ConPinRefTrg,
        SBTask_ConPinRefClk,
        SBTask_DisconnectAll,
        SBTask_DiscSyncRef,
        SBTask_ConSyncFlag,
        SBTask_DiscSyncFlag,
        SBTask_ClearLatch,
        SBTask_GetFlagSyncRef,
        SBTask_Error
};

// ******************************************************************
enum SB_STATE_STATUS
{
    SB_STATE_STATUS_VIRGIN              = 0x0000,
    SB_STATE_STATUS_INITIAL_STATE       = 0x0001,
    SB_STATE_STATUS_UPDATE_LINE_USAGE   = 0x0002,
    SB_STATE_STATUS_PINS_ALLOCATION     = 0x0004,
    SB_STATE_STATUS_UPDATE_SYNC_REF_SET = 0x0008,
    SB_STATE_STATUS_ERROR_STATE         = 0x1000,
    SB_STATE_STATUS_INCREMENTAL_CHANGE  = 0x2000,
    SB_STATE_STATUS_SKIP_DISPLAY_ERROR  = 0x8000,
    SB_STATE_STATUS_RESOLVE_ALL         = ( SB_STATE_STATUS_UPDATE_LINE_USAGE |
					  SB_STATE_STATUS_PINS_ALLOCATION   )
};

// valid enum for DIGITAL_PR_SB_EXEC_PERIOD
enum DIGITAL_A0_PERIOD_TASK
{
    A0_PERIOD_GLOBAL,
    A0_PERIOD_SYNCREF,
    A0_FREQUENCY_GLOBAL,
    A0_FREQUENCY_SYNCREF,
    A0_PERIOD_INVALID
};

struct UTL_DigitalSyncRefStruct : public UTL_GENERIC_STRUCT
{
    public:

    UTL_DigitalSyncRefStruct(UTL::IntS task, UTL::IntS burstLoaderID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(burstLoaderID), 
                         SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL),
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(UTL::UTL_VOID) { }


    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::StringS& syncRef, const UTL::PinM& pin, 
							const UTL::DigitalCmpPathS& cmpPath,
			     const UTL::EdgeTypeS& edgeType, const UTL::DigitalTriggerModeS& triggerMode, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(pin), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(cmpPath),
                         TriggerMode(triggerMode), EdgeType(edgeType),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)       { }

    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::StringS& syncRef = UTL::UTL_VOID, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)       { }

    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::DigitalFlagS & flag, const UTL::StringS& syncRef= UTL::UTL_VOID, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(flag), FlagSyncRef(flagSyncRef)           { }

    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::DigitalFlagS & flag, UTL::StringS& flagSyncRef)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(flag), FlagSyncRef(flagSyncRef){}

    UTL_DigitalSyncRefStruct(UTL::StringS & flagSyncRef = UTL::UTL_VOID)
	                   : Task(SBTask_Error), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
			     SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL),
			     TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)    { }

    public:
    enum SB_STATE_STATUS GetStatus() const           { return SBstatus; }
    void SetStatus(enum SB_STATE_STATUS newStatus)   { SBstatus = newStatus; }
    bool CheckData()    {return ((SBTask_NOUSED < Task) && (Task <SBTask_Error));}


    public:
    UTL::IntS                Task;
    const UTL::PinM&         Pin;
    SB_STATE_STATUS     SBstatus;
    UTL::IntS                BurstLoaderID;
    const UTL::StringS&      SyncRef;
    UTL::DigitalCmpPathS     CmpPath;      // EnumS has very low overhead in its constructor, so no need for reference.
    UTL::DigitalTriggerModeS TriggerMode;
    UTL::EdgeTypeS           EdgeType;
    UTL::DigitalFlagS        Flag;
    UTL::StringS &FlagSyncRef;
};

// ***************************************************************************** 


struct UTLWaveformCompileEventStruct : public UTL_GENERIC_STRUCT
{
    UTLWaveformCompileEventStruct(int event, unsigned int patsetup_id, int data1, int data2) : 
	UTL_GENERIC_STRUCT(), Event(event), PatSetupId(patsetup_id), Data1(data1), Data2(data2)
    {
    }
    int Event;                  // The WaveformCompiler event/task, see for a list of event types
    unsigned int PatSetupId;    // The ID of the PatternSetup object; it can be used to construct a UTLDigitalSetupSupport object
    int Data1;                  // Generic data used for different purposes depending on task, see Detailed Description for more information
    int Data2;                  // Generic data used for different purposes depending on task, see Detailed Description for more information
};

// ***************************************************************************** 


struct UTLBurstLoadEventStruct : public UTL_GENERIC_STRUCT
{
    UTLBurstLoadEventStruct(int event, int data, unsigned int burst) : UTL_GENERIC_STRUCT(), Event(event), Data(data), Burst(burst), Result(false)
    {
    }
    int Event;                  // The BurstLoader event, see for a list of event types
    int Data;                   // Generic data used for different purposes depending on task, see Detailed Description for more information
    unsigned int Burst;         // Pattern burst loader object identifier (different than pattern burst identifier)
    bool Result;                // Returned status information from the physical driver
};

struct UTL_DT_BURST_LOADER_RESULT_STRUCT {
    UTL_DT_BURST_LOADER_RESULT_STRUCT() : Result(false) { }
    bool Result;
};

struct UTL_DT_BURST_LOADER_EVENT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_BURST_LOADER_RESULT_STRUCT>
{
private:
    const UTLBurstLoadEventStruct& global_struct;
public:
    UTL_DT_BURST_LOADER_EVENT_STRUCT(const UTLBurstLoadEventStruct& st) : global_struct(st) { }
    int GetEvent() const { return (global_struct.Event); }
    int GetData() const { return (global_struct.Data); }
    unsigned int GetBurst() const { return (global_struct.Burst); }
};

// **************************************************************
// UDIG structure to support UTL::PatternBurst

enum UTL_PAT_BURST_TASK
{
    UTL_PAT_BURST_EVALUATE,             // Evaluate task for pattern burst
    UTL_PAT_BURST_ALLOCATE,             // Allocate task for pattern burst
    UTL_PAT_BURST_EXECPREP,             // Prepare for execution task for pattern burst
    UTL_PAT_BURST_EXECUTE,              // Execution task for pattern burst
    UTL_PAT_BURST_DEBUG,                // Debug information dumping task for pattern burst (uses File and Indent parameter)
    UTL_PAT_BURST_INVALID               // Invalid task for pattern burst (last enumeration in UTL_PAT_BURST_TASK)
};

struct UTL_PAT_BURST_STRUCT : public UTL_GENERIC_STRUCT {
    int Task;                           // The PattternBurst event/task, see for a list of event types
    bool Result;                        // Returned status information from the physical driver
    unsigned int BurstId;               // Pattern burst object identifier
    FILE *File;                         // Optional file pointer (used for UTL_PAT_BURST_DEBUG task)
    int Indent;                         // Optional indentation control (used for UTL_PAT_BURST_DEBUG task)

    UTL_PAT_BURST_STRUCT(int task, unsigned int burst_id, FILE *file = NULL, int indent = 0) :
        UTL_GENERIC_STRUCT(), Task(task), Result(true), BurstId(burst_id), File(file), Indent(indent)
    { /* Intentionally left blank */ }
};

// ***************************************************************************** 
struct UTL_ALIAS_MAP_STRUCT : public UTL_GENERIC_STRUCT {
    bool         Result;                // returned status of check 
    int          AliasMapId;            // AliasMap object identifier
    int          AliasGroupIndex;       // Group index within AliasMap object
    std::string& AvailabilityString;    // DigitalType availability return string

    UTL_ALIAS_MAP_STRUCT(int amId, int grpIdx, std::string& avilStr) :
        UTL_GENERIC_STRUCT(),
        Result(false),
        AliasMapId(amId),
        AliasGroupIndex(grpIdx),
        AvailabilityString(avilStr)
    {
        // Intentionally kept blank
    }
};

// **************************************************************
// UTL::Pattern model interface support




struct UTL_PATTERN_TASK_STRUCT : public UTL_GENERIC_STRUCT {
    int Task;        // UTL_PatternTask task, see for a list of task types
    unsigned int Id; // Generic identifier used for different purposes depending on task, see Detailed Description for more information
    int Data;        // Generic data used for different purposes depending on task, see Detailed Description for more information
    bool Result;     // Result of the task.

    UTL_PATTERN_TASK_STRUCT(int task, unsigned int id, int data) : Task(task), Id(id), Data(data), Result(true)   {  }
};

struct UTL_PAT_SYNCREF_MAP_TASK_STRUCT : public UTL_GENERIC_STRUCT {
    int SyncRefId;
    int PatId;
    std::vector<UTL_PatternTrigger> Triggers;

UTL_PAT_SYNCREF_MAP_TASK_STRUCT(int patid, int syncrefid, const std::vector<UTL_PatternTrigger>& triggers): SyncRefId(syncrefid), PatId(patid), Triggers(triggers) {}
};

// **************************************************************

enum UTL_SS_TASK
{
    UTL_SS_CREATE,    // The creation of a Stored State 
    UTL_SS_DELETE,    // The deletion of a Stored State 
    UTL_SS_OPEN,      // The open event of a Stored State recording
    UTL_SS_CLOSE,     // The close event of a Stored State recording
    UTL_SS_EXECUTE    // The execution of a Stored State 
};

struct UTL_SS_TASK_STRUCT : public UTL_GENERIC_STRUCT {
private:
    int                     Task;
    unsigned int            StoredStateId;
    UTL_StoredStateType     Type;
    unsigned int            Result;

public:

    UTL_SS_TASK_STRUCT(int task, unsigned int storedStateId) :
        Task(task), StoredStateId(storedStateId), Type(UTL_SEQUENTIAL), Result(0) { }


    UTL_SS_TASK_STRUCT(int task, UTL_StoredStateType type, unsigned int storedStateId) :
        Task(task), StoredStateId(storedStateId), Type(type), Result(0) { }
    
    unsigned int GetTask() const { return (Task); }

    unsigned int GetStoredStateId() const { return (StoredStateId); }

    UTL_StoredStateType GetStoredStateType() const { return (Type); }

    bool GetResult() const { return Result; }

    void SetResult(bool status) { Result = status; }
};

struct UTL_SS_TASK_STRUCT_DT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_BOOL_RESULTS_STRUCT>
{
private:
    const UTL_SS_TASK_STRUCT& ParentStruct;    // const reference to parent struct
    
public:
    UTL_SS_TASK_STRUCT_DT(const UTL_SS_TASK_STRUCT& parent) : ParentStruct(parent) { }

    unsigned int GetTask() const { return (ParentStruct.GetTask()); }

    unsigned int GetStoredStateId() const { return (ParentStruct.GetStoredStateId()); }

    UTL_StoredStateType GetStoredStateType() const { return (ParentStruct.GetStoredStateType()); }
};

   
// ***************************************************************************** 

enum UTL_SEGMENT_CONTEXT_EVENTS {
    UTL_SET_TEST_SEGMENT_CXT_EVENT,            // Task of setting TestGroup segment context, coming in scope
    UTL_ENABLE_TEST_SEGMENT_CXT_EVENT,         // Task of enabling of TestGroup segment context (when switching between TestGroup under Concurrent Test control)
    UTL_ENABLE_DOMAIN_SEGMENT_CXT_EVENT,       // Enabling of individual segment context (when switching between section under Concurrent Test control)
    UTL_ABORT_PATTERN_EVENT                    // Task to abort digital pattern (if running)
};

struct UTLSegmentContextEventStruct : public UTL_GENERIC_STRUCT
{
    UTLSegmentContextEventStruct (int event, unsigned int param) :
        UTL_GENERIC_STRUCT (),
        Event (event),
        Param (param)
    {
        // Intentionally kept blank
    }
    int Event;                  // The Segmentcontext event/task, see UTL_SEGMENT_CONTEXT_EVENTS for a list of event types
    unsigned int Param;         // Digital pattern setup identifier
}; // struct UTLSegmentContextEventStruct

// ***************************************************************************** 

struct UTL_DigitalDefaultsStruct : public UTL_GENERIC_STRUCT
{

	UTL_DigitalDefaultsStruct(int pinSize) :
		invalidFloat(std::pow(2.0,33)), invalidInt(2147483630), timeout(600), flags(false),
		connectStates(pinSize, UTL::CONNECT_OFF),	levels(pinSize, 0), rlv(pinSize, 0.0), 
		drvMode(pinSize, UTL::DIGITAL_DRV_MODE_OFF), cmpMode(pinSize, UTL::DIGITAL_CMP_MODE_MASK),
		loadMode(pinSize, UTL::DIGITAL_LD_MODE_OFF)
	{ 
	}

	UTL::FloatS invalidFloat;
	UTL::IntS   invalidInt;
	UTL::FloatS timeout;
	UTL::BoolS flags;
	UTL::ConnectStateM1D connectStates;
	UTL::FloatM1D levels;
	UTL::FloatM1D rlv;
	UTL::DigitalDrvModeM1D drvMode;
	UTL::DigitalCmpModeM1D cmpMode;
	UTL::DigitalLoadModeM1D loadMode;
};

// ***************************************************************************** 

// Task list for the UTL_DIGITAL_CONNECT_STRUCT structure
enum UTL_DIGITAL_CONNECT_PATH_TASK
{
    // Task for the Connect statement
    UTL_DIGITAL_CONNECT_TASK,
    // Task for the Disconnect statement
    UTL_DIGITAL_DISCONNECT_TASK
};

// A structure for passing to the DIGITAL_PR_CONNECT_SETUP property.
struct UTL_DIGITAL_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
{
    // Task to execute (UTL_DIGITAL_CONNECT_TASK, UTL_DIGITAL_DISCONNECT_TASK)
    const UTL_DIGITAL_CONNECT_PATH_TASK Task;
    // Connect path (DIGITAL_DCL_TO_DUT, DIGITAL_ALL_PATHS, DIGITAL_LIN_DCL_TO_DUT, DIGITAL_CAN_DCL_TO_DUT)
    const UTL::DigitalConnectPathS& Path;
    // SmartMatrix control flag.  true = Matrix not affected. false = whole path is controlled.
    const bool InstrToMatrixOnly;

    // Constructor
    UTL_DIGITAL_CONNECT_STRUCT (const UTL_DIGITAL_CONNECT_PATH_TASK task,
                                const UTL::DigitalConnectPathS& path,
                                bool iToMOnly = false) :
        Task(task), Path(path), InstrToMatrixOnly(iToMOnly)
    { /* Intentionally left blank */ }
};

// ***************************************************************************** 

enum DIAG_PERIOD_ACTION
{
    DIAG_PERIOD_GET_MOON_COUNTS,
    DIAG_PERIOD_INIT_MOON,
    DIAG_PERIOD_OTHER,
};

// This struct is named DiagPeriodInfo, to avoid confusion with an obsolete /
// deprecated struct named UTLPeriodInfo.  It is not reserved exclusively for
// diags.
struct DiagPeriodInfo : public UTL_GENERIC_STRUCT
{
  DiagPeriodInfo(UTL::UnsignedM n, UTL::FloatM b) :
      numUI(n)
    , baseUI(b) {};

  UTL::UnsignedM     numUI;              // number of user intervals, in
  UTL::FloatM        baseUI;             // base user interval, in seconds
  DIAG_PERIOD_ACTION  task;
  // The following values are set by MP1 pre-moon, and used to load moon
  // counters on all instruments.
  UTL::UnsignedM     ref50MoonCount;     // Ref50 moon count (system-wide)
  UTL::UnsignedM     SeqDdsMoonCount;    // MP1 DDS moon count (MP1 only)
};

struct UTL_DiagS2SInfoStruct: public UTL_GENERIC_STRUCT
{
    public:

    UTL_DiagS2SInfoStruct( UTL::FloatS &strtPt, UTL::FloatS &stpPt,  UTL::FloatS &wdth, UTL::FloatS &bstFind, UTL::FloatS &vrn)
      : startPt(strtPt),stopPt (stpPt), width(wdth), bestFind(bstFind), vernierLsb(vrn)
  {};

  UTL::FloatS &startPt; 
  UTL::FloatS &stopPt;                
  UTL::FloatS &width;                
  UTL::FloatS &bestFind; 
  UTL::FloatS &vernierLsb;
};

struct UTL_DiagS2SSaveCalInfoStruct: public UTL_GENERIC_STRUCT
{
    public:

    UTL_DiagS2SSaveCalInfoStruct( int slot, int refSlot, double offset, std::string SlotsUsedToCal)
      :  slot(slot), refSlot(refSlot),offset(offset), SlotsUsedToCal (SlotsUsedToCal)
  {};

  int slot;  // the slot number that this slot was in when the S2SCal was performed.
  int refSlot; // the reference slot used when S2SCal was performed.
  double offset; // the offset value that this slot needs to apply to be aligned with other slots.
  std::string SlotsUsedToCal; // The group of slots used when the S2S was perfomed.
};

// This struct contains the specific parameters for the Slot 2 Slot setEdge.
// struct to contain specific info for S2S diag

struct  UTL_DiagS2SSetEdgeStruct: public UTL_GENERIC_STRUCT
{

  UTL_DiagS2SSetEdgeStruct( const UTL::IntS &oft, const UTL::IntS &wdth)
    : offset(oft), width(wdth)
  {};
  
  const UTL::IntS &offset;
  const UTL::IntS &width;

};

// ******************************************************************

// Structure for use with DIGITAL_PR_PIN_EVENT_TRIGGER_TASK
struct UTL_DigitalEventTriggerStruct : public UTL_GENERIC_STRUCT
{
    // Connection Constructor.
    UTL_DigitalEventTriggerStruct(int id, const UTL::DigitalCmpPathS &path)
        : EventId(id), CmpPath(path), Disconnect(false) { }

    // Disconnect Constructor.
    UTL_DigitalEventTriggerStruct(int id)
        : EventId(id), CmpPath(UTL::DIGITAL_CMP_VOH), Disconnect(true) { }

    int   EventId;
    int   CmpPath;
    bool  Disconnect;
};

struct UTL_MUX_PIN_GROUP_STRUCT : public UTL_GENERIC_STRUCT
{
public:
    UTL_MUX_PIN_GROUP_STRUCT () { }

    std::vector <UTL::PinM> partnerPinsVector;
    UTL::PinM masterPin;
    UTL::SITE site;
};

enum UTL_LOW_HIGH_CMP_STATE
{
    UTL_LOW_HIGH_CMP_STATE_OFF,
    UTL_LOW_HIGH_CMP_STATE_ON,
    UTL_LOW_HIGH_CMP_STATE_UNKNOWN, 
};

// ******************************************************************
// Structure for reading measured Comparator State for GDT display
struct UTL_MEAS_CMP_STATE_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL::DigitalCmpStateM1D& cmpState;
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& highCmpState;
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& lowCmpState;


    UTL_MEAS_CMP_STATE_STRUCT ( UTL::DigitalCmpStateM1D& state, 
                                UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& hiState, 
                                UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& loState ) :
        cmpState(state), highCmpState(hiState), lowCmpState(loState)
    {
        // Intentionally kept blank
    }
};    

#define DIGITAL_NAME "digital"

namespace UTL {
enum DIGITAL_PR {
        DIGITAL_PR_INVALID = -1,


        DIGITAL_PR_VIL,

        DIGITAL_PR_VIH,

        DIGITAL_PR_EXEC_LEVELS,


        DIGITAL_PR_VOH,

        DIGITAL_PR_VOL,

        DIGITAL_PR_IOH,

        DIGITAL_PR_IOHR,

        DIGITAL_PR_IOL,

        DIGITAL_PR_IOLR,

        DIGITAL_PR_VREF,

        DIGITAL_PR_RLV,

        DIGITAL_PR_VCH,

        DIGITAL_PR_VCL,

        DIGITAL_PR_LVL_INTR,

        DIGITAL_PR_DRVMODE,

        DIGITAL_PR_CMPMODE,

        DIGITAL_PR_LOADMODE,

        DIGITAL_PR_DIFFMODE,            // Note: Usage of DIGITAL_PR_DIFFMODE property has been removed from DIGITAL generic API, but left for internal use by the WFCompiler.


        DIGITAL_PR_DRVSTATE,

        DIGITAL_PR_CMPSTATE,

        DIGITAL_PR_TESTSTATE,

        DIGITAL_PR_TESTPIN,

        DIGITAL_PR_DCL_PATH,

        DIGITAL_PR_ABUS_PATH,

        DIGITAL_PR_ALL_PATH,

        DIGITAL_PR_LIN_DCL_PATH,

        DIGITAL_PR_CAN_DCL_PATH,

        DIGITAL_PR_SPARE_000,


        DIGITAL_PR_MC_DATA,

        DIGITAL_PR_SPARE_001,


        DIGITAL_PR_PB_PAT_START,

        DIGITAL_PR_PB_PAT_RES,

        DIGITAL_PR_PB_PAT_TASK,

        DIGITAL_PR_PB_PAT_STAT,

        DIGITAL_PR_PB_PAT_PIN_FAILS,

        DIGITAL_PR_PB_JSRI,

        DIGITAL_PR_PB_JSRI_LABEL_ID,

        DIGITAL_PR_SPARE_002,


        DIGITAL_PR_FL_FVAL,

        DIGITAL_PR_FL_EXEC,

        DIGITAL_PR_FL_WVAL,

        DIGITAL_PR_SPARE_003,


        DIGITAL_PR_FL_GEXEC,

        DIGITAL_PR_FL_PCNTR,

        DIGITAL_PR_SPARE_004,


        DIGITAL_PR_TIMEOUT,

        DIGITAL_PR_SPARE_005,


        DIGITAL_PR_CF_EXEC,

        DIGITAL_PR_SPARE_006,
        DIGITAL_PR_SPARE_007,
        DIGITAL_PR_SPARE_008,
        DIGITAL_PR_SPARE_009,
        DIGITAL_PR_SPARE_010,
        DIGITAL_PR_SPARE_011,
        DIGITAL_PR_SPARE_012,
        DIGITAL_PR_SPARE_013,


        DIGITAL_PR_DS_PSEND,

        DIGITAL_PR_DS_SSEND,

        DIGITAL_PR_DS_SDATA,

        DIGITAL_PR_DS_START,

        DIGITAL_PR_RS_WORD_SIZE,

        DIGITAL_PR_DS_WORD_SIZE,

        DIGITAL_PR_DC_PCAPT,

        DIGITAL_PR_DC_SCAPT,

        DIGITAL_PR_DC_START,

        DIGITAL_PR_DC_RCAPT,

        DIGITAL_PR_DC_WORDC,

        DIGITAL_PR_DC_WAIT,

        DIGITAL_PR_DC_WORD_SIZE,

        DIGITAL_PR_SB_EXEC,

        DIGITAL_PR_SPARE_014,
        DIGITAL_PR_SPARE_015,
        DIGITAL_PR_SPARE_016,
        DIGITAL_PR_SPARE_017,
        DIGITAL_PR_SPARE_018,
        DIGITAL_PR_SPARE_019,
        DIGITAL_PR_SPARE_020,
        DIGITAL_PR_SPARE_021,
        DIGITAL_PR_SPARE_022,


        DIGITAL_PR_BL_TASK,

        DIGITAL_PR_SPARE_023,


        DIGITAL_PR_PATTERN_TASK,   

        DIGITAL_PR_MAP_SYNCREFS_TASK,

        DIGITAL_PR_MCL_EXEC,

        DIGITAL_PR_MCL_LEVELS,

        // A property, used by the model interface, to inform the physical drivers to process a Stored State task
        DIGITAL_PR_SS_TASK,


        DIGITAL_PR_TRANSL_TASK, 

        DIGITAL_PR_SPARE_024,

        DIGITAL_PR_PT_INTR,


        DIGITAL_PR_CAL_FIXTURE,

        DIGITAL_PR_CAL_TIMING,

        DIGITAL_PR_CALFILE_STATUS,


	DIGITAL_PR_PHASED_FIXTURE_CAL,

        DIGITAL_PR_WFCP_TRI_LEVEL_EXEC,

        DIGITAL_PR_WFCP_SCOPE_EXEC,

        DIGITAL_PR_WFCP_SAVE,

        DIGITAL_PR_WFCP_RESTORE,

        DIGITAL_PR_WFCP_PROGRESS_CALC,

        DIGITAL_PR_INITIALIZE,

        DIGITAL_PR_INVALID_FLOAT,

        DIGITAL_PR_INVALID_INT,

        // A property, used by the model interface, to program the master clock of the system (defaulted to 50MHz)
        DIGITAL_PR_MASTER_CLOCK,

        DIGITAL_PR_ABUS_CONNECT_QUERY,
        DIGITAL_PR_ABUS_CONNECT_SETUP,
        DIGITAL_PR_MCL_TIMING,                  // Used by MCL execution to convery timing information to the global driver

        DIGITAL_PR_SEGMENT_CONTEXT,

        // Digital Type Properties (Used internally by Global Digital driver for calling Digital Type drivers)
        // Levels properties
        // The Digital Type property for DIGITAL_PR_MCL_EXEC
        DIGITAL_PR_DT_MCL_EXEC,
        // pattern burst properties
        DIGITAL_PR_SPARE_025,
        DIGITAL_PR_SPARE_026,

        DIGITAL_PR_DT_PB_WAIT_DONE,

        DIGITAL_PR_DT_PB_CACHE_FC,
        DIGITAL_PR_DT_PB_SET_JSRI,

        DIGITAL_PR_DT_PB_ABORT,

        DIGITAL_PR_DT_PB_SET_EXEC_LAST,

        DIGITAL_PR_DT_PB_STARTED,

        DIGITAL_PR_DT_PB_KAP_RES,
        DIGITAL_PR_DT_PB_PAT_RES,
        DIGITAL_PR_DT_PB_PAT_STAT,
        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
        DIGITAL_PR_DT_MC_DATA,
        DIGITAL_PR_DT_FL_FVAL,
        DIGITAL_PR_DT_FL_EXEC,
        DIGITAL_PR_DT_FL_WVAL,
        DIGITAL_PR_DT_FL_GEXEC,
        DIGITAL_PR_DT_FL_PCNTR,
        DIGITAL_PR_SPARE_027,
        DIGITAL_PR_SPARE_028,

        DIGITAL_PR_DT_CF_EXEC,
        DIGITAL_PR_DT_DS_PSEND,
        DIGITAL_PR_DT_DS_SSEND,
        DIGITAL_PR_DT_DS_SDATA,
        DIGITAL_PR_DT_DS_START,
        DIGITAL_PR_DT_DC_PCAPT,
        DIGITAL_PR_DT_DC_SCAPT,
        DIGITAL_PR_DT_DC_START,
        DIGITAL_PR_DT_DC_RCAPT,
        DIGITAL_PR_DT_DC_WORDC,
        DIGITAL_PR_DT_DC_WAIT,
        DIGITAL_PR_DT_SB_EXEC,

        DIGITAL_PR_SPARE_029,

        //Model Interface
        DIGITAL_PR_DT_BURST_TASK,
        DIGITAL_PR_DT_BL_TASK,
        DIGITAL_PR_DT_PATTERN_TASK,

        DIGITAL_PR_DT_SR_MAPPING_TASK,
        DIGITAL_PR_DT_SS_TASK,
        DIGITAL_PR_DT_TRANSL_TASK,

        DIGITAL_PR_SPARE_030,

        DIGITAL_PR_DT_MASTER_CLOCK,
        DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
        DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
        DIGITAL_PR_DT_WFCP_SAVE,
        DIGITAL_PR_DT_WFCP_RESTORE,
        DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
        DIGITAL_PR_DT_PROGRAM_SECTION,
        DIGITAL_PR_SPARE_031,

        DIGITAL_PR_POST_MCL_EXEC,
        DIGITAL_PR_DT_MOON_ALIGN_EVENT,

        DIGITAL_PR_DT_SPEED_LIC_CHK,

        DIGITAL_PR_CAL_EVENT,

        // new UDIG events

        DIGITAL_PR_BURST_TASK,

        DIGITAL_PR_WFCOMPILER_TASK,


        DIGITAL_PR_DCV_DISPATCH,

        DIGITAL_PR_PROGRAM_SECTION,
        // This group of properties is related to DCV SetPeriod and moon alignment.

        DIGITAL_PR_SET_PERIOD_GLOBAL,
        DIGITAL_PR_SET_MOON_PERIOD_GLOBAL,
        DIGITAL_PR_PRE_MOON_SETUP,
        DIGITAL_PR_MOON_ALIGN,
        DIGITAL_PR_POST_MOON_CLEANUP,
        DIGITAL_PR_HWTOOL_EVENT,


        DIGITAL_PR_AM_AVAIL_CHK,

        DIGITAL_PR_S2S_INIT,
        DIGITAL_PR_S2S_SETUPFORTEST,
        DIGITAL_PR_S2S_CHECKCAL,
        DIGITAL_PR_S2S_GETSTARTSTOP_REF,
        DIGITAL_PR_S2S_GETSTARTSTOP ,
        DIGITAL_PR_S2S_SETUP_FINAL_REF,
        DIGITAL_PR_S2S_SET_EDGE_START,
        DIGITAL_PR_S2S_SETUPSTART_PAT,
        DIGITAL_PR_S2S_POSTSETUPSTART_PAT,
        DIGITAL_PR_S2S_SETUPSTOP_PAT,
        DIGITAL_PR_S2S_POSTSETUPSTOP_PAT,
        DIGITAL_PR_S2S_SAVE_CAL,
        DIGITAL_PR_S2S_CLEANUP,
        DIGITAL_PR_S2S_LOAD_PATTERN,
        /

        DIGITAL_PR_INSTR_MODE,

        DIGITAL_PR_LJC_MODE,

        DIGITAL_PR_MSP_FRAME_LGTH,
        DIGITAL_PR_DRVSTATE_STORED,


        DIGITAL_PR_PIN_EVENT_TRIGGER_TASK,
        DIGITAL_PR_CLEAR_INSTRUMENT_PTR,
        DIGITAL_PR_LOAD_CAL,

        DIGITAL_PR_CONNECT_SETUP,

        DIGITAL_PR_CLV,

        DIGITAL_PR_VOH_HYSTERESIS,

        DIGITAL_PR_VOL_HYSTERESIS,
        DIGITAL_PR_MUX_PIN_GROUP,

        DIGITAL_PR_MEAS_CMP_STATE,

        DIGITAL_PR_DEVICE_SETUP
    };
}

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Enums
//
// Define the GDT property, operation, and panel IDs here. We are
// using the term panel instead of the old term link. Note that
// the names should NOT be instrument specific (e.g. 
// HCOVI_GDT_PR_VFORCE), because we are looking for reusing this code 
// for multiple instruments with small modifications.
// Note also that the order of the enumeration determines the order of the
// property columns in the GDT spreadsheet panel. Care needs to be used when
// adding new GDT properties regarding its order in the list.
//
enum DIGITAL_GDT_PR
{
    // Connection / Relay Status
    DIGITAL_GDT_PR_CONNECT_STATE,
    DIGITAL_GDT_PR_DCL_RELAY,
    DIGITAL_GDT_PR_COMBO_DCL_RELAY,
    DIGITAL_GDT_PR_COMBO_PPMU_RELAY,
    DIGITAL_GDT_PR_DUT_RELAY,          // Added to support for DUT Relay Property for FXHV

    // DCL Levels
    DIGITAL_GDT_PR_VIL,
    DIGITAL_GDT_PR_VIH,
    DIGITAL_GDT_PR_VOL,
    DIGITAL_GDT_PR_VOH,
    DIGITAL_GDT_PR_IOL,
    DIGITAL_GDT_PR_IOH,
    DIGITAL_GDT_PR_VREF,
    DIGITAL_GDT_PR_RLV_USER,
    DIGITAL_GDT_PR_VCL,
    DIGITAL_GDT_PR_VCH,

    // DCL Modes
    DIGITAL_GDT_PR_DRIVE_MODE,
    DIGITAL_GDT_PR_DRIVE_STATE,
    DIGITAL_GDT_PR_COMPARE_MODE,
    DIGITAL_GDT_PR_LOAD_MODE,

    // Status on DCL and PPMU Connection / State
    DIGITAL_GDT_PR_PPMU_RELAY,
    DIGITAL_GDT_PR_ABUS_RELAY,
    DIGITAL_GDT_PR_DCL_STATE,
    DIGITAL_GDT_PR_PPMU_STATE,

    // Readback only fields (i.e, status)
    DIGITAL_GDT_PR_DRIVER_DATA,
    DIGITAL_GDT_PR_DRIVER_IO,
    DIGITAL_GDT_PR_DRIVER_RLOAD,
    DIGITAL_GDT_PR_DRIVER_PGL,
    DIGITAL_GDT_PR_DRIVER_VTT,
    DIGITAL_GDT_PR_50_OHM_TERM_MODE,

    // Status on Mux Mode and Differential Mode
    DIGITAL_GDT_PR_DRIVER_MUX_MODE,
    DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL,
    DIGITAL_GDT_PR_DRIVER_DIFF_MODE,
    DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE,
    DIGITAL_GDT_PR_CMP_MUX_MODE,
    DIGITAL_GDT_PR_CMP_MUX_CHANNEL,
    DIGITAL_GDT_PR_CMP_DIFF_MODE,
    DIGITAL_GDT_PR_CMP_DIFF_CHANNEL,
    DIGITAL_GDT_PR_CMP_MASTER_SLAVE,

    DIGITAL_GDT_PR_DRIVER_LJC_DDS,
    DIGITAL_GDT_PR_DRIVER_LJC_DIV,
    DIGITAL_GDT_PR_MSP_FRAME_LGTH,

    DIGITAL_GDT_PR_SPARE_000,
    DIGITAL_GDT_PR_SPARE_001,
    DIGITAL_GDT_PR_SPARE_002,
    DIGITAL_GDT_PR_SPARE_003,

    DIGITAL_GDT_PR_COMPARE_STATE,
    DIGITAL_GDT_PR_HIGH_CMP_STATE,
    DIGITAL_GDT_PR_LOW_CMP_STATE,
};

enum DIGITAL_GDT_OP
{
    DIGITAL_GDT_OP_MEASURE_CMPSTATE
};

enum DIGITAL_GDT_PANEL
{
	DIGITAL_GDT_PANEL_MAIN,
	DIGITAL_GDT_PANEL_SECONDARY
};


//----------------------------------------------------------------------------------
// Digital GDT Class
//----------------------------------------------------------------------------------
static const char *DIGITAL_GDT_NAME = "DIGITAL";

class UTL_DIGITAL_GDT_Instrument : public UTL_GDT_INSTRUMENT {

public:
    enum DRIVER_DATA { DRIVER_DATA_LOW, DRIVER_DATA_HIGH, DRIVER_DATA_UNKNOWN, DRIVER_DATA_BUSY };
    enum DRIVER_IO { DRIVER_IO_OFF, DRIVER_IO_ON, DRIVER_IO_UNKNOWN, DRIVER_IO_BUSY };

    UTL_DIGITAL_GDT_Instrument (int hw_type) : 
	UTL_GDT_INSTRUMENT (DIGITAL_GDT_NAME, hw_type) {
    }

    virtual ~UTL_DIGITAL_GDT_Instrument () {
    }

    int            Initialize ();
    void           GetProperties (const UTL::PinML& pins);
    void           CheckProperties (const UTL::PinM& pins);
    void           ApplyProperties (const UTL::PinM& pins);
    void           DoOperation (const UTL::PinML& pins, int operation);

    virtual void   InitializeSpecific ();

private:

    void           GetWaveformProperties (const UTL::PinML& pins);
    DRIVER_DATA    GetDriverData (UTL::SITE site, int pin,
                                  const UTL::DigitalDrvModeM1D &drive_mode, const UTL::DigitalDrvStateM1D &drive_state, 
                                  const UTL::DigitalPatternStatusM &pattern_status);
    DRIVER_IO      GetDriverIo (UTL::SITE site, int pin, 
                                const UTL::DigitalDrvModeM1D &drive_mode, const UTL::DigitalDrvStateM1D &drive_state, 
                                const UTL::DigitalPatternStatusM &pattern_status);
};

