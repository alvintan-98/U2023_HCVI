// Copyright (C) LTX-Credence Corporation 2010
//  			 All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENBase.h
// Description: RAVEN DCV source file
//

#pragma once



#include "DCVBase.h"


#include "raven.h" // for RAVEN_BRICK_PORT and RAVEN_PORT_MOD_PORT

//#define BRICK_FROM_PIN_INSTANCE(i) ((i - 1) % 2) + 1
//#define MODULE_FROM_PIN_INSTANCE(i) ((i - 1) / 2 % 4) + 1

#include "dev/UTLFocusFrequencySupport.h"
#include <math.h>

// Prime Number methods 
#include<bits/stdc++.h> 

// Macros
#define RAVEN_TRACE( name , val ) if( RavenTrace) std::cout << "RAVEN_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;


//for check port & Dutio. For Cal AWG,Noise,RFHH,For Verify AWG,Noise,RFHF

enum RF_MEAS_MODE
{
    RF_MEAS_SCALAR_PATH1_LOWEST_LVL,  // RF_RCV_PATH_1
    RF_MEAS_SCALAR_PATH2_LOW_LVL,     // RF_RCV_PATH_2
    RF_MEAS_SCALAR_PATH3_MID_LVL,     // RF_RCV_PATH_3
    RF_MEAS_SCALAR_PATH4_HIGH_LVL,    // RF_RCV_PATH_4
    RF_MEAS_SCALAR_PATH5_HIGHEST_LVL, // RF_RCV_PATH_5
    RF_MEAS_REFLECTED_PATH1_HIGH_LVL, // RF_RCV_PATH_6
    RF_MEAS_INCIDENT_PATH1_LOW_LVL,   // RF_RCV_PATH_7
    RF_MEAS_INCIDENT_PATH2_MID_LVL,   // RF_RCV_PATH_8
    RF_MEAS_INCIDENT_PATH3_HIGH_LVL   // RF_RCV_PATH_9
};
#define NUM_RF_MEAS_MODES 9

enum RF_CAL_FREQUENCY_RESTRICTION
{
    RF_CAL_FREQUENCY_LESS_THAN_100MHZ,
    RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ,
    RF_CAL_FREQUENCY_RESTRICTION_LAST
};

// IF Digitizer Filters to test
enum IF_DIG_FILTER
{
    IF_DIG_BYPASS, // ...800MHz
    IF_DIG_FLT_1,  // 100..200MHz
    IF_DIG_FLT_2,  // 200..400MHz
    IF_DIG_NUM
};

// IF Digitizer Convert to test
enum IF_DIG_CONV
{
    IF_DIG_CONV_BOTH, 
    IF_DIG_CONV_1,
    IF_DIG_CONV_2,
};

// IF Filter Combinations to test
struct gFilterCombo 
{
    RFPortFilterS filter;
    double minFreq;
    double cutoffFreq; // max will be 1.4 * cutoffFreq
    char comboName[100];
    double incFreq;
    double loOffsetFreq;
    IF_DIG_FILTER digfilter;
    IF_DIG_CONV digconverter;
};
#define NUM_FILTER_COMBOS 6
#define NUM_CALIBRATED_FILTER_COMBOS 6

enum RAVEN_DIAG_TYPE
{
    RAVEN_DIAG_TYPE_CAL,
    RAVEN_DIAG_TYPE_CHECK,
    RAVEN_DIAG_TYPE_VERIFY,
    RAVEN_DIAG_TYPE_DEV,
    RAVEN_DIAG_TYPE_NUM
};

// SVM limit enums
enum RF_SCALAR_SOURCE_VERIFY_MODE
{
    RF_SCALAR_SOURCE_VERIFY_MODE_CW,
    RF_SCALAR_SOURCE_VERIFY_MODE_2TONE,
    RF_SCALAR_SOURCE_VERIFY_MODE_LAST
};
enum RF_SCALAR_SOURCE_VERIFY_FREQUENCY_RANGE
{
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_10M_1G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_1G_3G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_3G_4200M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_4200M_5500M,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_5500M_6G,
    RF_SCALAR_SOURCE_VERIFY_FREQUENCY_6G_8G,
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
enum RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE
{
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_10M_100M,
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_100M_1G,
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_1G_3G,
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_3G_6G,
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_6G_8G,
    RF_SCALAR_MEASURE_VERIFY_FREQUENCY_RANGE_LAST
};
enum RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE
{
    RF_SCALAR_MEASURE_VERIFY_LEVEL_23_19,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_19_3,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_3_M12,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_M12_M27,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_M27_M42,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_M42_M57,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_M57,
    RF_SCALAR_MEASURE_VERIFY_LEVEL_RANGE_LAST
};


class RAVENBase : public DCVBase  // : UDS::UDSTask
{
public:
    RAVENBase();
    ~RAVENBase();






protected:

