// Copyright (C) COHU 2023
//  			 All Rights Reserved
// Author: MK
// Date: Mar 24, 2023
// File: RFMUXBase.h
// Description: RFMUX DCV source file
//
 
#pragma once


#include <Pgid.hxx>
#include "UnisonInclude.h"
#include <UDSTask.h>
#include "DCVBase.h"

#include "dev/UTLRFCalObject.h"

#include "reddragon.h" // for REDDRAGON_BRICK_PORT and REDDRAGON_PORT_MOD_PORT
#include "rfmux_cal_object.h"
#include "RFMUXCalTestIDRegistry.h"

#include "../../common/support/RFCommonFunctions.h" // class RFDIAGDigitizer csvClass

#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "rfmux_config.h"

#include "dev/UTLFocusFrequencySupport.h"
#include <cmath>


class MultiplotScalarParameters;
namespace Plottable {
    struct AdditionalTrace;
    typedef std::vector <AdditionalTrace>  AdditionalTraces;
}

// Macros
#define IF_TESTER  if(!SYS.TesterSimulated())
#define IF_SIM     if( SYS.TesterSimulated())
#define IS_TESTER  !SYS.TesterSimulated()
#define IS_SIM     SYS.TesterSimulated()

// e.g. STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "41"
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss

#define RFMUX_TRACE( name , val ) if( RFMUXBase::RfmuxTrace) std::cout << "RFMUX_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;
#define RFMUX_TRACE_VAL( val ) if( RFMUXBase::RfmuxTrace) std::cout << "RFMUX_TRACE " << __FILE__ << " " << __LINE__ << ": "<< #val << " = " << val << std::endl;
#define RFMUX_TRACE_COUT  if( RFMUXBase::RfmuxTrace) std::cout << "RFMUX_TRACE " << __FILE__ << " " << __LINE__ << ": "

#define GET_CHAR_PARAM_INT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || RfmuxTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_INT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || RfmuxTrace ) cout << #param << " = " << param <<  endl; 


#define GET_TASK_PARAM_BOOL( param, default) \
    GetTaskParameter( #param, param, default); \
    if(param!=default || RfmuxTrace ) cout << #param << " = " << param << endl;

#define GET_CHAR_PARAM_BOOL( param, default) \
    GetCharParameter( #param, param); \
    if(param!=default || RfmuxTrace ) cout << #param << " = " << param << endl;


#define GET_CHAR_PARAM_FLOAT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || RfmuxTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_FLOAT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || RfmuxTrace ) cout << #param << " = " << param <<  endl; 


#define DLOG_TITLE( title) \
    if(UseAppsDlog) \
        std::cout << "Test: " << title << std::endl << std::endl; \
    else \
        pDatalogger->DLogTestTitle(title); 


#define DLOG_MESSAGE(n, message) \
    if(UseAppsDlog) \
        std::cout << message << std::endl; \
    else \
        pDatalogger->DLogTestMessage(n, message); 

#define DLOG_VAL( testID, srcPin, dlogValue, dlogTargetS, dlogLoLimS, dlogHiLimS, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits, STDF_RATIO_LINEAR ) \
    if(UseAppsDlog) \
    { \
        thisPass = (dlogValue>=dlogLoLimS) && (dlogValue<=dlogHiLimS); \
        StringS   binName    = UTL_VOID; \
        BoolM     testFail; \
        DLOG.Value( srcPin, dlogValue, dlogLoLimS, dlogHiLimS, "dB", commentString, binName, testFail, testID); \
    } \
    else \
    { \
        thisPass = pDatalogger->DLog(testID, srcPin, dlogValue, dlogTargetS, dlogLoLimS, dlogHiLimS, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits, STDF_RATIO_LINEAR); \
    }

//for check port & Dutio. For Cal AWG,Noise,RFHH,For Verify AWG,Noise,RFHF

enum RF_MEAS_MODE
{
    RF_MEAS_REFLECTED_HI_LVL, // RF_RCV_PATH_2 ---- Assigned in RFMeasModes array and in driver all_factors array in reddragon_data.cpp
    RF_MEAS_SCALAR_HI_LVL,    // RF_RCV_PATH_12
    RF_MEAS_SCALAR_MID_LVL,   // RF_RCV_PATH_1
    RF_MEAS_SCALAR_LO_LVL,    // RF_RCV_PATH_13
    RF_MEAS_INCIDENT_HI_LVL,  // RF_RCV_PATH_14
    RF_MEAS_INCIDENT_LO_LVL   // RF_RCV_PATH_3
};
#define NUM_RF_MEAS_MODES 6



// TODO Find these elsewhere or move to common header file, talk to Niraj
enum HB_FILTER
{
    // these match cal keys in functional spec
    HB_FILTER_BP_300MHZ = 1,
    HB_FILTER_BP_150MHZ,
    HB_FILTER_BYPASS,
    HB_FILTER_NUM
};

enum HB_CONVERTER
{
    // these match cal keys in functional spec
    HB_CONVERTER_400MHZ = 1,
    HB_CONVERTER_250MHZ,
    HB_CONVERTER_NUM
};

#define AWGHSB_TYPE 1
#define AWGKS_TYPE  2

enum RFMUX_DIAG_TYPE
{
    RFMUX_DIAG_TYPE_CAL,
    RFMUX_DIAG_TYPE_CHECK,
    RFMUX_DIAG_TYPE_VERIFY,
    RFMUX_DIAG_TYPE_DEV,
    RFMUX_DIAG_TYPE_NUM
};

// Dlin limit enums
enum RF_SCALAR_SOURCE_VERIFY_MODE
{
    RF_SCALAR_SOURCE_VERIFY_MODE_CW,
    RF_SCALAR_SOURCE_VERIFY_MODE_2TONE,
    RF_SCALAR_SOURCE_VERIFY_MODE_CW_SPLIT,
    RF_SCALAR_SOURCE_VERIFY_MODE_2TONE_SPLIT,
    RF_SCALAR_SOURCE_VERIFY_MODE_LAST
};
enum RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE
{
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_100M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_100M_300M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_300M_600M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_600M_1G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8500M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE_LAST
};
enum RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE
{
    RF_SCALAR_SOURCE_VERIFY_LEVEL_10_7,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_7_4,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_4_0,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_0_M10,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M10_M20,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M20_M40,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M40_M60,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M60_M80,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M80_M100,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_M100,
    RF_SCALAR_SOURCE_VERIFY_LEVEL_RANGE_LAST
};
enum RF_SCALAR_SOURCE_Dlin_FREQUENCY_RANGE
{
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_10M_300M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_300M_600M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_600M_1000M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_1000M_3000M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_3000M_4200M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_4200M_5500M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_5500M_6000M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_6000M_8500M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_8500M_10000M,
    RF_SCALAR_SOURCE_Dlin_FREQUENCY_RANGE_LAST
};
enum RF_SCALAR_SOURCE_Dlin_LEVEL_RANGE
{
    RF_SCALAR_SOURCE_Dlin_LEVEL_10_7,
    RF_SCALAR_SOURCE_Dlin_LEVEL_7_4,
    RF_SCALAR_SOURCE_Dlin_LEVEL_4_0,
    RF_SCALAR_SOURCE_Dlin_LEVEL_0_M11,
    RF_SCALAR_SOURCE_Dlin_LEVEL_RANGE_LAST
};


class RFMUXBase : public DCVBase  // : UDS::UDSTask
{
public:
    RFMUXBase();
    ~RFMUXBase();
    
    static BoolS PostProcessCalFactors;             // pyoon

// These may not be being used right now, but should be as done in RF32 to reduce the Verify Time...DLIA 3/30/20
//#ifdef UNUSED_CODE
    // Diagnostic Frequency Functionality
    // Return a list of frequencies for the associated rfSetupModeString found in the specified DiagFreqFilename.
    //    If DiagFreqFilename==NULL the default Diagnostic Frequency list will be used from "<CUSTOMER_DIR>/unison/dcv/tasks/reddragon/REDDRAGONCalibration_RFCALCFG.csv".
    // Note: the Pin column in DiagFreqFilename is ignored.
    // The list will contain either above6GHz or below6Ghz frequencies but not both depending on the "above6GHz" argument.
    static doubleSet GetDiagnoticFrequencyList(const char *DiagFreqFilename, const char *rfSetupModeString);
    // Return true if the freq is in the diagFreqSet
    static bool IsDiagnosticFrequency(double freq, doubleSet/*list<double>*/& diagFreqSet);
//#endif //UNUSED_CODE

    //returns if Brick is selected in SMC+
    static bool isBrickSelected(int brickNum);
    static bool isPortSelected(int port);
    static BoolS RfmuxTrace;                         // assigned by REDDRAGONSetupTask using it's RfmuxTrace Characterization Parameter (for verbose task tracing purposes) used in DCV_TASK_TRACE macro and REDDRAGON_TRACE macro

    // Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
    static PinM GetGabPin(IntS port);

    typedef std::vector<int> FilterComboList; // List of Filter Combos to be calibrated  

    //used to differentiate settings used depending on what type of digitizer is in the system (WDSP vs DigHB)
    struct DigParams 
    {
       StringS hwTypeName;
       
       //supported filter combos
       FilterComboList const &calibratedFilterCombos;
       
       //dig settings to be used at certain DCV tasks
       REDDRAGON::FCDigSettings const (&srcRef_DigSettings)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];
       REDDRAGON::FCDigSettings const (&awgMod_DigSettings)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];
       REDDRAGON::FCDigSettings const (&srcVrf_DigSettings)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];
       
       REDDRAGON::FCDigSettings const (&SourceCalDeltaGain)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];
       REDDRAGON::FCDigSettings const (&SourceCalDeltaDigPot)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];

       
       //rules to determine what FC to use
       REDDRAGON::FCParams const (&paramsToDetermineFC)[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS];
    };
    static DigParams digParams[];

    //return DigParams containing many setups and rules to pick FC, dependent on type of digitizer used
    static DigParams const &GetAllDigParams ();
    
    //make sure Base RF System Calfile exists / is recent TODO: Not used for now, perhaps need similar code for driver?
    static int CheckBaseCalfile(RFMUX_DIAG_TYPE type);

    //Check the Brick serial numbers against the calfile numbers and update them
    void CheckCalfileSNs();
    void UpdateCalfileSNs();

    struct plotStruct
    {
        StringS   name;
        StringS   xLabel;
        StringS   yLabel;
        StringS   plotLimitString; 
    };
    plotStruct plotInfo;

    struct Limit_struct {
      FloatS dlogConditionS;
      FloatS dlogTargetS;
      FloatS dlogLoLimS;
      FloatS dlogHiLimS;
    };
    Limit_struct GetLimits(const StringS& limitName);


