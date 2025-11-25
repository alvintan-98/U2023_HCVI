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

/** @file 
    @brief Definitions shared between generic and physical DIGITAL drivers. */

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

/** A structure used by the DIGITAL_PR_CAL_EVENT property. */
struct UTL_CalEventStruct : public UTL_GENERIC_STRUCT {
    /** Constructor for initializing the data members (used for non UTL_CAL_COMPOSITE event type). */
    UTL_CalEventStruct(UTL_CAL_EVENT_TYPE event, int id) : Event(event), Id(id), CompIds() { }
    /** Constructor for initializing the data members (used for UTL_CAL_COMPOSITE event type). */
    UTL_CalEventStruct(UTL_CAL_EVENT_TYPE event, int id, const std::vector<int> &comp_ids) : Event(event), Id(id), CompIds(comp_ids) { }

    /** Calibration event type: UTL_CAL_DEALLOC, UTL_CAL_COMPOSITE. */
    UTL_CAL_EVENT_TYPE Event;
    /** Unique calibration identifier. */
    int Id;
    /** Vector of composite calibration ids for current calibration identifier (Id). */
    std::vector<int> CompIds;
};

// **************************************************************
// constants for level overall constraints
/** @cond INTERNAL */
#define UTL_DIGITAL_LEVEL_MIN_CONSTRAINT -1.0e6
#define UTL_DIGITAL_LEVEL_MAX_CONSTRAINT 1.0e6
/** @endcond */

/** A structure used by the DIGITAL_PR_MC_DATA property. */
struct UTL_ModCounterStruct : public UTL_GENERIC_STRUCT {

	/** Constructor for initializing the data members. */
    UTL_ModCounterStruct(UTL::IntS &task, int patternid, int labelId, const UTL::UnsignedM& value = UTL::UTL_VOID) 
                          : Task(task), PatternId(patternid), LabelId(labelId),  Value(value)  { }

    /** Task selection(task = 1 for loop counter and task = 2 for repeat counter). */
    UTL::IntS &Task;
    /** Pattern ID. */
    int   PatternId;
    /** Label ID. */
    int   LabelId;
    /** Counter value. */
    const UTL::UnsignedM &Value;
};

//****************************************************************************
// Structure for use with UTL::Pattern Bursts
/** A structure used by the DIGITAL_PR_DT_PB_KAP_RES property. */
struct UTL_DT_RD_KAP_RESULT_STRUCT {

	/** Pattern burst result. */
    bool Result;
};

/** A structure used by the DIGITAL_PR_DT_PB_KAP_RES property. */
struct UTL_RD_KAP_RESULT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_KAP_RESULT_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};

/** A structure used by the DIGITAL_PR_DT_PB_PAT_RES property. */
struct UTL_DT_RD_PAT_RESULT_STRUCT {

	/** Pattern burst result. */
    UTL::TMResultM Result;
};

/** A structure used by the DIGITAL_PR_PB_PAT_RES and DIGITAL_PR_DT_PB_PAT_RES properties. */
struct UTL_RD_PAT_RESULT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_PAT_RESULT_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};

/** A structure used by the DIGITAL_PR_PB_PAT_STAT and DIGITAL_PR_DT_PB_PAT_STAT properties. */
struct UTL_DT_RD_PAT_STATUS_STRUCT {
	/** Pattern status. */
    UTL::ArrayOfDigitalPatternStatusM Status;
};

/** A structure used by the DIGITAL_PR_PB_PAT_STAT and DIGITAL_PR_DT_PB_PAT_STAT properties. */
struct UTL_RD_PAT_STATUS_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_PAT_STATUS_STRUCT>
{
    // Intentionally left blank, since there are no const parameters
};

/** A structure used by the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property.
    This is used to query the type drivers for the number of passes
    that will be required per voltage level to render the capture on
    that digital type. */
struct UTL_WFCaptureProgressCalcPerDriverStruct
{
	/** Constructor for initializing the data members by 0. */
    UTL_WFCaptureProgressCalcPerDriverStruct() : numResponseIterations(0), numScopeIterations(0) {}

    /** Number of iterations required for response log. */
    int numResponseIterations;
    /** Number of iterations required for scope log. */
    int numScopeIterations;
};

/** A structure used by the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property. */
struct UTL_WFCaptureProgressCalcStruct  : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_WFCaptureProgressCalcPerDriverStruct>
{
	/** Constructor for initializing the data members. */
    UTL_WFCaptureProgressCalcStruct( int wfCaptureId_arg) : 
        wfCaptureId(wfCaptureId_arg) {}

    /** The waveform capture ID. */
    int wfCaptureId;
};

/** A structure used by the DIGITAL_PR_DT_WFCP_SAVE, DIGITAL_PR_DT_WFCP_RESTORE, DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC and DIGITAL_PR_DT_WFCP_SCOPE_EXEC properties. */
struct UTL_WFCaptureStruct : public UTL_GENERIC_STRUCT
{
public:
	/** Constructor for initializing the data members. The captureNotComplete is set to false. */
    UTL_WFCaptureStruct (int objectId_arg, int iteration_arg) : objectId(objectId_arg), iteration(iteration_arg), captureNotComplete(false) {}

    /** Object ID of the waveform capture or pattern debug object. Used to instantiate the model support class. */
    int objectId;
    /** Indicates which iteration of the capture are we executing. */
    int iteration;
    /** Returns param, any driver can set this if the capture is incomplete. */
    bool captureNotComplete;
};

/** A structure used to manage bool type of result (Used by UTL_GENERIC_STRUCT_PER_DRIVER template type of struct usage). */
struct UTL_BOOL_RESULTS_STRUCT {
/** @cond INTERNAL */
private:
    bool Result;
/** @endcond */

public:
    /** Default Constructor. Results set to true by default. */
    UTL_BOOL_RESULTS_STRUCT() : Result(true) { }
    /** Get method to return current Result setting value (true / false). */
    bool GetResult() const { return Result; }
    /** Set method method to update the Result with new value. */
    void SetResult (bool value) { Result = value; }
};

// ******************************************************************
/** A structure used by the DIGITAL_PR_PB_PAT_PIN_FAILS and DIGITAL_PR_DT_PB_PAT_PIN_FAILS properties. */
struct UTL_PinFailCountStruct : public UTL_GENERIC_STRUCT
{
  /** Constructor for initializing the data members. */
  UTL_PinFailCountStruct(const UTL::PinML &pins, UTL::UnsignedM1D &result) :  Pins(pins), Result(result) { }

  /** Digital pins. */
  const UTL::PinML &Pins;
  /** The result of pin fail count. */
  UTL::UnsignedM1D &Result;
};


// ******************************************************************
/** A structure used by the DIGITAL_PR_INSTR_MODE property. */
struct UTL_DigitalPwrModeStruct : public UTL_GENERIC_STRUCT
{
    /** Constructor for SetInstrumnetMode. */
    UTL_DigitalPwrModeStruct (const UTL::StringM1D& modes):
        Mode(UTL::UTL_VOID), RValue(UTL::UTL_VOID), Value(modes) { } 

    /** Constructor for GetInstrumnetMode. */
    UTL_DigitalPwrModeStruct (const UTL::StringS& mode, UTL::StringM1D& rValue):
        Mode(mode), RValue(rValue), Value(UTL::UTL_VOID) { } 

    /** Required Mode parameter for GetInstrumentMode function. */
    const UTL::StringS& Mode;
    /** Returned Value for GetInstrumentMode  function. */
    UTL::StringM1D& RValue;
    /** PwrMode setting values for SetInstrumentMode function. */
    const UTL::StringM1D& Value;
};

// ******************************************************************
// Structure for reading LJC mode support register for GX instrument

/** A structure used by the DIGITAL_PR_LJC_MODE property to return current Low Jitter Clock (LJC) setup information for GDT display. */
struct UTL_DigitalLJCModeStruct : public UTL_GENERIC_STRUCT
{
    /// Constructor for GetProperty
    UTL_DigitalLJCModeStruct ( UTL::FloatM1D& rValueDDS,UTL::UnsignedM1D& rValueDiv, UTL::BoolM1D& rValueConnect):
        RValueDDS(rValueDDS), RValueDiv(rValueDiv), RValueConnect(rValueConnect) { } 

    /// Returned DDS (Direct Digital Synthesizer) value programmed for LJC generation
    UTL::FloatM1D& RValueDDS;
    /// Returned per pin divisor programmed for LJC generation
    UTL::UnsignedM1D& RValueDiv;
    /// Returned per pin LJC enable(connected) / disable (disconnected) setting
    UTL::BoolM1D& RValueConnect;
};


// ******************************************************************

/** A structure used by the DIGITAL_PR_FL_FVAL, DIGITAL_PR_FL_EXEC,
    DIGITAL_PR_FL_WVAL, DIGITAL_PR_FL_GEXEC and DIGITAL_PR_FL_PCNTR properties. */
