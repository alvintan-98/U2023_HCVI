// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32Base.h
// Description: RF32 DCV source file
//


#ifndef RF32BASE_DEF
#define RF32BASE_DEF


#ifdef DEBUG
#define RF32_DEBUG_BUILD_ONLY(cppline) cppline
#else
#define RF32_DEBUG_BUILD_ONLY(cppline)
#endif


#include "DCVBase.h"
#include "UnisonDriverDiag.h"
#include "rf32_config.h"
#include "rf32_data.h"
#include "rf32_generator.h"
#include "rf32_module.h"
//#define BRICK_FROM_PIN_INSTANCE(i) ((i - 1) % 2) + 1
//#define MODULE_FROM_PIN_INSTANCE(i) ((i - 1) / 2 % 4) + 1
#include "dev/UTLFocusFrequencySupport.h"
#include <stdio.h>
#include <math.h>

// Macros
#define IF_TESTER  if(!SYS.TesterSimulated())
#define IF_SIM     if( SYS.TesterSimulated())
#define IS_TESTER  !SYS.TesterSimulated()
#define IS_SIM     SYS.TesterSimulated()

// e.g. STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "41"
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss

#define TASK_TRACE( name , val ) if( TaskTrace) std::cout << "TASK_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;
#define TASK_TRACE_VAL( val ) if( TaskTrace) std::cout << "TASK_TRACE " << __FILE__ << " " << __LINE__ << ": "<< #val << " = " << val << std::endl;
#define TASK_TRACE_COUT  if( TaskTrace) std::cout << "TASK_TRACE " << __FILE__ << " " << __LINE__ << ": "

#define GET_CHAR_PARAM_INT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || TaskTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_INT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || TaskTrace ) cout << #param << " = " << param <<  endl; 