protected:

    static RFFunctions::RFDIAGDigitizer *pDigitizer;       // Digitixer Class
    static RFFunctions::CSVFile *pcsvFile;         // CSVFile Class
    DCV::UnisonDlog *pDatalogger;
    StringS RFMUXDiagName;                           // assigned in the constructor and used by all tasks to inform the datalogger of the DiagName.
    static StringS UserCalModeString;                      // assigned in ConfigureCalObject() based on forceFullCal OpVar, FULL or SMART
    static RFCalibrationScopeS UserCalMode;                // assigned in ConfigureCalObject() based on forceFullCal OpVar
    static StringS EngineeringCalModeString;               // assigned in ConfigureCalObject() based on Sequential Characterization Parameter, SERIAL or PARALLEL
    static RFEngineeringCalibrationModeS EngineeringCalMode; // assigned in ConfigureCalObject() based on Sequential Characterization Parameter
    static RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup
    static BoolS UseServiceFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    static BoolS UseDefaultFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    static BoolS UseIncrementalFFF;                        // assigned by Opvar or InstrumentSpecificGlobalVariable
    static BoolS LastDefaultFFF;
    static BoolS LastServiceFFF;
    
    static BoolS IsDIGHB;                           // assigned in X_Series_Inventory(), initialized false in constructor
    static BoolS IsTesterSimulated;
    static BoolS IsDMDx;

    StringS OpVarName;                              // used multiple times when getting OpVar values
    static BoolS IgnoreHSBCalibrationState;         // assigned by REDDRAGONSetupTask using it's IgnoreHSBCalibrationState Characterization Parameter (to determine behavior when one or more HSB's sre uncalibrated)