struct UTL_DigitalFlagStruct : public UTL_GENERIC_STRUCT
{
  /** Constructor for DIGITAL_PR_FL_GEXEC property(non-pin-based ReadCounter API). */
  UTL_DigitalFlagStruct(const UTL::DigitalCounterS &counter, UTL::UnsignedM &value) :
                          Counter(counter), Flag(UTL::UTL_VOID), Pins(UTL::UTL_VOID), ValueM(value), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  /** Constructor for DIGITAL_PR_FL_PCNTR property(pin-based ReadCounter API). */
  UTL_DigitalFlagStruct(const UTL::PinML &pins, const UTL::DigitalCounterS &counter, UTL::UnsignedM1D &value) :
                          Counter(counter), Flag(UTL::UTL_VOID), Pins(pins), ValueM(UTL::UTL_VOID), ValueM1D(value), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  /** Constructor for DIGITAL_PR_FL_FVAL property(non-pin-based ReadFlag API). */
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, UTL::BoolM& value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(value), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(UTL::UTL_VOID){ }
  /** Constructor for DIGITAL_PR_FL_WVAL property(non-pin-based WaitForFlag API). */
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, const UTL::BoolM& value, UTL::BoolM& rvalue) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(rvalue), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(value){ }
  /** Constructor for DIGITAL_PR_FL_FVAL property(non-pin-based SetFlag API). */
  UTL_DigitalFlagStruct(const UTL::DigitalFlagS &flag, const UTL::BoolM& value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(UTL::UTL_VOID), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(UTL::UTL_VOID), DataBoolM(value){ }
  /** Constructor for DIGITAL_PR_FL_EXEC property(pin-based ReadFlag API). */
  UTL_DigitalFlagStruct(const UTL::PinML &pins, const UTL::DigitalFlagS &flag, UTL::BoolM1D &value) :
                          Counter(UTL::UTL_VOID), Flag(flag), Pins(pins), ValueM(UTL::UTL_VOID), ValueM1D(UTL::UTL_VOID), ValueBoolM(UTL::UTL_VOID), ValueBoolM1D(value), DataBoolM(UTL::UTL_VOID){ }

  /** Digital counter. */
  const UTL::DigitalCounterS &Counter;
  /** Digital flag. */
  const UTL::DigitalFlagS &Flag;
  /** Digital pins. */
  const UTL::PinML &Pins;
  /** Counter value(non-pin-based). */
  UTL::UnsignedM &ValueM;
  /** Counter value(pin-based). */
  UTL::UnsignedM1D &ValueM1D;
  /** True or false returned value(non-pin-based). */
  UTL::BoolM &ValueBoolM;
  /** True or false returned value(pin-based). */
  UTL::BoolM1D &ValueBoolM1D;
  /** A true or false value per site to set or wait for flag. */
  const UTL::BoolM DataBoolM;
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_FL_FVAL property call. This structure is dispactched to each of the digital type drivers for reading the pattern flags. */
struct UTL_DT_RD_FLAG_STRUCT {
public:

    /** Member variable containing the flag value */
    UTL::BoolM Value;

    UTL_DT_RD_FLAG_STRUCT() :
        Value(false)
    { /* Intentionally left blank */ }
        
    friend class UTL_FLAG_STRUCT;
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_FL_FVAL property call. This structure contains a merged result of the flag value from each of the digital types. */
struct UTL_FLAG_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_RD_FLAG_STRUCT>
{
private:
    UTL_DigitalFlagStruct& parent;

    UTL_FLAG_STRUCT(const UTL_FLAG_STRUCT& other); // Not implemented
    UTL_FLAG_STRUCT& operator= (const UTL_FLAG_STRUCT& other); // Not implemented
public:
    /** Constructor */
    UTL_FLAG_STRUCT(UTL_DigitalFlagStruct& st) :
        parent(st)
    {}

    /** Accesor API for obtaining the flag */
    UTL::DigitalFlagS GetFlag() const { return (parent.Flag); }

    /** Accesor API for obtaining the flag value */
    UTL::BoolM        GetData() const { return (parent.DataBoolM); }
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_FL_GEXEC property call. This structure is dispactched to a digital type driver for reading the pattern counter. */
struct UTL_RD_COUNTER_STRUCT : public UTL_GENERIC_STRUCT {

    /** Member variable for the digital counter type */
    const UTL::DigitalCounterS &Counter;

    /** Member variable for the digital counter value */
    UTL::UnsignedM &ValueM;

    UTL_RD_COUNTER_STRUCT(const UTL::DigitalCounterS &counter, UTL::UnsignedM &value) :
        Counter(counter), ValueM(value)
    { /* Intentionally left blank */ }
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_FL_WVAL property call. This structure is dispactched to each of the digital type drivers wait for the flag status. */
struct UTL_DT_WAIT_FLAG_STRUCT {
    UTL::BoolM Result;
    UTL_DT_WAIT_FLAG_STRUCT() : Result(false) { /* Intentionally left blank */ }
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_FL_FVAL property call. This structure contains a merged result of wait-for-flag result for each of the digital types. */
struct UTL_WAIT_FLAG_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_WAIT_FLAG_STRUCT>
{
private:
    LTXC::Cosmos::CpuTickTime StartTime;
    const UTL_DigitalFlagStruct& St;
public:
    UTL_WAIT_FLAG_STRUCT(const UTL_DigitalFlagStruct& st) :
        St(st)
    { /* Intentionally left blank */ }

    /** Accesor API for obtaining the flag */
    UTL::DigitalFlagS GetFlag() const { return (St.Flag); }

    /** Accesor API for obtaining the wait-for-flag value */
    const UTL::BoolM& GetFlagData() const { return (St.DataBoolM); }

    /** Accesor API for obtaining the StartTime, used to determine whether a time-out condition has been reached */
    LTXC::Cosmos::CpuTickTime GetStartTime() const { return (StartTime); }
};

// ******************************************************************
// Structure for use with DIGITAL_PR_DT_PB_WAIT_DONE property call
/** A structure used by the DIGITAL_PR_DT_PB_WAIT_DONE property. */
struct UTL_WAIT_FOR_BURST_DONE_STRUCT: public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_BOOL_RESULTS_STRUCT>
{
private:
    LTXC::Cosmos::CpuTickTime StartTime;
public:

    /** Default constructor. */
    UTL_WAIT_FOR_BURST_DONE_STRUCT()
    { /* Intentionally left blank */ }

    /** Function member to indicate the pattern burst state. */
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

    /** Function member to indicate the pattern burst start time. */
    LTXC::Cosmos::CpuTickTime GetStartTime() const { return (StartTime); }
};

// ******************************************************************
/** A structure used by the DIGITAL_PR_CF_EXEC property. */
struct UTL_CaptureFailsStruct : public UTL_GENERIC_STRUCT
{
public:
	/** Constructor for initializing the data members. */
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

    /** Destructor. */
    ~UTL_CaptureFailsStruct ()
    {
    }

    /** UTLDigitalFailsCache::DigitalFailTask FailCycles or AllCycles. */
    int Task;
    /** UTLBurstExecSupport class ID. */
    unsigned int BurstId;
    /** Digital pins. */
    const UTL::PinML &Pins;
    /** The maximum number of times the burst can be executed to collect the number of fails specified by the MaxFails parameter. */
    const UTL::UnsignedS &MaxExec;
    /** The maximum number of fail cycles to capture. */
    const UTL::UnsignedS &MaxFails;
    /** The start point of cycle to collect the data . */
    const UTL::UnsignedS &StartCycle;
    /** Pack mode(DIGITAL_PACK_BY_PINS, DIGITAL_PACK_BY_CYCLE). */
    const UTL::DigitalPackModeS &Pack;
    /** A structure containing multi-site results per domain and data ratio. */
    UTL::DigitalPackedFailsStructArray &Data;
};

// ***************************************************************************** 
// Structures for use between global_ and type_ drivers for CaptureFailCycles and CaptureAllCycles

/** A structure used by the DIGITAL_PR_CF_EXEC property for each digital type driver per digital slice for CaptureFailCycles and CaptureAllCycles API. */
struct UTL_DTCaptureFailsResStruct {
    utl_IPinML Pins;				///< Filtered pins
    std::vector<unsigned int> StartCycle;	///< Starting cycle per PatSetup slice
    std::vector<unsigned int> TotalCycles;	///< Total cycles executed, needed for CaptureAllFails
    UTLDigitalFailArray *Fails;			///< UTL_DigitalFailRecord by slice, by site, by ascending fail index
    bool Done;					///< Indicates driver is done collecting
    bool HasError;				///< Indicates driver processed an exception / error condition

    /** Constructor for initializing the data members. */
    UTL_DTCaptureFailsResStruct() : Pins(), StartCycle(), Fails(NULL), Done(true), HasError(false) { }
};

/** A structure used by the DIGITAL_PR_CF_EXEC property for each digital type driver for CaptureFailCycles and CaptureAllCycles API. */
struct UTL_DTCaptureFailsStruct : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DTCaptureFailsResStruct>
{
public:
    /** Constructor for initializing the data members. */
    UTL_DTCaptureFailsStruct (int task, unsigned int burstId, const UTL::PinML &userPins, unsigned int maxFails) :
 	Task(task), BurstId(burstId), Phase(0), UserPins(userPins), MaxFails(maxFails), ValidSlice(), Slice()
    {
    }
    /** Destructor. */
    ~UTL_DTCaptureFailsStruct ()
    {
    }

    int Task;				///< DigitalFailTask::DigitalFailTask
    unsigned int BurstId;		///< Id of UTLBurstExecSupport class
    int Phase;				///< will be incremented by global driver for each loop of the pattern execution. Phase 0 means setup before first burst.
    const UTL::PinML &UserPins;		///< User pins that can be used to compute other UTL::PinMLs
    unsigned int MaxFails;              ///< Maximum fail cycles to collect / capture
    std::vector<bool> ValidSlice;	///< Indexed by slice index, will be true if the pins are part of the slice
    std::vector<UTLDigitalSlice> Slice;	///< Slice identifier by index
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

/** A structure used by the DIGITAL_PR_DT_MOON_ALIGN_EVENT property for digital type drivers to perform their moon alignment. */
struct UTL_DTMoonAlignStruct : public UTL_GENERIC_STRUCT_PER_DRIVER<int>
{
public:
    UTL_DTMoonAlignStruct(UTL_MOON_PHASE phase = UTL_MOON_COLLECT_PER) : Phase(phase), MoonPeriod(0)
    {
    }
    ~UTL_DTMoonAlignStruct()
    {
    }

    UTL_MOON_PHASE Phase;               ///< There are six phases: 1) Collect Moon Period, 2) Pre Msync, 3) Post Msync, 4) Connect, 5) Disconnect, 6) Pipe Align (MP1)
    int MoonPeriod;			///< Moon period going back to phase Pre and Post Msync phases
};

// ******************************************************************
/** A structure used by the DIGITAL_PR_DS_PSEND property. */
struct UTL_DigitalPSendStruct : public UTL_GENERIC_STRUCT {
	public:
	/** Constructor for initializing the data members. */
    UTL_DigitalPSendStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, 
                           const UTL::StringS &sendRef, const UTL::StringS &groupName, const UTL::UnsignedS &wordCount )
                     : Task(task), Pins(pins), Name(name), SendRef(sendRef), GroupName(groupName), 
		       WordCount(wordCount){}

    /** Constructor for initializing the data members. */
    UTL_DigitalPSendStruct(UTL::IntS task,  
                       const UTL::StringS &name = UTL::UTL_VOID,
                       const UTL::UnsignedS &wordCount = UTL::UTL_VOID)
                     : Task(task), Pins(UTL::UTL_VOID), Name(name), SendRef(UTL::UTL_VOID), GroupName(UTL::UTL_VOID),
		       WordCount(wordCount){}
 
    public:
    /** ParallelSendTaskType enumeration for Task member. */
    enum ParallelSendTaskType {
    	/** task 1, without SendRef defined. */
        PSend_NoRef = 0,
        /** task 2, with SendRef defined. */
        PSend_WRef,
        /** task 3, ClearSend. */
        PSend_Clear,
        /** task 4, ClearAllSends. */
        PSend_ClearAll,
        /** Unsupported. */
        PSend_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((PSend_NoRef <= Task) && (Task <PSend_Error));}

    public:
    /** ParallelSendTaskType(zero based). */
    UTL::IntS Task;
    /** Digital pins. */
    const UTL::PinML   &Pins;
    /** Send name. */
    const UTL::StringS &Name;
    /** Send Reference. */
    const UTL::StringS &SendRef;
    /** Group Name. */
    const UTL::StringS &GroupName;
    /** The number of words in the send. */
    const UTL::UnsignedS &WordCount;
};

/** A structure used by the DIGITAL_PR_DS_SSEND property. */
struct UTL_DigitalSSendStruct  : public UTL_GENERIC_STRUCT {
    
    public:
	/** Constructor for initializing the data members. */
    UTL_DigitalSSendStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, const UTL::StringS &sendRef,
                           const UTL::StringS &groupName, const UTL::UnsignedS &wordCount, const UTL::UnsignedS &wordSize,
                           const UTL::WordOrientationS &wordOrientation)
                     : Task(task), Pins(pins), Name(name), SendRef(sendRef), GroupName(groupName),
                       WordCount(wordCount), WordSize(wordSize), Orient(wordOrientation){}
 
    /** SerialSendTaskType enumeration for Task member. */
    enum SerialSendTaskType {
    	/** task 1, without SendRef defined. */
        SSend_NoRef = 0,
        /** task 2, with SendRef defined. */
        SSend_WRef,
        /** Unsupported. */
        SSend_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((SSend_NoRef <= Task) && (Task <SSend_Error));}

    public:
    /** SerialSendTaskType(zero based). */
    UTL::IntS Task;
    /** Digital pins. */
    const UTL::PinML   &Pins;
    /** Send name. */
    const UTL::StringS &Name;
    /** Send Reference. */
    const UTL::StringS & SendRef;
    /** Group Name. */
    const UTL::StringS & GroupName;
    /** The maximum number of serial data words in the send. */
    const UTL::UnsignedS &WordCount;
    /** The number of bits per serial data word. */
    const UTL::UnsignedS &WordSize;
    /** WordOrientationS(WORD_MSB_FIRST, WORD_LSB_FIRST). */
    const UTL::WordOrientationS &Orient;
};

/** A structure used by the DIGITAL_PR_DS_SDATA property. */
struct UTL_DigitalSDataStruct : public UTL_GENERIC_STRUCT  {
    /* define static members so that the const reference data members can have a
        concrete instance to refer to when they are defaulted. */
    static UTL::UnsignedM OffsetDefaultValue;    // = 0, defined in digital.cpp
    static UTL::UnsignedM WordCountDefaultValue; // = 0, defined in digital.cpp
    static UTL::UnsignedM RatioDefaultValue;     // = 1, defined in digital.cpp

    /** Constructor for initializing the data members. Offset, WordCount and Ratio are set
        accordingly to OffsetDefaultValue, WordCountDefaultValue and RatioDefaultValue static members. */
    UTL_DigitalSDataStruct(UTL::IntS task, const UTL::StringS &name, const UTL::UnsignedM1D &data)
                     : Task(task), Name(name), Data(data),
                       Offset(OffsetDefaultValue), WordCount(WordCountDefaultValue), Ratio(RatioDefaultValue){}

    /** Constructor for initializing the data members. */
    UTL_DigitalSDataStruct(UTL::IntS task, const UTL::StringS &name, const UTL::UnsignedM1D &data,
                           const UTL::UnsignedM &offset, const UTL::UnsignedM &wordCount, const UTL::UnsignedM &ratio = UTL::UnsignedM(1))
                     : Task(task), Name(name), Data(data),
                       Offset(offset), WordCount(wordCount), Ratio(ratio){}

    public:
    /** SDataTaskType enumeration for Task member. */
    enum SDataTaskType {
    	/** task 1, without SendRef defined. */
        SData_NoOffSet = 0,
        /** task 2, with SendRef defined. */
        SData_WOffSet,
        /** task 3, with Ratio. */
        SData_Ratio,
        /** Unsupported. */
        SData_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((SData_NoOffSet <= Task) && (Task <SData_Error));}

    public:
    /** SDataTaskType(zero based). */
    UTL::IntS Task;
    /** Send name. */
    const UTL::StringS &Name;
    /** Send data. */
    const UTL::UnsignedM1D &Data;
    /** An offset to load the data from. */
    const UTL::UnsignedM &Offset;
    /** A number of send words to load . */
    const UTL::UnsignedM &WordCount;
    /** The ratio between send events and increments of the memory pointer. */
    const UTL::UnsignedM &Ratio;
};

/** A structure used by the DIGITAL_PR_DS_START property. */
struct UTL_DigitalSStartStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_DigitalSStartStruct(UTL::IntS task, const UTL::StringS1D &names, 
			    const UTL::UnsignedM1D &offset = UTL::UnsignedM1D(0), 
                            const UTL::UnsignedM1D &wordCount = UTL::UnsignedM1D(0), 
                            const UTL::DigitalSendSwitchModeS &mode = UTL::DIGITAL_SEND_SWITCH_MODE(UTL::DIGITAL_SEND_SWITCH_START))
	: Task(task), Names(names), Offset(offset), WordCount(wordCount), Mode(mode), Result(false){}

    public:
    /** SStartTaskType enumeration for Task member. */
    enum SStartTaskType {
    	/** task 1, without SwitchMode defined. */
        SStart_NoSwitchMode = 0,
        /** task 2, with SwitchMode defined. */
        SStart_WSwitchMode,
        /** task 3, if the instrument type supports start register send while pattern is running. */
        SStart_WPatRunning,
        /** Unsupported. */
        SStart_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((SStart_NoSwitchMode <= Task) && (Task <SStart_Error));}

    public:
    /** SStartTaskType(zero based). */
    UTL::IntS Task;
    /** Send name. */
    const UTL::StringS1D &Names;
    /** An offset in terms of words for each send. */
    const UTL::UnsignedM1D &Offset;
    /** The number of words to send. */
    const UTL::UnsignedM1D &WordCount;
    /** DigitalSendSwitchModeS(DIGITAL_SEND_SWITCH_START, DIGITAL_SEND_SWITCH_NEXT, DIGITAL_SEND_SWITCH_LAST). */
    const UTL::DigitalSendSwitchModeS &Mode;
    /** Flag to move register send waveforms from 'Started' to 'Active' state. */
    UTL::BoolS Result;
};

/** A structure used by the DIGITAL_PR_DT_DS_START property. */
struct SStartSendInfo {

	/** Constructor for initializing the data members. */
    SStartSendInfo(UTL::StringS &name, unsigned int selectNum )
	: Name(name), SelectNum(selectNum) {}

    /** Overloaded assignment operator. */
    SStartSendInfo &operator=(const SStartSendInfo &rhs )
    { Name = rhs.Name; SelectNum = rhs.SelectNum; return *this;}

    public:
    /** Name of the send. */
    UTL::StringS Name;
    /** Index of this send name in the UTL_DigitalSStartStruct.Names[]. */
    unsigned int SelectNum;
};

/** A structure used by the DIGITAL_PR_DT_DS_START property. */
struct UTL_Digital_DT_SStartStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_Digital_DT_SStartStruct(const UTL_DigitalSStartStruct &parent, 
				const std::vector<SStartSendInfo> &sendList)
	: Parent(parent), SendList(sendList){}

    public:
    /** Parent. */
    const UTL_DigitalSStartStruct &Parent;
    /** The list of sends belong to this type driver, filtered from Parent.Names.
        This list can be longer than Parent.Names, because sends in groups are expended. */
    const std::vector<SStartSendInfo> &SendList;
};

/** A structure used by the DIGITAL_PR_DC_PCAPT property. */
struct UTL_DigitalPCaptStruct : public UTL_GENERIC_STRUCT {
	public:
	/** Constructor for initializing the data members. */
    UTL_DigitalPCaptStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, 
                           const UTL::StringS &captureRef, const UTL::UnsignedS &maxWords )
                     : Task(task), Pins(pins), Name(name), CaptureRef(captureRef), MaxWords(maxWords){}

    /** Constructor for initializing the data members. */
    UTL_DigitalPCaptStruct(UTL::IntS task,  
                       const UTL::StringS &name = UTL::StringS(UTL::UTL_VOID),
                       const UTL::UnsignedS &maxWords = UTL::UnsignedS(UTL::UTL_VOID))
                     : Task(task), Pins(UTL::UTL_VOID), Name(name), CaptureRef(UTL::UTL_VOID), MaxWords(maxWords){}
 
    public:
    /** ParallelCaptureTaskType enumeration for Task member. */
    enum ParallelCaptureTaskType {
    	/** task 1, without CaptureRef defined. */
        PCapture_NoRef = 0,
        /** task 2, with CaptureRef defined. */
        PCapture_WRef,
        /** task 3, ClearCapture. */
        PCapture_Clear,
        /** task 4, ClearAllCaptures. */
        PCapture_ClearAll,
        /** Unsupported. */
        PCapture_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((PCapture_NoRef <= Task) && (Task <PCapture_Error));}

    public:
    /** ParallelCaptureTaskType(zero based). */
    UTL::IntS Task;
    /** Digital pins. */
    const UTL::PinML   &Pins;
    /** Capture name. */
    const UTL::StringS &Name;
    /** Capture Reference. */
    const UTL::StringS &CaptureRef;
    /** The maximum number of words to collect. */
    const UTL::UnsignedS &MaxWords;
};

/** A structure used by the DIGITAL_PR_DC_SCAPT property. */
struct UTL_DigitalSCaptStruct  : public UTL_GENERIC_STRUCT {
    
    public:
	/** Constructor for initializing the data members. */
    UTL_DigitalSCaptStruct(UTL::IntS task, const UTL::PinML &pins, const UTL::StringS &name, const UTL::StringS &captureRef,
                           const UTL::UnsignedS &maxWords, const UTL::UnsignedS &wordSize,
                           const UTL::WordOrientationS &wordOrientation)
                     : Task(task), Pins(pins), Name(name), CaptureRef(captureRef),
                       MaxWords(maxWords), WordSize(wordSize), Orient(wordOrientation){}
 
    /** SerialCaptureTaskType enumeration for Task member. */
    enum SerialCaptureTaskType {
    	/** task 1, without CaptureRef defined. */
        SCapture_NoRef = 0,
        /** task 2, with CaptureRef defined. */
        SCapture_WRef,
        /** Unsupported. */
        SCapture_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((SCapture_NoRef <= Task) && (Task <SCapture_Error));}

    public:
    /** SerialCaptureTaskType(zero based). */
    UTL::IntS Task;
    /** Digital pins. */
    const UTL::PinML   &Pins;
    /** Capture name. */
    const UTL::StringS &Name;
    /** Capture Reference. */
    const UTL::StringS & CaptureRef;
    /** The maximum number of words to collect. */
    const UTL::UnsignedS &MaxWords;
    /** The number of bits in a word . */
    const UTL::UnsignedS &WordSize;
    /** WordOrientationS(WORD_MSB_FIRST, WORD_LSB_FIRST). */
    const UTL::WordOrientationS &Orient;
};

/** A structure used by the DIGITAL_PR_DC_RCAPT property. */
struct UTL_DigitalCReadStruct : public UTL_GENERIC_STRUCT  {
    /* define static members so that the const reference data members can have a
       concrete instance to refer to when they are defaulted. */
    static UTL::UnsignedM OffsetDefaultValue;      // = 0, defined in digital.cpp
    static UTL::UnsignedS WordCountDefaultValue;   // = 0, defined in digital.cpp

    /** Constructor for initializing the data members. Offset and WordCount are set accordingly to OffsetDefaultValue and WordCountDefaultValue static members. */
    UTL_DigitalCReadStruct(UTL::IntS task, const UTL::StringS &name, UTL::UnsignedM1D &data)
                     : Task(task), Name(name), 
                       Offset(OffsetDefaultValue), WordCount(WordCountDefaultValue), Data(data){}

    /** Constructor for initializing the data members. */
    UTL_DigitalCReadStruct(UTL::IntS task, const UTL::StringS &name, 
                           const UTL::UnsignedM &offset, const UTL::UnsignedS &wordCount, UTL::UnsignedM1D &data)
                     : Task(task), Name(name), 
                       Offset(offset), WordCount(wordCount), Data(data){}

    public:
    /** CReadTaskType enumeration for Task member. */
    enum CReadTaskType {
    	/** task 1, without CaptureRef defined. */
        CRead_NoOffSet = 0,
        /** task 2, with CaptureRef defined. */
        CRead_WOffSet,
        /** Unsupported. */
        CRead_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((CRead_NoOffSet <= Task) && (Task <CRead_Error));}

    public:
    /** CReadTaskType(zero based). */
    UTL::IntS Task;
    /** Capture name. */
    const UTL::StringS &Name;
    /** An offset in terms of words. */
    const UTL::UnsignedM &Offset;
    /** The number of words to read. */
    const UTL::UnsignedS &WordCount;
    /** Capture data. */
    UTL::UnsignedM1D &Data;
};

/** A structure used by the DIGITAL_PR_DC_START property. */
struct UTL_DigitalCStartStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_DigitalCStartStruct(UTL::IntS task, const UTL::StringS1D &names, 
			    const UTL::UnsignedM1D &offset = UTL::UnsignedM1D(0,0), 
                            const UTL::UnsignedS1D &maxWords = UTL::UnsignedS1D(0, 0))
	: Task(task), Names(names), Offset(offset), MaxWords(maxWords), Result(false){}


    public:
    /** CStartTaskType enumeration for Task member. */
    enum CStartTaskType {
    	/** task 1, without Offset defined. */
        CStart_NoOffset = 0,
        /** task 2, with Offset defined. */
        CStart_WOffset,
        /** task 3, if the instrument type supports start capture while pattern is running. */
        CStart_WPatRunning,
        /** Unsupported. */
        CStart_Error
    };

    public:
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((CStart_NoOffset <= Task) && (Task <CStart_Error));}

    public:
    /** CStartTaskType(zero based). */
    UTL::IntS Task;
    /** Capture name. */
    const UTL::StringS1D &Names;
    /** An offset in terms of words for each capture. */
    const UTL::UnsignedM1D &Offset;
    /** The maximum number of words to acquire for each capture. */
    const UTL::UnsignedS1D &MaxWords;
    /** Flag to move the capture waveforms from 'Started' to 'Active' state. */
    UTL::BoolS Result;
};