    UTL::RFRcvPathS RavenRcvPaths[NUM_RF_MEAS_MODES]; // assigned in constructor

    DCV::UnisonDlog *pDatalogger;                   // Generic datalogger: new'd in the constructor and deleted in the destructor
    StringS RAVENDiagName;                           // assigned in the constructor and used by all tasks to inform the datalogger of the DiagName.
    static StringS UserCalModeString;                      // assigned in ConfigureCalObject() based on forceFullCal OpVar, FULL or SMART
    static RFCalibrationScopeS UserCalMode;                // assigned in ConfigureCalObject() based on forceFullCal OpVar
    static StringS EngineeringCalModeString;               // assigned in ConfigureCalObject() based on Sequential Characterization Parameter, SERIAL or PARALLEL
    static RFEngineeringCalibrationModeS EngineeringCalMode; // assigned in ConfigureCalObject() based on Sequential Characterization Parameter
    static RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup
    BoolS UseServiceFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    BoolS UseDefaultFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    static BoolS IsDIGHB;                           // assigned in X_Series_Inventory(), initialized false in constructor
    static BoolS IsTesterSimulated;
    static BoolS IsDMDx;

    StringS OpVarName;                              // used multiple times when getting OpVar values
    static BoolS IgnoreHSBCalibrationState;         // assigned by RAVENSetupTask using it's IgnoreHSBCalibrationState Characterization Parameter (to determine behavior when one or more HSB's sre uncalibrated)
    static BoolS RavenTrace;                         // assigned by RAVENSetupTask using it's RavenTrace Characterization Parameter (for verbose task tracing purposes) used in DCV_TASK_TRACE macro and RAVEN_TRACE macro
    static BoolS RFDumpTrace;                       // assigned by RAVENSetupTask using it's RFDumpTrace Characterization Parameter (for verbose RF Dump and Debug tracing purposes)
    static BoolS TimeTrace;                         // assinged by RAVENSetupTask using its TimeTrace Characterization Parameter( for verbose time tracing purposes)
    static FloatS DebugReadDelay;

    static BoolS TaskSetupPassed;                   // assigned by RAVENSetupTask TRUE by default - TRUE = Task Setup passed.
    static BoolS ContinueOnCheckSetupFail;          // assigned by RAVENSetupTask - TRUE = Continue Checker Tests on RAVENCheckSetup fail.
    static BoolS UniqueTestIDPerPort;               // assigned by RAVENSetupTask - enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined.(csh use setenv, ksh use set of typeset. Undefine in csh using	unsetenv	or	in	ksh	unset.)
    static BoolS FactoryMode;                       // assigned in GetGlobalOptions()
    static BoolS ExpandedDatalog;                   // assigned in GetGlobalOptions()
    static BoolS ResumeCal;                         // assigned in GetGlobalOptions()
    static BoolS ForceFullCal;                      // assigned in GetGlobalOptions()
    static BoolS DoSerialMeasure;                   // assigned in the <Diag>SetupTask by DoSerialMeasure Characterization Parameter
    static BoolS AlwaysSaveCalFile;                 // assigned in the CalSetupTask by AlwaysSaveCalFile Characterization Parameter
    static BoolS Enable_HIGH_SNR;                   // assigned in the VerifySetuptask by Enable_HIGH_SNR Characterization Parameter

    static RAVEN::RAVEN_CAL_OBJECT *pRAVENCalObj;            // assigned in constructor. RAVEN calibration object: obtained from RFDIAG.GetCalObject("RAVEN").
    static BoolS DoGroupSerialMeasure;              // assigned in the RAVENSetupTask to it's DoGroupSerialMeasure characterization parameter and used by each task to override it's own DoSerialMeasure characterization parameter
    static RFAutoCalStatusS AutoCalLbStatus;        // Return value from RF.OpenAutoCalLoadBoard(). Assigned in the RAVENSetupTask or other tasks. Closed in RAVENCleanupTask.
    static BoolS CalObjStatus;                      // Return value from ConfigureCalObj()...true means the CalObject is happy.

    static StringS TesterNameString;                // assigned in the <Diag>SetupTask and available to all diags - example "rxrack3".
    static StringS Brick1SnRevString;               // assigned in the <Diag>SetupTask and available to all diags - example "12345678_AB".
    static StringS Brick2SnRevString;               // assigned in the <Diag>SetupTask and available to all diags - example "12345679_AB".
    static StringS SystemIdentificationString;      // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SystemIdentificationStringNS;    // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".