//    static BoolS RfmuxTrace;                         // assigned by REDDRAGONSetupTask using it's RfmuxTrace Characterization Parameter (for verbose task tracing purposes) used in DCV_TASK_TRACE macro and REDDRAGON_TRACE macro
    static BoolS useAlb;                         // assigned by REDDRAGONSetupTask using it's RfmuxTrace Characterization Parameter (for verbose task tracing purposes) used in DCV_TASK_TRACE macro and REDDRAGON_TRACE macro
    static BoolS RFDumpTrace;                       // assigned by REDDRAGONSetupTask using it's RFDumpTrace Characterization Parameter (for verbose RF Dump and Debug tracing purposes)
    static BoolS TimeTrace;                         // assinged by REDDRAGONSetupTask using its TimeTrace Characterization Parameter( for verbose time tracing purposes)
    static FloatS DebugReadDelay;
    static FloatS SrcRefDigSettleDelay;                 // for Source Ref Measurements
    static BoolS ForceExternalSourceCal;            // assigned by REDDRAGONSetupTask using it's ForceExternalSourceCal Characterization Parameter (for forcing the Vaunix cal to run for every task that uses the Vaunix)
    static BoolS PlotExternalSourceCalFactors;      // assigned by REDDRAGONSetupTask using it's PlotExternalSourceCalFactors Characterization Parameter (for plotting Vaunix Calfactors)
    

    static BoolS TaskSetupPassed;                   // assigned by REDDRAGONSetupTask TRUE by default - TRUE = Task Setup passed.
    static BoolS ContinueOnCheckSetupFail;          // assigned by REDDRAGONSetupTask - TRUE = Continue Checker Tests on REDDRAGONCheckSetup fail.
    static BoolS UniqueTestIDPerPort;               // assigned by REDDRAGONSetupTask - enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined.(csh use setenv, ksh use set of typeset. Undefine in csh using	unsetenv	or	in	ksh	unset.)
    static BoolS FactoryMode;                       // assigned in GetGlobalOptions()
    static BoolS ExpandedDatalog;                   // assigned in GetGlobalOptions()
    static BoolS ResumeCal;                         // assigned in GetGlobalOptions()
    static BoolS ForceFullCal;                      // assigned in GetGlobalOptions()
    static BoolS DoSerialMeasure;                   // assigned in the <Diag>SetupTask by DoSerialMeasure Characterization Parameter
    static BoolS AlwaysSaveCalFile;                 // assigned in the CalSetupTask by AlwaysSaveCalFile Characterization Parameter
    static BoolS Enable_HIGH_SNR;                   // assigned in the VerifySetuptask by Enable_HIGH_SNR Characterization Parameter

    static RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj;            // assigned in constructor. REDDRAGON calibration object: obtained from RFDIAG.GetCalObject("RED_DRAGON").
    static BoolS DoGroupSerialMeasure;              // assigned in the REDDRAGONSetupTask to it's DoGroupSerialMeasure characterization parameter and used by each task to override it's own DoSerialMeasure characterization parameter
    static RFAutoCalStatusS AutoCalLbStatus;        // Return value from RF.OpenAutoCalLoadBoard(). Assigned in the REDDRAGONSetupTask or other tasks. Closed in REDDRAGONCleanupTask.
    static BoolS CalObjStatus;                      // Return value from ConfigureCalObj()...true means the CalObject is happy.

    static StringS TesterNameString;                // assigned in the <Diag>SetupTask and available to all diags - example "rxrack3".
    static StringS Brick1SnRevString;               // assigned in the <Diag>SetupTask and available to all diags - example "12345678_AB".
    static StringS Brick2SnRevString;               // assigned in the <Diag>SetupTask and available to all diags - example "12345679_AB".
    static StringS SystemIdentificationString;      // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SystemIdentificationStringNS;    // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".
    static StringS AutocalPN;                       // stores Part Number of Autocal being used
    static StringS AutocalSN;                       // stores Serial Number of Autocal being used

    static StringS TaskGroupStartTimeString;        // assigned in the <Diag>SetupTask and available to all diags - Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock.

    // System Identification Strings with Current Date & Time suffix
    static StringS SystemIdentificationWithTaskGroupStartTimeString;  // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SystemIdentificationWithTaskGroupStartTimeStringNS;  // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".

    static FloatS ALBNoiseOnOffDelay;
    static FloatS REDDRAGON_StartMeasureWait;

    // Delay variables
    static FloatS InitializeDelay;
    static FloatS ALBConnectDelay;
    static FloatS AdjPortDelay;
    static FloatS SourceDelay;
    static FloatS ReflectDelay;
    static FloatS DigitizerDelay;
    static FloatS FilterDelay;
    static FloatS NoiseDelay;
    static FloatS DetectorDelay;
    static FloatS FrequencyDelay;
    static FloatS DSADelay;
    static FloatS DigiPotDelay;
    static FloatS ExtSourceDelay;
    static FloatS ExtFrequencyDelay;
    static FloatS ExtMeterDelay;
    static FloatS AwgDelay;

    static FloatS maxGeneratorLevel;
    static FloatS minGeneratorLevel;
    static FloatS offGeneratorFrequency;
    static FloatS offLOFrequency;
    static FloatS minLOLevel;

    static FloatS parkVaunixFreq;
    static FloatS parkVaunixLevel;


    // Test variables
    static FloatS MaxSourceLevel;                   // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
    static FloatS MeasureLevelBelowMax;             // dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
    static FloatS IFReferenceRFDiagnosticFrequency; // RF frequency used to test IF and IFFreq
    static FloatS IFReferenceRFDiagnosticFrequencyFC10; // RF frequency used to test IF and IFFre
    static FloatS IFReferenceRFDiagnosticFrequencyFC13; // RF frequency used to test IF and IFFreq
    static FloatS IFReferenceRFDiagnosticFrequencyFC17; // RF frequency used to test IF and IFFreq

    static ArrayOfFloatS2D ScalarSourceVerifyTolerance;
    static FloatS2D ScalarMeasureTolerance;
    static FloatS2D ScalarSourceDlinStep;

    static BoolS EnableWriteTmpPlotFiles;

//Noise parameters
    static RF_FILTER_TYPE NoiseFilterType;
    static FloatS NoiseFiltervalue;
    static FloatS NoiseDiplexerValue;
    static FloatS NoiseDigHsbFilter;
    static FloatS NoiseSampleRate;
    static IntS   NoiseNumsamples;
    static FloatS NoiseLOoffset;
    static FloatS NoiseStartFreq;
    static FloatS NoiseStopFreq;

    static IntS NoiseStartBin;
    static IntS NoiseStopBin;
    static IntS NoiseLObin;
    static FloatS NoiseMeasureTime;

    static FloatM1D receiveDSAValue;       //IF DSA value
    static FloatS NoiseIFdsaValue;
    static BoolS NoiseGain1;
    static BoolS NoiseGain2;
    static BoolS LOLowFrequencyAmp;



    BoolS GetResumeCal();           // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetForceFullCal();        // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetExpandedDatalog();     // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseServiceFFF();       // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseDefaultFFF();       // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseIncrementalFFF();   // get SMC+ Instrument specific Variable or Optool OpVar

    // Get slot BitMask for requested instrument. If no slots exist, an empty Bitmask is returned.
    LTXC::Cosmos::BitMask const &GetDigSlots(StringS const &hwType);

    //get list of calibrated filter combos for digitizer type used (from DigParams)
    FilterComboList const &GetCalibratedFilterCombos();
    
    //Used by Measure Tasks to get Dig Settings setup for a specific combo
    REDDRAGON::FCDigSettings const &GetFilterComboSetups(int filterComboIndex);

    void GetGlobalOptions();        // Encapsulates getting all of the global option ( FactoryMode, ResumeCal, ForceFullCal, ExpandedDatalog )

    void TaskGroupSetup(RFMUX_DIAG_TYPE diagType);                   // Hardware setup
    void TaskGroupCleanup(bool is_reset, RFMUX_DIAG_TYPE diagType); // Cleanup hardware setup
    void TaskGroupHardwareChecks(RFMUX_DIAG_TYPE diagType);          // Check the hardware i set up properly
    bool CheckAutoLB10MHzCable();
    FloatS GetMeasure_dbM(PinM pinMsr, FloatS digSampleRate, UnsignedS numOfsamples, UnsignedS sampleBin); //set up digitizer, Start and return bin value in dbM
    BoolS CheckTempMonitors();       // Check the distribution module monitors and datalog. Used by TaskSetup in REDDRAGONCalSetup and REDDRAGONVerifySetup
    BoolS CheckSGSKernalVersion(PinM rfPin);   // Check the Version as read when doing inventory in task setup is correct.

    time_t TaskStartTime, TaskEndTime;
    void StartTaskTimeTrace();
    void EndTaskTimeTrace();

    BoolS SWGsAreCalibrated;

    static BoolS SWGsAreInstalled;
    static float SGSKernalVersion;

