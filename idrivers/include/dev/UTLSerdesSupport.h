#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// @cond INTERNAL
#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"
#include "dev/UTLWaveformManager.h"
#include <map>
#include <vector>

const   char  *const SERDES_NAME       =   "serdes";
const   char  *const SERDES_GDT_NAME   =   "SERDES";

namespace UTL {

// Structure definitions in /vobs/idrivers/include/dev/SerdesSupport.h
// This file is meant to contain common definitions between the generic
// and phisical drivers, such as the structures passed down via
// properties. This file is separate from the SERDES.h to reduce the
// compile time for the user.
// The file has to be included from the
// /vobs/idrivers/include/dev/UnisonDriver.h header file.


//  SERDES Property Enums for drivers
enum UTL_SERDES_PR
{
    UTL_SERDES_PR_INVALID = -1,

    //------------------------------------------------------------------
    // I.  Structure Properties
    // 1. Connect Section

    // 2. PinModes Section

    // 3. Sequence Section
    UTL_SERDES_PR_SEQUENCER_CONTROL,
    UTL_SERDES_PR_SEQUENCE_DEFINE,

    // 4. Waveform Section
    UTL_SERDES_PR_DEFINE_CAPTURE_WF,
    UTL_SERDES_PR_DEFINE_SEND_WF,
    UTL_SERDES_PR_READ_CAPTURE_WF,
    UTL_SERDES_PR_WAVEFORM_CONTROL,
    UTL_SERDES_PR_DEFINE_DATASET,
    UTL_SERDES_PR_DATASET_CONTROL,

    // 5. Trigger Section
    UTL_SERDES_PR_TRIGGER_CONNECT,

    // 6. Levels Section
    UTL_SERDES_PR_LEVELS_SETUP,

    // 7. Jitter Section

    // 8. EyeMeasure Section
    UTL_SERDES_PR_EYE_MEASURE_READ_RESULT,
    UTL_SERDES_PR_EYE_MEASURE_SETUP,

    // 9. Capture Section 
    // defined at the end

    // 10. Timing Offset Section
    // 11. Misc Section
    // 12. Model Interface Section

    //-------------------------------------------------------------------
    // II. Individual Properties
    // 1. Connect Section
    UTL_SERDES_PR_DCL_PATH,

    // 2. PinModes Section
    UTL_SERDES_PR_DRVMODE,
    UTL_SERDES_PR_CMPMODE,
    UTL_SERDES_PR_LOADMODE,
    UTL_SERDES_PR_COMMONMODE,
    UTL_SERDES_PR_JITTERMODE,
    UTL_SERDES_PR_JITTER_WITH_CONTROL,
    UTL_SERDES_PR_JITTER_CONTROL_ONLY,

    // 3. Sequencer Section
    UTL_SERDES_PR_TIMEOUT,
    UTL_SERDES_PR_RD_STATUS_CODE,
    UTL_SERDES_PR_RD_ALARMS,
    UTL_SERDES_PR_RD_FAIL_COUNTER,

    // 4. Waveform Section
    UTL_SERDES_PR_READ_CAPTURE_WF_DATA,

    // 5. Trigger Section
    UTL_SERDES_PR_TRIGGER_STATUS,
    UTL_SERDES_PR_TRIGGER_SYNCREF,

    // 6. Levels Section
    UTL_SERDES_PR_VSWING,   
    UTL_SERDES_PR_VIH,
    UTL_SERDES_PR_VIL,
    UTL_SERDES_PR_VOB,
    UTL_SERDES_PR_VCOM,
    UTL_SERDES_PR_EMPHASIS,
    UTL_SERDES_PR_EMPHASIS_POST_TAP1,
    UTL_SERDES_PR_EMPHASIS_POST_TAP2,
    UTL_SERDES_PR_EMPHASIS_WITH_CONTROL,
    UTL_SERDES_PR_VOD,
    UTL_SERDES_PR_VREF,
    UTL_SERDES_PR_EQUALIZATION,
    UTL_SERDES_PR_EQUALIZATION_DCGAIN,
    UTL_SERDES_PR_EQUALIZATION_SETUP,

    // 7. Jitter Section
    UTL_SERDES_PR_JITTER_AMPLITUDE,
    UTL_SERDES_PR_JITTER_WAVEFORM,
    UTL_SERDES_PR_JITTER_FREQUENCY,
    UTL_SERDES_PR_RANDOM_JITTER_AMPLITUDE,

    // 8. EyeMeasure Section
    UTL_SERDES_PR_EYE_MEASURE_TIME,
    UTL_SERDES_PR_EYE_MEASURE_LEVEL,

    // 9. Capture Section 

    // 10. Timing Offset Section
    UTL_SERDES_PR_DRIVE_OFFSET,
    UTL_SERDES_PR_DIGITAL_DRIVE_OFFSET,
    UTL_SERDES_PR_COMPARE_OFFSET,

    // 11. Misc Section
    UTL_SERDES_PR_INITIALIZE,
    UTL_SERDES_PR_PT_INTR,                 // Serdes PinType interpreter
    UTL_SERDES_PR_LVL_INTR,                // Serdes Levels interpreter
    UTL_SERDES_PR_LVL_MCL_EXEC,            // Serdes Levels MCL (Master Cell List) execute
    UTL_SERDES_PR_TIMING_INTR,             // Serdes timing interpreter
    UTL_SERDES_PR_TIMING_MCL_EXEC,         // Serdes Timing MCL (Master Cell List) execute
    UTL_SERDES_PR_RD_PIN_STATUS,           // Serdes PinStatus read
    UTL_SERDES_PR_SEQUENCE_EXECUTED,       // Serdes Sequence executed

    // 12. Model Interface Section
    /// A property, used by the model interface, to inform the physical drivers to process a Stored State task
    UTL_SERDES_PR_SS_TASK,

    UTL_SERDES_PR_DCV_DISPATCH,
    
    UTL_SERDES_PR_INSTR_MODE,

    UTL_SERDES_PR_TRIGGER_DUT_CONNECT,
    UTL_SERDES_PR_TRIGGER_DUT_STATUS,
    UTL_SERDES_PR_TRIGGER_SYNCREF_STATUS,
    // The following properties were added as part of new instrument development
    // targetted for an existing release. This property can be resorted into 
    // the connect section (section #1) upon a next major release.
    UTL_SERDES_PR_CONNECT_SETUP,
    UTL_SERDES_PR_CONNECT_PATH,
    UTL_SERDES_PR_PT_COUPLING,                 // Serdes PinType coupling (AC/DC)

    /** Property for Bit-stream Capture operations. Called by generic driver SERDES::Setup | Read | Clear BitStreamCapture
        This is a pin-based property and operates on the UTL_SERDES_BITSTREAM_CAPTURE_STRUCT data structure. */
    UTL_SERDES_PR_BITSTREAM_CAPTURE,

    /** Property for Analog Capture operations. Called by generic driver SERDES::Setup | Read | Clear AnalogCapture
        This is a pin-based property and operates on the UTL_SERDES_ANALOG_CAPTURE_STRUCT data structure. */
    UTL_SERDES_PR_ANALOG_CAPTURE,

    /** Property for fixture calibration. Called by generic driver SERDES::CalibrateFixture.
        This is a pin-based property and operates on the UTL_CalibrateFixtureStruct data structure. 
        This property will be depricated, it is replaced by UTL_SERDES_PR_PHASED_FIXTURE_CAL. */
    UTL_SERDES_PR_CAL_FIXTURE,

