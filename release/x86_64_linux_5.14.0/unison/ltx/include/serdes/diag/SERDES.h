#ifndef SERDES_APPS_DRIVER_H
#define SERDES_APPS_DRIVER_H

//-------------------------------------------------------------------------------------------------
// SERDES.h
//-------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic SERDES instrument driver defines the APIs for all the SERDES physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all SERDES functions, and have the physical
// drivers ignore APIs that they cannot support.
// This module implements a set of SERDES properties that represent atomic parameters to a SERDES instrument,
// and a set of APIs that breakdown a user's function into property values.  The physical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// SERDES_PR is the set of SERDES properties which represent the values that define the state of any SERDES pin.
// SERDES parameter enums which work with the generic APIs.
// UTL_SERDES class contains the API for unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
//
// 2011-03-10 -jhanson
//-------------------------------------------------------------------------------------------------

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"

namespace UTL
{



    enum SERDES_CONNECT_PATH {
        SERDES_DCL_TO_DUT,       /* Instrument to DUT connection */
        SERDES_DCL_AC_TO_DUT,    /* Instrument to AC coupled DUT connection */
        SERDES_DCL_DC_TO_DUT,    /* Instrument to DC coupled DUT connection */
        SERDES_DISCONNECTED      /* Instrument to DUT disconnected */
    };
    typedef EnumS<SERDES_CONNECT_PATH> SerdesConnectPathS;
    typedef EnumM<SERDES_CONNECT_PATH> SerdesConnectPathM;
    typedef EnumM1D<SERDES_CONNECT_PATH> SerdesConnectPathM1D;

    enum SERDES_DRV_MODE
    {
        SERDES_DRV_MODE_PAT,     /* Driver under pattern control */
        SERDES_DRV_MODE_LOW,     /* P driver always low, N driver always high */
        SERDES_DRV_MODE_HIGH,    /* P driver always high, N driver always low */
        SERDES_DRV_MODE_LOOPBACK /* Incoming RX data transmitted onto TX */
    };
    typedef EnumS<SERDES_DRV_MODE>   SerdesDrvModeS;
    typedef EnumM<SERDES_DRV_MODE>   SerdesDrvModeM;
    typedef EnumM1D<SERDES_DRV_MODE> SerdesDrvModeM1D;

    enum SERDES_CMP_MODE
    {
        SERDES_CMP_MODE_PATTERN,    /* Enable all fails */
        SERDES_CMP_MODE_OFF         /* Disable all fails */
    };
    typedef EnumS<SERDES_CMP_MODE>   SerdesCmpModeS;
    typedef EnumM<SERDES_CMP_MODE>   SerdesCmpModeM;
    typedef EnumM1D<SERDES_CMP_MODE> SerdesCmpModeM1D;

    enum SERDES_LOAD_MODE
    {
        SERDES_LD_MODE_OFF,               /* Disable termination */
        SERDES_LD_MODE_VTT                /* 50 ohm termination */
    };
    typedef EnumS<SERDES_LOAD_MODE>   SerdesLoadModeS;
    typedef EnumM<SERDES_LOAD_MODE>   SerdesLoadModeM;
    typedef EnumM1D<SERDES_LOAD_MODE> SerdesLoadModeM1D;

    enum SERDES_COMMON_MODE
    {
        SERDES_COM_MODE_OFF,              /* Disable common mode voltage */
        SERDES_COM_MODE_ON                /* Enable common mode voltage */
    };
    typedef EnumS<SERDES_COMMON_MODE>   SerdesCommonModeS;
    typedef EnumM<SERDES_COMMON_MODE>   SerdesCommonModeM;
    typedef EnumM1D<SERDES_COMMON_MODE> SerdesCommonModeM1D;

    enum SERDES_JITTER_MODE
    {
        SERDES_JT_MODE_OFF,               /* Jitter inducement disabled */
        SERDES_JT_MODE_PATTERN,           /* Jitter inducement enabled by pattern */
        SERDES_JT_MODE_ON                 /* Jitter inducement enabled */
    };
    typedef EnumS<SERDES_JITTER_MODE>   SerdesJitterModeS;
    typedef EnumM<SERDES_JITTER_MODE>   SerdesJitterModeM;
    typedef EnumM1D<SERDES_JITTER_MODE> SerdesJitterModeM1D;