    static StringS TaskGroupStartTimeString;        // assigned in the <Diag>SetupTask and available to all diags - Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock.

    // System Identification Strings with Current Date & Time suffix
    static StringS SystemIdentificationWithTaskGroupStartTimeString;  // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SystemIdentificationWithTaskGroupStartTimeStringNS;  // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".

    static FloatS ALBNoiseOnOffDelay;
    static FloatS RAVEN_StartMeasureWait;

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
    //min and max frequency for Raven instrument
    static double minFrequency;
    static double maxFrequency;
    static int numFreqSteps; //number of 1MHz frequency steps

    static FloatS parkVaunixFreq;
    static FloatS parkVaunixLevel;


    // Test variables
    static FloatS MaxSourceLevel;                   // dB, Maximum Level to be sourced to avoid compression for Cal and Verify
    static FloatS MeasureLevelBelowMax;             // dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated
    static FloatS IFReferenceRFDiagnosticFrequency; // RF frequency used to test IF and IFFreq

    static ArrayOfFloatS2D ScalarSourceVerifyTolerance;
    static FloatS2D ScalarMeasureVerifyTolerance;

    static BoolS EnableWriteTmpPlotFiles;
    static BoolS EnableHBHS;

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

    void GetGlobalOptions();        // Encapsulates getting all of the global option ( FactoryMode, ResumeCal, ForceFullCal, ExpandedDatalog )

    void TaskGroupSetup(RAVEN_DIAG_TYPE diagType);                   // Hardware setup
    void TaskGroupCleanup(bool is_reset, RAVEN_DIAG_TYPE diagType); // Cleanup hardware setup
    void CheckTempMonitors();       // Check the distribution module monitors and datalog. Used by TaskSetup in RAVENCalSetup and RAVENVerifySetup
    void CheckSGSKernalVersion();   // Check the Version as read when doing inventory in task setup is correct.

    time_t TaskStartTime, TaskEndTime;
    void StartTaskTimeTrace();
    void EndTaskTimeTrace();

    BoolS SWGsAreCalibrated;
    BoolS DIGHSBsAreCalibrated;

    static BoolS SWGsAreInstalled;
    static float SGSKernalVersion;

#define REF_NUM_PORTS 32	 // port1..32
#define REF_NUM_FREQS 8001   // 0..8GHz
#define REF_NUM_LEVELS 124   // +23..-100dBm
    void ClearScaSrcRefTable();
    void SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval); // srcPortNum=1..32=GetChanFromPinM( PinM ),  mHzNum=(unsigned int)(freq/1.0e6),  levelNum=(int)(levelDBm/1.0)
    double GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum);
    void DumpScaSrcRefTable();
    void DumpScaSrcRefTable(StringS& fileName);

    void GetDigitizerSamplingArguments( IF_DIG_FILTER digFilter, double(& sampleRates)[2], int(& numSampless)[2], double(& aliasFilterFreqs)[2]);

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
    void MeasureSrcRefLevels(RF_MEAS_MODE rfMeasMode, FloatS& msrLevelBelowMax, bool vrfmode, bool useDigCorrection = true, int SelectedMsrPort = 0, int SelectedFreq = 0, bool doIFRefRFDiagFreqOnly = false, bool usingDet = false);
    FloatM1D SrcRefLockLevelM1D;    // Resize( numSrcPorts, lockLevel );  Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatM1D SrcRefLockFreqM1D;     // Resize( numSrcPorts, lockFreq );   Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatS2D MsrRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D MaxMsrRefLevelsS2D;    // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D SrcRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used


    ////////////////////////////////////
    // common methods - RAVEN Specific //
    ////////////////////////////////////

    // SPR175917 void ResetMuxesAndPorts();      // Encapsulates number of driver calls to insure that the muxes and ports don't interact between settings

    // Encapsulates the code needed to configure the CalObject
    // Uses current values of properties ForceFullCal and ResumeCal from Global Options .
    // Uses current value of property DoSerialMeasure set from the tasks Characterization Parameters.
    bool ConfigureCalObject(RAVEN_DIAG_TYPE diagType);


    ///////////////////////////////////////////////////////
    // common methods - TODO: consider moving to DCVBase //
    ///////////////////////////////////////////////////////
    //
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
    bool DownConvert_SetupForLooping(RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize = 16, BoolS syncDDC = true, BoolS utpSync = true, BoolS	isSwept = false);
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
    static BoolS EnableDIGHBStep3;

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

    bool GetBrickAndModule(PinML msrPort, RF_BRICK& brick, RF_MODULE& module);

    FloatM1D GetAutoCalLbS12Mag(const PinML& srcPorts, const PinML& msrPorts, const RFAutoCalConnectModeS connectMode, const FloatM1D& frequencies);

    void ReadTimeAndFreqDomainAndPlot(bool enable, const PinML& msrPorts, StringS& conditionsString);
    void SetSourceAndReadDigitizerAndDetector(const PinML& srcPorts, const FloatM1D& srcLevels, const FloatM1D& frequencies, double ts_PrepareDetectSeconds,
                                              const PinML& msrPorts, const FloatM1D& msrLevels, const RF_RCV_PATH& path, FloatS& digitizerReadingDB, FloatS& detectorVoltage,
                                              const FloatM& loOffsetFreq, const IntS& filterComboIndexS, const int detAvgNum = 1, const double dsaAtten = 0.0, const double digSettleDelay = 0.050, const double detSettleDelay = 0.010);
    double CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double level1, double level2, double level3, bool enablePlot);

    float RAVENSourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, RF_ADJACENT_PORT_MODULE adjacentPortModuleState);
    float RAVENMeasureVerifyGetTolerance(float Frequency, float level);
    float GetTolerance(const StringS& limitName);

    int CalculateBin(int	NumSamples, // (in)    number of samples
                     double Fs,         // (in)    sampling frequency
                     double Ftone);     // (in)    desired tone frequency

    void FillCalIFFreqArray(double *ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq);

    void ForceTrigger(PinML msrPins);

    void DoDebugReadDelay();

    void DlogGeneratorInfo();

    #define MAX_PRIME_NUMS 1000000  
    static vector<int> PrimeNums; 
    void CreatePrimes(); 
    int  BinarySearch(int left,int right,int n);
    int  FindClosesPrimeToNum( int n); 

 struct NoiseMsrStruct
{
   //Digitizer
   PinML msrPin;
   UnsignedS digNumSamples;
   FloatS digSampleRate;
   FloatS digFilter;
   UnsignedS numofAverages;