/** A structure used by the DIGITAL_PR_DT_DC_START property. */
struct UTL_Digital_DT_CStartStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_Digital_DT_CStartStruct(const UTL_DigitalCStartStruct &parent, 
				const std::vector<UTL::StringS> &captureList)
	: Parent(parent), CaptureList(captureList){}

    public:
    /** Parent. */
    const UTL_DigitalCStartStruct &Parent;
    /** The list of captures belong to this type driver, filtered from Parent.Names. */
    const std::vector<UTL::StringS> &CaptureList;
};

/** A structure used by the DIGITAL_PR_DC_WAIT property. */
struct UTL_DigitalCWaitStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_DigitalCWaitStruct(const UTL::StringS &name , UTL::BoolM &timeout)
	: Name(name), TimeOut(timeout){}

    public:
    /** Capture name. */
    const UTL::StringS &Name;
    /** Flag to indicate the timeout. */
    UTL::BoolM &TimeOut;
};

/** A structure used by the DIGITAL_PR_DC_WORDC property. */
struct UTL_DigitalCWordCountStruct : public UTL_GENERIC_STRUCT  {

	/** Constructor for initializing the data members. */
    UTL_DigitalCWordCountStruct(const UTL::StringS &name , UTL::UnsignedM &wordCount)
	: Name(name), WordCount(wordCount){}

    public:
    /** Capture name. */
    const UTL::StringS &Name;
    /** The number of capture words collected. */
    UTL::UnsignedM &WordCount;
};

// ******************************************************************
// Structure for use with Sync Reference Services
/** SyncRefTaskType enumeration for Task member. */
enum SyncRefTaskType {
        /** task not used. */
        SBTask_NOUSED,
        /** combined task 1, ConnectSyncRefs(Burst) and task 2, ConnectSyncRefs(Pat). */
        SBTask_ConSyncRefs,
        /** task 5, ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode). */
        SBTask_ConPinRefTrg,
        /** task 6, ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType). */
        SBTask_ConPinRefClk,
        /** task 7, DisconnectSyncRefs(). */
        SBTask_DisconnectAll,
        /** task 8, DisconnectSyncRef(SyncRef). */
        SBTask_DiscSyncRef,
        /** task 9, ConnectFlag(SyncRef, Flag). */
        SBTask_ConSyncFlag,
        /** task 10, DisconnectFlag(SyncRef, Flag). */
        SBTask_DiscSyncFlag,
        /** task 13, ClearSyncRefTriggerLatch(syncRef). */
        SBTask_ClearLatch,
        /** task 14, GetFlagSyncRef(flag). */
        SBTask_GetFlagSyncRef,
        /** Unsupported. */
        SBTask_Error
};

