// Copyright (C) LTX-Credence Corporation 2014
//               All Rights Reserved
// Author: Dennis Lia
// Date: July, 18 2014
// File: HMMBase.h
// Description: HMM DCV source file
//


#pragma once

#include "DCVBase.h"
#include "UnisonDriverDiag.h"
#include "RFDiag.h"

// Macros
#define IF_TESTER  if(!SYS.TesterSimulated())
#define IF_SIM     if( SYS.TesterSimulated())
#define IS_TESTER  !SYS.TesterSimulated()
#define IS_SIM     SYS.TesterSimulated()

// e.g. STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "41"
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss

#define HMM_TRACE( name , val ) if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": " << name << " = " << val << std::endl;
#define HMM_TRACE_VAL( val )    if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": " << #val << " = " << val << std::endl;
#define HMM_TRACE_BEGIN( str )  if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": " << str << " BEGIN" << std::endl;
#define HMM_TRACE_END( str )    if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": " << str << " END" << std::endl;
#define HMM_TRACE_STR( str )    if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": " << str << std::endl;
#define HMM_TRACE_COUT          if( HMMTrace) std::cout << "HMM_TRACE " << __FILE__ << " " << __LINE__ << ": "

#define GET_CHAR_PARAM_INT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || ReddragonTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_INT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || ReddragonTrace ) cout << #param << " = " << param <<  endl; 