#define GET_TASK_PARAM_BOOL( param, default) \
    GetTaskParameter( #param, param, default); \
    if(param!=default || TaskTrace ) cout << #param << " = " << param << endl;

#define GET_CHAR_PARAM_BOOL( param, default) \
    GetCharParameter( #param, param); \
    if(param!=default || TaskTrace ) cout << #param << " = " << param << endl;


#define GET_CHAR_PARAM_FLOAT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || TaskTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_FLOAT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || TaskTrace ) cout << #param << " = " << param <<  endl; 

// Common typedefs in RF32 Vector cal/verify
typedef std::vector< ArrayOfFloatS1D > Array2DOfFloatS1D;
typedef std::vector< std::vector< ArrayOfFloatS1D > > Array3DOfFloatS1D;
typedef std::vector< std::vector< ArrayOfFloatS2D > > Array3DOfFloatS2D;
typedef std::vector< std::vector< ArrayOfBoolS > > Array3DOfBoolS;
struct SweptFreqBandStruct
{
    double start;
    double stop;
};
typedef std::vector< SweptFreqBandStruct > FreqBands;


//for check port & Dutio. For Cal AWG,Noise,RFHH,For Verify AWG,Noise,RFHF

enum RF_CAL_FREQUENCY_RESTRICTION
{
	RF_CAL_FREQUENCY_LESS_THAN_100MHZ,
	RF_CAL_FREQUENCY_GREATER_THAN_OR_EQUAL_100MHZ,
	RF_CAL_FREQUENCY_RESTRICTION_LAST
};

enum RF_DIG_FILTER
{
    RF_DIG_BYPASS,
    RF_DIG_FLT_1,  // 35..200MHz 
    RF_DIG_FLT_2,  // 250..350MHz
    RF_DIG_NUM
};

struct gFilterCombo
{
	RFPortDiplexerS diplexer;
	RFPortFilterS filter;
	double minFreq;
	double cutoffFreq; // max will be 1.4 * cutoffFreq
	char comboName[100];
    double incFreq;
    RF_DIG_FILTER digfilter;
};
#define NUM_FILTER_COMBOS 17  
#define NUM_CALIBRATED_FILTER_COMBOS 11

enum RF32_DIAG_TYPE
{
    RF32_DIAG_TYPE_CAL,
    RF32_DIAG_TYPE_CHECK,
    RF32_DIAG_TYPE_VERIFY,
    RF32_DIAG_TYPE_DEV,
    RF32_DIAG_TYPE_NUM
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


using namespace UTL;

class RF32Base : public DCVBase  // : UDS::UDSTask
{
public:
	RF32Base();
	~RF32Base();

    // Diagnostic Frequency Functionality
    // Return a list of frequencies for the associated rfSetupModeString found in the specified DiagFreqFilename.
    //    If DiagFreqFilename==NULL the default Diagnostic Frequency list will be used from "<CUSTOMER_DIR>/unison/dcv/tasks/rf32/RF32Calibration_RFCALCFG.csv".
    // Note: the Pin column in DiagFreqFilename is ignored.
    // The list will contain either above6GHz or below6Ghz frequencies but not both depending on the "above6GHz" argument.
    static doubleSet GetDiagnoticFrequencyList(const char *DiagFreqFilename, const char *rfSetupModeString, bool above6GHz = false);
    // Return true if the freq is in the diagFreqSet
    static bool IsDiagnosticFrequency(double freq, doubleSet/*list<double>*/& diagFreqSet);

	// Function to convert RF32 port number into the Generic Adapter Board pin that is auto-generated
	static PinM GetGabPin(IntS port);






protected:
    DCV::UnisonDlog *pDatalogger;                   // Generic datalogger: new'd in the constructor and deleted in the destructor
    StringS RF32DiagName;                           // assigned in the constructor and used by all tasks to inform the datalogger of the DiagName.
    static StringS UserCalModeString;                      // assigned in ConfigureCalObject() based on forceFullCal OpVar, FULL or SMART
    static RFCalibrationScopeS UserCalMode;                // assigned in ConfigureCalObject() based on forceFullCal OpVar
    static StringS EngineeringCalModeString;               // assigned in ConfigureCalObject() based on Sequential Characterization Parameter, SERIAL or PARALLEL
    static RFEngineeringCalibrationModeS EngineeringCalMode;// assigned in ConfigureCalObject() based on Sequential Characterization Parameter
    static RFEngineeringCalibrationModeS PreviousCalMode;  // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup
    BoolS UseServiceFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    BoolS UseDefaultFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    static BoolS IsDIGHB;                           // assigned in X_Series_Inventory(), initialized false in constructor

    StringS OpVarName;                              // used multiple times when getting OpVar values
    static BoolS IgnoreHSBCalibrationState;         // assigned by RF32SetupTask using it's IgnoreHSBCalibrationState Characterization Parameter (to determine behavior when one or more HSB's sre uncalibrated)
    static BoolS TaskTrace;                         // assigned by RF32SetupTask using it's TaskTrace Characterization Parameter (for verbose task tracing purposes)
    static BoolS RFDumpTrace;                       // assigned by RF32SetupTask using it's RFDumpTrace Characterization Parameter (for verbose RF Dump and Debug tracing purposes)
    static BoolS TimeTrace;                         // assinged by RF32SetupTask using its TimeTrace Characterization Parameter( for verbose time tracing purposes)
    static BoolS UseOpToolOpVars;                   // assigned by RF32SetupTask - when set to true in the Optool, DCV programs will use Optool OpVars in place of Characterization Parameter variables with the same name.
    static BoolS ScaSrc_LimitFocusedFrequenciesTo6GHz; // assigned by RF32CalSetupTask used by Scalar Source cal tasks to utilize >6GHz Frequencies or not
    // Note that in the SMC+, when the Optool is not present or UseOpToolOpVars is set to false, Characterization Parameter variables will be used

    static BoolS TaskSetupPassed;                   // assigned by RF32SetupTask TRUE by default - TRUE = Task Setup passed.
    static BoolS ContinueOnCheckSetupFail;          // assigned by RF32SetupTask - TRUE = Continue Checker Tests on RF32CheckSetup fail.
    static BoolS UniqueTestIDPerPort;               // assigned by RF32SetupTask - enables ability to datalog a unique test ID per port when environment variable UNIQUE_TESTID_PER_PORT is defined.(csh use setenv, ksh use set of typeset. Undefine in csh using unsetenv or in ksh unset.)
    static BoolS FactoryMode;                       // assigned in GetGlobalOptions()
    static BoolS ExpandedDatalog;                   // assigned in GetGlobalOptions()
    static BoolS ResumeCal;                         // assigned in GetGlobalOptions()
    static BoolS ForceFullCal;                      // assigned in GetGlobalOptions()
    static BoolS DoSerialMeasure;                   // assigned in the <Diag>SetupTask by DoSerialMeasure Characterization Parameter
    static BoolS AlwaysSaveCalFile;                 // assigned in the CalSetupTask by AlwaysSaveCalFile Characterization Parameter
	static BoolS Enable_HIGH_SNR;					// assigned in the VerifySetuptask by Enable_HIGH_SNR Characterization Parameter

    static UTL_RF_CAL_OBJECT *pRF32CalObj;          // assigned in constructor. RF32 calibration object: obtained from RFDIAG.GetCalObject().
    static BoolS DoGroupSerialMeasure;              // assigned in the RF32SetupTask to it's DoGroupSerialMeasure characterization parameter and used by each task to override it's own DoSerialMeasure characterization parameter
    static RFAutoCalStatusS AutoCalLbStatus;        // Return value from RF.OpenAutoCalLoadBoard(). Assigned in the RF32SetupTask or other tasks. Closed in RF32CleanupTask.
    static BoolS CalObjStatus;                      // Return value from ConfigureCalObj()...true means the CalObject is happy.
    static StringS AutocalPN;                       // stores Part Number of Autocal being used
    static StringS AutocalSN;                       // stores Serial Number of Autocal being used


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
    static FloatS RF32_StartMeasureWait;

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

	BoolS GetResumeCal();       	// get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetForceFullCal();    	// get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetExpandedDatalog();    	// get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseServiceFFF();    	// get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseDefaultFFF();    	// get SMC+ Instrument specific Variable or Optool OpVar

	void GetGlobalOptions();		// Encapsulates getting all of the global option ( FactoryMode, ResumeCal, ForceFullCal, ExpandedDatalog )

    void TaskGroupSetup(RF32_DIAG_TYPE diagType);                   // Hardware setup
    void TaskGroupCleanup(bool is_reset, RF32_DIAG_TYPE diagType); // Cleanup hardware setup
    bool CheckAutoLB10MHzCable();
    FloatS GetMeasure_dbM(PinM pinMsr,FloatS digSampleRate, UnsignedS numOfsamples,UnsignedS sampleBin); //set up digitizer, Start and return bin value in dbM
    void CheckTempMonitors();       // Check the distribution module monitors and datalog. Used by TaskSetup in RF32CalSetup and RF32VerifySetup
    void CheckSGSKernalVersion();   // Check the Version as read when doing inventory in task setup is correct.

    time_t TaskStartTime, TaskEndTime;
    void StartTaskTimeTrace();
    void EndTaskTimeTrace();

    BoolS SWGsAreCalibrated;
    BoolS DIGHSBsAreCalibrated; 

    static BoolS SWGsAreInstalled;
    static float SGSKernalVersion;

    #define REF_NUM_PORTS 32     // port1..32
    #define REF_NUM_FREQS 8001   // 0..8GHz
    #define REF_NUM_LEVELS 124   // +23..-100dBm
    void ClearScaSrcRefTable();
    void SetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum, double refval); // srcPortNum=1..32=GetChanFromPinM( PinM ),  mHzNum=(unsigned int)(freq/1.0e6),  levelNum=(int)(levelDBm/1.0)
    double GetScaSrcRefTable(unsigned int srcPortNum, unsigned int mHzNum, int levelNum);
    void DumpScaSrcRefTable();
    void DumpScaSrcRefTable(StringS& fileName);

    void GetDigitizerSamplingArguments( double (&sampleRates)[2], int (&numSampless)[2], double (&aliasFilterFreqs)[2] );

enum RF_SRC_REF_MODE
{
	RF_SRC_REF_MODE_SCA_CAL,
	RF_SRC_REF_MODE_SCA_VRF,
	RF_SRC_REF_MODE_INC_VRF
};

    // Measure the ScaSrcRefTable values for RF Measure Cal and Verity purposes.
    // Use GetScaSrcRefTable() afterwards to get the RefLevels.
    // RefLevels are calibrated to the Powersensor.
    void MeasureSrcRefLevels(RF_SRC_REF_MODE srcRefMode, FloatS& msrLevelBelowMax, double lockLevel = 0.0, double lockFreq = 10.0e6, bool useDigCorrection = true, int SelectedMsrPort = 0, bool doIFRefRFDiagFreqOnly = false);
    FloatM1D SrcRefLockLevelM1D;    // Resize( numSrcPorts, lockLevel );  Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatM1D SrcRefLockFreqM1D;     // Resize( numSrcPorts, lockFreq );   Use in calling routine to lock the source in the same way: RF.SetSource( msrPorts, SrcRefLockLevelM1D, SrcRefLockFreqM1D ); RF.SetPathMode( srcPorts, RF_PATH_LOCKED );
    FloatS2D MsrRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D MaxMsrRefLevelsS2D;    // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used
    FloatS2D SrcRefLevelsS2D;       // Resize( numScaMsrLevels,numFreqs,0.0);   Can be used in Calling Routine to assure that the same ref levels are used


	////////////////////////////////////
	// common methods - RF32 Specific //
	////////////////////////////////////

	void ResetMuxesAndPorts();		// Encapsulates number of driver calls to insure that the muxes and ports don't interact between settings

	// Encapsulates the code needed to configure the CalObject
	// Uses current values of properties ForceFullCal and ResumeCal from Global Options .
	// Uses current value of property DoSerialMeasure set from the tasks Characterization Parameters.
	bool ConfigureCalObject( RF32_DIAG_TYPE diagType); 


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
	bool DownConvert_Connect( PinML& trigOutPins );

	// Setup DownConversion parameters prior to the frequency loop
	bool DownConvert_SetupForLooping( RF_RCV_PATH msrPath, PinML& msrPorts, UnsignedS& numLoops, UnsignedS capturesPerLoop, FloatS& ifFreq, FloatS& sampleFreq, UnsignedS& numUtps, unsigned int ddcCaptureSize=16, BoolS syncDDC=true, BoolS utpSync=true, BoolS isSwept=false );

	// Execute DownConversion Trigger numLoops times in the loop
	bool DownConvert_ScalarTrigger( FloatS& level, FloatS& levelSettleTime, FloatS& frequency, 
                                    const RFRcvPathS& rfPath = RF_RCV_PATH_UNKNOWN );    // Use this if source level or frequency  or measure path changes. Call SetMeasureUser internally


    // Execute DownConversion Tigger in two parts
    bool DownConvert_ScalarLevelFreq( FloatS& msrLevel, FloatS& frequency );                        // Use this if to set the level and frequency before triggering
    bool DownConvert_ScalarTrigger( FloatS& levelSettleTime );                                      // Use this if level and frequency are the same. Settling delay and Trigger only
                                                                                                     
	// Get DownConversion reading and process it into an array of parallel Readings after the Loop
	bool DownConvert_ScalarGetReadingsArray( ArrayOfFloatM1D& digitizerReadingsArray );

	// Cleanup after DownConversion
	bool DownConvert_Disconnect( );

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
						const UTL::FloatS2D& inArray,			// S2D inArray[width][length]
						const UTL::IntS width, 				// dim1, Columns, 1 xaxis + N yaxis + 2 limits
						const UTL::IntS length, 				// dim2, Rows, length of inArray
						const UTL::FloatS emptyVal,			// initial value to be used to identify empty rows
						const UTL::StringS plotFileName, 		// plotFileName
						const UTL::StringS plotTitle,			// plotTitle
						const UTL::StringS plotXLabel, 		// XLabel
						const UTL::StringS plotYLabel, 		// YLabel
						const UTL::StringS plotDescription,	// Series 0 description
						const UTL::StringS plotSeriesPrefix,	// SeriesPrefix
						const UTL::BoolS plotShowGrid, 		// Show Grid
						const UTL::IntS plotLinesPointsStyle, 	// LinesPointsStyle 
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
                                              const FloatM& loOffsetFreq, const IntS& diplexerFilter, const int detAvgNum = 1, const double dsaAtten = 0.0, const double digSettleDelay = 0.050, const double detSettleDelay = 0.010);
    double CheckDetVsDigDeltaSlope(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts, double level1, double level2, double level3, bool enablePlot);

    float RF32SourceVerifyGetTolerance(bool IsModeCW, float frequency, float level, RF_ADJACENT_PORT_MODULE adjacentPortModuleState);
    float RF32MeasureVerifyGetTolerance(float Frequency, float level);
    float GetTolerance(const StringS& limitName);

	int CalculateBin(int    NumSamples, // (in)    number of samples
					 double Fs,         // (in)    sampling frequency
					 double Ftone);     // (in)    desired tone frequency

    void FillCalIFFreqArray( double* ifFreqs, int numIfFreqs, double nomLOOffsetFreq, double incFreq, int filterCombo, double DebugIFFreq, double cutoffFreq, double minFreq);

	// For demonstration purposes
    static IntS S_RF32BaseVal;
    IntS PrintArg(IntS& i);
    void ForceTrigger(PinML msrPins);

    //
    // These routines are used for the sweptS 1-port and 2-port cal
    //
	void SetupAndStartSWG(PinML rfPins, const StringS& Wave);
	void SetTuningWords(const UnsignedS& freqStep, const PinML& awgPins, const PinML& digPins);

	// Returns a vector of contiguous frequency bands' start and stop frequencies
	// when passed a list of center frequencies
	// used for the sweptS 1-port and 2-port verify
	//
	FreqBands GetSweptFreqBands(FloatS1D centerFreqList);
	void DatalogPassFailForRFBrick(bool taskPass);

}; // end class RF32Base



// Call back function the Maps the Focused Frequency File to One Port Per Module
// This MapFFFToOnePortPerModule& is an argument to pRF32CalObj->GetPortList(...)
fffMap MapFFFToOnePortPerModule( fffMap origMap);
fffMap MapFFFForScaSrcStage0(fffMap origMap); // Map all the odd Brick's freqs to Port1,  all the even Brick's freqs to Port2
fffMap MapFFFRemoveAbove6GHz(fffMap origMap);

fffMap MapFFFRemoveBelow100MHzAbove6GHz(fffMap origMap);
fffMap MapFFFRemoveAbove100MHz(fffMap origMap);

fffMap MapFFFToOnePortPerModuleGreaterThanOrEqual100MHzBelow6GHz(fffMap origMap);
fffMap MapFFFToOnePortPerModuleLessThan100MHz(fffMap origMap);
fffMap MapFFFToOnePortPerModuleWithRestrictionsBelow6GHz(fffMap origMap, RF_CAL_FREQUENCY_RESTRICTION restriction);
fffMap MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin(fffMap origMap);
bool LessThanEqual6Ghz (const float& value) ;
bool GreaterThan8Ghz (const float& value) ;
fffMap MapFFFRemoveBelow300MHzAbove6GHz(fffMap origMap);

#endif