// ******************************************************************
/** States status enumeration for SBstatus member. */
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

/** A structure used by the DIGITAL_PR_SB_EXEC property. */
struct UTL_DigitalSyncRefStruct : public UTL_GENERIC_STRUCT
{
    public:

	/** task1 ConnectSyncRefs(Burst) and task2 ConnectSyncRefs(Pat). */
    UTL_DigitalSyncRefStruct(UTL::IntS task, UTL::IntS burstLoaderID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(burstLoaderID), 
                         SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL),
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(UTL::UTL_VOID) { }

    /** task5 ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
        task6 ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType). */
    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::StringS& syncRef, const UTL::PinM& pin, 
							const UTL::DigitalCmpPathS& cmpPath,
			     const UTL::EdgeTypeS& edgeType, const UTL::DigitalTriggerModeS& triggerMode, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(pin), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(cmpPath),
                         TriggerMode(triggerMode), EdgeType(edgeType),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)       { }

    /** task7 DisconnectSyncRefs(), task8 DisconnectSyncRef(SyncRef), task13 ClearcSyncRefLatch. */
    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::StringS& syncRef = UTL::UTL_VOID, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)       { }

    /** task9 ConnectFlag(SyncRef, Flag), task10 DisconnectFlag(SyncRef, Flag). */
    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::DigitalFlagS & flag, const UTL::StringS& syncRef= UTL::UTL_VOID, UTL::StringS & flagSyncRef = UTL::UTL_VOID)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(syncRef), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(flag), FlagSyncRef(flagSyncRef)           { }

    /** task 14 GetFlagSyncRef(flag). */
    UTL_DigitalSyncRefStruct(UTL::IntS task, const UTL::DigitalFlagS & flag, UTL::StringS& flagSyncRef)
                       : Task(task), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
                         SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL), 
                         TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(flag), FlagSyncRef(flagSyncRef){}

    /** Default constructor. */
    UTL_DigitalSyncRefStruct(UTL::StringS & flagSyncRef = UTL::UTL_VOID)
	                   : Task(SBTask_Error), Pin(UTL::UTL_VOID), SBstatus(SB_STATE_STATUS_VIRGIN),
                         BurstLoaderID(-1), 
			     SyncRef(UTL::UTL_VOID), CmpPath(UTL::DIGITAL_CMP_VOL),
			     TriggerMode(UTL::DIGITAL_TRIGGER_EDGE), EdgeType(UTL::EDGE_RISING),
                         Flag(UTL::DIGITAL_FLAG_GF), FlagSyncRef(flagSyncRef)    { }

    public:
    /** Function member to get the SBstatus. */
    enum SB_STATE_STATUS GetStatus() const           { return SBstatus; }
    /** Function member to set the SBstatus. */
    void SetStatus(enum SB_STATE_STATUS newStatus)   { SBstatus = newStatus; }
    /** Function member to check the existence of Task. */
    bool CheckData()    {return ((SBTask_NOUSED < Task) && (Task <SBTask_Error));}


    public:
    /** SyncRefTaskType(zero based). */
    UTL::IntS                Task;
    /** Digital pins. */
    const UTL::PinM&         Pin;
    /** SB_STATE_STATUS_VIRGIN. */
    SB_STATE_STATUS     SBstatus;
    /** Burst loader ID. */
    UTL::IntS                BurstLoaderID;
    /** Sync reference. */
    const UTL::StringS&      SyncRef;
    /** DigitalCmpPathS(DIGITAL_CMP_VOL, DIGITAL_CMP_VOH). */
    UTL::DigitalCmpPathS     CmpPath;      // EnumS has very low overhead in its constructor, so no need for reference.
    /** DigitalTriggerModeS(DIGITAL_TRIGGER_EDGE, DIGITAL_TRIGGER_PULSE, DIGITAL_TRIGGER_LATCH). */
    UTL::DigitalTriggerModeS TriggerMode;
    /** EdgeTypeS(EDGE_RISING, EDGE_FALLING). */
    UTL::EdgeTypeS           EdgeType;
    /** DigitalFlagS(DIGITAL_FLAG_GF). */
    UTL::DigitalFlagS        Flag;
    /** Sync reference flag name. */
    UTL::StringS &FlagSyncRef;
};

// ***************************************************************************** 

/** A structure used by the DIGITAL_PR_WFCOMPILER_TASK property. It is used by the generic Timing Resolver (aka the Waveform Compiler) to 
communicate different resolve stages and tasks to the phyical driver(s). Besides the event/task, and the PatternSetup ID, this structure also
passes down two integers, named Data1 and Data2. These integer values contain different type of data depending on the event/task. The
following table describes the content of Data1 and Data2 depending on the event:

    @starttable
      @startrow
         @header{ The @ref UTL_WFC_EXEC_EVENTS Event }
         @header{ Content for Data1 }
         @header{ Content for Data2 }
      @endrow
      @startrow
       @cell{ UTL_WFC_RESOLVE_EVENT }
       @cell{ 0 = Implies that no pattern, waveform, or low-speed changes were made since the last resolve stage <br>
              1 = Implies that pattern, waveform, or low-speed changes were made since the last resolve stage }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_COMPILE_EVENT }
       @cell{ 0 = Implies that no pattern, waveform, or low-speed changes were made since the last compile stage<br>
              1 = Implies that pattern, waveform, or low-speed changes were made since the last compile stage }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_EXECUTE_EVENT }
       @cell{ Current flow node ID context. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_PINMODE_LOAD_EVENT}
       @cell{ Not Used }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_CARRY_EVENT }
       @cell{ Current flow node ID context. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_TESTPIN_EVENT }
       @cell{ Not Used }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_REPORT_EVENT }
       @cell{ The integer represents the Pgid for the pins to run the report on. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_WFC_VALIDATE_EVENT }
       @cell{ An integer value used for indenting the output. Each integer value equals to 4 character spaces. }
       @cell{ 0 = Do not show the header in the output stream<br>
              1 = Do show the header in the output stream }
      @endrow
      @startrow
       @cell{ UTL_WFC_DEBUG_DUMP }
       @cell{ Contains the indentation setting (used for formatting the text output). Each integer value equals to 4 character spaces. }
       @cell{ The output stream pointer (FILE *) }
      @endrow
      @startrow
       @cell{ UTL_WFC_INVALID_EVENT }
       @cell{ Not Used }
       @cell{ Not Used }
      @endrow
    @endtable
*/
struct UTLWaveformCompileEventStruct : public UTL_GENERIC_STRUCT
{
    UTLWaveformCompileEventStruct(int event, unsigned int patsetup_id, int data1, int data2) : 
	UTL_GENERIC_STRUCT(), Event(event), PatSetupId(patsetup_id), Data1(data1), Data2(data2)
    {
    }
    int Event;                  ///< The WaveformCompiler event/task, see @ref UTL_WFC_EXEC_EVENTS for a list of event types
    unsigned int PatSetupId;    ///< The ID of the PatternSetup object; it can be used to construct a UTLDigitalSetupSupport object
    int Data1;                  ///< Generic data used for different purposes depending on task, see Detailed Description for more information
    int Data2;                  ///< Generic data used for different purposes depending on task, see Detailed Description for more information
};

// ***************************************************************************** 

/** A structure used by the DIGITAL_PR_BL_TASK property. It is used by the generic burst loader to
communicate different events to the phyical driver(s). Besides the event, this structure also
passes down an integer named Data. This paramter is used for different purposes depending on the event. 
The following table describes the usage depending on the event:

    @starttable
      @startrow
         @header{ The @ref UTL_BL_EventType event }
         @header{ Content for Data }
      @endrow
      @startrow
       @cell{ UTL_BL_CONFIG }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_EVALUATE }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_ALLOCATE }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_START_PATTERN_LOAD }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_END_PATTERN_LOAD }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_DEALLOC_PID }
       @cell{ Used to identify the Pattern identifier. }
      @endrow
      @startrow
       @cell{ UTL_BL_DEALLOC_PMID }
       @cell{ Used to identify the contiguous Pattern Memory identifier. }
      @endrow
      @startrow
       @cell{ UTL_BL_DEBUG_DUMP }
       @cell{ Contains the indentation setting (used for formatting the text output). Each integer value equals to 4 character spaces. }
      @endrow
      @startrow
       @cell{ UTL_BL_QUERY_CONTIG }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_PATTERN_INFO }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY }
       @cell{ Used to identify the Pattern Setup identifier. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_PATTERN_RES_SUMMARY }
       @cell{ Used to identify the Pattern Setup identifier. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_BURST_TYPE_SUMMARY }
       @cell{ Not used. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_BURST_RES_SUMMARY }
       @cell{ Used to identify the Pattern Execution identifier. }
      @endrow
      @startrow
       @cell{ UTL_BL_SUBMIT_FREE_USAGE_INFO }
       @cell{ Not used. }
      @endrow
    @endtable
*/
struct UTLBurstLoadEventStruct : public UTL_GENERIC_STRUCT
{
	/** Constructor for initializing the data members. */
    UTLBurstLoadEventStruct(int event, int data, unsigned int burst) : UTL_GENERIC_STRUCT(), Event(event), Data(data), Burst(burst), Result(false)
    {
    }
    int Event;                  ///< The BurstLoader event, see @ref UTL_BL_EventType for a list of event types
    int Data;                   ///< Generic data used for different purposes depending on task, see Detailed Description for more information
    unsigned int Burst;         ///< Pattern burst loader object identifier (different than pattern burst identifier)
    bool Result;                ///< Returned status information from the physical driver
};

/** A structure used by the DIGITAL_PR_BL_TASK, DIGITAL_PR_DT_BL_TASK property. */
struct UTL_DT_BURST_LOADER_RESULT_STRUCT {
    UTL_DT_BURST_LOADER_RESULT_STRUCT() : Result(false) { }
    /** Pattern load result (defaults to false (no error)). */
    bool Result;
};

/** A structure used by the DIGITAL_PR_BL_TASK, DIGITAL_PR_DT_BL_TASK property. */
struct UTL_DT_BURST_LOADER_EVENT_STRUCT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_DT_BURST_LOADER_RESULT_STRUCT>
{
/** @cond INTERNAL */
private:
    const UTLBurstLoadEventStruct& global_struct;
/** @endcond */
public:
    /** Constructor (with reference to parent UTLBurstLoadEventStruct). */
    UTL_DT_BURST_LOADER_EVENT_STRUCT(const UTLBurstLoadEventStruct& st) : global_struct(st) { }
    /** UTL_BL_EventType event type (UTL_BL_CONFIG, UTL_BL_EVALUATE, ..., UTL_BL_DEBUG_DUMP). */
    int GetEvent() const { return (global_struct.Event); }
    /** Generic data used for different purposes depending on task, see Detailed Description for more information. */
    int GetData() const { return (global_struct.Data); }
    /** Pattern burst loader object identifier (different than pattern burst identifier). */
    unsigned int GetBurst() const { return (global_struct.Burst); }
};

// **************************************************************
// UDIG structure to support UTL::PatternBurst

/** Valid enum for Task of UTL_PAT_BURST_STRUCT */
enum UTL_PAT_BURST_TASK
{
    UTL_PAT_BURST_EVALUATE,             ///< Evaluate task for pattern burst
    UTL_PAT_BURST_ALLOCATE,             ///< Allocate task for pattern burst
    UTL_PAT_BURST_EXECPREP,             ///< Prepare for execution task for pattern burst
    UTL_PAT_BURST_EXECUTE,              ///< Execution task for pattern burst
    UTL_PAT_BURST_DEBUG,                ///< Debug information dumping task for pattern burst (uses File and Indent parameter)
    UTL_PAT_BURST_INVALID               ///< Invalid task for pattern burst (last enumeration in UTL_PAT_BURST_TASK)
};

/** A structure used by the DIGITAL_PR_BURST_TASK property. */
struct UTL_PAT_BURST_STRUCT : public UTL_GENERIC_STRUCT {
    int Task;                           ///< The PattternBurst event/task, see @ref UTL_PAT_BURST_TASK for a list of event types
    bool Result;                        ///< Returned status information from the physical driver
    unsigned int BurstId;               ///< Pattern burst object identifier
    FILE *File;                         ///< Optional file pointer (used for UTL_PAT_BURST_DEBUG task)
    int Indent;                         ///< Optional indentation control (used for UTL_PAT_BURST_DEBUG task)