    enum SERDES_DISPARITY
    {
        SERDES_DISPARITY_NONE,            /* Disparity off */
        SERDES_DISPARITY_8B10B            /* 8b10b disparity correction */
    };

    enum SERDES_JITTER_WF_TYPE
    {
        SERDES_JT_SINE_WAVE,              /* Jitter waveform Sine Wave */
        SERDES_JT_TRIANGLE_WAVE,          /* Jitter waveform Triangle */
        SERDES_JT_SQUARE_WAVE             /* Jitter waveform Square */
    };
    typedef EnumS<SERDES_JITTER_WF_TYPE>   SerdesJitterWFTypeS;
    typedef EnumM<SERDES_JITTER_WF_TYPE>   SerdesJitterWFTypeM;
    typedef EnumM1D<SERDES_JITTER_WF_TYPE> SerdesJitterWFTypeM1D;

    enum SERDES_STATUS_CODE
    {
        SERDES_STATUS_NO_ERROR,                 /* No error detected. This ENUM is not returned by HSIO */
        SERDES_STATUS_SIGNAL_DETECT,            /* No signal detected. This ENUM is not returned by HSIO  */
        SERDES_STATUS_CLOCK_DATA_RECOVERY,      /* CDR failed */
        SERDES_STATUS_SYNC_KEY_TIMEOUT,         /* Sync Key not found */
        SERDES_STATUS_MATCH_KEY_TIMEOUT,        /* One or more Match Key failed */
        SERDES_STATUS_ACQUISITION_UNDERFLOW,    /* Acquisition underflow detected */
        SERDES_STATUS_ACQUIRE_COUNT,            /* Actual acquire count less than expected */
        SERDES_STATUS_ALARM,                    /* Over-voltage or Power fault detected */
        SERDES_STATUS_MEMORY_INTERFACE,         /* Memory interface error detected */
        SERDES_STATUS_TRACKING,                 /* Tracking error detected */
        SERDES_STATUS_PERIOD_LOCK,              /* Period/Frequency setup lock failed */
        SERDES_STATUS_COMPARE_FAILURES,         /* Compare failures detected */
        SERDES_STATUS_COMPARE_OVERFLOW,         /* Compare overflow detected */
        SERDES_STATUS_IDLE,                     /* Sequencer is Idle */
        SERDES_STATUS_RUNNING,                  /* Sequencer is Running */
        SERDES_STATUS_INFINITE_REPEAT,          /* Sequencer is in Infinite Repeat */
        SERDES_STATUS_USER_KEEP_ALIVE,          /* Sequencer is in User Keep Alive */
        SERDES_STATUS_HOME_KEEP_ALIVE           /* Sequencer is in Home Keep Alive */
    };
    typedef EnumS<SERDES_STATUS_CODE>   SerdesStatusS;
    typedef EnumM<SERDES_STATUS_CODE>   SerdesStatusM;
    typedef EnumM1D<SERDES_STATUS_CODE> SerdesStatusM1D;

    enum SERDES_ALARMS
    {
        SERDES_ALARM_NONE = 0,                  /* No alarm (integer value 0x0) */
        SERDES_ALARM_OVER_VOLTAGE_DETECT = 1,   /* Over voltage alarm (integer value 0x1) */
        SERDES_ALARM_POWER_FAULT = 2            /* Power fault alarm (integer value of 0x2) */
    };

    typedef EnumS<SERDES_ALARMS>   SerdesAlarmsS;
    typedef EnumM<SERDES_ALARMS>   SerdesAlarmsM;
    typedef EnumM1D<SERDES_ALARMS> SerdesAlarmsM1D;

    enum SERDES_COUNTER
    {
        SERDES_FAIL_COUNTER   /* Fail Counter */
    };
    typedef EnumS<SERDES_COUNTER> SerdesCounterS;