   //SetMeasureUser
   RFRcvPathS receivePath;
   FloatM receiveLevel;
   FloatM frequency;
   FloatM LoOffset;
   RFFilterTypeS msrFilterType;
   FloatM msrFilter;




   //noise algorithm 
   IntS processHotCold;  //= 1 for just hot or cold. = 2 for both. Use 1 for cal and check 
   IntS startBin;        //start bin for data calc 
   IntS stopBin;         //Stop bin for data calc
   IntS numSpursToRemove;
   UnsignedS LoOffsetIndex;

   StringS plotName;

};
 NoiseMsrStruct msrNoiseParams;





    FloatS MeasureNoise(NoiseMsrStruct msrNoiseParams);

    
    // These routines are used for the sweptS 1-port and 2-port cal
    PinM GetFirstPinForBrick(int brickNum);

    double GetMeasureMaxLevel(const RF_RCV_PATH path, const double frequency, const bool useDetector = false, const bool vrfmode = false);

    // Common typedefs in RAVEN Vector cal/verify
    typedef std::vector<ArrayOfFloatS1D> Array2DOfFloatS1D;
    typedef std::vector<Array2DOfFloatS1D > Array3DOfFloatS1D;
    typedef std::vector<Array3DOfFloatS1D > Array4DOfFloatS1D;
    typedef std::vector<std::vector<ArrayOfFloatS2D> > Array3DOfFloatS2D;
    typedef std::vector<std::vector<ArrayOfBoolS> > Array3DOfBoolS;
    
    const UnsignedS MAX_NUM_DIG_OPTIONS = 8;

    void DatalogPassFailForRFBrick(bool taskPass);

}; // end class RAVENBase



// Call back function the Maps the Focused Frequency File to One Port Per Module
// This MapFFFToOnePortPerModule& is an argument to pRAVENCalObj->GetPortList(...)
fffMap MapFFFToOnePortPerModule(fffMap origMap);
fffMap MapFFFForScaSrcStage0(fffMap origMap); // Map all the odd Brick's freqs to Port1,  all the even Brick's freqs to Port2
fffMap MapFFFRemoveAbove6GHz(fffMap origMap);

fffMap MapFFFRemoveBelow100MHzAbove6GHz(fffMap origMap);
fffMap MapFFFRemoveAbove100MHz(fffMap origMap);

fffMap MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz(fffMap origMap);
fffMap MapFFFToOnePortPerModuleLessThan100MHz(fffMap origMap);
fffMap MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(fffMap origMap, RF_CAL_FREQUENCY_RESTRICTION restriction);
fffMap MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin(fffMap origMap);
bool LessThanEqual6Ghz(const float& value);
bool GreaterThan8Ghz(const float& value);
fffMap MapFFFRemoveBelow300MHzAbove6GHz(fffMap origMap); 