    /** Constructor with task, burst_id. */
    UTL_PAT_BURST_STRUCT(int task, unsigned int burst_id, FILE *file = NULL, int indent = 0) :
        UTL_GENERIC_STRUCT(), Task(task), Result(true), BurstId(burst_id), File(file), Indent(indent)
    { /* Intentionally left blank */ }
};

// ***************************************************************************** 
/** A structure used by the DIGITAL_PR_AM_AVAIL_CHK property. */
struct UTL_ALIAS_MAP_STRUCT : public UTL_GENERIC_STRUCT {
    bool         Result;                ///< returned status of check 
    int          AliasMapId;            ///< AliasMap object identifier
    int          AliasGroupIndex;       ///< Group index within AliasMap object
    std::string& AvailabilityString;    ///< DigitalType availability return string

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


/** A structure used by the DIGITAL_PR_PATTERN_TASK property. It is used by the generic pattern system to
communicate different tasks to the phyical driver(s). Besides the task, this structure also
passes down an identifier named Id and an integer named Data. These parameters are used for 
different purposes depending on the task. The following table describes the usage depending on the task:

    @starttable
      @startrow
         @header{ The @ref UTL_PatternTask Task }
         @header{ Content for Id }
         @header{ Content for Data }
      @endrow
      @startrow
       @cell{ UTL_LoadPattern }
       @cell{ Used to identify the instrument specific pattern object to be loaded. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_RemapPattern }
       @cell{ Used to identify the instrument specific pattern object to be re-read from the binary pattern file. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_DebugDumpPattern }
       @cell{ Used to identify the instrument specific pattern object for the internal DebugDump feature for debug.  }
       @cell{ Contains the indentation setting (used for formatting the text output). Each integer value equals to 4 character spaces. }
      @endrow
      @startrow
       @cell{ UTL_SetupPatternTranslation }
       @cell{ Used to identify the instrument specific pattern object to be setup for translation. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_TranslatePattern }
       @cell{ Used to identify the instrument specific pattern object to be translated. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_DestructPattern }
       @cell{ Used to identify the instrument specific pattern object to be destroyed. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_DestructPatternLV }
       @cell{ Used to identify the instrument specific pattern load variation object to be destroyed. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_VerifyPattern }
       @cell{ Used to identify the instrument specific pattern object to be verified. }
       @cell{ Not Used }
      @endrow
      @startrow
       @cell{ UTL_DebugDumpTimesetLookup }
       @cell{ Not Used }
       @cell{ Contains the indentation setting (used for formatting the text output). Each integer value equals to 4 character spaces. }
      @endrow
    @endtable
*/

struct UTL_PATTERN_TASK_STRUCT : public UTL_GENERIC_STRUCT {
    int Task;        ///< UTL_PatternTask task, see @ref UTL_PatternTask for a list of task types
    unsigned int Id; ///< Generic identifier used for different purposes depending on task, see Detailed Description for more information
    int Data;        ///< Generic data used for different purposes depending on task, see Detailed Description for more information
    bool Result;     ///< Result of the task.

    /** Constructor with task, id, and data parameters. */
    UTL_PATTERN_TASK_STRUCT(int task, unsigned int id, int data) : Task(task), Id(id), Data(data), Result(true)   {  }
};

struct UTL_PAT_SYNCREF_MAP_TASK_STRUCT : public UTL_GENERIC_STRUCT {
    int SyncRefId;
    int PatId;
    std::vector<UTL_PatternTrigger> Triggers;

UTL_PAT_SYNCREF_MAP_TASK_STRUCT(int patid, int syncrefid, const std::vector<UTL_PatternTrigger>& triggers): SyncRefId(syncrefid), PatId(patid), Triggers(triggers) {}
};

// **************************************************************

/** Enumeration for each of the Stored State tasks */
enum UTL_SS_TASK
{
    UTL_SS_CREATE,    ///< The creation of a Stored State 
    UTL_SS_DELETE,    ///< The deletion of a Stored State 
    UTL_SS_OPEN,      ///< The open event of a Stored State recording
    UTL_SS_CLOSE,     ///< The close event of a Stored State recording
    UTL_SS_EXECUTE    ///< The execution of a Stored State 
};

/** A structure used by the DIGITAL_PR_SS_TASK property. */
struct UTL_SS_TASK_STRUCT : public UTL_GENERIC_STRUCT {
private:
    int                     Task;
    unsigned int            StoredStateId;
    UTL_StoredStateType     Type;
    unsigned int            Result;

public:
    /** Constructor with input parameters: <br>
        Task - The Stored State event/task, see @ref UTL_SS_TASK for a list of event types<br>
        Stored State ID - The ID used as a handle for this Stored State<br> */
    UTL_SS_TASK_STRUCT(int task, unsigned int storedStateId) :
        Task(task), StoredStateId(storedStateId), Type(UTL_SEQUENTIAL), Result(0) { }

    /** Constructor with input parameters: <br>
        Task - The Stored State event/task, see @ref UTL_SS_TASK for a list of event types<br>
        Type - The type of Stored State, see UTL_StoredStateType for a list of Stored State types<br>
        Stored State ID - The ID used as a handle for this Stored State<br> */
    UTL_SS_TASK_STRUCT(int task, UTL_StoredStateType type, unsigned int storedStateId) :
        Task(task), StoredStateId(storedStateId), Type(type), Result(0) { }
    
    /** Returns the Stored State event/task, see @ref UTL_SS_TASK for a list of event types */
    unsigned int GetTask() const { return (Task); }

    /** Returns the ID handle for this Stored State */
    unsigned int GetStoredStateId() const { return (StoredStateId); }

    /** Returns the type of the Stored State, see UTL_StoredStateType for a list of Stored State types */
    UTL_StoredStateType GetStoredStateType() const { return (Type); }

    /** Returns the result of the Stored State operation */  
    bool GetResult() const { return Result; }

    /** Sets the result of the Stored State operation */  
    void SetResult(bool status) { Result = status; }
};

/** A structure used by the infrastructure driver (global driver) upon a DIGITAL_PR_SS_TASK property call. This structure is dispactched to each of the digital type drivers for Stored State operation tasks. */
struct UTL_SS_TASK_STRUCT_DT : public UTL_GENERIC_STRUCT_PER_DRIVER<UTL_BOOL_RESULTS_STRUCT>
{
private:
    const UTL_SS_TASK_STRUCT& ParentStruct;    // const reference to parent struct
    
public:
    /** Constructure using UTL_SS_TASK_STRUCT */
    UTL_SS_TASK_STRUCT_DT(const UTL_SS_TASK_STRUCT& parent) : ParentStruct(parent) { }

    /** Returns the Stored State event/task, see @ref UTL_SS_TASK for a list of event types */
    unsigned int GetTask() const { return (ParentStruct.GetTask()); }

    /** Returns the ID handle for this Stored State */
    unsigned int GetStoredStateId() const { return (ParentStruct.GetStoredStateId()); }

    /** Returns the type of the Stored State, see UTL_StoredStateType for a list of Stored State types */
    UTL_StoredStateType GetStoredStateType() const { return (ParentStruct.GetStoredStateType()); }
};

   
// ***************************************************************************** 

/** @cond INTERNAL */
/** Valid enum for Task of DIGITAL_PR_SEGMENT_CONTEXT */
enum UTL_SEGMENT_CONTEXT_EVENTS {
    UTL_SET_TEST_SEGMENT_CXT_EVENT,            ///< Task of setting TestGroup segment context, coming in scope
    UTL_ENABLE_TEST_SEGMENT_CXT_EVENT,         ///< Task of enabling of TestGroup segment context (when switching between TestGroup under Concurrent Test control)
    UTL_ENABLE_DOMAIN_SEGMENT_CXT_EVENT,       ///< Enabling of individual segment context (when switching between section under Concurrent Test control)
    UTL_ABORT_PATTERN_EVENT                    ///< Task to abort digital pattern (if running)
};

/** A structure used by the DIGITAL_PR_SEGMENT_CONTEXT property (only applicable for X-Series digital), replaced by DIGITAL_PR_PROGRAM_SECTION property. */
struct UTLSegmentContextEventStruct : public UTL_GENERIC_STRUCT
{
    /** Constructor with event, id parameter. */
    UTLSegmentContextEventStruct (int event, unsigned int param) :
        UTL_GENERIC_STRUCT (),
        Event (event),
        Param (param)
    {
        // Intentionally kept blank
    }
    int Event;                  ///< The Segmentcontext event/task, see UTL_SEGMENT_CONTEXT_EVENTS for a list of event types
    unsigned int Param;         ///< Digital pattern setup identifier
}; // struct UTLSegmentContextEventStruct
/** @endcond */

// ***************************************************************************** 

/** A structure used by the DIGITAL_PR_INITIALIZE property. */
struct UTL_DigitalDefaultsStruct : public UTL_GENERIC_STRUCT
{
	/** Constructor for initializing the data members by default values: invalidFloat - 2.0 raised to the power of 33, invalidInt - 2147483630,
	    timeout - 600sec, connectStates - CONNECT_OFF, levels - 0.0, rlv - 0.0, flags - false, drvMode - DIGITAL_DRV_MODE_OFF,
	    cmpMode - DIGITAL_CMP_MODE_MASK, loadMode - DIGITAL_LD_MODE_OFF. */
	UTL_DigitalDefaultsStruct(int pinSize) :
		invalidFloat(std::pow(2.0,33)), invalidInt(2147483630), timeout(600), flags(false),
		connectStates(pinSize, UTL::CONNECT_OFF),	levels(pinSize, 0), rlv(pinSize, 0.0), 
		drvMode(pinSize, UTL::DIGITAL_DRV_MODE_OFF), cmpMode(pinSize, UTL::DIGITAL_CMP_MODE_MASK),
		loadMode(pinSize, UTL::DIGITAL_LD_MODE_OFF)
	{ 
	}

	/** Invalid float value. */
	UTL::FloatS invalidFloat;
	/** Invalid integer value. */
	UTL::IntS   invalidInt;
	/** Timeout. */
	UTL::FloatS timeout;
	/** Flags. */
	UTL::BoolS flags;
	/** Connection states. */
	UTL::ConnectStateM1D connectStates;
	/** Levels. */
	UTL::FloatM1D levels;
	/** Resistive load value. */
	UTL::FloatM1D rlv;
	/** Driver mode. */
	UTL::DigitalDrvModeM1D drvMode;
	/** Compare mode. */
	UTL::DigitalCmpModeM1D cmpMode;
	/** Load mode. */
	UTL::DigitalLoadModeM1D loadMode;
};

// ***************************************************************************** 

/// Task list for the UTL_DIGITAL_CONNECT_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_DIGITAL_CONNECT_PATH_TASK
{
    /// Task for the Connect statement
    UTL_DIGITAL_CONNECT_TASK,
    /// Task for the Disconnect statement
    UTL_DIGITAL_DISCONNECT_TASK
};

/// A structure for passing to the DIGITAL_PR_CONNECT_SETUP property.
struct UTL_DIGITAL_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
{
    /// Task to execute (UTL_DIGITAL_CONNECT_TASK, UTL_DIGITAL_DISCONNECT_TASK)
    const UTL_DIGITAL_CONNECT_PATH_TASK Task;
    /// Connect path (DIGITAL_DCL_TO_DUT, DIGITAL_ALL_PATHS, DIGITAL_LIN_DCL_TO_DUT, DIGITAL_CAN_DCL_TO_DUT)
    const UTL::DigitalConnectPathS& Path;
    /// SmartMatrix control flag.  true = Matrix not affected. false = whole path is controlled.
    const bool InstrToMatrixOnly;

    /// Constructor
    UTL_DIGITAL_CONNECT_STRUCT (const UTL_DIGITAL_CONNECT_PATH_TASK task,
                                const UTL::DigitalConnectPathS& path,
                                bool iToMOnly = false) :
        Task(task), Path(path), InstrToMatrixOnly(iToMOnly)
    { /* Intentionally left blank */ }
};

// ***************************************************************************** 

/** @cond INTERNAL */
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
/** @endcond */

// ******************************************************************

/// Structure for use with DIGITAL_PR_PIN_EVENT_TRIGGER_TASK
struct UTL_DigitalEventTriggerStruct : public UTL_GENERIC_STRUCT
{
    /// Connection Constructor.
    UTL_DigitalEventTriggerStruct(int id, const UTL::DigitalCmpPathS &path)
        : EventId(id), CmpPath(path), Disconnect(false) { }

    /// Disconnect Constructor.
    UTL_DigitalEventTriggerStruct(int id)
        : EventId(id), CmpPath(UTL::DIGITAL_CMP_VOH), Disconnect(true) { }