    enum SERDES_CONSTR
    {
        SERDES_CONSTR_VSWING,          /* Vswing voltage for drive channels */
        SERDES_CONSTR_VIL,             /* Input voltage low limit for drive channels */
        SERDES_CONSTR_VIH,             /* Input voltage high limit for drive channels */
        SERDES_CONSTR_VOB,             /* Out of band voltage limit for drive channels */
        SERDES_CONSTR_VCOM,            /* Common mode voltage for drive channels */
        SERDES_CONSTR_EMPHASIS,        /* Pre-emphasis percentage for the drive channels */
        SERDES_CONSTR_EMPHASIS_POST_TAP1,        /* Post-tap1-emphasis percentage for the drive channels */
        SERDES_CONSTR_EMPHASIS_POST_TAP2,        /* Post-tap2-emphasis percentage for the drive channels */
        SERDES_CONSTR_VOD,             /* Differential voltage threshold for compare channels */
        SERDES_CONSTR_VREF,            /* Voltage reference (vterm) for the compare channels */
        SERDES_CONSTR_EQUALIZATION,    /* Equalization percentage for the compare channels */
        SERDES_CONSTR_EQUALIZATION_DCGAIN,    /* Equalization DCGain value for the compare channels */
        SERDES_CONSTR_NUM              /* Number of constraints */
    };

    enum SERDES_EMPHASIS_CONTROL
    {
        SERDES_EMPHASIS_PRE_TAP,      /* Controls the pre-emphasis on the data bit before the transition */
        SERDES_EMPHASIS_POST_TAP1,    /* Controls the post-emphasis on the transition bit */
        SERDES_EMPHASIS_POST_TAP2     /* Controls the post-emphasis on the following transition bit */
    };
    typedef EnumM<SERDES_EMPHASIS_CONTROL>   SerdesEmphasisControlM;

    enum SERDES_TRIGGER_EVENT {
        SERDES_TRIGGER_HIGH,      // Triggering will occur when a high of the trigger signal is detected
        SERDES_TRIGGER_LOW,       // Triggering will occur when a low of the trigger signal is detected
        SERDES_TRIGGER_RISING,    // Triggering will occur when a rising edge of the trigger signal is detected
        SERDES_TRIGGER_FALLING,   // Triggering will occur when a falling edge of the trigger signal is detected
        SERDES_TRIGGER_ANY_EDGE   // Triggering will occur when either a rising or falling edge of the trigger signal is detected
    };
    typedef EnumS<SERDES_TRIGGER_EVENT>      SerdesTriggerEventS;
    typedef EnumM<SERDES_TRIGGER_EVENT>      SerdesTriggerEventM;  
    typedef EnumM1D<SERDES_TRIGGER_EVENT>    SerdesTriggerEventM1D;



    //----------------------------------------------------------------------------------------------------------------------------