    /** Property for phased fixture calibration. Called by generic ModelInterface UTL_CalibrateFixture method
        This is a pin-based property and operates on the UTL_PhasedFixtureCalStruct data structure. */
    UTL_SERDES_PR_PHASED_FIXTURE_CAL,
    
    /** Property to check the calibration file status. Called by generic driver SERDES::CalibrateFixture.
        This is a pin-based property and operates on the UTL_CalFileStatusStruct data structure. */
    UTL_SERDES_PR_CALFILE_STATUS,
    /** Property to pass the data rate information to serdes driver */
    UTL_SERDES_PR_DATA_RATE
};

//Task list for UTL_SERDES_CONNECT_SETUP_STRUCT/UTL_SERDES_CONNECT_RESULT_STRUCT
enum UTL_SERDES_CONNECT_TASK
{
    UTL_SERDES_CONNECT_DUT_TASK,
    UTL_SERDES_CONNECT_AC_TASK,
    UTL_SERDES_CONNECT_DC_TASK
};

struct UTL_SERDES_CONNECT_SETUP_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_CONNECT_TASK Task;
    const ConnectStateM1D& ConnectState;
    UTL_SERDES_CONNECT_SETUP_STRUCT (UTL_SERDES_CONNECT_TASK task, const ConnectStateM1D& connectState) :
        Task (task), ConnectState (connectState)
    {
        // Intentionally kept blank
    }

};

struct UTL_SERDES_CONNECT_RESULT_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_CONNECT_TASK Task;
    ConnectStateM1D& ConnectState;

    UTL_SERDES_CONNECT_RESULT_STRUCT (UTL_SERDES_CONNECT_TASK task, ConnectStateM1D& connectState) :
        Task (task), ConnectState(connectState)
    {
        // Intentionally kept blank
    }

};

struct UTL_SERDES_SEQUENCE_DEFINE_STRUCT : public UTL_GENERIC_STRUCT
{
    const StringS& SequenceName;
    const SERDES_DISPARITY& Disparity;
    const UnsignedS& SymbolLength;

    UTL_SERDES_SEQUENCE_DEFINE_STRUCT(const StringS& iSequenceName,
                                      const SERDES_DISPARITY& iDisparity,
                                      const UnsignedS& iSymbolLength) :
        SequenceName(iSequenceName), Disparity(iDisparity), SymbolLength(iSymbolLength)
    {

    }

};

//Task list for SERDES_SEQUENCER_CNTRL structure
enum UTL_SERDES_SEQUENCER_CNTRL_TASK
{
    UTL_SERDES_SEQUENCER_START_TASK,
    UTL_SERDES_SEQUENCER_STOP_TASK,
    UTL_SERDES_SEQUENCER_STOPALL_TASK,
    UTL_SERDES_SEQUENCER_WAIT_TASK,
    UTL_SERDES_SEQUENCER_WFWAIT_TASK,
    UTL_SERDES_SEQUENCE_DELETE_ALL_TASK,
    UTL_SERDES_SEQUENCE_DELETE_TASK,
    UTL_SERDES_SEQUENCE_END_TASK,
    UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK,
    UTL_SERDES_SEQUENCE_SELECT_TASK,
    UTL_SERDES_SEQUENCE_PREPARE_TASK,
    UTL_SERDES_SEQUENCER_DIG_START_TASK,
    UTL_SERDES_SEQUENCER_DIG_STOP_TASK,
    UTL_SERDES_SEQUENCE_DIG_SELECT_TASK,
    UTL_SERDES_SEQUENCE_DIG_ADD_PATTERN_TASK,
    UTL_SERDES_SEQUENCE_DIG_ADD_SEQ_TASK,
    UTL_SERDES_SEQUENCE_DIG_LOAD_PATTERNS_TASK,
    UTL_SERDES_SEQUENCE_DIG_LOAD_TASK,
    UTL_SERDES_SEQUENCE_DIG_GET_PAT_SLOTS_TASK,
    UTL_SERDES_SEQUENCE_DIG_DELETE_PAT_TASK,
    UTL_SERDES_CHANGE_DIG_KAP_PAT_TASK,
    UTL_SERDES_DIG_VERIFY_PAT_DATA_TASK,
    UTL_SERDES_GET_USAGE_DATA_TASK,
    UTL_SERDES_GET_NUM_WAVEFORMS_TASK,
    UTL_SERDES_GET_WAVEFORM_INFO_TASK,
    UTL_SERDES_GET_PAT_SLOT_SIZES_TASK,
    UTL_SERDES_SET_DIGITAL_USE_MODEL_TASK
};