#define REF_NUM_PORTS 64	 // port1..32
#define REF_NUM_FREQS 10001   // 0..10GHz
#define REF_NUM_LEVELS 8 //124   // +23..-100dBm
    void ClearScaSrcRefTable();
    void ClearScaSrcRefTableNew();
    void SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval); // srcPortNum=1..32=GetChanFromPinM( PinM ),  mHzNum=(unsigned int)(freq/1.0e6),  levelNum=(int)(levelDBm/1.0)
    void SetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, FloatM1D refvalues);
    double GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum);
    FloatM1D GetScaSrcRefTableNew(unsigned int srcPortNum, unsigned int mHzNum, int levelNum);
    void DumpScaSrcRefTable();
    void DumpScaSrcRefTable(StringS& fileName);
    void CalibrateRx_SourceLevels(int fCNum, BoolS FastCal = false);
    FloatM1D CheckPowerSensorNoiseFloor(double level, double freq);
    
    enum REF_ARRAY_INDEX
    {   
        GAIN_INDEX = 0,
        ACTUAL_SRC_INDEX = 0,
        LEVEL_INDEX = 1,
        PATH_INDEX =2,
        DSA_INDEX =3,
        REF_ARRAY_SIZE = 4
    };

    enum RF_SRC_REF_MODE
    {
        RF_SRC_REF_MODE_SCA_CAL,
        RF_SRC_REF_MODE_INC_CAL,
        RF_SRC_REF_MODE_REF_CAL,
        RF_SRC_REF_MODE_SCA_VRF,
        RF_SRC_REF_MODE_INC_VRF,
        RF_SRC_REF_MODE_REF_VRF
    };

    // Measure the ScaSrcRefTable values for RF Measure Cal and Verity purposes.
    // Use GetScaSrcRefTable() afterwards to get the RefLevels.
    // RefLevels are calibrated to the Powersensor.
    void MeasureSrcRefLevels( FloatS& msrLevelBelowMax, int fcNum, double lockLevel = 0.0, double lockFreq = 10.0e6, bool useDigCorrection = true, int SelectedFreq = 0, bool doIFRefRFDiagFreqOnly = false, BoolS FastCal = false);
    FloatM1D SrcRefLockLevelM1D;    // Resize( numSrcPorts, lockLevel );  Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatM1D SrcRefLockFreqM1D;     // Resize( numSrcPorts, lockFreq );   Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatS2D MsrRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    //FloatS2D MaxMsrRefLevelsS2D;    // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D NomMsrRefLevelsS2D;    // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D SrcRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used

    // Stores Vaunix source calfactors
    // VaunixSrcMap[frequency][measuredLevel][programmedLevel]
    typedef std::map<double, std::map<double,double>> VaunixSrcMap;
    static VaunixSrcMap VaunixLevelTable;
    static FloatS1D VaunixCalibratedLevels;

    static BoolS isValidVaunixCaldata; // External Source (Vaunix) cal has been run
    
    // Should be called in every test that requires the external source (Vaunix). The cal data will be stored in a
    // software cache (and the calfile) after the first run (or if forceCal is true). All subsequent runs in the same
    // session will not re-run the cal if calid cal data has been stored. This
    // method can be called with no paramters for default settings
    // Arguments:
    //         forceCal: Force the cal to be executed even if valid cal already exists (Input)
    //         startLevel: Level to start level sweep at in dBm (Input)
    //         stopLevel:  Level to stop level sweep at in dBm (Input)
    //         stepLevel:  Level step size in dBm (Input)
    //         numOfPowerSensorAverages: Number of averages for power sensor reading (Input)
    //         plotCalFactors: Enable plot of calfactors (Input)
    void Get_6GhzTo8GhzSourceFactors(bool forceCal=false, double startLevel=-30,  double stopLevel=10,  double stepLevel=1, unsigned numOfPowerSensorAverages=1, bool plotCalFactors=false);
    
    // Arguments:
    //         desiredLevel: Expected level at output (Input)
    //         freq: RF Frequency being programmed (Input)
    //         calibratedLevel: Level to program to RF.SetAutoCalLoadBoardExternalSource() (Output)
    //         calFactor: calibratedLevel may not exactly be the desiredLevel. This is the calFactor 
    //                    that needs to be applied to the measure to offset this error.
    //                    It is desiredLevel - actualLevel. (Output)
    // Return:
    //         bool - true is valid calfactor found, false if no calfactors found at requested frequecny
    //bool GetVaunixCalFactor(double desiredLevel, double freq, double& calibratedLevel, double& calFactor);

    // SetDigProperties: 
    //     This function is used to set digitizer properties based on frequency.
    // Input Arugments: 
    //     pDigitizer: Digitizer to be set and used (Input)
    //     freq: Frequency being used in the loop (Input)
    //     msrPorts: Current measure port in port list (Input)
    void SetDigProperties(RFFunctions::RFDIAGDigitizer*& pDigitizer, PinML msrPorts, int fcNum, int ddcBin = 0);
     
    // Updatefiltercombo: 
    //   Update selected filter combo and digsettings based on frequency.
    // Input Argument:  
    //   srcfreq: current source frequency from frequency list.
    void Updatefiltercombo_Mod(FloatS srcfreq);

    ////////////////////////////////////
    // common methods - REDDRAGON Specific //
    ////////////////////////////////////

    void ResetMuxesAndPorts();      // Encapsulates number of driver calls to insure that the muxes and ports don't interact between settings

    // Encapsulates the code needed to configure the CalObject
    // Uses current values of properties ForceFullCal and ResumeCal from Global Options .
    // Uses current value of property DoSerialMeasure set from the tasks Characterization Parameters.
    bool ConfigureCalObject(RFMUX_DIAG_TYPE diagType);


    //-------------------------------------------------------------------------------------------------
    FloatS GetMsrPathNomGain( RF_RCV_PATH rcvPath,RF_PORT_DISCRIMINATOR discriminator, FloatS freqS, int fcNum = 0);

    //-------------------------------------------------------------------------------------------------
    FloatS GetMsrPathNomLevelIn( RF_RCV_PATH rcvPath, FloatS freqS, RFPrecisionS precision = RF_HIGH_PRECISION, int fcNum = 0);



    ///////////////////////////////////////////////////////
    // common methods - TODO: consider moving to DCVBase //
    ///////////////////////////////////////////////////////
    //
#ifdef UNUSED_CODE
    bool NoisePowerCalc(FloatS1D TimeDomainData, StringS PlotTitle, FloatS& NoisePower, FloatS1D& NoisePowerSpursRemoved, UnsignedS numaverages);


    bool RFAutoLBCalFolderExists();
#endif //UNUSED_CODE  
    ////////////////////////////////////////
    // Digital Down Conversion Functionality
    ////////////////////////////////////////
    //
    // The following methods are used setup and use the Digitizer's Digital Down Conversion capabilities.
    // The intention is to reduce the total time to make a sequence of digitizer measurements that are performed in a loop.
    // The triggered readings are stored in the digitizers until the loop is complete.
    // After the loop is complete the digitizers readings are retreived and converted into an array of parallel readings that would be equivalent to an array of individually digitizers measurements.
    //
    // Setup for DownConversion using the designated Sync Table references ( when done call DownConvert_Disconnect() )
    bool DownConvert_Connect(PinML& trigOutPins);

    // Setup DownConversion parameters prior to the frequency loop
    bool DownConvert_SetupForLooping(RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize = 32, BoolS syncDDC = true, BoolS utpSync = true, BoolS	isSwept = false, int comboIndex = 7);