    // Global configurations definitions for a Dataset
    struct DatasetStruct    {
        StringS Mode;                       /* "Drive", "Compare", "Acquire", or "Mask".   */
        StringS Location;                   /* Data destination: "SRAM" or "DRAM".         */
        StringS BuiltIn;                    /* Instrument specific builtin patterns.      */
        StringS Instr;                      /* Element Instruction. i.e. "RPT 2, SYNC ON". */
        // Initialization constructors
        DatasetStruct (const StringS& mode = "Drive") :
            Mode(mode), Location(UTL_VOID), BuiltIn(UTL_VOID), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location) :
            Mode(mode), Location(location), BuiltIn(UTL_VOID), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location,
                       const StringS& builtin) :
            Mode(mode), Location(location), BuiltIn(builtin), Instr(UTL_VOID)
            {
            // Intentionally kept blank
            }
        DatasetStruct (const StringS& mode,
                       const StringS& location,
                       const StringS& builtin,
                       const StringS& instruction) :
            Mode(mode), Location(location), BuiltIn(builtin), Instr(instruction)
            {
            // Intentionally kept blank
            }
    };


    //-------------------------------------------------------------------------------------------------

    class UTL_SERDES
    {

    public:




        //////
        // Connect
        //////



        static void Connect(const PinML& Pins, const SerdesConnectPathS& Path);



        static void Disconnect(const PinML& Pins, const SerdesConnectPathS& Path);



        static ConnectStateM1D GetConnectState(const PinML& Pins, const SerdesConnectPathS& Path);



        //-------------------------------------------------------------------------------------------------
        //  Pin Mode
        //-------------------------------------------------------------------------------------------------






        static void SetDriveMode(const PinML& Pins, const SerdesDrvModeM& Mode);
        static void SetDriveMode(const PinML& Pins, const SerdesDrvModeM1D& Modes);



        static SerdesDrvModeM GetDriveMode(const PinM& Pin);
        static SerdesDrvModeM1D GetDriveMode(const PinML& Pins);



        static void SetCompareMode(const PinML& Pins, const SerdesCmpModeM& Mode);
        static void SetCompareMode(const PinML& Pins, const SerdesCmpModeM1D& Modes);



        static SerdesCmpModeM GetCompareMode(const PinM& Pin);
        static SerdesCmpModeM1D GetCompareMode(const PinML& Pins);



        static void SetLoadMode(const PinML& Pins, const SerdesLoadModeM& Mode);
        static void SetLoadMode(const PinML& Pins, const SerdesLoadModeM1D& Modes);



        static SerdesLoadModeM GetLoadMode(const PinM& Pin);
        static SerdesLoadModeM1D GetLoadMode(const PinML& Pins);



        static void SetCommonMode(const PinML& Pins, const SerdesCommonModeM& Mode);
        static void SetCommonMode(const PinML& Pins, const SerdesCommonModeM1D& Modes);



        static SerdesCommonModeM GetCommonMode(const PinM& Pin);
        static SerdesCommonModeM1D GetCommonMode(const PinML& Pins);



        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM& Mode);
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM1D& Modes);
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM& Mode, const StringM& Control);
        static void SetJitterMode(const PinML& Pins, const SerdesJitterModeM1D& Modes, const StringM1D& Controls);



        static SerdesJitterModeM GetJitterMode(const PinM& Pin);
        static SerdesJitterModeM1D GetJitterMode(const PinML& Pins);
        static SerdesJitterModeM GetJitterMode(const PinM& Pin, StringM& Control);
        static SerdesJitterModeM1D GetJitterMode(const PinML& Pins, StringM1D& Controls);


    
        static void SetInstrumentMode (const PinML& Pins, const StringM& Mode);
        static void SetInstrumentMode (const PinML& Pins, const StringM1D& Modes);
    

    
        static StringM GetInstrumentMode (const PinM& Pin, const StringS& Mode);
        static StringM1D GetInstrumentMode (const PinML& Pins, const StringS& Mode);
        
        
        //-------------------------------------------------------------------------------------------------
        //  Trigger
        //-------------------------------------------------------------------------------------------------





	static void ConnectDUTTrigger(const PinML& Pins, const SerdesTriggerEventS& Event);




        static void ConnectTrigger(const PinML& Pins, const StringS& SyncRef);



        static void DisconnectTrigger(const PinML& Pins);



        static ConnectStateM GetTriggerConnectState(const PinM& Pin);
        static ConnectStateM1D GetTriggerConnectState(const PinML& Pins);



        static StringS GetTriggerSyncRef(const PinM& Pin);
        static StringS1D GetTriggerSyncRef(const PinML& Pins);


        //-------------------------------------------------------------------------------------------------
        //  Sequence Definition
        //-------------------------------------------------------------------------------------------------






        static void DefineSequence(const StringS& Sequence, const PinML& Pins, const SERDES_DISPARITY& Disparity, const UnsignedS& SymbolLength);



        static void EndSequence(const StringS& Sequence);



        static void AddWavelet(const StringS& Sequence, const StringS& Waveform, const StringS& Instructions);



         static void AddDataset (const StringS& Sequence, const StringS& Dataset);




         static void AddSyncWord(const StringS& Sequence, const PinML& Pins, const StringS& SyncWord);




        static void AddMatchWord(const StringS& Sequence, const PinML& Pins, const StringS& MatchWord, const IntS& MatchIndex);



        static void DeleteAllSequences();



        static void DeleteSequence(const StringS& Sequence);



        static StringS1D GetSequenceNames(const PinM &Pin);



        static UnsignedS GetSeqEntryCount(const StringS& Sequence);



        static StringS GetSeqEntrySettings(const StringS& Sequence, const UnsignedS& Index, const BoolS& AllSettings = false);



        //-------------------------------------------------------------------------------------------------
        //  Sequence Control
        //-------------------------------------------------------------------------------------------------






        static void Select(const StringS& Sequence);




        static void Prepare();




        static void Start(const StringS& Sequence, const BoolS& Triggered);



        static void Stop(const StringS& Sequence);



        static void StopAll();



        static TMResultM WaitForSequenceResult(const StringS& Sequence, const TMResultM& SimulatedValue);
        static TMResultM WaitForSequenceResult(const StringS& Sequence, const StringS& Waveform, const TMResultM& SimulatedValue);



        static void SetTimeout(const FloatS& Time);



        static FloatS GetTimeout();




        static SerdesStatusM ReadStatus(const PinM& Pin, const SerdesStatusM& SimulatedData);
        static SerdesStatusM1D ReadStatus(const PinML& Pins, const SerdesStatusM1D& SimulatedData);




        static void ReadCounter (const PinM&  Pin,  const SerdesCounterS& CounterType, UnsignedM   &Value, const UnsignedM& SimulatedValue);
        static void ReadCounter (const PinML& Pins, const SerdesCounterS& CounterType, UnsignedM1D &Value, const UnsignedM& SimulatedValue);



        static SerdesAlarmsM ReadAlarms(const PinM& Pin);
        static SerdesAlarmsM1D ReadAlarms(const PinML& Pins);



        //-------------------------------------------------------------------------------------------------
        //  Datasets and Waveforms
        //-------------------------------------------------------------------------------------------------





        static void DefineCaptureWaveform (const StringS& Waveform, const PinML& Pins, const UnsignedS& Symbols);


        static void DefineSendWaveform(const StringS& Waveform, const PinML& Pins, const UnsignedM1D& DataArray);
        static void DefineSendWaveform(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& DataArray);



        static void ReadWaveform(const StringS& Sequence, const StringS& Waveform, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData);
        static void ReadWaveform(const StringS& Sequence, const StringS& Waveform, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData);


        static void DeleteAllWaveforms();



        static void DeleteWaveform(const StringS& Waveform);



        static StringS1D GetWaveformNames(const PinM& Pin);




        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config);
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS1D& SymbolData, const StringS1D& SymbolInstruction);
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM1D& SymbolData, const StringS1D& SymbolInstruction);
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedS2D& SymbolData, const StringS1D& SymbolInstruction);
        static void DefineDataset (const StringS& Dataset, const PinML& Pins, const DatasetStruct& Config, const UnsignedM2D& SymbolData, const StringS1D& SymbolInstruction);

        

        //-------------------------------------------------------------------------------------------------
        //  Levels
        //-------------------------------------------------------------------------------------------------






        static void SetVswing(const PinML& Pins, const FloatM& VswingValue);
        static void SetVswing(const PinML& Pins, const FloatM1D& VswingValues);




        static FloatM GetVswing(const PinM& Pin);
        static FloatM1D GetVswing(const PinML& Pins);




        static void SetVih(const PinML& Pins, const FloatM& VihValue);
        static void SetVih(const PinML& Pins, const FloatM1D& VihValues);




        static FloatM GetVih(const PinM& Pin);
        static FloatM1D GetVih(const PinML& Pins);




        static void SetVil(const PinML& Pins, const FloatM& VilValue);
        static void SetVil(const PinML& Pins, const FloatM1D& VilValues);



        static FloatM GetVil(const PinM& Pin);
        static FloatM1D GetVil(const PinML& Pins);



        static void SetVihVil(const PinML& Pins, const FloatM& VihValue, const FloatM& VilValue);
        static void SetVihVil(const PinML& Pins, const FloatM1D& VihValues, const FloatM1D& VilValues);



        static void SetVob(const PinML& Pins, const FloatM& VobValue);
        static void SetVob(const PinML& Pins, const FloatM1D& VobValues);



        static FloatM GetVob(const PinM& Pin);
        static FloatM1D GetVob(const PinML& Pins);



        static void SetVcom(const PinML& Pins, const FloatM& VcomValue);
        static void SetVcom(const PinML& Pins, const FloatM1D& VcomValues);



        static FloatM GetVcom(const PinM& Pin);
        static FloatM1D GetVcom(const PinML& Pins);



        static void SetEmphasis(const PinML& Pins, const FloatM& EmphasisValue);
        static void SetEmphasis(const PinML& Pins, const FloatM1D& EmphasisValues);
        static void SetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM& EmphasisValue);
        static void SetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control, const FloatM1D& EmphasisValues);



        static FloatM GetEmphasis(const PinM& Pin);
        static FloatM1D GetEmphasis(const PinML& Pins);
        static FloatM GetEmphasis(const PinM& Pin, const SerdesEmphasisControlM& Control);
        static FloatM1D GetEmphasis(const PinML& Pins, const SerdesEmphasisControlM& Control);

    

        static void SetVod(const PinML& Pins, const FloatM& VodValue);
        static void SetVod(const PinML& Pins, const FloatM1D& VodValues);



        static FloatM GetVod(const PinM& Pin);
        static FloatM1D GetVod(const PinML& Pins);



        static void SetVref(const PinML& Pins, const FloatM& VrefValue);
        static void SetVref(const PinML& Pins, const FloatM1D& VrefValues);



        static FloatM GetVref(const PinM& Pin);
        static FloatM1D GetVref(const PinML& Pins);



        static void SetEqualization(const PinML& Pins, const FloatM& EqualizationValue);
        static void SetEqualization(const PinML& Pins, const FloatM1D& EqualizationValues);
        static void SetEqualization(const PinML& Pins, const FloatM& EqualizationValue, const FloatM& DCGainValue);
        static void SetEqualization(const PinML& Pins, const FloatM1D& EqualizationValues, const FloatM1D& DCGainValues);



        static FloatM GetEqualization(const PinM& Pin);
        static FloatM1D GetEqualization(const PinML& Pins);
        static FloatM GetEqualization(const PinM& Pin, FloatM& DCGainValue);
        static FloatM1D GetEqualization(const PinML& Pins, FloatM1D& DCGainValues);



        //-------------------------------------------------------------------------------------------------
        //  Jitter
        //-------------------------------------------------------------------------------------------------






        static void SetJitterAmplitude(const PinML& Pins, const FloatM& AmplitudeValue);
        static void SetJitterAmplitude(const PinML& Pins, const FloatM1D& AmplitudeValues);



        static FloatM GetJitterAmplitude(const PinM& Pin);
        static FloatM1D GetJitterAmplitude(const PinML& Pins);



        static void SetJitterFrequency(const PinML& Pins, const FloatM& FrequencyValue);
        static void SetJitterFrequency(const PinML& Pins, const FloatM1D& FrequencyValues);



        static FloatM GetJitterFrequency(const PinM& Pin);
        static FloatM1D GetJitterFrequency(const PinML& Pins);



        static void SetJitterWaveform(const PinML& Pins, const SerdesJitterWFTypeM& Waveform);
        static void SetJitterWaveform(const PinML& Pins, const SerdesJitterWFTypeM1D& Waveforms);



        static SerdesJitterWFTypeM GetJitterWaveform(const PinM& Pin);
        static SerdesJitterWFTypeM1D GetJitterWaveform(const PinML& Pins);



        static void SetRandomJitterAmplitude(const PinML& Pins, const FloatM& AmplitudeValue);
        static void SetRandomJitterAmplitude(const PinML& Pins, const FloatM1D& AmplitudeValue);



        static FloatM GetRandomJitterAmplitude(const PinM& Pin);
        static FloatM1D GetRandomJitterAmplitude(const PinML& Pins);



        //-------------------------------------------------------------------------------------------------
        //  Eye Measure
        //-------------------------------------------------------------------------------------------------







        // Eye Measure
        static void SetupEyeMeasure (const PinML& Pins, const FloatM1D& TestPointTimeArray, const FloatM1D& TestPointLevelArray);
        static void SetupEyeMeasure (const PinML& Pins, const FloatM1D& TimeStartValue, const FloatM1D& TimeStopValue, const UnsignedM1D& NumberOfTimePoints, const FloatM1D& LevelStartValue, const FloatM1D& LevelStopValue, const UnsignedM1D& NumberOfLevelPoints);




        static TMResultM ReadEyeMeasureResult (const PinML& Pins);




        static TMResultM ReadEyeMeasureResult (const PinML& Pins, UnsignedM2D& EyeMeasureFailData);



        //-------------------------------------------------------------------------------------------------
        //  Capture
        //-------------------------------------------------------------------------------------------------






        static void SetupBitStreamCapture (const PinML& Pins, const UnsignedS& numUI);




        static void ReadBitStreamCapture (const PinM& Pins, UnsignedM1D& DataArray, const UnsignedM1D& SimulatedData);
        static void ReadBitStreamCapture (const PinML& Pins, UnsignedM2D& DataArray, const UnsignedM2D& SimulatedData);



        static void ClearBitStreamCapture (const PinML& Pins);


        static void SetupAnalogCapture (const PinML& Pins, const UnsignedS& NumUI, const FloatS &MinVoltage, const FloatS &MaxVoltage, const UnsignedS &UIOffset);




        static void ReadAnalogCapture (const PinM& Pins, FloatM1D& DataArray, FloatM& SampleInterval, const FloatM1D& SimulatedData, const FloatM& SimulatatedInterval);
        static void ReadAnalogCapture (const PinML& Pins, FloatM2D& DataArray, FloatM1D& SampleInterval, const FloatM2D& SimulatedData, const FloatM1D& SimulatedInterval);



        static void ClearAnalogCapture (const PinML& Pins);




        //-------------------------------------------------------------------------------------------------
        //  Timing Offsets
        //-------------------------------------------------------------------------------------------------





        static void SetDriveOffset(const PinML &pins, const FloatM &value);
        static void SetDriveOffset(const PinML &pins, const FloatM1D &value);



        static FloatM GetDriveOffset (const PinM &pins);
        static FloatM1D GetDriveOffset (const PinML &pins);