struct UTL_SERDES_SEQUENCER_CNTRL_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_SEQUENCER_CNTRL_TASK Task;
    const StringS& SequenceName;
    const StringS& WaveformName;
    const BoolS& Triggered;
    const StringS& Instructions;
    TMResultM& Result;
    const TMResultM& SimulatedResult;
    const utl_IPinML Pins;  // filtered pins
    const UTL::UnsignedM2D& digPinData;
    std::map<int, std::vector<int>>* patSlotsUsed;
    int subPatIndex;
    bool firstSeqEntry;
    bool lastEntry;
    bool overwriteData;
    bool kapPattern;
    std::map<int,int>* pgidLookup;
    unsigned int loopCount;
    int* numWaveforms;
    int* slotsUsed;
    StringS* rName;
    int* symbolSize;
    long long* numBits;
    std::map<int, long long>* patSlotSizes;



    //UTL_SERDES_SEQUENCER_STOP_TASK,
    //UTL_SERDES_SEQUENCER_DIG_STOP_TASK,
    //UTL_SERDES_SEQUENCER_STOPALL_TASK,
    //UTL_SERDES_SEQUENCE_DELETE_TASK,
    //UTL_SERDES_SEQUENCE_SELECT_TASK
    //UTL_SERDES_SEQUENCE_DIG_SELECT_TASK
    //UTL_SERDES_SEQUENCE_END_TASK
    //UTL_SERDES_SEQUENCE_LOAD_PATTERNS_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName) :
        Task (task), SequenceName (SequenceName), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL),  subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(0), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_LOAD_PATTERNS_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& iSequenceName,
                                       TMResultM& result) :
        Task (task), SequenceName (iSequenceName), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (result), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL),  subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(0), slotsUsed(0), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCER_START_TASK
    //UTL_SERDES_SEQUENCER_DIG_START_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& iSequenceName,
                                       const BoolS& iTriggered) :
        Task (task), SequenceName (iSequenceName), WaveformName (UTL_VOID), Triggered (iTriggered), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCER_WAIT_TASK
    //UTL_SERDES_SEQUENCER_WFWAIT_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName,
                                       const StringS& WaveformName,
                                       TMResultM& Result, const TMResultM& SimulatedResult) :                                 // Returned Status
        Task (task), SequenceName (SequenceName), WaveformName (WaveformName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (Result), SimulatedResult (SimulatedResult), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_DELETE_ALL_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task) :
        Task (task), SequenceName (UTL_VOID), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_ADD_WAVELET_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName,
                                       const StringS& WaveformName,
                                       const StringS& Instructions) :
        Task (task), SequenceName (SequenceName), WaveformName (WaveformName), Triggered (UTL_VOID), Instructions (Instructions), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_DIG_ADD_SEQ_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName,
                                       const utl_IPinML& ipins) :
        Task (task), SequenceName (SequenceName), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(ipins), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
       // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_DIG_ADD_PATTERN_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName,
                                       const StringS& PatternName,
                                       const utl_IPinML& ipins,
                                       const UTL::UnsignedM2D& digData, 
                                       unsigned int loopCountValue,
                                       int subPatternIndex,
                                       bool firstEntry,
                                       bool lastPatternEntry,
                                       bool kap) :
        Task (task), SequenceName (SequenceName), WaveformName (PatternName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(ipins), digPinData(digData), patSlotsUsed(NULL), subPatIndex(subPatternIndex), firstSeqEntry(firstEntry), lastEntry(lastPatternEntry), overwriteData(false), kapPattern(kap), pgidLookup(NULL), loopCount(loopCountValue), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }


    //UTL_SERDES_SEQUENCE_DIG_GET_PAT_SLOTS_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& PatternName,
                                       std::map<int, std::vector<int>>* PatSlotsUsed,
                                       bool lastPatEntry) :
        Task (task), SequenceName (UTL_VOID), WaveformName (PatternName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(PatSlotsUsed), subPatIndex(0), firstSeqEntry(true), lastEntry(lastPatEntry), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SEQUENCE_DIG_DELETE_PAT_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& PatternName,
                                       const std::map<int, std::vector<int>>* PatSlotsUsed,
                                       bool overwrite) :
        
        Task (task), SequenceName (UTL_VOID), WaveformName (PatternName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed((std::map<int, std::vector<int>>*)PatSlotsUsed), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(overwrite), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_CHANGE_DIG_KAP_PAT_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& SequenceName,
                                       const StringS& PatternName) :
        Task (task), SequenceName (SequenceName), WaveformName (PatternName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(false), lastEntry(true), overwriteData(false), kapPattern(true), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_DIG_VERIFY_PAT_DATA_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& PatternName,
                                       const utl_IPinML& pins, 
                                       const UTL::UnsignedM2D& digData, 
                                       const std::map<int, std::vector<int>>* PatSlotsUsed,
                                       const std::map<int, int>*pinLookup,
                                       bool kap,
                                       TMResultM& result) :
        Task (task), SequenceName (UTL_VOID), WaveformName (PatternName), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (result), SimulatedResult (UTL_VOID), Pins(pins), digPinData(digData), patSlotsUsed((std::map<int, std::vector<int>>*)PatSlotsUsed), subPatIndex(0), firstSeqEntry(false), lastEntry(true), overwriteData(false), kapPattern(kap), pgidLookup((std::map<int,int>*)pinLookup), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_GET_USAGE_DATA_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       long long& memUsed,
                                       int& pSlotsUsed,
                                       int& maxSlots,
                                       int& segId):

    Task (task), SequenceName (UTL_VOID), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(&segId), slotsUsed(&pSlotsUsed), rName(NULL), symbolSize(&maxSlots), numBits(&memUsed), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }



    //    UTL_SERDES_GET_NUM_WAVEFORMS_TASK,
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& sequenceName,
                                       int& numWaveformsP):
        
        Task (task), SequenceName (sequenceName), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(&numWaveformsP), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    //    UTL_SERDES_GET_WAVEFORM_INFO_TASK,
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const StringS& sequenceName,
                                       int waveformIndex,
                                       StringS& waveformName,
                                       int& pSlotsUsed,
                                       int& pSymbolSize,
                                       int& maxSlots,
                                       long long& pNumBits):
        
        Task (task), SequenceName (sequenceName), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(waveformIndex), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(&maxSlots), slotsUsed(&pSlotsUsed), rName(&waveformName), symbolSize(&pSymbolSize), numBits(&pNumBits), patSlotSizes(NULL)
    {
        // Intentionally kept blank
    }

    // UTL_SERDES_GET_PAT_SLOT_SIZES_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       int segId,
                                       std::map<int, long long>& patSlotsBitsUsed):
        
        Task (task), SequenceName (UTL_VOID), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(segId), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(&patSlotsBitsUsed)
    {
        // Intentionally kept blank
    }

    //UTL_SERDES_SET_DIGITAL_USE_MODEL_TASK
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT (UTL_SERDES_SEQUENCER_CNTRL_TASK task,
                                       const utl_IPinML& ipins):
        Task (task), SequenceName (UTL_VOID), WaveformName (UTL_VOID), Triggered (UTL_VOID), Instructions (UTL_VOID), Result (UTL_VOID), SimulatedResult (UTL_VOID), Pins(ipins), digPinData(UTL_VOID), patSlotsUsed(NULL), subPatIndex(0), firstSeqEntry(true), lastEntry(true), overwriteData(false), kapPattern(false), pgidLookup(NULL), loopCount(1), numWaveforms(NULL), slotsUsed(NULL), rName(NULL), symbolSize(NULL), numBits(NULL), patSlotSizes(NULL)
    {
       // Intentionally kept blank
    }


}; // struct UTL_SERDES_SEQUENCER_CNTRL_STRUCT


//Task list for SERDES_DRV_LEVELS structure
enum UTL_SERDES_LEVELS_TASK {
    UTL_SERDES_VIH_TASK, UTL_SERDES_VIL_TASK, UTL_SERDES_VIH_VIL_TASK
};


struct UTL_SERDES_LEVELS_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_LEVELS_TASK Task;
    const FloatM1D& Vih;
    const FloatM1D& Vil;

    UTL_SERDES_LEVELS_STRUCT(UTL_SERDES_LEVELS_TASK task,
                             const FloatM1D& iVih,
                             const FloatM1D& iVil) :
        Task (task), Vih(iVih), Vil(iVil)
    {

    }
};


// Task list for SERDES_WAVEFORM_CONTROL structure
enum UTL_SERDES_WAVEFORM_CONTROL_TASK_ENUM
{
    UTL_SERDES_WAVEFORM_DELETE_TASK,          // To delete one waveform
    UTL_SERDES_WAVEFORM_DELETE_ALL_TASK       // To delete all waveforms
};


struct UTL_SERDES_WAVEFORM_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_WAVEFORM_CONTROL_TASK_ENUM Task;
    const StringS&                        WaveformName;

    UTL_SERDES_WAVEFORM_CONTROL_STRUCT (UTL_SERDES_WAVEFORM_CONTROL_TASK_ENUM task,
                                        const StringS& waveformName) :
        Task (task), WaveformName (waveformName)
    {
        // Intentionally kept blank
    }
}; // struct UTL_SERDES_WAVEFORM_CONTROL_STRUCT


struct UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT : public UTL_GENERIC_STRUCT
{
    const StringS& WaveformName;
    const UnsignedS& NumSymbols;

    UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT (const StringS& waveformName,
                                         const UnsignedS& numSymbols) :
        WaveformName (waveformName), NumSymbols (numSymbols)
    {
        // Intentionally kept blank
    }
}; // struct UTL_SERDES_DEFINE_CAPTURE_WF_STRUCT


struct UTL_SERDES_DEFINE_SEND_WF_STRUCT : public UTL_GENERIC_STRUCT
{
    const StringS& WaveformName;
    const UnsignedM2D& DataArray;