//#ifdef UNUSED_CODE
    // Execute DownConversion Trigger numLoops times in the loop
    bool DownConvert_ScalarTrigger(FloatS& level, FloatS& levelSettleTime, FloatS& frequency,
                                   const RFRcvPathS& rfPath = RF_RCV_PATH_UNKNOWN);    // Use this if source level or frequency  or measure path changes. Call SetMeasureUser internally


    // Execute DownConversion Tigger in two parts
    bool DownConvert_ScalarLevelFreq(FloatS& msrLevel, FloatS& frequency);                        // Use this if to set the level and frequency before triggering
    bool DownConvert_ScalarTrigger(FloatS& levelSettleTime);                                      // Use this if level and frequency are the same. Settling delay and Trigger only

    // Get DownConversion reading and process it into an array of parallel Readings after the Loop
    bool DownConvert_ScalarGetReadingsArray(ArrayOfFloatM1D& digitizerReadingsArray);
//#endif //UNUSED_CODE  
    // Cleanup after DownConversion
    bool DownConvert_Disconnect();

    // Down Converter Parameters shared between methods
    PinML DownConvertTrigOutPins;
    PinML DownConvertDigitizerPins;
    StringS DownConvertSyncTableName;
    StringS DownConvertSyncRef;
    RF_RCV_PATH DownConvertMsrPath;
    PinML DownConvertMsrPorts;
    FloatS DownConvertMsrLevel;
    FloatS DownConvertFreq;
    FloatS DownConvertLOOffset;
    FloatS DownConvertIfFreq;
    FloatS DownConvertSampleFreq;
    UnsignedS DownConvertCapturesPerLoop;
    UnsignedS DownConvertNumLoops;
    UnsignedS DownConvertNumUtps;
    RF_RCV_PATH DownConvertPath;
    FloatS DownConvertCaptureTime;
    FloatS DownConvertUtpTime;
    UnsignedS DownConvertNumMsrPorts;
    UnsignedS DownConvertNumCaptures;
    UnsignedS DownConvertDigM;
    UnsignedS DownConvertDigN;


    static UnsignedS Override_DownConvertCaptureSize;
    static FloatS Override_DownConvertIfFreq;
    static FloatS Override_DownConvertSampleFreq;
    static UnsignedS Override_DownConvertNumUtps;
    static UnsignedS Override_DownConvertCapturesPerLoop;
    static FloatS Override_DownConvertLevelSettleTime;
    static BoolS DownConvertEnabled;

    static StringS WdspHwType;
    static StringS DigHBHwType;
    
    // Discriminator Cross Over Frequency Methods used in Measure RF Path and RF DSA Cal
    // Causes the Frequency loop to Cal the cross over frequency with both discriminators
    bool                  UseCrossOverDiscriminator;
    RF_PORT_DISCRIMINATOR CrossOverDiscriminator;
    void                  DiscrCrossOver_PreFreqLoop();
    RF_PORT_DISCRIMINATOR DiscrCrossOver_StartFreqLoop(FloatS freqS);
    void                  DiscrCrossOver_AfterPrepare( PinML msrPorts);
    void                  DiscrCrossOver_EndFreqLoop( int *pfreqLoopIndex);
    FloatS1D GetDiscCalFrequencies(RF_PORT_DISCRIMINATOR discriminator,FloatS1D freqs, bool isVaunix);

    // Plots an Array in a persistent window.
    // If there are empty rows they will be removed so that points will be connected by lines
    void PlotFloatS2DArray(
       const UTL::FloatS2D& inArray,           // S2D inArray[width][length]
       const UTL::IntS width,              // dim1, Columns, 1 xaxis + N yaxis + 2 limits
       const UTL::IntS length,                 // dim2, Rows, length of inArray
       const UTL::FloatS emptyVal,         // initial value to be used to identify empty rows
       const UTL::StringS plotFileName,        // plotFileName
       const UTL::StringS plotTitle,           // plotTitle
       const UTL::StringS plotXLabel,      // XLabel
       const UTL::StringS plotYLabel,      // YLabel
       const UTL::StringS plotDescription, // Series 0 description
       const UTL::StringS plotSeriesPrefix,    // SeriesPrefix
       const UTL::BoolS plotShowGrid,      // Show Grid
       const UTL::IntS plotLinesPointsStyle,   // LinesPointsStyle
       const UTL::StringS1D& plotSeriesSuffixArray = UTL::UTL_VOID,
       const UTL::BoolS enablePlot = true
       );


    // Calculates Statistics on an Array and displays in the dataviewer for debug purposes.
    // If there are empty rows they will be removed so that they will not be counted
    void StatisticsOfFloatS2DArray(
       const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
       const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
       const UTL::IntS length,                // dim2, Rows, length of inArray
       const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
       );

    void X_Series_Inventory();
    
    // datalogs the inventory information presented from X_Series_Inventory(). used in SetUp tasks.
    void dlog_inventory();

    bool GetBrickAndModule(PinML msrPort, RF_BRICK& brick, RF_MODULE& module);

    FloatS GetDiplexerFrequency(RF_PORT_DIPLEXER diplexer);
    RF_PORT_DISCRIMINATOR GetDiscriminator(FloatS freq);
    void GetPortFilterValues(RF_PORT_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq);
    void GetMSBFilterValues(RF_MSB_FILTER filter, RF_FILTER_TYPE& filterType, FloatS& filterFreq);

    FloatM1D GetAutoCalLbS12Mag(const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies);




    void ReadTimeAndFreqDomainAndPlot(bool enable, const PinML& msrPorts, StringS& conditionsString);





#ifdef UNUSED_CODE
    FloatS ReadDetector(const PinML& msrPorts, const int detAvgNum, double detSettleDelay = 0.0);
#endif //UNUSED_CODE  
    double CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double level1, double level2, double level3, bool enablePlot);

    float RFMUXSourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, bool splitMode);
    float REDDRAGONSourceDlinGetTolerance(float frequency, float level);
    int ScalarVerifyGetLevelRange(double frequency, double level);
    const char* ScalarVerifyGetLevelRangeName(double frequency, double level);
    double ScalarVerifyGetFreqBand(double frequency, bool isSrc);
    RFMUXBase::Limit_struct ScalarVerifyGetTolerance(double Frequency, double level);
    void ScalarVerifyGetFreqErrLimitLines(Plottable::AdditionalTraces& traces, double maxLevel, double minLevel, double maxFreq, double minFreq, bool isSrc, double LimitScale, bool portExpSplit = false);
    void ScalarVerifyGetLinearityErrLimitLines(Plottable::AdditionalTraces& traces, double maxLevel, double minLevel, double maxFreq, double minFreq, bool isSrc, double LimitScale);
    float GetTolerance(const StringS& limitName);

    int CalculateBin(int	NumSamples, // (in)    number of samples
                     double Fs,         // (in)    sampling frequency
                     double Ftone);     // (in)    desired tone frequency

    void FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq);

    void ForceTrigger(PinML msrPins);

    void DoDebugReadDelay();

    void DlogGeneratorInfo();


struct structCalParameters
{
   BoolS plotEnable;
   BoolS plotResultsBool;

   FloatS awgTone;

   PinM srcPin;
   PinM msrPin;
   RFSrcPathS sourcePath;
   RFRcvPathS msrPath;

   IntS iffPath;

   UnsignedS generatorOption;


   FloatS bandwidth;
   FloatS freqStepSize;

   FloatS sourceLevel;
   FloatS srcFreq;
   FloatS msrLevel;
   FloatS msrFreq;

   FloatS awgSampleRate;
   IntS   awgNumSamples;
   FloatS awgFilter;
   int awgType;   //1 = AWGHSB. 2 = External AWG