    int   EventId;
    int   CmpPath;
    bool  Disconnect;
};

/** A structure used by the DIGITAL_PR_MUX_PIN_GROUP property. */
struct UTL_MUX_PIN_GROUP_STRUCT : public UTL_GENERIC_STRUCT
{
public:
    /** Constructor for initializing the data members */
    UTL_MUX_PIN_GROUP_STRUCT () { }

    /** Array of Pins which are grouped for mux mode. This is an output from driver. */
    std::vector <UTL::PinM> partnerPinsVector;
    /** The masterPin is one of the pins in the partnerPinsVector. This is an output from driver */
    UTL::PinM masterPin;
    /** The displayable site. This is an input to driver */
    UTL::SITE site;
};

/** Enumerated type to convey the state of the comparators (VOL / VOH) */
enum UTL_LOW_HIGH_CMP_STATE
{
    /** Conveys the OFF state of a comparator */
    UTL_LOW_HIGH_CMP_STATE_OFF,
    /** Conveys the ON state of a comparator */
    UTL_LOW_HIGH_CMP_STATE_ON,
    /** Conveys the UNKNOWN state of a comparator; for example, in simulation mode.  */
    UTL_LOW_HIGH_CMP_STATE_UNKNOWN, 
};

// ******************************************************************
// Structure for reading measured Comparator State for GDT display
/** A structure used by the DIGITAL_PR_MEAS_CMP_STATE property. */
struct UTL_MEAS_CMP_STATE_STRUCT : public UTL_GENERIC_STRUCT
{
    /** The current compare state */
    UTL::DigitalCmpStateM1D& cmpState;
    /** The current state of the high comparator */
    UTL::EnumM1D<UTL_LOW_HIGH_CMP_STATE>& highCmpState;
    /** The current state of the low comparator */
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

/** DIGITAL driver property IDs. */
namespace UTL {
enum DIGITAL_PR {
        DIGITAL_PR_INVALID = -1,

        /** Property to set/get the VIL level of the DCL pin driver. Called by generic driver SetVil, SetVihVil, GetVil.
            This is a pin-based property and operates on the UTL::FloatM1D array.*/
        DIGITAL_PR_VIL,
        /** Property to set/get the VIH level of the DCL pin driver. Called by generic driver SetVih, SetVihVil, GetVih.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VIH,

        /** @cond INTERNAL */
        DIGITAL_PR_EXEC_LEVELS,
        /** @endcond */

        /** Property to set/get the VOH level of the DCL comparator. Called by generic driver SetVoh, SetVohVol, GetVoh.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VOH,
        /** Property to set/get the VOL level of the DCL comparator. Called by generic driver SetVol, SetVohVol, GetVol.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VOL,
        /** Property to set/get the IOH level of the DCL load circuit. Called by generic driver SetIoh, SetIohIol, GetIoh.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_IOH,
        /** Property to set/get the IOH range of the DCL load circuit. Called by generic driver SetIoh, GetIohRange.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_IOHR,
        /** Property to set/get the IOL level of the DCL load circuit. Called by generic driver SetIol, SetIohIol, GetIol.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_IOL,
        /** Property to set/get the IOL range of the DCL load circuit. Called by generic driver SetIol, GetIolRange.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_IOLR,
        /** Property to set/get the VREF level of the DCL load circuit. Called by generic driver SetVref, SetIohIol, GetVref.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VREF,
        /** Property to set/get the resistive load value. Called by generic driver SetRlv, GetRlv.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_RLV,
        /** Property to set/get the high level of voltage clamp. Called by generic driver SetVch, SetVchVcl, GetVch.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VCH,
        /** Property to set/get the low level of voltage clamp. Called by generic driver SetVcl, SetVchVcl, GetVcl.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VCL,
        /** Model interface property called by UTL_UpdateLevelsMCL. It is called whenever the MCL entries for a Levels column of type Digital need to be created / updated.
            This is a pin-based property and operates on a UTLLevelsStruct data structure. */
        DIGITAL_PR_LVL_INTR,
        /** Property to set/get the DCL pin driver mode. Called by generic driver SetDriveMode, GetDriveMode.
            This is a pin-based property and operates on the UTL::DigitalDrvModeM1D enum. */
        DIGITAL_PR_DRVMODE,
        /** Property to set/get the DCL compare mode. Called by generic driver SetCompareMode, GetCompareMode.
            This is a pin-based property and operates on the UTL::DigitalCmpModeM1D enum. */
        DIGITAL_PR_CMPMODE,
        /** Property to set/get the DCL load mode. Called by generic driver SetLoadMode, GetLoadMode.
            This is a pin-based property and operates on the UTL::DigitalLoadModeM1D enum. */
        DIGITAL_PR_LOADMODE,

        /** @cond INTERNAL */
        DIGITAL_PR_DIFFMODE,            // Note: Usage of DIGITAL_PR_DIFFMODE property has been removed from DIGITAL generic API, but left for internal use by the WFCompiler.
        /** @endcond */

        /** Property to set/get the DCL pin driver state. Called by generic driver SetDriveState, GetDriveState.
            This is a pin-based property and operates on the UTL::DigitalDrvStateM1D enum. */
        DIGITAL_PR_DRVSTATE,
        /** Property to read the DCL compare state. Called by generic driver ReadCompareState.
            This is a pin-based property and operates on the DigitalCmpStateM1D enum. */
        DIGITAL_PR_CMPSTATE,
        /** Property to test the DCL compare state (in conjunction with DIGITAL_PR_TESTPIN). Called by generic driver TestCompareState.
            This is a pin-based property and operates on the DigitalCmpStateM1D enum. */
        DIGITAL_PR_TESTSTATE,
        /** Property to test the DCL compare state (in conjunction with DIGITAL_PR_TESTSTATE). Called by generic driver TestCompareState.
            This is a pin-based property and operates on the UTL::TMResultM1D enum. */
        DIGITAL_PR_TESTPIN,
        /** Property to connect/disconnect the DUT to DCL circuit and get connection state. Called by generic driver Connect, Disconnect, GetConnectState.
            This is a pin-based property and operates on the UTL::ConnectStateM1D enum. */
        DIGITAL_PR_DCL_PATH,
        /** Property to get the connection state from DUT to Analog Bus lines. Called by generic driver GetConnectState.
            This is a pin-based property and operates on the UTL::ConnectStateM1D enum. */
        DIGITAL_PR_ABUS_PATH,
        /** Property to disconnect DUT from the DCL circuit (does not affect the PPMU connection). Called by generic driver Disconnect.
            This is a pin-based property and operates on the UTL::ConnectStateM1D enum. */
        DIGITAL_PR_ALL_PATH,
        /** Property to connect/disconnect the DUT to LIN DCL circuit and get connection state. Called by generic driver GetConnectState.
            This is a pin-based property and operates on the UTL::ConnectStateM1D enum. */
        DIGITAL_PR_LIN_DCL_PATH,
        /** Property to connect/disconnect the DUT to CAN DCL circuit and get connection state. Called by generic driver GetConnectState.
            This is a pin-based property and operates on the UTL::ConnectStateM1D enum. */
        DIGITAL_PR_CAN_DCL_PATH,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_000,
        /** @endcond */

        /** Property to modify loop/repeat count setting of the LOOP/RPT microinstruction. Called by generic driver ModifyLoopCounter, ModifyRepeatCounter.
            This is a non-pin-based property and operates on the UTL_ModCounterStruct data structure. */
        DIGITAL_PR_MC_DATA,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_001,
        /** @endcond */

        /** Property to start, execute and test the pattern. Called by generic driver StartPattern, ExecutePattern, TestPattern.
            This is a non-pin-based property and operates on the UTL::IntS array. */
        DIGITAL_PR_PB_PAT_START,
        /** Property to get the results of pattern burst execution. Called by generic driver TestPattern, WaitForPatternResult.
            This is a non-pin-based property and operates on the UTL::TMResultM enum. */
        DIGITAL_PR_PB_PAT_RES,
        /** Property to abort a running pattern or wait for its termination (or time out). Called by generic driver AbortPattern, WaitForPattern, WaitForPatternResult.
            This is a non-pin-based property and operates on the UTL::IntS array. */
        DIGITAL_PR_PB_PAT_TASK,
        /** Property to check the pattern is running or not. Called by generic driver ReadPatternStatus.
            This is a non-pin-based property and operates on the UTL::DigitalPatternStatusM enum. */
        DIGITAL_PR_PB_PAT_STAT,
        /** Property to read per-site, per-pin fail counts from last pattern burst execution.
            This is a pin-based property and called by Search. */
        DIGITAL_PR_PB_PAT_PIN_FAILS,
        /** Property to set/get the pattern subroutine address for the JSRI microinstruction (in conjunction with DIGITAL_PR_PB_JSRI_LABEL_ID).
            Called by generic driver SetJSRIAddress, GetJSRIAddress. This is a non-pin-based property and operates on the StringM array. */
        DIGITAL_PR_PB_JSRI,
        /** Property to set the pattern subroutine address for the JSRI microinstruction (in conjunction with DIGITAL_PR_PB_JSRI). Called by generic driver SetJSRIAddress.
            This is a non-pin-based property and operates on the IntM array. */
        DIGITAL_PR_PB_JSRI_LABEL_ID,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_002,
        /** @endcond */

        /** Property to set/read the digital hardware flag. Called by generic driver SetFlag, ReadFlag.
            This is a non-pin-based property and operates on the UTL_DigitalFlagStruct data structure. */
        DIGITAL_PR_FL_FVAL,
        /** Property to read the digital hardware flag. Called by generic driver ReadFlag.
            This is a pin-based property and operates on the UTL_DigitalFlagStruct data structure. */
        DIGITAL_PR_FL_EXEC,
        /** Property to wait for the pattern to set a flag to a given value. Called by generic driver WaitForFlag.
            This is a non-pin-based property and operates on the UTL_DigitalFlagStruct data structure. */
        DIGITAL_PR_FL_WVAL,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_003,
        /** @endcond */

        /** Property to read the status of a digital counter. Called by generic driver ReadCounter.
            This is a non-pin-based property and operates on the UTL_DigitalFlagStruct data structure. */
        DIGITAL_PR_FL_GEXEC,
        /** Property to read the status of a digital counter. Called by generic driver ReadCounter.
            This is a pin-based property and operates on the UTL_DigitalFlagStruct data structure. */
        DIGITAL_PR_FL_PCNTR,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_004,
        /** @endcond */

        /** Property to set/get the pattern burst timeout. Called by generic driver SetTimeout, GetTimeout.
            This is a non-pin-based property and operates on the UTL::FloatS array. */
        DIGITAL_PR_TIMEOUT,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_005,
        /** @endcond */

        /** Property to execute the specified pattern and return packed data representing failing cycles.
            Called by generic driver CaptureFailCycles, CaptureDomainFailCycles, CaptureAllCycles, CaptureAllDomainCycles.
            This is a pin-based property and operates on the UTL_CaptureFailsStruct data structure. */
        DIGITAL_PR_CF_EXEC,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_006,
        DIGITAL_PR_SPARE_007,
        DIGITAL_PR_SPARE_008,
        DIGITAL_PR_SPARE_009,
        DIGITAL_PR_SPARE_010,
        DIGITAL_PR_SPARE_011,
        DIGITAL_PR_SPARE_012,
        DIGITAL_PR_SPARE_013,
        /** @endcond */