    UTL_SERDES_DEFINE_SEND_WF_STRUCT (const StringS& waveformName,
                                      const UnsignedM2D& dataArray):
        WaveformName (waveformName), DataArray (dataArray)
    {
        // Intentionally kept blank
    }
}; // struct UTL_SERDES_DEFINE_SEND_WF_STRUCT


struct UTL_SERDES_READ_CAPTURE_WF_STRUCT : public UTL_GENERIC_STRUCT
{
    const StringS& SequenceName;
    const StringS& WaveformName;

    UTL_SERDES_READ_CAPTURE_WF_STRUCT (const StringS& iSequenceName,
                                       const StringS& iWaveformName):
        SequenceName(iSequenceName), WaveformName(iWaveformName)
    {
        // Intentionally kept blank
    }
}; // struct UTL_SERDES_READ_CAPTURE_WF_STRUCT


//Task list for SERDES_TRIGGER structure
enum UTL_SERDES_TRIGGER_TASK
{
    UTL_SERDES_TRIGGER_CONNECT_TASK,
    UTL_SERDES_TRIGGER_DISCONNECT_TASK
};


struct UTL_SERDES_TRIGGER_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_TRIGGER_TASK Task;
    const StringS& SyncRef;
    const IntM1D& SyncLine;

    // UTL_SERDES_TRIGGER_CONNECT_TASK
    UTL_SERDES_TRIGGER_CONNECT_STRUCT (UTL_SERDES_TRIGGER_TASK task,
                                       const StringS& iSyncRef,
                                       const IntM1D& iSyncLine):
        Task (task), SyncRef(iSyncRef), SyncLine(iSyncLine)
    {

    }

    // UTL_SERDES_TRIGGER_DISCONNECT_TASK
    UTL_SERDES_TRIGGER_CONNECT_STRUCT (UTL_SERDES_TRIGGER_TASK task):
        Task (task), SyncRef (UTL_VOID), SyncLine (UTL_VOID)
    {

    }
};

// ---------------------------------------------------------------------------

struct UTL_PROCESS_INSTRUMENT_ROW_STRUCT : public UTL_GENERIC_STRUCT
{
    const int WrapperType;
    const int Id;
    bool Result;

    UTL_PROCESS_INSTRUMENT_ROW_STRUCT (const int wrapper_type, int id) :
	WrapperType (wrapper_type), Id (id), Result (true)
    {
        // Intentionally kept blank
    }
};

// ---------------------------------------------------------------------------

/** A structure used by the UTL_SERDES_PR_EYE_MEASURE_SETUP property. */
struct UTL_SERDES_EYE_MEASURE_STRUCT : public UTL_GENERIC_STRUCT
{
    /** Flag indicating whether the eye measure is an EyeScan setup (true) or an EyeMask setup (false) */
    bool eyeScan;

    /** Array containing the level values for an eye MaskTest */
    const FloatM1D& testPointsLevel;
    /** Array containing the timing  values for an eye MaskTest */
    const FloatM1D& testPointsTime;

    /** The start level value of the EyeScan */
    const FloatM1D& startPointLevel;
    /** The stop level value of the EyeScan */
    const FloatM1D& stopPointLevel;
    /** The number of level points for the EyeScan. The level step size will be calculated using (stop - start) / (number_of_points - 1) */
    const UnsignedM1D& numberOfLevelPoints;
    /** The start timing value of the EyeScan */
    const FloatM1D& startPointTiming;
    /** The stop timing value of the EyeScan */
    const FloatM1D& stopPointTiming;
    /** The number of timing points for the EyeScan. The timing step size will be calculated using (stop - start) / (number_of_points - 1) */
    const UnsignedM1D& numberOfTimingPoints;

    UTL_SERDES_EYE_MEASURE_STRUCT (const FloatM1D& time, const FloatM1D& level) :
        eyeScan(false),
	testPointsLevel(level),
	testPointsTime(time),
	startPointLevel(UTL_VOID),
	stopPointLevel(UTL_VOID),
	numberOfLevelPoints(UTL_VOID),
	startPointTiming(UTL_VOID),
	stopPointTiming(UTL_VOID),
	numberOfTimingPoints(UTL_VOID)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_EYE_MEASURE_STRUCT (const FloatM1D& startTime, const FloatM1D& stopTime, const UnsignedM1D& numTimePoints,
				   const FloatM1D& startLevel, const FloatM1D& stopLevel, const UnsignedM1D& numLevelPoints) :
        eyeScan(true),
	testPointsLevel(UTL_VOID),
	testPointsTime(UTL_VOID),
	startPointLevel(startLevel),
	stopPointLevel(stopLevel),
	numberOfLevelPoints(numLevelPoints),
	startPointTiming(startTime),
	stopPointTiming(stopTime),
	numberOfTimingPoints(numTimePoints)
    {
        // Intentionally kept blank
    }
};


//Task list for UTL_SERDES_EYE_MEASURE_RESULT_STRUCT structure
enum UTL_SERDES_EYE_MEASURE_RESULT_TASK
{
    UTL_SERDES_EYE_MEASURE_GET_RESULT_TASK,
    UTL_SERDES_EYE_MEASURE_GET_RESULT_AND_FAIL_TASK,
    UTL_SERDES_EYE_MEASURE_GET_SETUP_TASK
};


// ---------------------------------------------------------------------------

struct UTL_SERDES_EYE_MEASURE_RESULT_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_EYE_MEASURE_RESULT_TASK Task;
    TMResultM      flag;
    UnsignedM2D&   failData;
    FloatM2D&      timeTestPoint;
    UnsignedM1D&   timeTestPointNum;
    FloatM2D&      levelTestPoint;
    UnsignedM1D&   levelTestPointNum;
    bool           eyeScan;

    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT (
                             UTL_SERDES_EYE_MEASURE_RESULT_TASK task,
                             TMResultM& resultFlag) :
        Task(task), flag(resultFlag), 
        failData(UTL_VOID), timeTestPoint(UTL_VOID), timeTestPointNum(UTL_VOID), levelTestPoint(UTL_VOID), levelTestPointNum(UTL_VOID), eyeScan(true)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT (
                             UTL_SERDES_EYE_MEASURE_RESULT_TASK task,
                             TMResultM& resultFlag,
                             UnsignedM2D&  failDataArray) :
        Task(task), flag(resultFlag), failData(failDataArray), 
        timeTestPoint(UTL_VOID), timeTestPointNum(UTL_VOID), levelTestPoint(UTL_VOID), levelTestPointNum(UTL_VOID), eyeScan(true)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_EYE_MEASURE_RESULT_STRUCT (
                             UTL_SERDES_EYE_MEASURE_RESULT_TASK task,
                             TMResultM& resultFlag,
                             UnsignedM2D&  failDataArray,
                             FloatM2D& timeTestPoint,
                             UnsignedM1D& timeTestPointNum,
                             FloatM2D& levelTestPoint,
                             UnsignedM1D& levelTestPointNum) :
        Task(task), flag(resultFlag), failData(failDataArray), 
        timeTestPoint(timeTestPoint), timeTestPointNum(timeTestPointNum), levelTestPoint(levelTestPoint), levelTestPointNum(levelTestPointNum), eyeScan(true)
    {
        // Intentionally kept blank
    }

};