   FloatS loOffset;
   StringS diplexerS;
   RFPortDiplexerS diplexer;
   FloatS diplexerFreq;

   RF_PORT_FILTER portFilter;
   StringS portFilterTypeS;
   RF_FILTER_TYPE portFilterType;
   FloatS portFilterFreq;
   FloatS ifDSA;

   RF_MSB_FILTER msbFilter;
   RF_FILTER_TYPE msbFilterType;
   FloatS msbFilterFreq;
   FloatS msbDSA;

   FloatS      digSampleRate;
   UnsignedS   digNumSamples;
   UnsignedS   digNumAverages;
   UnsignedS   digDecimationRatio;

   StringS hbFilterTypeS;
   HB_FILTER hbFilter;
   DSP_FILTER_TYPE hbFilterType;
   FloatS hbFilterFreq; 


   HB_CONVERTER hbConverter;
   FloatS refIFFreq;

};
structCalParameters calParameters;



FloatS1D freqList;


void DumpIFFCalParm(structCalParameters IFFCalParm);

//void GetModFilterType();
void DumpModCalParameters();

void SetParametersIFFPath(int iffPath);
FloatS1D GetFreqListIFFPath(int iffPath);



void GetSrcMsrParameters( FloatS freqS);
void plotResults(plotStruct plotInfo, FloatS2D plotArray, StringS1D plotLables);
FloatS1D CharacteriseIFFPaths(structCalParameters calParameters, FloatS1D freqList);
BoolS  CheckOverRange(PinM msrPort);
BoolS  CheckOverRange(PinML msrPort);

 struct NoiseMsrStruct
{
  BoolS bSourceCal;
   BoolS hotNoise;
   FloatS dutDSA;


   PinML msrPin;
   PinML srcPin;

   //SetMeasureUser
   FloatM LoOffset;
   RFRcvPathS receivePath;
   FloatM receiveLevel;
   FloatM frequency;
 
   FloatM diplexerFreq;
   RFFilterTypeS msrFilterType;
   FloatM msrFilter;

   IntS DecRatio; 
   FloatS RBW;
   IntS sampleOffset;   //TODO this is used in DDC to avoid corrupted first few samples remover when driver or FPGA fixed 
   UnsignedS digNumSamples;
   FloatS digSampleRate;
   DSP_FILTER_TYPE  digFilter;
   FloatS digFilterFreq;
   UnsignedS numofAverages;

   



};
 NoiseMsrStruct msrNoiseParams;





    //FloatS MeasureNoise(NoiseMsrStruct msrNoiseParams);
    //FloatS MeasureNoiseDDC(NoiseMsrStruct msrNoiseParams);
    //FloatS MeasureNoiseAPI(NoiseMsrStruct msrNoiseParams);
    //FloatS MeasureNoiseTerm(NoiseMsrStruct msrNoiseParams);

    
    // These routines are used for the sweptS 1-port and 2-port cal
#ifdef UNUSED_CODE
    void SetupAndStartSWG(PinML rfPins, const StringS& Wave);
    void SetTuningWords(const UnsignedS& freqStep, const PinML& awgPins, const PinML& digPins);
#endif //UNUSED_CODE    
    PinM GetFirstPinForBrick(int brickNum);
    PinM GetFirstPinForRDBrick(int brickNum);

    PinML GetCheckerPinList();
    PinML GetCheckerBuddyPinList();

    double GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector = false);
#ifdef UNUSED_CODE
    void SetupAndStartSWGForVector(PinML rfPins, const StringS& Wave);
#endif //UNUSED_CODE

    // Common typedefs in REDDRAGON Vector cal/verify
    typedef std::vector<ArrayOfFloatS1D> Array2DOfFloatS1D;
    typedef std::vector<std::vector<ArrayOfFloatS1D> > Array3DOfFloatS1D;
    typedef std::vector<std::vector<ArrayOfFloatS2D> > Array3DOfFloatS2D;
    typedef std::vector<std::vector<ArrayOfBoolS> > Array3DOfBoolS;
    
    const UnsignedS MAX_NUM_DIG_OPTIONS = 1;
    const UnsignedS MAX_NUM_MUX_MODULES = 3;
    const UnsignedS MAX_NUM_PORT_MODULES = 4;

 
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalGain(
                               UnsignedS           selectedRFMUXpath,  // 1..2: 1=mux 2=split
                               UnsignedS           selectedPath,       // In CalMode: 0=all 1..4 = RF_SRC_PATH_1..4 , ignored in VrfMode 
                               FloatS              levelBelowNomCal,   // move all CalVrf Levels down by this amount
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               UnsignedS           selectedToneMode,   // 1=RF_SOURCE_CW, 2=RF_SOURCE_2TONE needed for DefineSetup and GetPortList
                               FloatS              meterDelay,         // Before Measurement
                               UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector 
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               FloatS              selectedFreq,       // 0=All from FFF
                               FloatS              nomTolS  ,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
                               BoolS               expandDlog,         // Expand the data log
                               BoolS               enablePlot,          // True=Plot All levels or selected level
                               BoolS               doDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False)             
                               );
    

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaGainLoopDSAs(
                               BoolS               enabMDsaIn,         // enable RF_MUXMOD_DSA_IN cal
                               BoolS               enabRFMUXdsa,       // enable RF_PORTEXP_DSA cal
                               BoolS               enabPDsaIn,         // enable RF_PORTMOD_DSA_IN cal
                               BoolS               enabPDsaOut,        // enable RF_PORTMOD_DSA_OUT cal
                               UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               UnsignedS           selectedRFMUXpath,  // 1..2 : 1=mux 2=split
//                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               FloatS              settlingTime,       // Delay between DSA code changes
                               FloatS              selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot,         // True=Plot
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False) 
                            );

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS2D SourceMeasureGainLoopDSAs(
                                    PinML        srcPins,  // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                    PinML        msrPins,
                                    RFToneS      rfTone,   // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                    RFSrcPathS   srcPath,  // RF_SRC_PATH_1..19
                                    FloatS       srcLevel, // dBm: Source Output Level
                                    FloatS       srcFreq,  // Hertz
                                    FloatS       srcDelay,  // Before Measurement
                                    RFFunctions::RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                    UnsignedS    avgNum,    // Number of Digitizer or Detector readings averaged
                                    RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
                                    FloatS       expGain,   // Nominal or measured Gain Frequency at another level
                                    FloatS       settlingTime,
                                    IntS         dsa,
                                    FloatS       digFs, 
                                    UnsignedS    deciRatio,
                                    UnsignedS    deciNs,
                                    UnsignedS    powAvg,
                                    FloatS msrLevel, 
                                    FloatS DUTDSAAtten, 
                                    FloatS IFDSAAtten,
                                    FloatS VecDSAAtten, 
                                    FloatS loOffset,
                                    RFFilterTypeS filterType,
                                    FloatS ifFltF,
                                    FloatS diplxF,
                                    UnsignedS digNs,
                                    FloatS digFltF,
                                    IntS        genOpt = UTL_VOID,
                                    BoolS       doDDC = false,
                                    BoolS       msrDSAcal  = false //false = srcDSA cal, true = msrDSA cal
                                    );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void MeasureCalDeltaGainLoopDSAs(
                               UnsignedS           lsbBit,             // 0=2^0=1, 1=2^1=2 all DSA codes calibrated but bit 0 is disabled
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType,          // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               FloatS              settlingTime,       // Delay between DSA code changes
                               FloatS              selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot,         // True=Plot
                               BoolS               doDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False) 
                            );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    void SourceCalDeltaDigPot(
                               UnsignedS           startDigPotCode,       
                               UnsignedS           endDigPotCode,       
                               UnsignedS           refDigPotCode,       
                               UnsignedS           genOpt,             // In CalMode: 1 to Number of generator options, ignored in VrfMode
                               RFSrcPathS          srcPath,            // In CalMode: RF_SRC_PATH_1..19 , ignored in VrfMode
                               UnsignedS           selectedToneMode,   // 1=CW 1Tone or 2=2TONE
                               UnsignedS           selectedLevel,      // Source Level Number to perform DeltaPA
                               FloatS              levelBelowNom,      // test level below genLevel
                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
                               BoolS               adjActive,          // True=Active False=Disabled
                               FloatS              meterDelay,         // Before Measurement
                               RFFunctions::RFFunctionsMeterS   meterType, // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
                               UnsignedS           selectedFreq,       // 0=Default=F1 else Fnum, from FFF
                               FloatS              nomTol,             // Test Tolerance: Hilim = code * 0.25 + Tol, LoLim = code * 0.25 - Tol
                               BoolS               enablePlot,         // True=Plot
                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False) 

                              );