        /** Property to define a parallel send on the specified digital pins and clear the given send. Called by generic driver DefineParallelSend, ClearSend, ClearAllSends.
            This is a non-pin-based property and operates on the UTL_DigitalPSendStruct data structure. */
        DIGITAL_PR_DS_PSEND,
        /** Property to define a serial send on the specified digital pins. Called by generic driver DefineSerialSend.
            This is a non-pin-based property and operates on the UTL_DigitalSSendStruct data structure. */
        DIGITAL_PR_DS_SSEND,
        /** Property to load the memory allocated for a given send with data. Called by generic driver LoadSend.
            This is a non-pin-based property and operates on the UTL_DigitalSDataStruct data structure. */
        DIGITAL_PR_DS_SDATA,
        /** Property to enable the sends to be performed during the subsequent pattern execution. Called by generic driver StartSend.
            This is a non-pin-based property and operates on the UTL_DigitalSStartStruct data structure. */
        DIGITAL_PR_DS_START,
        /** Property to get the constraints of Register Send word size. Called by generic driver GetConstraints.
            This is a pin-based property and operates on the unsigned int type. */
        DIGITAL_PR_RS_WORD_SIZE,
        /** Property to get the constraints of DSP Send word size. Called by generic driver GetConstraints.
            This is a pin-based property and operates on the unsigned int type. */
        DIGITAL_PR_DS_WORD_SIZE,
        /** Property to define a parallel capture on the specified digital pins and clear the given capture.
            Called by generic driver DefineParallelCapture, ClearCapture, ClearAllCaptures.
            This is a non-pin-based property and operates on the UTL_DigitalPCaptStruct data structure. */
        DIGITAL_PR_DC_PCAPT,
        /** Property to define a serial capture on the specified digital pins. Called by generic driver DefineSerialCapture.
            This is a non-pin-based property and operates on the UTL_DigitalSCaptStruct data structure. */
        DIGITAL_PR_DC_SCAPT,
        /** Property to enable the captures to be acquired during the subsequent pattern execution. Called by generic driver StartCapture.
            This is a non-pin-based property and operates on the UTL_DigitalCStartStruct data structure. */
        DIGITAL_PR_DC_START,
        /** Property to read the capture data. Called by generic driver ReadCapture.
            This is a non-pin-based property and operates on the UTL_DigitalCReadStruct data structure. */
        DIGITAL_PR_DC_RCAPT,
        /** Property to read the number of words collected for specified capture. Called by generic driver ReadCaptureWordCount.
            This is a non-pin-based property and operates on the UTL_DigitalCWordCountStruct data structure. */
        DIGITAL_PR_DC_WORDC,
        /** Property to indicate if a capture has completed or timed out. Called by generic driver WaitForCapture.
            This is a non-pin-based property and operates on the UTL_DigitalCWaitStruct data structure. */
        DIGITAL_PR_DC_WAIT,
        /** Property to get the constraints of capture word size. Called by generic driver GetConstraints.
            This is a pin-based property and operates on the unsigned int type. */
        DIGITAL_PR_DC_WORD_SIZE,
        /** Property to connect/disconnect Sync References to digital pins. Called by generic driver ConnectSyncRefs, ConnectSyncRefTrigger,
            ConnectSyncRefClock, DisconnectSyncRefs, ClearSyncRefTriggerLatch, ConnectFlag, DisconnectFlag, GetFlagSyncRef.
            This is a non-pin-based property and operates on the UTL_DigitalSyncRefStruct data structure. */
        DIGITAL_PR_SB_EXEC,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_014,
        DIGITAL_PR_SPARE_015,
        DIGITAL_PR_SPARE_016,
        DIGITAL_PR_SPARE_017,
        DIGITAL_PR_SPARE_018,
        DIGITAL_PR_SPARE_019,
        DIGITAL_PR_SPARE_020,
        DIGITAL_PR_SPARE_021,
        DIGITAL_PR_SPARE_022,
        /** @endcond */

        /** Property to perform various pattern burst loader related tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_BL_EventType and uses UTLBurstLoadEventStruct data structure to convery task and related parameters. */
        DIGITAL_PR_BL_TASK,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_023,
        /** @endcond */

        /** Property to perform various pattern object related tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_PatternTask and uses UTL_PATTERN_TASK_STRUCT data structure to convery task and related parameters. */
        DIGITAL_PR_PATTERN_TASK,   
        /** Property used by the SyncReference resolver to notify the pattern system which physical pattern trigger resources were assigned to the
          pattern trigger references. This is needed by the pattern loader */
        DIGITAL_PR_MAP_SYNCREFS_TASK,

        /** A property, used by the model interface, to inform the physical drivers to execute their timing related MCL entries */
        DIGITAL_PR_MCL_EXEC,

        /** @cond INTERNAL */
        DIGITAL_PR_MCL_LEVELS,
        /** @endcond */

        /// A property, used by the model interface, to inform the physical drivers to process a Stored State task
        DIGITAL_PR_SS_TASK,

        /** Property to perform various pattern translation related tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_TRANSL_TASK and uses UTL_TRANSL_TASK_STRUCT data structure to convery task and related parameters. */
        DIGITAL_PR_TRANSL_TASK, 

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_024,
        /** @endcond */

        /** @cond INTERNAL */
        DIGITAL_PR_PT_INTR,
        /** @endcond */

        /** Property for fixture calibration. Called by generic driver CalibrateFixture.
            This is a pin-based property and operates on the UTL_CalibrateFixtureStruct data structure. */
        DIGITAL_PR_CAL_FIXTURE,
        /** Property for fixture calibration. Called by generic driver CalibrateTiming.
            This is a pin-based property and operates on the UTL_CalibrateTimingStruct data structure. 
            This property will be depricated, it is replaced by DIGITAL_PR_PHASED_FIXTURE_CAL.
	*/
        DIGITAL_PR_CAL_TIMING,
        /** Property to check the calibration file status. Called by generic driver CalibrateFixture, CalibrateTiming.
            This is a pin-based property and operates on the UTL_CalFileStatusStruct data structure. 
            This property will be depricated, it is replaced by DIGITAL_PR_PHASED_FIXTURE_CAL.
        */
        DIGITAL_PR_CALFILE_STATUS,

        /** Property for fixture calibration which is executed in phases. Called by ModelInterface UTL_CalibrateFixture method
            This is a pin-based property and operates on the UTL_PhasedFixedCalStruct data structure. 
        */
	DIGITAL_PR_PHASED_FIXTURE_CAL,
        /** Property to execute the response log portion of waveform capture. Called by waveform capture.
         */
        DIGITAL_PR_WFCP_TRI_LEVEL_EXEC,
        /** Property to execute the scope log portion of waveform capture. Called by waveform capture.
         */
        DIGITAL_PR_WFCP_SCOPE_EXEC,
        /** Property to save hardware state prior to waveform capture. Called by waveform capture.
         */
        DIGITAL_PR_WFCP_SAVE,
        /** Property to restore hardware state after waveform capture. Called by waveform capture.
         */
        DIGITAL_PR_WFCP_RESTORE,
        /** Property used by the drivers to inform waveform capture how many pattern executions they require to
          do TRI_LEVEL_EXEC and SCOPE_EXEC. */
        DIGITAL_PR_WFCP_PROGRESS_CALC,
        /** Property to initialize the digital pins. Called by generic driver Initialize.
            This is a pin-based property and operates on the UTL_DigitalDefaultsStruct data structure. */
        DIGITAL_PR_INITIALIZE,
        /** Property to set/get invalid float value. Called by generic driver SetInvalidFloatValue, GetInvalidFloatValue.
            This is a non-pin-based property and operates on the UTL::FloatS array. */
        DIGITAL_PR_INVALID_FLOAT,
        /** Property to set/get invalid integer value. Called by generic driver SetInvalidIntegerValue, GetInvalidIntegerValue.
            This is a non-pin-based property and operates on the UTL::IntS array. */
        DIGITAL_PR_INVALID_INT,

        /// A property, used by the model interface, to program the master clock of the system (defaulted to 50MHz)
        DIGITAL_PR_MASTER_CLOCK,

        /** @cond INTERNAL */
        DIGITAL_PR_ABUS_CONNECT_QUERY,
        DIGITAL_PR_ABUS_CONNECT_SETUP,
        DIGITAL_PR_MCL_TIMING,                  // Used by MCL execution to convery timing information to the global driver
        /** Property to perform test, digital context based tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_SEGMENT_CONTEXT_EVENTS and uses UTLSegmentContextEventStruct data structure to convery task and related parameters. */
        DIGITAL_PR_SEGMENT_CONTEXT,
        /** @endcond */

        // Digital Type Properties (Used internally by Global Digital driver for calling Digital Type drivers)
        // Levels properties
        /// The Digital Type property for DIGITAL_PR_MCL_EXEC
        DIGITAL_PR_DT_MCL_EXEC,
        // pattern burst properties
        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_025,
        DIGITAL_PR_SPARE_026,
        /** @endcond */
        /** Digital Type Property to wait for last pattern burst to be completed.
            This is a non-pin-based property called by global physical driver to wait for pattern burst to finish. */
        DIGITAL_PR_DT_PB_WAIT_DONE,
        /** Digital Type Property to update the datalog cache UTLDigitalDlogCache with failing pin / cycle information.
            This is a non-pin-based property called by global physical burst driver which updates their UTLDigitalDlogSiteCache per UTLDigitalDlogSliceCache used.  */
        DIGITAL_PR_DT_PB_CACHE_FC,
        /** The Digital Type property for DIGITAL_PR_PB_JSRI_LABEL_ID. */
        DIGITAL_PR_DT_PB_SET_JSRI,
        /** Digital Type Property to abort last pattern burst.
            This is a non-pin-based property called by global physical driver to unconditionally stop digital pattern sub-system. */
        DIGITAL_PR_DT_PB_ABORT,
        /** Digital Type Property to perform re-execution of last executed pattern burst.
            This is a non-pin-based property called to re-execute the last executed pattern burst (Used by digital Search)  */
        DIGITAL_PR_DT_PB_SET_EXEC_LAST,
        /** Digital Type Property to update various run-time pattern burst setup information.
            This is a non-pin-based property called before generating pattern START event. Typical use is to cache the datalog setup, update expected burst result based on task, and post deferred JSRI setup. */
        DIGITAL_PR_DT_PB_STARTED,
        /** Digital Type Property to identify whether to generate RESUME event or START event to start new pattern burst.
            This is a non-pin-based property called from global physical driver. If all involved digital types are executing KeepAlive pattern, RESUME event is generated to start new pattern burst, else START event is generated. */
        DIGITAL_PR_DT_PB_KAP_RES,
        /** The Digital Type property for DIGITAL_PR_PB_PAT_RES. */
        DIGITAL_PR_DT_PB_PAT_RES,
        /** The Digital Type property for DIGITAL_PR_PB_PAT_STAT. */
        DIGITAL_PR_DT_PB_PAT_STAT,
        /** The Digital Type property for DIGITAL_PR_PB_PAT_PIN_FAILS. */
        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
        /** The Digital Type property for DIGITAL_PR_MC_DATA. */
        DIGITAL_PR_DT_MC_DATA,
        /** The Digital Type property for DIGITAL_PR_FL_FVAL. */
        DIGITAL_PR_DT_FL_FVAL,
        /** The Digital Type property for DIGITAL_PR_FL_EXEC. */
        DIGITAL_PR_DT_FL_EXEC,
        /** The Digital Type property for DIGITAL_PR_FL_WVAL. */
        DIGITAL_PR_DT_FL_WVAL,
        /** The Digital Type property for DIGITAL_PR_FL_GEXEC. */
        DIGITAL_PR_DT_FL_GEXEC,
        /** The Digital Type property for DIGITAL_PR_FL_PCNTR. */
        DIGITAL_PR_DT_FL_PCNTR,
        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_027,
        DIGITAL_PR_SPARE_028,
        /** @endcond */

        /** The Digital Type property for DIGITAL_PR_CF_EXEC. */
        DIGITAL_PR_DT_CF_EXEC,
        /** The Digital Type property for DIGITAL_PR_DS_PSEND. */
        DIGITAL_PR_DT_DS_PSEND,
        /** The Digital Type property for DIGITAL_PR_DS_SSEND. */
        DIGITAL_PR_DT_DS_SSEND,
        /** The Digital Type property for DIGITAL_PR_DS_SDATA. */
        DIGITAL_PR_DT_DS_SDATA,
        /** The Digital Type property for DIGITAL_PR_DS_START. */
        DIGITAL_PR_DT_DS_START,
        /** The Digital Type property for DIGITAL_PR_DC_PCAPT. */
        DIGITAL_PR_DT_DC_PCAPT,
        /** The Digital Type property for DIGITAL_PR_DC_SCAPT. */
        DIGITAL_PR_DT_DC_SCAPT,
        /** The Digital Type property for DIGITAL_PR_DC_START. */
        DIGITAL_PR_DT_DC_START,
        /** The Digital Type property for DIGITAL_PR_DC_RCAPT. */
        DIGITAL_PR_DT_DC_RCAPT,
        /** The Digital Type property for DIGITAL_PR_DC_WORDC. */
        DIGITAL_PR_DT_DC_WORDC,
        /** The Digital Type property for DIGITAL_PR_DC_WAIT. */
        DIGITAL_PR_DT_DC_WAIT,
        /** The Digital Type property for DIGITAL_PR_SB_EXEC. */
        DIGITAL_PR_DT_SB_EXEC,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_029,
        /** @endcond */