//Task list for UTL_SERDES_BITSTREAM_CAPTURE_STRUCT structure
enum UTL_SERDES_BITSTREAM_CAPTURE_TASK
{
    UTL_SERDES_BITSTREAM_CAPTURE_SETUP_TASK,
    UTL_SERDES_BITSTREAM_CAPTURE_RESULT_TASK,
    UTL_SERDES_BITSTREAM_CAPTURE_CLEAR_TASK
};

// ---------------------------------------------------------------------------
/** A structure used by the UTL_SERDES_PR_BITSTREAM_CAPTURE property. */
struct UTL_SERDES_BITSTREAM_CAPTURE_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_BITSTREAM_CAPTURE_TASK Task;

    // setup
    const UnsignedS& NumUI;

    // result
    UnsignedM2D&   CaptureData;


    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT (
                                  UTL_SERDES_BITSTREAM_CAPTURE_TASK task,
                                  const UnsignedS& numUI) :
        Task(task), NumUI(numUI), CaptureData(UTL_VOID)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT (
                                  UTL_SERDES_BITSTREAM_CAPTURE_TASK task,
                                  UnsignedM2D&  dataArray) :
        Task(task), NumUI(UTL_VOID), CaptureData(dataArray)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_BITSTREAM_CAPTURE_STRUCT (
                                  UTL_SERDES_BITSTREAM_CAPTURE_TASK task) :
        Task(task), NumUI(UTL_VOID), CaptureData(UTL_VOID)
    {
        // Intentionally kept blank
    }
};


//Task list for UTL_SERDES_ANALOG_CAPTURE_STRUCT structure
enum UTL_SERDES_ANALOG_CAPTURE_TASK
{
    UTL_SERDES_ANALOG_CAPTURE_SETUP_TASK,
    UTL_SERDES_ANALOG_CAPTURE_RESULT_TASK,
    UTL_SERDES_ANALOG_CAPTURE_CLEAR_TASK
};

// ---------------------------------------------------------------------------
/** A structure used by the UTL_SERDES_PR_ANALOG_CAPTURE property. */
struct UTL_SERDES_ANALOG_CAPTURE_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_ANALOG_CAPTURE_TASK Task;

    // setup
    const UnsignedS& NumUI;
    const FloatS& MinVoltage;
    const FloatS& MaxVoltage;
    const UnsignedS& UIOffset;

    // result
    FloatM2D&   CaptureData;
    FloatM1D&   SampleInterval;

    UTL_SERDES_ANALOG_CAPTURE_STRUCT (
                                  UTL_SERDES_ANALOG_CAPTURE_TASK task,
                                  const UnsignedS& numUI,
                                  const FloatS& minVoltage,
                                  const FloatS& maxVoltage,
                                  const UnsignedS& uiOffset) :

        Task(task), NumUI (numUI), MinVoltage(minVoltage), MaxVoltage(maxVoltage), UIOffset(uiOffset),
        CaptureData(UTL_VOID), SampleInterval (UTL_VOID) 
    {
        // Intentionally kept blank
    }

    UTL_SERDES_ANALOG_CAPTURE_STRUCT (
                                  UTL_SERDES_ANALOG_CAPTURE_TASK task,
                                  FloatM2D&  dataArray,
                                  FloatM1D&  sampleInterval) :
        Task(task), NumUI (UTL_VOID), MinVoltage(UTL_VOID), MaxVoltage(UTL_VOID), UIOffset(UTL_VOID),
        CaptureData (dataArray), SampleInterval(sampleInterval)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_ANALOG_CAPTURE_STRUCT (
                                  UTL_SERDES_ANALOG_CAPTURE_TASK task) :
        Task(task), NumUI (UTL_VOID), MinVoltage(UTL_VOID), MaxVoltage(UTL_VOID), UIOffset(UTL_VOID),
        CaptureData(UTL_VOID), SampleInterval (UTL_VOID) 

    {
        // Intentionally kept blank
    }
};

// ---------------------------------------------------------------------------

struct UTL_SERDES_PIN_STATUS_STRUCT : public UTL_GENERIC_STRUCT
{
    BoolM1D& Coupling;
    BoolM1D& VComActive;
    BoolM1D& PpmuActive;
    StringM1D& SequenceExecuted;

    UTL_SERDES_PIN_STATUS_STRUCT (const PinML &Pins, BoolM1D& coupling_status, BoolM1D& vcom_status, BoolM1D& ppmu_status, StringM1D& sequence_executed) :
        Coupling (coupling_status), VComActive (vcom_status), PpmuActive (ppmu_status), SequenceExecuted (sequence_executed)
    {
        // Presize the output reference arrays for all pins
        int NumPins = Pins.GetNumPins ();
        Coupling.Resize (NumPins, false, SV_CONTENT_LOSE);
        VComActive.Resize (NumPins, false, SV_CONTENT_LOSE);
        PpmuActive.Resize (NumPins, false, SV_CONTENT_LOSE);
        SequenceExecuted.Resize (NumPins, "", SV_CONTENT_LOSE);
    }
};
// ---------------------------------------------------------------------------

// Task list for SERDES_DATASET_CONTROL structure
enum UTL_SERDES_DATASET_CONTROL_TASK_ENUM
{
    UTL_SERDES_DATASET_DELETE_TASK,          // To delete one dataset
    UTL_SERDES_DATASET_DELETE_ALL_TASK       // To delete all datasets
};


struct UTL_SERDES_DATASET_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_DATASET_CONTROL_TASK_ENUM Task;
    const StringS&                       DatasetName;

    UTL_SERDES_DATASET_CONTROL_STRUCT (UTL_SERDES_DATASET_CONTROL_TASK_ENUM task,
                                       const StringS& datasetName) :
        Task (task), DatasetName (datasetName)
    {
        // Intentionally kept blank
    }
}; // struct UTL_SERDES_DATASET_CONTROL_STRUCT




struct UTL_SERDES_DEFINE_DATASET_STRUCT : public UTL_GENERIC_STRUCT
{
    const UTL_SERDES_DATATYPE_ENUM dataType;
    const StringS& DatasetName;
    const DatasetStruct& Config;
    const UnsignedS1D& SymbolDataS1D;
    const UnsignedM1D& SymbolDataM1D;
    const UnsignedS2D& SymbolDataS2D;
    const UnsignedM2D& SymbolDataM2D;
    const StringS1D& SymbolInstruction;