//    //-------------------------------------------------------------------------------------------------
//    // Prerequisites:
//    // 1) Initialize
//    // 2) LoadboardOpen
//    void SourceCalDeltaGainGen(
//                               UnsignedS           selectedGenOpt,     // In CalMode: 1 to Number of generator options, ignored in VrfMode
//                               FloatS              levelBelowNomCal,   // move all CalVrf Levels down by this amount
//                               BoolS               useALB,             // true=AutoCalLoadboard false=ManualCalLoadboard(srcPins[0])
//                               FloatS              lbDelay,            // Delay in seconds after loadboard connection
//                               BoolS               loop,               // true skips the manual loadboard prompt to connect the power meter to srcPins[0]
//                               BoolS               usePushBut,         // true prompts using the LED and Pushbutton on the Loadboard, false prompts using the dataviewer
//                               FloatS              meterDelay,         // Before Measurement
//                               UnsignedS           selectedMeterType,  // 1 = PowerMeter, 2 = Digitizer, 3 = Detector 
//                               UnsignedS           meterAvgN,          // Number of Digitizer or Detector readings averaged
//                               UnsignedS           selectedFreq,       // 0=All from FFF
//                               FloatS              nomTolS  ,          // Test Tolerance: Hilim = NomGain+Tol, LoLim = NomGain-Tol
//                               BoolS               expandDlog,         // Expand the data log
//                               BoolS               enablePlot,          // True=Plot All levels or selected level
//                               BoolS               DoDDC = false       // True = for Digitizer measurements use DDC vs NonDDC (False)             
//                               );

    //-------------------------------------------------------------------------------------------------
    double  GetRDSrcPathGainCalfactor( int pmePort, RFSrcPathS srcPath, UnsignedS toneMode, UnsignedS genOpt, FloatS freq);
    double  GetRDMsrPathGainCalfactor( int pmePort, int msrPath, int discriminatorKey, int diplexerKey, int portMsrFilterKey, int msbFilterKey, int digFilterKey, int digConvKey, double freq);
    double  GetRDawgModulationCalfactorGainI(UnsignedS genID, int awgFilterKey, int awgType, FloatS freq);
    double  GetRDawgModulationCalfactorGainQ(UnsignedS genID, int awgFilterKey, int awgType, FloatS freq);
    double  GetRDtemperature(PinM pmePin, IntS location = 0);
    double  GetPMEtemperature(PinM pmePin);

    int     MapPMEportToRDrefPort(int pmePort);
    PinM    MapPMEpinToRDrefPinXseries(PinM pmePin);
    
    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceMeasureGain(
                                    PinML        srcPins,  // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                    RFToneS      rfTone,   // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                    RFSrcPathS   srcPath,  // RF_SRC_PATH_1..19
                                    FloatS       srcLevel, // dBm: Source Output Level
                                    FloatS       srcFreq,  // Hertz
                                    IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        MGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         RFMUXdsaCode,    // PORTEXP DSA Code: 0..N, -1 Not Applicable
                                    IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                    BoolS        PGnEn,    // Mux Gain: True=Thru, False=Gain
                                    IntS         PPADigPotCode,      // Port PA Code: 127..255 0=NoChange
                                    IntS         PDsaOutCode,    // Port DSA Output Code:  0..N
                                    FloatS       srcDelay,  // Before Measurement
                                    RFFunctions::RFFunctionsMeterS    meterType,  // RF_LB_MTR, = PowerMeter, RF_DIG = digitizer, RF_DET = Detector
                                    UnsignedS    avgNum,    // Number of Digitizer or Detector readings averaged
                                    RFNominalCalFactorS nomCalFac,  // RF_NOMINAL_CAL_FACTOR_NONE ...
                                    FloatS       expGain,   // Nominal or measured Gain Frequency at another level
                                    IntS        genOpt = UTL_VOID,
                                    PinML       msrPins = UTL_VOID,
                                    BoolS       doDDC = false
                                    );


    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) Initialize
    // 2) LoadboardOpen
    // 3) SourceConnect
    // 4) SourceDefineSetup
    FloatS1D SourceMeasure(
                                        PinML        srcPins,   // Slot228_RF_<N> or Slot229_RF_<N>, or Slot228_RF_<N>+Slot228_RF_<M> ex: Slot228_RF2+Slot228_RF_4
                                        RFToneS      rfTone,    // RF_TONE_1 or RF_TONE_2, RF_TONE_BOTH
                                        RFSrcPathS   srcPath,   // RF_SRC_PATH_1..19
                                        FloatS       genLevel,  // dBm: CalMode is the Generator Level, VrfMode is the Source Output Level[calfactors applied]
                                        FloatS       genFreq,   // Hertz
                                        IntS         MDsaInCode,    // Mux DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        MGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         RFMUXdsaCode,    // PORTEXP DSA Code: 0..N, -1 Not Applicable
                                        IntS         PDsaInCode,    // Port DSA Input Code: 0..N, -1 Not Applicable
                                        BoolS        PGnEn,     // Mux Gain: True=Thru, False=Gain
                                        IntS         PPADigPotCode, // Port PA Code: 127..255 0=NoChange
                                        IntS         PDsaOutCode,   // Port DSA Output Code:  0..N
                                        FloatS       srcDelay,  // Before Measurement
                                        RFFunctions::RFFunctionsMeterS    meterType,   // RF_LB_MTR, = PowerMeter, RF_DIG = Digitizer, RF_DET = Detector
                                        UnsignedS    avgNum,     // Number of Digitizer or Detector readings averaged
                                        IntS        genOpt = UTL_VOID,
                                        PinML       msrPins = UTL_VOID,
                                        BoolS       doDDC = false
                            );


}; // end class RFMUXBase