        //Model Interface
        /** The Digital Type property for DIGITAL_PR_BURST_TASK. */
        DIGITAL_PR_DT_BURST_TASK,
        /** The Digital Type property for DIGITAL_PR_BL_TASK. */
        DIGITAL_PR_DT_BL_TASK,
        /** The Digital Type property for DIGITAL_PR_PATTERN_TASK. */
        DIGITAL_PR_DT_PATTERN_TASK,
        /** Property used by the SyncReference resolver to notify the pattern system which physical pattern trigger resources were assigned to the
          pattern trigger references. This is needed by the pattern loader */
        DIGITAL_PR_DT_SR_MAPPING_TASK,
        /** The Digital Type property for DIGITAL_PR_SS_TASK. */
        DIGITAL_PR_DT_SS_TASK,
        /** The Digital Type property for DIGITAL_PR_TRANSL_TASK. */
        DIGITAL_PR_DT_TRANSL_TASK,

        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_030,
        /** @endcond */

        /** The Digital Type property for DIGITAL_PR_MASTER_CLOCK. */
        DIGITAL_PR_DT_MASTER_CLOCK,
        /** The Digital Type property for DIGITAL_PR_WFCP_TRI_LEVEL_EXEC. */
        DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
        /** The Digital Type property for DIGITAL_PR_WFCP_SCOPE_EXEC. */
        DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
        /** The Digital Type property for DIGITAL_PR_WFCP_SAVE. */
        DIGITAL_PR_DT_WFCP_SAVE,
        /** The Digital Type property for DIGITAL_PR_WFCP_RESTORE. */
        DIGITAL_PR_DT_WFCP_RESTORE,
        /** The Digital Type property for DIGITAL_PR_WFCP_PROGRESS_CALC. */
        DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
        /** The Digital Type property for DIGITAL_PR_PROGRAM_SECTION. */
        DIGITAL_PR_DT_PROGRAM_SECTION,
        /** @cond INTERNAL */
        DIGITAL_PR_SPARE_031,
        /** @endcond */

        /** A property, used by the model interface, to inform the physical drivers that the MCL call completed */
        DIGITAL_PR_POST_MCL_EXEC,
        /** A property, used by the global driver to inform the digital type drivers to perform their moon alignment. */
        DIGITAL_PR_DT_MOON_ALIGN_EVENT,

        /** A property used to qualify the vector speed of the digital instrument against the purchased speed license.*/
        DIGITAL_PR_DT_SPEED_LIC_CHK,
        /** Property to update composite calibration tables.
            This is a non-pin-based property called one time after the calibration flow has been executed to update composite calibration tables. */
        DIGITAL_PR_CAL_EVENT,

        // new UDIG events
        /** Property to perform various pattern burst execution related tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_PAT_BURST_TASK and uses UTL_PAT_BURST_STRUCT data structure to convery task and related parameters. */
        DIGITAL_PR_BURST_TASK,

        /** A property, used by the model interface, to inform the physical drivers of a waveform compliler task */
        DIGITAL_PR_WFCOMPILER_TASK,


        DIGITAL_PR_DCV_DISPATCH,
        /** Property to perform various program section context tasks.
            This is a non-pin-based property with supported tasks defined by enum UTL_PROGRAM_SECTION_EVENTS and uses UTLProgramSectionEventStruct data structure to convery task and related parameters. */
        DIGITAL_PR_PROGRAM_SECTION,
        // This group of properties is related to DCV SetPeriod and moon alignment.

        /** @cond INTERNAL */
        DIGITAL_PR_SET_PERIOD_GLOBAL,
        DIGITAL_PR_SET_MOON_PERIOD_GLOBAL,
        DIGITAL_PR_PRE_MOON_SETUP,
        DIGITAL_PR_MOON_ALIGN,
        DIGITAL_PR_POST_MOON_CLEANUP,
        DIGITAL_PR_HWTOOL_EVENT,
        /** @endcond */

        /** Property to perform a check to validate that the AliasMap and the AliasGroupId contain attributes that are supported by the instrument.
            This is a non-pin-based property that uses UTL_ALIAS_MAP_STRUCT data structure to convery task and related parameters. */
        DIGITAL_PR_AM_AVAIL_CHK,

        /** @cond INTERNAL */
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
        //** @endcond */

        /** Property to perform instrument specific pin-mode support.
            This is a pin-based property allowing each physical driver to process (Get/Set) its instrument specific pin-modes definitions. */
        DIGITAL_PR_INSTR_MODE,
        /** Property to get the Low Jitter Clock (LJC) divisor setup for GDT display.
            This is a pin-based property used for reading LJC divisors setup for the GDT display. */
        DIGITAL_PR_LJC_MODE,
        /** Property to get the Microsequencer (MSPG) frame count value for GDT display.
            This is a pin-based property used for reading MSPG frame count value used in last pattern burst for the GDT display. */
        DIGITAL_PR_MSP_FRAME_LGTH,
        /** @cond INTERNAL */
        DIGITAL_PR_DRVSTATE_STORED,
        /** @endcond */

        /** Property to support freelance Event connection between a pin Comparator and an allocated HW Event Id (backplane wire).
            Used on the UCST instrument for the global HV-Gate control pin. */
        DIGITAL_PR_PIN_EVENT_TRIGGER_TASK,
        /** @cond INTERNAL */
        DIGITAL_PR_CLEAR_INSTRUMENT_PTR,
        DIGITAL_PR_LOAD_CAL,
        /** @endcond */
        /** Property to connect/disconnect the DUT to DCL circuit and get connection state. Called by generic driver Connect, Disconnect, GetConnectState.
            This is a pin-based property and operates using UTL_DIGITAL_CONNECT_STRUCT. */
        DIGITAL_PR_CONNECT_SETUP,
        /** Property to set/get the capacitive load value. Called by generic driver SetClv, GetClv.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_CLV,
        /** Property to set/get the VOH hysteresis level of the DCL comparator. Called by generic driver SetVoh, SetVohVol, GetVohHysteresis.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VOH_HYSTERESIS,
        /** Property to set/get the VOL hysteresis level of the DCL comparator. Called by generic driver SetVol, SetVohVol, GetVolHysteresis.
            This is a pin-based property and operates on the UTL::FloatM1D array. */
        DIGITAL_PR_VOL_HYSTERESIS,
        /** A property, used to obtain mux pin partners from the physical drivers */
        DIGITAL_PR_MUX_PIN_GROUP,

        /** Property to read the DCL compare state and the current state of the high and low comparator */
        DIGITAL_PR_MEAS_CMP_STATE,
        /** Property to initiate various Digital Device Setup operations.
            This is a pin-based property and operates using UTL_DeviceSetupStruct. */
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
	/** GDT: Property to reflect the connection state on GDT panel. */
    DIGITAL_GDT_PR_CONNECT_STATE,
    /** GDT: Property to reflect the DCL relay state on GDT panel. */
    DIGITAL_GDT_PR_DCL_RELAY,
    /** GDT: Property to reflect the combo DCL relay state on GDT panel. */
    DIGITAL_GDT_PR_COMBO_DCL_RELAY,
    /** GDT: Property to reflect the combo PPMU relay state on GDT panel. */
    DIGITAL_GDT_PR_COMBO_PPMU_RELAY,
    /** GDT: Property to reflect the DUT relay state on GDT panel. */
    DIGITAL_GDT_PR_DUT_RELAY,          // Added to support for DUT Relay Property for FXHV

    // DCL Levels
    /** GDT: Property to reflect the VIL level of the DCL pin driver on GDT panel. */
    DIGITAL_GDT_PR_VIL,
    /** GDT: Property to reflect the VIH level of the DCL pin driver on GDT panel. */
    DIGITAL_GDT_PR_VIH,
    /** GDT: Property to reflect the VOL level of the DCL comparator on GDT panel. */
    DIGITAL_GDT_PR_VOL,
    /** GDT: Property to reflect the VOH level of the DCL comparator on GDT panel. */
    DIGITAL_GDT_PR_VOH,
    /** GDT: Property to reflect the IOL level of the DCL load circuit on GDT panel. */
    DIGITAL_GDT_PR_IOL,
    /** GDT: Property to reflect the IOH level of the DCL load circuit on GDT panel. */
    DIGITAL_GDT_PR_IOH,
    /** GDT: Property to reflect the VREF level of the DCL load circuit on GDT panel. */
    DIGITAL_GDT_PR_VREF,
    /** GDT: Property to reflect the driver resistive load value on GDT panel. */
    DIGITAL_GDT_PR_RLV_USER,
    /** GDT: Property to reflect the low level of voltage clamp on GDT panel. */
    DIGITAL_GDT_PR_VCL,
    /** GDT: Property to reflect the high level of voltage clamp on GDT panel. */
    DIGITAL_GDT_PR_VCH,

    // DCL Modes
    /** GDT: Property to reflect the DCL pin driver mode on GDT panel. */
    DIGITAL_GDT_PR_DRIVE_MODE,
    /** GDT: Property to reflect the DCL pin driver state on GDT panel. */
    DIGITAL_GDT_PR_DRIVE_STATE,
    /** GDT: Property to reflect the DCL compare mode on GDT panel. */
    DIGITAL_GDT_PR_COMPARE_MODE,
    /** GDT: Property to reflect the DCL load mode on GDT panel. */
    DIGITAL_GDT_PR_LOAD_MODE,

    // Status on DCL and PPMU Connection / State
    /** GDT: Property to reflect the PPMU relay state on GDT panel. */
    DIGITAL_GDT_PR_PPMU_RELAY,
    /** GDT: Property to reflect the ABUS relay state on GDT panel. */
    DIGITAL_GDT_PR_ABUS_RELAY,
    /** GDT: Property to reflect the DCL state on GDT panel. Can change the state of the DUT if it is active and cannot change if it is passive. */
    DIGITAL_GDT_PR_DCL_STATE,
    /** GDT: Property to reflect the PPMU state on GDT panel. Can change the state of the DUT if it is active and cannot change if it is passive. */
    DIGITAL_GDT_PR_PPMU_STATE,

    // Readback only fields (i.e, status)
    /** GDT: Property to reflect the current state of driver data on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_DATA,
    /** GDT: Property to reflect the current state of driver I/O on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_IO,
    /** GDT: Property to reflect the current state of rload driver on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_RLOAD,
    /** GDT: Property to reflect the current state of programmable load circuit on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_PGL,
    /** GDT: Property to reflect the current state of VTT driver on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_VTT,
    /** GDT: Property to reflect the 50Ohm termination mode on GDT panel. */
    DIGITAL_GDT_PR_50_OHM_TERM_MODE,

    // Status on Mux Mode and Differential Mode
    /** GDT: Property to reflect the driver mux mode on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_MUX_MODE,
    /** GDT: Property to reflect the driver mux/diff pin on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_MUX_CHANNEL,
    /** GDT: Property to reflect the driver differential mode on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_DIFF_MODE,
    /** GDT: Property to reflect the driver mux/diff pin association on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_MASTER_SLAVE,
    /** GDT: Property to reflect the comparator mux mode on GDT panel. */
    DIGITAL_GDT_PR_CMP_MUX_MODE,
    /** GDT: Property to reflect the comparator mux/diff pin on GDT panel. */
    DIGITAL_GDT_PR_CMP_MUX_CHANNEL,
    /** GDT: Property to reflect the comparator differential mode on GDT panel. */
    DIGITAL_GDT_PR_CMP_DIFF_MODE,
    /** GDT: Property to reflect the other channel of differential compare on GDT panel. */
    DIGITAL_GDT_PR_CMP_DIFF_CHANNEL,
    /** GDT: Property to reflect the comparator mux/diff pin association on GDT panel. */
    DIGITAL_GDT_PR_CMP_MASTER_SLAVE,

    /** GDT: Property to reflect the Low Jitter Clock DDS generator frequency on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_LJC_DDS,
    /** GDT: Property to reflect the Low Jitter Clock divider on GDT panel. */
    DIGITAL_GDT_PR_DRIVER_LJC_DIV,
    /** GDT: Property to reflect the length of frame loop on GDT panel. */
    DIGITAL_GDT_PR_MSP_FRAME_LGTH,

    /** @cond INTERNAL */
    DIGITAL_GDT_PR_SPARE_000,
    DIGITAL_GDT_PR_SPARE_001,
    DIGITAL_GDT_PR_SPARE_002,
    DIGITAL_GDT_PR_SPARE_003,
    /** @endcond */

    /** GDT Property to reflect the DCL compare state on GDT panel. */
    DIGITAL_GDT_PR_COMPARE_STATE,
    /** GDT Property to reflect the current state of the high comparator on GDT panel. */
    DIGITAL_GDT_PR_HIGH_CMP_STATE,
    /** GDT Property to reflect the current state of the low comparator on GDT panel. */
    DIGITAL_GDT_PR_LOW_CMP_STATE,
};

enum DIGITAL_GDT_OP
{
    /** GDT Property to perform the ReadCompareState of the VOL/VOH comparators */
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