    UTL_SERDES_DEFINE_DATASET_STRUCT (const StringS& datasetName,
                                      const DatasetStruct& config,
                                      const StringS1D& symbolInstruction) :
        DatasetName (datasetName), dataType(UTL_SERDES_NO_DATA), Config (config), SymbolDataS1D(UTL_VOID), SymbolDataM1D(UTL_VOID), SymbolDataS2D(UTL_VOID), SymbolDataM2D (UTL_VOID), SymbolInstruction (symbolInstruction)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_DEFINE_DATASET_STRUCT (const StringS& datasetName,
                                      const DatasetStruct& config,
                                      const UnsignedS1D& symbolData,
                                      const StringS1D& symbolInstruction) :
        DatasetName (datasetName), dataType(UTL_SERDES_S1D_DATA), Config (config), SymbolDataS1D(symbolData), SymbolDataM1D(UTL_VOID), SymbolDataS2D(UTL_VOID), SymbolDataM2D (UTL_VOID), SymbolInstruction (symbolInstruction)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_DEFINE_DATASET_STRUCT (const StringS& datasetName,
                                      const DatasetStruct& config,
                                      const UnsignedM1D& symbolData,
                                      const StringS1D& symbolInstruction) :
        DatasetName (datasetName), dataType(UTL_SERDES_M1D_DATA), Config (config), SymbolDataS1D(UTL_VOID), SymbolDataM1D(symbolData), SymbolDataS2D(UTL_VOID), SymbolDataM2D (UTL_VOID), SymbolInstruction (symbolInstruction)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_DEFINE_DATASET_STRUCT (const StringS& datasetName,
                                      const DatasetStruct& config,
                                      const UnsignedS2D& symbolData,
                                      const StringS1D& symbolInstruction) :
        DatasetName (datasetName), dataType(UTL_SERDES_S2D_DATA), Config (config), SymbolDataS1D(UTL_VOID), SymbolDataM1D(UTL_VOID), SymbolDataS2D(symbolData), SymbolDataM2D (UTL_VOID), SymbolInstruction (symbolInstruction)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_DEFINE_DATASET_STRUCT (const StringS& datasetName,
                                      const DatasetStruct& config,
                                      const UnsignedM2D& symbolData,
                                      const StringS1D& symbolInstruction) :
        DatasetName (datasetName), dataType(UTL_SERDES_M2D_DATA), Config (config), SymbolDataS1D(UTL_VOID), SymbolDataM1D(UTL_VOID), SymbolDataS2D(UTL_VOID), SymbolDataM2D (symbolData), SymbolInstruction (symbolInstruction)
    {
        // Intentionally kept blank
    }


}; // struct UTL_SERDES_DEFINE_DATASET_STRUCT

struct UTL_SERDES_EMPHASIS_STRUCT : public UTL_GENERIC_STRUCT
{
    const SerdesEmphasisControlM& Control;
    const FloatM1D& Emphasis;
    FloatM1D& EmphasisReadback;

    UTL_SERDES_EMPHASIS_STRUCT(const SerdesEmphasisControlM& control,
                               const FloatM1D& emphasis) :
        Control(control), Emphasis(emphasis), EmphasisReadback(UTL_VOID)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_EMPHASIS_STRUCT(const SerdesEmphasisControlM& control,
                               FloatM1D& emphasisReadback) :
        Control(control), Emphasis(UTL_VOID), EmphasisReadback(emphasisReadback)
    {
        // Intentionally kept blank
    }

}; // struct UTL_SERDES_EMPHASIS_STRUCT

//Task list for UTL_SERDES_EQUALIZATION_STRUCT structure
enum UTL_SERDES_EQUALIZATION_TASK
{
    UTL_SERDES_EQUALIZATION_SET_TASK,
    UTL_SERDES_EQUALIZATION_GET_TASK
};

struct UTL_SERDES_EQUALIZATION_STRUCT : public UTL_GENERIC_STRUCT
{
    UTL_SERDES_EQUALIZATION_TASK Task;
    const FloatM1D& Equalization;
    const FloatM1D& DCGain;
    FloatM1D& EqualizationReadBack;
    FloatM1D& DCGainReadBack;

    UTL_SERDES_EQUALIZATION_STRUCT(UTL_SERDES_EQUALIZATION_TASK Task,
                                   const FloatM1D& iEqualization,
                                   const FloatM1D& iDCGain) :
        Equalization(iEqualization), DCGain(iDCGain), EqualizationReadBack(UTL_VOID), DCGainReadBack(UTL_VOID)
    {
        // Intentionally kept blank
    }

    UTL_SERDES_EQUALIZATION_STRUCT(UTL_SERDES_EQUALIZATION_TASK Task,
                                   FloatM1D& iEqualization,
                                   FloatM1D& iDCGain) :
        Equalization(UTL_VOID), DCGain(UTL_VOID), EqualizationReadBack(iEqualization), DCGainReadBack(iDCGain)
    {
        // Intentionally kept blank
    }

}; // struct UTL_SERDES_EQUALIZATION_STRUCT


struct UTL_SERDES_JITTER_CONTROL_STRUCT : public UTL_GENERIC_STRUCT
{
    const SerdesJitterModeM1D&  Mode;
    const StringM1D&            Control;
    SerdesJitterModeM1D&        ModeReadBack;
    StringM1D&                  ControlReadBack;

    UTL_SERDES_JITTER_CONTROL_STRUCT(const SerdesJitterModeM1D& mode, const StringM1D& control) :
	Mode(mode), Control(control), ModeReadBack(UTL_VOID), ControlReadBack(UTL_VOID)  {}

    UTL_SERDES_JITTER_CONTROL_STRUCT(SerdesJitterModeM1D& mode, StringM1D& control) :
	Mode(UTL_VOID), Control(UTL_VOID), ModeReadBack(mode), ControlReadBack(control) {}
};
 
/** A structure used by the UTL_SERDES_PR_DATA_RATE property. */
struct UTL_SERDES_DATA_RATE_STRUCT : public UTL_GENERIC_STRUCT
{
    /** Digital pins. This is an input to serdes driver*/
    const PinML &Pins;
    /** Timing value. This is an input to serdes driver*/
    const UTL::FloatM &Value;
    /** Constructor for initializing the data members. */
    UTL_SERDES_DATA_RATE_STRUCT(const PinML& pins,
                                     const FloatM& value) :
        Pins(pins), Value(value)
    {
        // Intentionally kept blank
    }
};



// ******************************************************************
/** A structure used by the SERDES_PR_INSTR_MODE property. */
struct UTL_SERDES_INSTR_MODE_STRUCT : public UTL_GENERIC_STRUCT
{
    /** Constructor for SetInstrumnetMode. */
    UTL_SERDES_INSTR_MODE_STRUCT (const UTL::StringM1D& modes):
        Mode(UTL::UTL_VOID), RValue(UTL::UTL_VOID), Value(modes) { } 

    /** Constructor for GetInstrumnetMode. */
    UTL_SERDES_INSTR_MODE_STRUCT (const UTL::StringS& mode, UTL::StringM1D& rValue):
        Mode(mode), RValue(rValue), Value(UTL::UTL_VOID) { } 

    /** Required Mode parameter for GetInstrumentMode function. */
    const UTL::StringS& Mode;
    /** Returned Value for GetInstrumentMode  function. */
    UTL::StringM1D& RValue;
    /** InstrumentMode setting values for SetInstrumentMode function. */
    const UTL::StringM1D& Value;
};


// ---------------------------------------------------------------------------

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//      GDT Class
//
// Define the GDT class here to be used up by the physical drivers
//

//struct serdesPinPair
//{
//	serdesPinPair() :
//		i_idxPinP(-1),
//		i_idxPinN(-1),
//		str_pinNameP(),
//		str_pinNameN()
//	{}
//	int i_idxPinP;
//	int i_idxPinN;
//	std::string str_pinNameP;
//	std::string str_pinNameN;
//};

class UTL_SERDES_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:

    UTL_SERDES_GDT_Instrument(int hw_type) :
        UTL_GDT_INSTRUMENT(SERDES_GDT_NAME, hw_type)
    {
        // printf( "\n *****     Created UTL_SERDES_GDT_INSTRUMENT : name %s : hwType %d\n", SERDES_GDT_NAME, hw_type );
    }

    ~UTL_SERDES_GDT_Instrument()
    {
    }

    int Initialize(void);
    void GetProperties(const PinML& pins);
    void CheckProperties(const PinM& pin);
    void ApplyProperties(const PinM& pin);
    void DoOperation(const PinML& pins, int operation);

    virtual void InitializeSpecific(void);
	virtual void TiePins(const PinML& pins);    