// @cond DoNotProcess

        static void SetCompareOffset(const PinML &pins, const FloatM &value);
        static void SetCompareOffset(const PinML &pins, const FloatM1D &value);



        static FloatM GetCompareOffset (const PinM &pins);
        static FloatM1D GetCompareOffset (const PinML &pins);
// @endcond



        //-------------------------------------------------------------------------------------------------
        //  Constraints
        //-------------------------------------------------------------------------------------------------





        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, IntS& MaxConstraint, IntS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, IntS1D& MaxConstraint, IntS1D& MinConstraint);

        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, UnsignedS& MaxConstraint, UnsignedS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint);

        static void GetConstraints(const PinM& Pin, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, FloatS& MaxConstraint, FloatS& MinConstraint);
        static void GetConstraints(const PinML& Pins, SERDES_CONSTR Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint);




        //-------------------------------------------------------------------------------------------------
        //  Initialize
        //-------------------------------------------------------------------------------------------------






        static void Initialize(const PinML& pins);



        UTL_SERDES();
        ~UTL_SERDES();

        static TMResultM CalibrateFixture (const PinML& Pins, const StringS& FileName, const BoolS& LoadFromFile);

    }; // class UTL_SERDES

    extern UTL_SERDES SERDES;       /* Instantiated class for the "SERDES.*" API calls */

} // namespace UTL

//-------------------------------------------------------------------------------------------------

#endif // #ifndef SERDES_APPS_DRIVER_H