// Call back function the Maps the Focused Frequency File to One Port Per Module
// This MapFFFToOnePortPerModule& is an argument to pREDDRAGONCalObj->GetPortList(...)
//fffMap MapFFFAddDiscriminatorCrossOverFreqs(fffMap origMap);
fffMap MapFFFAddBuddies(fffMap origMap);
//fffMap MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz(fffMap origMap);
//fffMap MapFFFToOnePortPerModule6GHzTo8GHz(fffMap origMap);
//fffMap MapFFFRemoveBelow600MHzAbove8500MHz(fffMap origMap);
//----------CHANGE---add vaunix range
//fffMap MapFFFRemoveEqualBelow6GHzAbove8GHz(fffMap origMap);
//fffMap MapFFFRemoveAboveMaxSourceFreq(fffMap origMap);
//fffMap MapFFFRemoveBelow6GHzAbove8GHz(fffMap origMap);
fffSweptMap MapFFFRemoveSweptBelow600MHzAbove8500MHz(fffSweptMap origMap);

namespace RFMUXFunctions
{
    // Get slot BitMask for requested instrument. If no slots exist, an empty Bitmask is returned.
    LTXC::Cosmos::BitMask const &GetDigSlots(StringS const &hwType);
    // Call back function the Maps the Focused Frequency File to One Port Per Module
    // This MapFFFToOnePortPerModule& is an argument to pREDDRAGONCalObj->GetPortList(...)
    fffMap MapFFFToFirst16Ports(fffMap origMap);
    fffMap MapFFFToOnePortPerModule(fffMap origMap);
    fffMap MapFFFToOnePortPerRfmuxModule(fffMap origMap);
    fffMap MapFFFToOnePortPerBrick(fffMap origMap);
    fffMap MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz(fffMap origMap);
    fffMap MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz(fffMap origMap);
    fffMap MapFFFRemoveNonRFMUXPortsOnePortPerRDportModuleRemoveBelow600MHzAbove8500MHz(fffMap origMap); //modulation cal
    fffMap MapFFFRemoveAboveMaxSourceFreq(fffMap origMap);
    fffMap MapFFFRemoveNonRD6Ports(fffMap origMap);  
    fffMap MapFFFRemoveNonRFMUXPorts(fffMap origMap);  //src+msr path and dsa
    fffMap MapFFFRemoveVectorFreqs(fffMap origMap);
    fffSweptMap MapFFFRemoveSweptNonRFMUXPortsBelow600MHzAbove8500MHz(fffSweptMap origMap);
    fffSweptMap MapFFFRemoveSweptNonRFMUXPorts(fffSweptMap);

//    //-------------------------------------------------------------------------------------------------
//    FloatM1D DigitizerIncidentReadPower( PinML srcPins);  

    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentReadPowerDDC( PinML srcPins); 

    
    //-------------------------------------------------------------------------------------------------
    FloatS getSrcPathNomGain( RFSrcPathS srcPath, FloatS freqS, RFSetupModeS rfToneSetup, UnsignedS genOptS);
  
    //-------------------------------------------------------------------------------------------------
    FloatS getSrcPathNomLevelOut( RFSrcPathS srcPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    FloatS getMsrIncidentPathNomGain( RFRcvPathS msrPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    FloatS getMsrPathNomGain( RFRcvPathS msrPath, FloatS freqS);

    //-------------------------------------------------------------------------------------------------
    void getCalSrcPathInOutLevels( /*in args*/ RFSrcPathS calPathS, FloatS freqS, RFSetupModeS toneModeS,  UnsignedS genOptS, FloatS levelBelowNomS,
                               /*return args*/ FloatS& calPathExpGainS, FloatS& calPathGenLevelInS, FloatS& calPathSrcLevelOutS);


 
    //-------------------------------------------------------------------------------------------------
    RFSrcPathS getDSASrcPath( int dsa);


    //-------------------------------------------------------------------------------------------------
    FloatS1D getSrcPathLevels(RFSrcPathS srcPath);
    
    //-------------------------------------------------------------------------------------------------
    BoolS ZeroDSADeltaCalfactors();

    //-------------------------------------------------------------------------------------------------
    FloatS1D LoopDSAsReadPowerMeter( PinM srcPin, FloatS srcFreq,FloatS srcLevel, RFToneS rfTone, IntS startCode,IntS endCode, UnsignedS dsa, RFFunctions::RFFunctionsMeterS meterType, FloatS meterDelay, UnsignedS meterAvgN, IntS genOpt, FloatS settlingTime, PinM RDRefPin = UTL_VOID);

    //-------------------------------------------------------------------------------------------------
    //void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS IFDSAAtten, int code = 0, FloatS loOffset = 288.0e6, RFFilterTypeS filterType = RF_FILTER_LOW_PASS,  FloatS ifFltF = 1000.0e6,  FloatS diplxF = 400.0e6, FloatS digFs = 384.0e6, UnsignedS digNs = 10000, FloatS digFltF = 1000.0e6, BoolS doDDC = false, UnsignedS deciRatio = 256, UnsignedS deciNs = 150, UnsignedS powAvg = 48, IntS loops = 1, IntS averages = 0);
    void DigitizerIncidentSetup(  PinML srcPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS IFDSAAtten, int code = 0, FloatS loOffset = 288.0e6, RFFilterTypeS filterType = RF_FILTER_LOW_PASS,  FloatS ifFltF = 1000.0e6,  FloatS diplxF = 400.0e6, FloatS digFs = 384.0e6, UnsignedS digNs = 10000, FloatS digFltF = 1000.0e6, BoolS doDDC = false, UnsignedS deciRatio = 256, UnsignedS deciNs = 150, UnsignedS powAvg = 48  );

    //-------------------------------------------------------------------------------------------------
    void DigitizerLoopbackSetup(  PinML srcPins, PinML msrPins, FloatS msrLevel, FloatS srcFreq, FloatS VecDSAAtten, FloatS IFDSAAtten, int code = 0, FloatS loOffset = 388.0e6, RFFilterTypeS filterType = RF_FILTER_LOW_PASS,  FloatS ifFltF = 1000.0e6,  FloatS diplxF = 400.0e6, FloatS digFs = 384.0e6, UnsignedS digNs = 10000, FloatS digFltF = 400.0e6, BoolS doDDC = false, UnsignedS deciRatio = 256, UnsignedS deciNs = 150, UnsignedS powAvg = 48 , IntS loops = 1, IntS averages = 0, PinM msrPinRD = UTL_VOID);

    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentReadPower( PinML srcPins);
    
    //-------------------------------------------------------------------------------------------------
    FloatM1D DigitizerIncidentReadPowerDDC( PinML srcPins); 

    //-------------------------------------------------------------------------------------------------
    FloatS1D LoopDSAsReadPowerDigitizer( PinM srcPin, PinM msrPin, FloatS srcLevel,FloatS msrLevel,RFToneS rfTone, IntS startCode,IntS endCode, UnsignedS dsa, IntS loops, RFFunctions::RFFunctionsMeterS meterType, IntS genOpt, FloatS settlingTime, FloatS captureTimePerTrigger, FloatS corrFactor = 0, BoolS msrDSAcal = false, PinM RDRefPin = UTL_VOID);
    
    //-------------------------------------------------------------------------------------------------
    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);

    //-------------------------------------------------------------------------------------------------
    void SetModuleDSAs(PinM srcPin, IntS code, IntS dsa, RFToneS rfTone, IntS genOpt, PinM RDRefPin = UTL_VOID);
    
    //-------------------------------------------------------------------------------------------------
    int GetChanFromPinM( const PinM  &pinm ); 

} //RFMUXFunctions namespace