protected:
	bool GetTiedPin( const char* strPin,  const char*& strTiedPin, bool& bpPinType);
	bool GetTiedPin( const char* strPin,  const char*& strTiedPin);
	struct serdesPinPair
	{
		serdesPinPair() :
			i_idxPinP(-1),
			i_idxPinN(-1),
			str_pinNameP(),
			str_pinNameN()
		{}
		int i_idxPinP;
		int i_idxPinN;
		std::string str_pinNameP;
		std::string str_pinNameN;
	};
	std::map<int, int> mapPinPair;
	std::map<int, int> mapPinIdPair;
	std::map<int, serdesPinPair> mapPinPairs;

private:
    int EyeMeasureGetPinIndexInArrayFromName(const char * pinName);
    void EyeMeasureRegisterProperties();
    void EyeMeasureDisable(const SiteIter& siter, int pIdx_gdt);
    void EyeMeasureResetAllValues(const SiteIter& siter, int pIdx_gdt);
    void EyeMeasure2Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray);
    void EyeMeasure4Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray);
    void EyeMeasure6Points(const SiteIter& siter, int pIdx_gdt, int pIdx, const TMResultM& result, const UnsignedM2D& FailData, const FloatM2D& TestPointTimeArray, const FloatM2D& TestPointLevelArray);
    void EyeMeasureSetProperties(const PinML& pins, bool callFromCheckProperties = false);
    void SetEditableStateOfProperty(const char * PropertyXmlName, bool state);

    void GetWaveformProperties(const PinML& pins);

    void CreateSequencesContainer(const PinM& pin,
                                   const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                   std::vector<UTL_SERDES_SEQUENCE*>& SequencesContainer);

    void CreateDatasetsAndWaveformsContainer(const PinM& pin,
                                             const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                             std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                             std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                             std::set<const char *>& SeqWaveformsContainer);

    void CreateDatasetsAndWaveformsContainer_oldStyle(const PinM& pin,
                                             const UTL_WAVEFORM_MANAGER* serdesWMPtr,
                                             std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                             std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer);


    // functions that Fill Header's with color
    void SetRowTitleColor(EVD_GDTProperty* propx, int pinIndex,
                          int rowIndex, int iNumColumns,
                          std::string *str_Header, int color, bool SubHeader = false);
    void SetRowHeader(EVD_GDTProperty* propx, int pinIndex,
                          int &rowIndex, int iNumColumns, std::string *str_Header);
    void SetRowHeader_oldStyle(EVD_GDTProperty* propx, int pinIndex,
                          int &rowIndex, int iNumColumns, std::string *str_Header);
    void SetRowFooter(EVD_GDTProperty* propx, int pinIndex,
                      int &rowIndex, int iNumColumns);
    void SetRowSubHeader(EVD_GDTProperty* propx, int pinIndex,
                        int &rowIndex, int iNumColumns, std::string *str_Header);
    void ZapAllRows(EVD_GDTProperty* propx, int pinIndex, int iNumColumns);

    void SetCellData(EVD_GDTProperty* propx, int pinIndex,
                     int rowIndex, int columnIndex, const char *data);
    void SetCellData_oldStyle(EVD_GDTProperty* propx, int pinIndex,
                     int rowIndex, int columnIndex, const char *data);
    void SetCellColor(EVD_GDTProperty* propx, int pinIndex,
                     int rowIndex, int columnIndex, int color);


    // Fill data of Sequence
    void FillSequenceDataSection(const UTL_SERDES_SEQUENCE* sequence,
                                 const PinM& pin,
                                 bool RX,
                                 EVD_GDTProperty* propx,
                                 int pinIndex,
                                 int& rowIndex,
                                 int iNumColumns,
                                 std::string* str_SeqHeader,
                                 std::string* str_SeqSubHeader,
                                 std::set<const char *>& SeqWaveformsContainer);

    void FillSequenceDataSection_oldStyle(const UTL_SERDES_SEQUENCE* sequence,
                                          const PinM& pin,
                                          bool RX,
                                          EVD_GDTProperty* propx,
                                          int pinIndex,
                                          int& rowIndex,
                                          int iNumColumns,
                                          std::string* str_SeqHeader,
                                          std::string* str_WaveletHeader,
                                          std::string* str_MatchKeysHeader);

    void FillDatasetDataInSeqSection(const UTL_SERDES_DATASET* dataset,
                                     EVD_GDTProperty* propx,
                                     int pinIndex,
                                     int& rowIndex,
                                     int iNumColumns);

    void FillDatasetDataInSeqSection_oldStyle(const UTL_SERDES_DATASET* dataset,
                                              EVD_GDTProperty* propx,
                                              int pinIndex,
                                              int& rowIndex,
                                              int iNumColumns);

    void FillWaveletDataInSeqSection(UTL_SERDES_WAVELET* wavelet,
                                     EVD_GDTProperty* propx,
                                     int pinIndex,
                                     int& rowIndex,
                                     int iNumColumns);

    void FillWaveletDataInSeqSection_oldStyle(UTL_SERDES_WAVELET* wavelet,
                                              EVD_GDTProperty* propx,
                                              int pinIndex,
                                              int& rowIndex,
                                              int iNumColumns);

    void FillAllDatasetsAndWaveletsDataInSeqSection(const UTL_SERDES_SEQUENCE* sequence,
                                                   const PinM& pin,
                                                   EVD_GDTProperty* propx,
                                                   int pinIndex,
                                                   int& rowIndex,
                                                   int iNumColumns,
                                                   std::set<const char *>& SeqWaveformsContainer);

    void FillAllDatasetsAndWaveletsDataInSeqSection_oldStyle(const UTL_SERDES_SEQUENCE* sequence,
                                                             const PinM& pin,
                                                             EVD_GDTProperty* propx,
                                                             int pinIndex,
                                                             int& rowIndex,
                                                             int iNumColumns);

    void FillOneMatchWordDefDataInSeqSection(const UTL_SERDES_SEQUENCE::MatchWordDefs* MatchWordDef,
                                             EVD_GDTProperty* propx,
                                             int pinIndex,
                                             int& rowIndex,
                                             int iNumColumns);

    void FillAllMatchWordDefsDataInSeqSection(const UTL_SERDES_SEQUENCE* sequence,
                                              const PinM& pin,
                                              EVD_GDTProperty* propx,
                                              int pinIndex,
                                              int& rowIndex,
                                              int iNumColumns);

    void FillDatasetDataWithHeader(const std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                   EVD_GDTProperty* propx,
                                   int pinIndex,
                                   int& rowIndex,
                                   int iNumColumns,
                                   std::string *str_DatasetHeader);


    void FillDatasetDataWithHeader_oldStyle(const std::vector<UTL_SERDES_DATASET*>& AllDatasetsContainer,
                                            EVD_GDTProperty* propx,
                                            int pinIndex,
                                            int& rowIndex,
                                            int iNumColumns,
                                            std::string *str_DatasetHeader);

    void FillWaveformDataWithHeader(const std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                    EVD_GDTProperty* propx,
                                    int pinIndex,
                                    int& rowIndex,
                                    int iNumColumns,
                                    std::string* str_WaveformHeader);

    void FillWaveformDataWithHeader_oldStyle(const std::vector<UTL_SERDES_WAVEFORM*>& AllWaveformsContainer,
                                             EVD_GDTProperty* propx,
                                             int pinIndex,
                                             int& rowIndex,
                                             int iNumColumns,
                                             std::string* str_WaveformHeader);

	void InsertAllEnums();
	
	FloatM1D fEmphasis;
	bool bEmphasisNew;

};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//      GDT Enums
//
// Define the GDT property, operation, and panel IDs here. We are
// using the term panel instead of the old term link. Note that
// the names should NOT be instrument specific (e.g.
// HSIO_GDT_PR_VFORCE), because we are looking for reusing this code
// for multiple instruments with small modifications.
//
enum SERDES_GDT_PR {
//TXRX
        SERDES_GDT_PR_CONNECT_STATE_TXRX,
	SERDES_GDT_PR_VCOM_TXRX,
	SERDES_GDT_PR_TRIGGER_STATE_TXRX,
	SERDES_GDT_PR_TRIGGER_SYNCREF_TXRX,
	SERDES_GDT_PR_SEQ_NAME_TXRX,
	SERDES_GDT_PR_SEQ_EXEC_STATUS_TXRX,
	SERDES_GDT_PR_ALARM_OVER_VOLTAGE_TXRX,
	SERDES_GDT_PR_ACDC_COUP_STATUS_P_TXRX,
	SERDES_GDT_PR_ACDC_COUP_STATUS_N_TXRX,
	SERDES_GDT_PR_ACDC_COUP_RELEY_P_TXRX,
	SERDES_GDT_PR_ACDC_COUP_RELEY_N_TXRX,
	SERDES_GDT_PR_PPMU_RELEY_P_TXRX,
	SERDES_GDT_PR_PPMU_RELEY_N_TXRX,
	SERDES_GDT_PR_PPMU_STATUS_TXRX,
	SERDES_GDT_PR_VCOM_STATUS_TXRX,
//TX
	SERDES_GDT_PR_DRIVER_TX,
	SERDES_GDT_PR_COMMON_MODE_TX,
	SERDES_GDT_PR_JITTER_MODE_TX,
	SERDES_GDT_PR_DJ_ENABLE_TX,
	SERDES_GDT_PR_RJ_ENABLE_TX,
	SERDES_GDT_PR_WAVEFORM_TYPE_TX,
	SERDES_GDT_PR_EMPHASIS_TX,
	SERDES_GDT_PR_POST_TAP1_TX,
	SERDES_GDT_PR_POST_TAP2_TX,
	SERDES_GDT_PR_VSWING_TX,
	SERDES_GDT_PR_VIH_TX,
	SERDES_GDT_PR_VIL_TX,
	SERDES_GDT_PR_VOB_TX,
	SERDES_GDT_PR_VCOM_TX,
	SERDES_GDT_PR_JITTER_AMPLITUDE_TX,
	SERDES_GDT_PR_JITTER_FREQUENCY_TX,
	SERDES_GDT_PR_RANDOM_JITTER_AMPLITUDE_TX,
	SERDES_GDT_PR_REL_PPMU_P_TX,
	SERDES_GDT_PR_REL_PPMU_N_TX,