#define GET_TASK_PARAM_BOOL( param, default) \
    GetTaskParameter( #param, param, default); \
    if(param!=default || ReddragonTrace ) cout << #param << " = " << param << endl;

#define GET_CHAR_PARAM_BOOL( param, default) \
    GetCharParameter( #param, param); \
    if(param!=default || ReddragonTrace ) cout << #param << " = " << param << endl;


#define GET_CHAR_PARAM_FLOAT( param, default, min, max) \
    GetCharParameter( #param, param); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || ReddragonTrace ) cout << #param << " = " << param <<  endl; 

#define GET_TASK_PARAM_FLOAT( param, default, min, max) \
    GetTaskParameter( #param, param, default); \
    if( param<min || param>max ) param = default; \
    if( (param!=default) || ReddragonTrace ) cout << #param << " = " << param <<  endl; 




enum HMM_DIAG_TYPE
{
    HMM_DIAG_TYPE_CAL,
    HMM_DIAG_TYPE_CHECK,
    HMM_DIAG_TYPE_VERIFY,
    HMM_DIAG_TYPE_NUM
};

enum DRAGONRF_CALFILE_STATUS
{
	DRAGONRF_CALFILE_OK,
	DRAGONRF_CALFILE_EXPIRED,
	DRAGONRF_CALFILE_NOT_CALIBRATED
};

typedef EnumS<DRAGONRF_CALFILE_STATUS>  DragonRFCalFileStatusS;

using namespace UTL;

class HMMBase : public DCVBase //LTXC::DCVAPI::DcvTaskBase  
{
public:
    HMMBase();
    ~HMMBase();

protected:
    DCV::UnisonDlog* pDatalogger;                   // Generic datalogger: new'd in the constructor and deleted in the destructor
    StringS HMMDiagName;                            // assigned in the constructor and used by all tasks to inform the datalogger of the DiagName.

    static BoolS DoGroupSerialMeasure;              // assigned in the RF32SetupTask to it's DoGroupSerialMeasure characterization parameter and used by each task to override it's own DoSerialMeasure characterization parameter
    static RFAutoCalStatusS CalLbStatus;             // Return value from RF.OpenAutoCalLoadBoard(). Assigned in the HMMSetupTask or other tasks. Closed in HMMCleanupTask.  
    static BoolS CalConfigPass;                     // Return value from ConfigureCalObj()...true means the configuration passed.

    static StringS UserCalModeString;                       // assigned in ConfigureCalObject() based on forceFullCal OpVar, FULL or SMART
    static RFCalibrationScopeS UserCalMode;                  // assigned in ConfigureCalObject() based on forceFullCal OpVar
    static StringS EngineeringCalModeString;                // assigned in ConfigureCalObject() based on Sequential Characterization Parameter, SERIAL or PARALLEL
    static RFEngineeringCalibrationModeS EngineeringCalMode;// assigned in ConfigureCalObject() based on Sequential Characterization Parameter
    static RFEngineeringCalibrationModeS PreviousCalMode;   // LoadEngineeringCalMode(PreviousCalMode) in TaskCleanup
    BoolS UseServiceFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    BoolS UseDefaultFFF;                            // assigned by Opvar or InstrumentSpecificGlobalVariable
    StringS OpVarName;                              // used multiple times when getting OpVar values

    static BoolS UseOpToolOpVars;                   // assigned by HMMSetupTask - when set to true in the Optool, DCV programs will use Optool OpVars in place of Characterization Parameter variables with the same name.                                                    // Note that in the SMC+, when the Optool is not present or UseOpToolOpVars is set to false, Characterization Parameter variables will be used
    static BoolS TaskSetupPass;                     // assigned by HMMSetupTask TRUE by default - TRUE = Task Setup passed.
    static BoolS ContinueOnSetupFail;               // assigned by HMMSetupTask - TRUE = Continue Checker Tests on HMMCheckSetup fail.
    static BoolS FactoryMode;                       // assigned in GetGlobalOptions() 
    static BoolS ExpandedDatalog;                   // assigned in GetGlobalOptions() 
    static BoolS ResumeCal;                         // assigned in GetGlobalOptions() 
    static BoolS ForceFullCal;                      // assigned in GetGlobalOptions()
    static BoolS DoSerialMeasure;                   // assigned in the <Diag>SetupTask by DoSerialMeasure Characterization Parameter
    static BoolS AlwaysSaveCalFile;                 // assigned in the CalSetupTask by AlwaysSaveCalFile Characterization Parameter                                    
    static BoolS HMMTrace;                          // assigned by HMMSetupTask using it's HMMTrace Characterization Parameter (for verbose task tracing purposes) used in DCV_TASK_TRACE macro and HMM_TRACE macro
    static BoolS DRVTrace;                          // assigned in the SetupTask by DRVTrace Characterization Parameter                                    

    static StringS WdspHwType;
    static StringS DigHBHwType;

    static StringS TesterNameStr;       // assigned in the <Diag>SetupTask and available to all diags - example "rxrack3".
    static StringS Brick1SnRevStr;      // assigned in the <Diag>SetupTask and available to all diags - example "12345678_AB".
    static StringS Brick2SnRevStr;      // assigned in the <Diag>SetupTask and available to all diags - example "12345679_AB".
    static StringS SysIdStr;            // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SysIdStr_NS;          // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".
    static StringS StartTimeStr;        // assigned in the <Diag>SetupTask and available to all diags - Current Date & Time as string using the format YYYYMMDD_HHMM  using 24-hour clock.
    static StringS SysIdStr_StartTimeStr;     // Consists of TesterNameString and BrickSnRevStrings assigned in the <Diag>SetupTask and available to all diags - example "rxrack3 12345678_AB 12345679_AB".
    static StringS SysIdStr_StartTimeStr_NS;  // Consists of TesterNameString and BrickSnRevStrings (no spaces) assigned in the <Diag>SetupTask and available to all diags - example "rxrack3_12345678_AB_12345679_AB".

    static FloatS MaxSourceLevel;                   // dB, Maximum Level to be programmed by external source to avoid compression for Cal and Verify
    static FloatS MinSourceLevel;                   // dB, Minimum Level to be programmed by external source to avoid inaccuracy for Cal and Verify

    static FloatS MeasureLevelBelowMax;             // dB, Used by Scalar Measure RF, IF and IFFreq so that ScrRefTable levels are coordinated

    BoolS GetResumeCal();           // get SMC+ Instrument specific Variable or Optool OpVar 
    BoolS GetForceFullCal();        // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetExpandedDatalog();     // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseServiceFFF();       // get SMC+ Instrument specific Variable or Optool OpVar
    BoolS GetUseDefaultFFF();       // get SMC+ Instrument specific Variable or Optool OpVar
                                    
    void GetGlobalOptions();        // Encapsulates getting all of the global option ( FactoryMode, ResumeCal, ForceFullCal, ExpandedDatalog )

    void Inventory();               // Checks the inventory and reports to the dataviewer
    void InventoryAWGs();
    void InventoryDIGs();
    void InventoryGENs();
    void InventoryBRICKs();
    void Identification();

    // Delay variables
    static FloatS InitializeDelay;
    static FloatS LBConnectDelay;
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

    // Hardware Setup
    // Called from TaskSetup in Check, Cal and Verify programs
    void TaskGroupSetup( HMM_DIAG_TYPE diagType);                 

    // Hardware Cleanup 
    // Called from TaskSetup in Check, Cal and Verify programs
    void TaskGroupCleanup(bool is_reset, HMM_DIAG_TYPE diagType); 

    // Check the distribution module monitors and datalog. Used in Setup task of Cal and Verify
    void CheckTempMonitors();       

    // Turns on the Loadboard Power
    // Turns on 48V, 15V and 5V power and waits 20sec
    void TurnOnLoadboardPower();   
    
    // Open the HMM Loadboard
    void OpenLoadboard();                              

    // Configure the CalObject
    // Uses current values of properties ForceFullCal and ResumeCal from Global Options .
    // Uses current value of property DoSerialMeasure set from the tasks Characterization Parameters.
    bool ConfigureCalObject( HMM_DIAG_TYPE diagType); 

    // Get calfactors from Loadboard
    FloatM1D GetCalLbS12Mag(  const PinML& msrPorts, const FloatM1D& frequencies );

    // Get the SVM Tolerance from what was read from the xml file here
    FloatS HMMMeasureVerifyGetTolerance( float Frequency, float level );

    //This method plots a time domain and frequency domain plot for each port in the port list, for debug purposes.
    //This method is intended to be called on a very limited basis.
    //"enable" should be for a single level and frequency, otherwise you will be overwhelmed with plots
    void ReadTimeAndFreqDomainAndPlot( bool enable, const PinML& msrPorts, StringS& conditionsString );

    // Returns the brick and module for the msrPort
	bool GetBrickModuleMonitor( PinML msrPort, RF_BRICK& brick, RF_MODULE& module, RF_HMM_MONITOR& monitor);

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
                        const UTL::BoolS enablePlot = true,
						const UTL::BoolS enableLabelNumbers = true
						);


    // Calculates Statistics on an Array and displays in the dataviewer for debug purposes.
    // If there are empty rows they will be removed so that they will not be counted
    void StatisticsOfFloatS2DArray( 
                        const UTL::FloatS2D& inArray,          // S2D inArray[width][length]
                        const UTL::IntS width,                 // dim1, Columns, 1 xaxis + N yaxis + 2 limits
                        const UTL::IntS length,                // dim2, Rows, length of inArray
                        const UTL::FloatS emptyVal             // initial value to be used to identify empty rows
                        );

    ////////////////////////////////////////
    // Digital Down Conversion Functionality
    ////////////////////////////////////////
    // 
    // The following methods are used setup and use the Digitizer's Digital Down Conversion capabilities.
    // The intention is to reduce the total time to make a sequence of digitizer measurements that are performed in a loop.
    // The triggered readings are stored in the digitizers until the loop is complete.
    // After the loop is complete the digitizers readings are retreived and converted into an array of parallel readings that would be equivalent to an array of individually digitizers measurements.
    // 

    // Get the Sampling Plan parameters to be used for harmonic measurements
    void GetSamplingPlan( IntS& planNum, FloatS& fRes, FloatS& freqC0, IntS& numC0, FloatS& freqC1, IntS& numC1, bool &hasConverter1, FloatS& fNom, FloatS& fStep);

	DragonRFCalFileStatusS GetRFCalFileStatus(StringS &msgString);  

	int CalculateBin(int    NumSamples, // (in)    number of samples
					 double Fs,         // (in)    sampling frequency
					 double Ftone);     // (in)    desired tone frequency


    //need to dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
    void dlogHmmSlot(bool taskPass, IntS testId);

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

    // IF and IFF
    static FloatS RefRFFreq; 

    // Get the HMM CalObject instance
    UTL_CAL_OBJECT* getHMMCalObj();

    const bool hmmPortValid(const int portFromBoardChannel);

    static int hmmPinToCalPort(const utl_PinSRec&);

    const std::string getDigType();
    const std::string getRfType();
}; // end class HMMBase

fffMap MapFFFRemoveBelow8GHzAbove18Ghz(fffMap origMap); // remove <8GHz and >18GHz for HMM Harmonics
fffMap MapFFFRemoveBelow50MHzAbove8Ghz(fffMap origMap); // remove <50MHz and >8GHzfor HMM Fundamental     