	SERDES_GDT_PR_SEQWAVE_TX,
	SERDES_GDT_PR_SEQWAVE_TX_oldStyle,

//RX
	SERDES_GDT_PR_LOAD_RX,
	SERDES_GDT_PR_CMP_MODE_RX,
	SERDES_GDT_PR_EQUALIZATION_RX,
        SERDES_GDT_PR_EQUALIZATION_DCGAIN_RX,
	SERDES_GDT_PR_VOD_RX,
	SERDES_GDT_PR_VREF_RX,
	SERDES_GDT_PR_SEQWAVE_RX,
	SERDES_GDT_PR_SEQWAVE_RX_oldStyle,
	SERDES_GDT_PR_FAILCOUNT_RX,
//RX EYEMEASURE
	SERDES_GDT_PR_EYEMEASURE_VOLT_CE_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_AB_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_DF_RX,

	SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LBL_RX,
	
	SERDES_GDT_PR_EYEMEASURE_TIME_A_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_EF_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_B_RX,

	SERDES_GDT_PR_EYEMEASURE_TIME_A_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_LBL_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_EF_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_B_LBL_RX,
	
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_C_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_E_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_A_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_B_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_D_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_FAILDATA_F_RX,
	
	SERDES_GDT_PR_EYEMEASURE_VOLT_CE_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_AB_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_VOLT_DF_LINE_RX,
	
	SERDES_GDT_PR_EYEMEASURE_TIME_A_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_6PT_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_CD_4PT_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_EF_LINE_RX,
	SERDES_GDT_PR_EYEMEASURE_TIME_B_LINE_RX,
	
	SERDES_GDT_PR_EYEMEASURE_C_6PT_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_C_4PT_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_E_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_A_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_B_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_D_6PT_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_D_4PT_POINT_RX,
	SERDES_GDT_PR_EYEMEASURE_F_POINT_RX,

	SERDES_GDT_PR_EYEMEASURE_OFF_TESTPOINT_COUNT_RX,
	SERDES_GDT_PR_EYEMEASURE_RESULT_RX,

	SERDES_GDT_PR_EYEMEASURE_A_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_C_LBL_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_D_LBL_6PT_RX,
	SERDES_GDT_PR_EYEMEASURE_C_LBL_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_D_LBL_4PT_RX,
	SERDES_GDT_PR_EYEMEASURE_E_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_F_LBL_RX,
	SERDES_GDT_PR_EYEMEASURE_B_LBL_RX,

	SERDES_GDT_PR_NUM

};

enum SERDES_GDT_DRIVER_TX {
	SERDES_TX_DRIVER_PATTERN,
	SERDES_TX_DRIVER_LOW,
	SERDES_TX_DRIVER_HIGH,
        SERDES_TX_DRIVER_LOOPBACK
};

enum SERDES_GDT_COMMON_MODE_TX {
	SERDES_TX_COMMON_MODE_OFF,
	SERDES_TX_COMMON_MODE_ON
};

enum SERDES_GDT_JITTER_MODE_TX {
	SERDES_TX_JT_MODE_OFF,
	SERDES_TX_JT_MODE_PATTERN,
	SERDES_TX_JT_MODE_ON
};

enum SERDES_GDT_WAVEFORM_TYPE_TX {
    SERDES_TX_JT_SINE_WAVE,
    SERDES_TX_JT_TRIANGLE_WAVE,
    SERDES_TX_JT_SQUARE_WAVE
};

enum SERDES_GDT_LOAD_RX {
	SERDES_RX_LOAD_OFF,
	SERDES_RX_LOAD_VTT
};

enum SERDES_GDT_OP {
    // general GDT operations
    //
    SERDES_GDT_OP_INITIALIZE,
    // how many GDT operations are there
    //
    SERDES_GDT_OP_NUMBER

};

enum SERDES_GDT_PANEL {
    SERDES_GDT_PANEL_MAIN,
    SERDES_GDT_PANEL_SECONDARY
};

enum SERDES_GDT_GRAPHIC_TAG {
    SERDES_GDT_TAG_TEXT1,
    SERDES_GDT_TAG_BOX1,
    SERDES_GDT_TAG_LINE1
};

}//namespace
// @endcond

