// Copyright (C) Cohu Corporation 2023
//               All Rights Reserved
// Author: MK
// Date: May 1, 2023
// File: RFMUXCalScalarMeasurePath.cpp
// Description: RFMUX DCV source file
// 

#include <math.h>
#include "RFMUXCalScalarMeasurePath.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]
#include "../../common/support/RFInitializeFunctions.h"
#include "common/RFMUXMeasureAlgs.h"
#include "rfmux_config.h"

using namespace DCV;  // DCV Namespace
using namespace UDS;
using namespace std;
using namespace REDDRAGON;
using namespace RFMUX;

static int gPlotArrayWidth = 35;	   // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static StringS1D gplotGainSuffix(gPlotArrayWidth, "+32");
static int gPlotArrayLength = 10001;	   // 10GHz/1MHz = 10000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 10000=10GHz
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 9;

static FloatS2D DigGainPath1PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath2PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath3PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath4PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath5PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath6PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath7PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath8PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath9PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(gNumPlotArrays);

const int LEN_LNR_FREQ = 11;
const int LEN_PATH = 4;
const int REDDRAGON_MEASURE_PATH_FREQUENCIES = 13;
    
std::vector<double> GetInputMsrLevels(double frequency)
{
    static double Level_LNR[LEN_LNR_FREQ][LEN_PATH] =
    {
     //path1 path2 path4 path5  
       { -200, -200,  -200,  -200 },// 25 frequency (<= GHz) path = 4   //dont run offset cal 25MHz and below  
       { -32, -13,  10,  23 },// 599 frequency (<= GHz) path = 4
       { -32, -13,  10,  23 },// 1
       { -32, -10,  10,  23 },// 2
       { -30, -10,  10,  23 },// 3
       { -30, -10,  10,  23 },// 4
       { -24, -10,  10,  23 },// 5
       { -23, -4,   10,  23 },// 6
       { -23, -4,   14,  23 },// 7
       { -17, -4,   14,  23 },// 8
       { -17, -1,   17,  23 } // 9
    };
    
    std::vector<double> msrLevels;
       
    static double measure_frequency_list[REDDRAGON_MEASURE_PATH_FREQUENCIES] = { 25e6, 599.9e6, 1.0e9, 2.0e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9, 7.0e9, 8.0e9, 9.0e9, 10.0e9 };
    
     // find frequency index
     int frequency_index = 0;
     for (frequency_index = 0; frequency_index < (REDDRAGON_MEASURE_PATH_FREQUENCIES - 1); ++frequency_index)
         if (frequency <= measure_frequency_list[frequency_index])
             break;
      
    double* levels = Level_LNR[frequency_index];
    for(int index = 0; index < LEN_PATH; index++)
    {
        msrLevels.push_back(levels[index]);
    }
    return msrLevels;

}

void RFMUXCalScalarMeasurePath::InitParams()				// Used to initialize Task data
{
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedFreq", "0 = All, Value=Freq(Hz); for example enter 7.2e9 for 7.2GHz", FloatS(0.0));    
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(10));
    AddCharParameter( "EnablePlotDig", "True=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter( "MsrLevelBelowNom", "Measurement Input Level Below the Max Path Level in dB", FloatS(0.0));
//    AddCharParameter( "TaskIsInCalMode", "True=CalMode, False=VerifyMode", BoolS(true) );
    AddCharParameter( "DoSerialScaMsrPath", "False=Parallel", BoolS(true));
//    AddCharParameter( "DoRefMeasurements", "True=Do Source Reference Measurements", BoolS(false));
    //AddCharParameter( "DoDDC", "True=DDC", BoolS(true));
    AddCharParameter( "DigAverages1", ">=1, for Frequencies <4GHz", IntS(32));      //64  
    AddCharParameter( "DigAverages2", ">=1, for Frequencies >=4GHz", IntS(64));   //1024    
    AddCharParameter( "RunOffsetCalOnly","True=offset cal on (apply delta gain from RedDragon calibrated measurements)", BoolS(false));

	ArrayOfDigGainPathPlotArrays[0]=DigGainPath1PlotArray;
	ArrayOfDigGainPathPlotArrays[1]=DigGainPath2PlotArray;
	ArrayOfDigGainPathPlotArrays[2]=DigGainPath3PlotArray;
    ArrayOfDigGainPathPlotArrays[3]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[4]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[5]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[6]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[7]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[8]=DigGainPath4PlotArray;

}


void RFMUXCalScalarMeasurePath::TaskSetup()				// Hardware setup
{
	// Hardware setup should be done here.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
	
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasurePath::TaskSetup", "EXIT");
        return;
    }

    GET_CHAR_PARAM_INT( SelectedFilterCombo, 0, 0, 17)
    GET_CHAR_PARAM_INT( SelectedPath, 0, 0, 9)
    GET_CHAR_PARAM_FLOAT( SelectedFreq, 0.0, 0.0, 8.5e9)
    //GET_CHAR_PARAM_INT( SelectedFreqRange, 0, 0, 2)
    SelectedFreqRange = 1;
    GET_CHAR_PARAM_FLOAT( DebugFreq, 0, 0, 10.0e9)
    GET_CHAR_PARAM_INT( NumDebugFreqs, 10, 2, 100)
    GET_CHAR_PARAM_BOOL( EnablePlotDig, false)
    GET_CHAR_PARAM_FLOAT( MsrLevelBelowNom, 0, -100, +100)
    //GET_CHAR_PARAM_BOOL( TaskIsInCalMode, true)
    TaskIsInCalMode = true;
    GET_CHAR_PARAM_BOOL( DoSerialScaMsrPath, true)
    //GET_CHAR_PARAM_BOOL( DoDDC, true)
    DoDDC = true;
    //GET_CHAR_PARAM_BOOL( CableCal, false)
    CableCal = false;
    //GET_CHAR_PARAM_BOOL( DoRefMeasurements, false)
    DoRefMeasurements = false;
    //GET_CHAR_PARAM_BOOL( UseExtSourceAbove6GHz, false) 
    UseExtSourceAbove6GHz = false;
    //GET_CHAR_PARAM_FLOAT( SrcRefDigSettleDelay, 0, 0, 100.0)
    SrcRefDigSettleDelay = 0.0;
    GET_CHAR_PARAM_INT( DigAverages1, 32, 1, 4096)  //64
    GET_CHAR_PARAM_INT( DigAverages2, 64, 1, 4096)//1024
    GET_CHAR_PARAM_BOOL( RunOffsetCalOnly, false);

    //GET_CHAR_PARAM_INT( PwrAveragesExt, 1, 1, 16)
    PwrAveragesExt = 1;
    // Setup and Open a CSV characterization file
    StringS charactrizationFileName = "";
    if( TaskIsInCalMode)
    {
        charactrizationFileName = "/tmp/RFMUX_Cal_MsrPath_Characterization_Data.csv";
    }
    else
    {
        charactrizationFileName = "/tmp/RFMUX_Vrf_MsrPath_Characterization_Data.csv";
    }
    pcsvFile->Open( charactrizationFileName); 
    pcsvFile->Clear();

}


void RFMUXCalScalarMeasurePath::DCVTaskExecute()		 // Used to execute a Task
{
	// trace Internal Task Name 
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
	
	//skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasurePath::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	// Note: Global Options are set by REDDRAGONCalSetup task
	// Note:  ReddragonTrace and DoSerialMeasure are set by REDDRAGONCalSetup task
	// Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_START
	// Note: UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in REDDRAGONCalSetup task.
	// Note: CalObject is configured by REDDRAGONCalSetup task
	// Note: REDDRAGON AutoCalLoadBoard is opened by the REDDRAGONCalSetup task

    // Clear the plot arrays when plotting
    for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++)
        for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++)
            for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++)
                ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;


	// Use generic datalogger
	pDatalogger->useRegistry(RFMUXCalRegistry);
	pDatalogger->DLogTestTitle("RFMUXCalScalarMeasure_Path");

    int pwrAvgs = 1;
    IntS maxFreqRngNum = 1;

    FloatS maxFreqRng2 = 8.0e9; // Max Freq for freqRng2 (Vaunix)
    FloatS maxMsrFreq = maxFreqRng2;
    RFMUX_TRACE_VAL(maxFreqRng2)
    
    //------------------------------------------------
    // Set All RF Hardware to a known default condition
    //------------------------------------------------    
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    RFMUX_TRACE_COUT << "RFDIAG.GetMaxMeasureFrequency();" << endl;
    IF_TESTER maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
    RFMUX_TRACE_VAL(maxMsrFreq)

    if( (maxMsrFreq == maxFreqRng2) || UseExtSourceAbove6GHz)
    {
        maxFreqRngNum = 2;
    }
    RFMUX_TRACE_VAL(maxFreqRngNum)
    // reset RD
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL); //rd
        
        //-------------------------------
        // RFDIAGDigitizer Class instantiation doesn't work in RF_SYSTEM_RFMUX, so do it here
        //-------------------------------
        if( RFFunctions::pRFDiagDig==NULL)
            RFFunctions::pRFDiagDig = new RFFunctions::RFDIAGDigitizer;
          
    ResetMuxesAndPorts(); //this func resets RD HW and sets RF_SYSTEM_RFMUX at the end    
                        
    RFFunctions::Initialize( 
                        RF_SYSTEM_RFMUX,       // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        RF_INITIALIZE_FULL,        // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        TaskIsInCalMode,                 // BoolS inCalMode:               True=CalMode, False=VerifyMode
                        RF_NOMINAL_CAL_FACTOR_ALL_MSR, // RFNominalCalFactorS nomCalFac: RF_NOMINAL_CAL_FACTOR_NONE ...
                        1.0,                       // FloatS rfInitDelay:            Delay after RFInitialize
                        5.0,                       // FloatS dspTimeOut:             Delay in seconds
                        false,                     // BoolS resumeCal:               True=resume current cal, False=start new cal
                        false /* intentionally */, // BoolS forceFullCal:            True=FullCal, False=IncrementalCal
                        UseServiceFFF,             // BoolS useServiceFFF:           True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
                        UseDefaultFFF,             // BoolS useDefaultFFF:           True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
                        UseIncrementalFFF,
                        DoSerialMeasure,           // BoolS doSerialMeasure:         True=Get one pin at a time from the CalObject, False=multiple pins        
                        ExpandedDatalog,           // BoolS expandedDatalog:         True=datalog supporting information, False=do not
                        RfmuxTrace,                // BoolS dcvTrace:                True=call trace macros, False= don't call trace macros      
                        RFDumpTrace,               // BoolS drvTrace:                True=setup driver debug tracing, False=turn off drive debug tracing
                        false                      // BoolS useAppsDlog:             True=Apps datalogger, False=DCV datalogger
                      );
    
    
    IF_TESTER TIME.Wait( InitializeDelay );
    
    //------------------------------------------------
    // Set Serial/Parallel measurement mode
    //------------------------------------------------
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup

    RFMUX_TRACE_COUT << "DoSerialScaMsrPath = " << DoSerialScaMsrPath << endl;
    if( DoSerialScaMsrPath==true)
    {
        pRFMUXCalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
        pDatalogger->DLogTestMessage(1, "SERIAL" );
    }
    else
    {
        pRFMUXCalObj->LoadEngineeringCalMode( RF_ENG_CAL_PARALLEL );
        pDatalogger->DLogTestMessage(1, "PARALLEL" );
    }

    //------------------------------------------------
    // DLog for DDC vs NON-DDC
    //------------------------------------------------

    if( DoDDC) 
        pDatalogger->DLogTestMessage(1, "DDC");
    else 
        pDatalogger->DLogTestMessage(1, "Non-DDC");

    // Get Characterization Parameters 
    bool useDebugFreq = ( DebugFreq>=10.0e6 && DebugFreq<=10.0e9);
    RFMUX_TRACE_COUT << "useDebugFreq = " << useDebugFreq << endl;

    int filterComboToPlot(8);
    
    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
   
    // discriminator is determined by path and frequency
    // path is looped
    // port is looped

    if(!RunOffsetCalOnly)
    {
      //---------------
      // Get Port List
      //---------------
      //determine the CalList of ports and freqM1D from the CalObject
      RFMUX_TRACE_COUT << "GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveNonRFMUXPorts);" << endl;
      pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts); 
    
      //-----------
      // Port Loop
      //-----------
      RFMUX_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
      unsigned int portsIndex = 0;
      for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
           calListIter != pCalList->end();
           calListIter++, portsIndex++ )
      {
    
                    TestFreqPortStructure calStruct = (*calListIter);
                    
                    UnsignedS numPinSets = pCalList->size();
                    RFMUX_TRACE_COUT << "numPinSets = " << numPinSets <<  endl;
                    if(numPinSets < 1) {
                        cout << "CalScaMeasPath Cal Port List Has No Ports\n";
                        continue;
                    }                
                    
                    PinML msrPorts = calStruct.Ports;
                    PinML srcPorts = calStruct.PairedPort;
    
                    RF_BRICK brick;
                    RF_MODULE module; 
                    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                    UnsignedS numbricks = RFDIAG.GetNumBricks();                          
                    GetBrickAndModule(msrPorts, brick, module);     //msrPorts.Print();srcPorts.Print();
                    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
                    UnsignedS numMsrPorts = msrPorts.GetNumPins();  //numMsrPorts.Print();
                    UnsignedS numSrcPorts = srcPorts.GetNumPins();
                    
                    // allow for selecting an individual path (skip non-selected paths)
                    PinM msrPort1 = msrPorts[0];
                    PinM msrPort2 = msrPorts[0];
                    if(numMsrPorts>1) msrPort2 = msrPorts[1];
                    IntS Port1NumI=IntS(GetChanFromPinM(msrPort1));
                    IntS Port2NumI=IntS(GetChanFromPinM(msrPort2));
                    
                    if(!RFMUXBase::isPortSelected(Port1NumI)){
                        cout << "Measure port " << Port1NumI << " not selected, skipping." << endl;
                        continue;
                    }
                    if(!RFMUXBase::isPortSelected(Port2NumI)){
                        cout << "Measure port " << Port2NumI << " not selected, skipping." << endl;
                        continue;
                    }
                    
        cout << "\nCalibrating measure port " << msrPorts << " using source port " << srcPorts << endl;
    
        //-----------
        // Path Loop
        //-----------
        PinML pairedSrcPorts = srcPorts;    
        RF_RCV_PATH startPath = RF_RCV_PATH_1;
        RF_RCV_PATH stopPath = RF_RCV_PATH_8;
                       
        for( RF_RCV_PATH path = startPath; path <= stopPath; path=RF_RCV_PATH(path+1) )  
        {
            bool isIncident = (path==RF_RCV_PATH_6) || (path==RF_RCV_PATH_7);
            int levelIndex = (int)(RF_RCV_PATH_8) - (int)(path);
            int levelNum = levelIndex+1;
                                
            // allow for selecting an individual path (skip non-selected paths)
            bool isSelectedPath = SelectedPath==IntS((int)path);
            if ( ( SelectedPath!=0  && !isSelectedPath ) )
            {
                cout << "Skipping Path " << IntS((int)path) << endl;
                continue;
            }
                                                   
                                                    
            RFMUX_TRACE_COUT << "---------------------------path" << path << "----------------------- " << endl;
                        
    
          //---------------
          // FreqRange Loop
          //---------------
        
          // freqRng1 is 600MHz to 8.5GHz using 12GHz Gen
          // freqRng1 is 600MHz to 6.0GHz using 6GHZ Gen
          // freqRng2 is >6GHz to 8.0GHz using Vaunix Gen
          for( IntS freqRngNum = 1; freqRngNum<=maxFreqRngNum; ++freqRngNum)
          {
            // Vaunix
            if( freqRngNum==2)
            {
                //useVaunix=true; // equivalent to freqRngNum==2
                DoRefMeasurements = false;
                pwrAvgs = PwrAveragesExt; 
            }
            else
            {
                //useVaunix=false; // equivalent to freqRngNum==1
                pwrAvgs = 1;
            }
            RFMUX_TRACE_VAL(freqRngNum)
            //RFMUX_TRACE_VAL(useVaunix)
    
            // Skip non-selected Freq Ranges
            RFMUX_TRACE_VAL(SelectedFreqRange)
            bool isSelectedFreqRange = (SelectedFreqRange == freqRngNum);
            RFMUX_TRACE_VAL(isSelectedFreqRange)
            if( SelectedFreqRange!=0  && !isSelectedFreqRange  )  // 0 = do all freq ranges
            {
                cout << "Skipping Non-Selected Frequency Range " << freqRngNum << endl;
                continue;
            }
    
            //------------------
            // FilterCombo Loop
            //------------------
            
            // Get the appropriate filter combo indexs for WDSP or DIGHB
            FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
            BoolS isFactory = RFMUXBase::FactoryMode;
    
            for(auto fCIndex : calibratedFilterCombos)
            {
                //FCDigSettings fcDigSettings = GetAllDigParams().srcRef_DigSettings[1];//GetFilterComboSetups(fCIndex);
                
                int fCNum = fCIndex +1;
                
                RFMUX_TRACE_COUT << "**FilterCombo Cal Loop " << IntS(fCNum) << endl;
    
                
                filterComboToPlot = fCNum; // Filter Combo data to plot, last one wins
                IntS fCNumS = fCNum;
                RFMUX_TRACE_VAL(fCNum)
    
                    
                // Skip FC1 unless in Factory Mode
                if(!isFactory && fCNum == 1){
    
                    RFMUX_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
                    continue;
                }
    
                // Skip Non-selected Filter combos
                if( (SelectedFilterCombo!=0 && SelectedFilterCombo!=fCNum) )
                {
                    RFMUX_TRACE_COUT << "Skipping FilterCombo Number " << IntS(fCNum) << endl;
                    continue;
                }
                
          
                    if( TaskIsInCalMode )
                    {
                        if(CableCal)
                        {
                             // CalMode delta gain     
                            cout << "Applying PORTEXP_NOMINAL_MSR_RF_PATH_GAIN Calfactors" << endl;
                            IF_TESTER RFDIAG.UseNominalCalFactor( PORTEXP_NOMINAL_MSR_RF_PATH_GAIN );                   
                        }
                        else
                        {
                            // CalMode full path gain       
                            //cout << "Applying Nominal Msr Calfactors" << endl;
                            IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );  
                        }                  
                    }
                    else
                    {
                        // Verify Mode
                        cout << "Applying Actual Msr Calfactors" << endl;
                        IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );
                    }
                
        
    
                //---------------------------
                // open the AutoCalLoadBoard 
                //---------------------------
            
                RFMUX_TRACE_COUT << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
                if( AutoCalLbStatus!=RF_AUTOCAL_OK)
                {
                    RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
                    IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
                    RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
                }
                IF_TESTER if( AutoCalLbStatus!=RF_AUTOCAL_OK )
                    throw TaskIncompleteException( "CalScaMeasRFDDC Auto Cal Loadboard Not Open" );
        
    
                    // XY: When the first port or selected port is run, setmux on adjacent brick to avoid loading issue. 
                    //     Otherwise LO generator level is off for the first port. Remove after this is root caused.
                    if(portsIndex == 0 && numbricks == 2)
                    {
                        RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                        RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_INPUT_A, (FloatS)0.0 /*Input DSA */, module, (FloatS)0.0 /* Output DSA */, false /* Gain */);
                        RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                    }
    
                    FloatM1D validFreqs;
                    int numValidFreqs = 0;
                    FloatM1D msrFreqsM1D = calStruct.FrequencyList;
                    //check if frequency is supported by filter combo currently being looped, if not, skip and remove from freq list
                    for(int i = 0; i < msrFreqsM1D.GetSize(); ++i)
                    { 
                        if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, msrFreqsM1D[SITE_1][i], filterComboDecision))
                        {
                            RFMUX_TRACE_COUT << "freq not supported by filter combo " << fCNum << ", removing " << msrFreqsM1D[SITE_1][i] << endl;  
                            continue;
                        }
                        else
                        {
                            validFreqs.Resize(numValidFreqs + 1);
                            validFreqs[SITE_1][numValidFreqs] = msrFreqsM1D[SITE_1][i];
                            ++numValidFreqs;
                        }
                    }
                    
                    if(numValidFreqs == 0)
                    {
                        RFMUX_TRACE_COUT << "filter combo " << fCNum << " has no supported freqs, skipping port " << msrPorts << endl;
                        continue;
                    }
                    
                    msrFreqsM1D = validFreqs;
    
                    FloatS1D origFreqList = msrFreqsM1D[SITE_1];
    
                    IFFilterCombo filterCombo = REDDRAGON::filterCombos[fCIndex]; // fCIndex 7 is Filter Combo number 8
                    
                    // LOOP discr            
                    for (int discInt = RF_PORT_DISCRIMINATOR_3_2GHZ; discInt < RF_PORT_DISCRIMINATOR_NUM; ++discInt)
                    {
                    
                        RF_PORT_DISCRIMINATOR discriminator = static_cast<RF_PORT_DISCRIMINATOR>(discInt);
                        msrFreqsM1D =   GetDiscCalFrequencies(discriminator, origFreqList, false);
                        int numFreqs = msrFreqsM1D.GetSize();
                        
                        if(numFreqs == 0)
                            continue;
                        
                        RFMUX_TRACE("numFreqs", numFreqs);
                        RFMUX_TRACE("msrFreqsM1D", msrFreqsM1D);
        
                        // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
                        if( useDebugFreq )
                        {
                            if(NumDebugFreqs<2)
                            {
                                NumDebugFreqs = 2;
                            }
                            msrFreqsM1D.Resize( NumDebugFreqs );
                            numFreqs = msrFreqsM1D.GetSize();
                            for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
                            {
                                msrFreqsM1D.SetValue( fIndex, DebugFreq );
                                RFMUX_TRACE_COUT << "msrFreqsM1D[" << fIndex << "] = " << msrFreqsM1D[fIndex] << endl;
                            }
                        }
                        RFMUX_TRACE_COUT << "numFreqs = " << numFreqs << endl;
                        RFMUX_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
                        RFMUX_TRACE_COUT << endl;
                        RFMUX_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
                        RFMUX_TRACE_COUT << "---------------------------msrPorts" << msrPorts << "----------------------- " << endl;
                        RFMUX_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
                        RFMUX_TRACE_COUT << "msrPorts = " << msrPorts << endl << "srcPorts = " << srcPorts << endl;
        
                        // Calfactor Keys
                        int digConverterKey =  HB_CONVERTER_400MHZ; //only 400MHz is used in RD
                        
                        int digFilterKey;       
                        if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 300e6)
                        {
                          digFilterKey = HB_FILTER_BP_300MHZ;
                        }
                        else if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 150e6)
                        {
                          digFilterKey = HB_FILTER_BP_150MHZ;
                        }
                        else
                        {
                          digFilterKey = HB_FILTER_BYPASS;
                        }
                               
                        RF_MSB_FILTER msbFilter =  filterCombo.msbFilter;
                        RF_PORT_FILTER portFilter = filterCombo.portFilter;
                        RF_PORT_DIPLEXER portDiplexer = filterCombo.diplexer;
    
                        
                            // Scalar Conditions
                            double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
                            
                            if ( fCNum ==1 || fCNum== 17 )
                                maxSourceLevel = 15.0; //added loss in FC1/17
                            
                            double nom10dBThru = -10.0;
    
                            // Incident Conditions - Paths RF_RCV_PATH_6 and RF_RCV_PATH_7
                            if( isIncident )
                            {
                                // source on the same port as measure
                                srcPorts = msrPorts;                            
                                // incident measurement does not go through the ALB
                                nom10dBThru = 0.0;
                            }
                            else
                            {
                                srcPorts = pairedSrcPorts;
                            }
    
                            //-------------
                            // Define Setup
                            //-------------
                            
                            RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
                            RF.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE);
                            RF.ResolveSetup("ScaMeasRFSetup");
                            
                            IF_TESTER if( RFDIAG.GetSetupResolved()==false )  //if valid digitizer
                                throw TaskIncompleteException( "CalScaMeasRFDDC Setup is invalid" );
                                
                            RF.SelectSetup("ScaMeasRFSetup");
                            
                            // Avoid slamming digitizer input
                            RFMUX_TRACE_COUT << "RF.SetSource( srcPorts, -119.0, 600.0e6) " << endl;
                            IF_TESTER RF.SetSource( srcPorts, -119.0, 600.0e6);                        
    
    
                            //-----------------------------
                            // AutoCalLoadBoard connections
                            //-----------------------------
                            
                            if( isIncident )
                            {
                                RFMUX_TRACE_COUT << "RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_50OHM) " << endl;
                                IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_50OHM);
                            }
                            else
                            {
                                RFMUX_TRACE_COUT << "RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB) " << endl;
                                IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU); 
                            }
                            
                            
                            IF_TESTER TIME.Wait( ALBConnectDelay ); 
    
                            //------------------------------------
                            // Frequency Loop - Fill Measure Array
                            //------------------------------------
            
                            //DiscrCrossOver_PreFreqLoop();
                            for( int f=0 ; f < numFreqs ; f++)
                            {
                                RFMUX_TRACE_COUT << "---------------------------f" << f << "------Measures with Digitizer ----------- " << endl;
            
                                FloatS freqS = msrFreqsM1D[SITE_1][f]; 
                                // Skip non-selected frequencies
                                if((SelectedFreq > 0.1) && (SelectedFreq != freqS))
                                {
                                    cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                                    continue;
                                }                            
            
                                //check if frequency is supported by filter combo currently being looped, if not, skip
                                if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, freqS, filterComboDecision))
                                {
                                    RFMUX_TRACE_COUT << "freq not supported by filter combo " << fCNum << ", skipping " << freqS << endl;
                                    continue;
                                }
                                FloatM1D freqM1D(numMsrPorts) ;
                                freqM1D = double(freqS);  // each port is at the same frequency
                                //frequencyArrayM1D[f] = freqM1D;
                                RFMUX_TRACE_COUT << "freqS = " << freqS << endl;
            
                                unsigned int mHzNum = (unsigned int)(freqS/1.0e6 ); 
                                unsigned int mHzIndex = mHzNum -1;
     
                                 //-------------------------
                                // Set Digitizer Properties
                                //-------------------------  
                                int ddcBin = 0;
                                SetDigProperties(pDigitizer, msrPorts, fCNum, ddcBin);
            
                                // Digitizer RF Frequency
                                pDigitizer->RFFrequency = freqM1D;
                                    
                    
                                // Discriminator for path
                                // RF_PORT_DISCRIMINATOR discriminator = DiscrCrossOver_StartFreqLoop( freqS);
                                // RFMUX_TRACE_COUT << "discriminator = " << discriminator << endl;
            
                                //------
                                // Level
                                //------
            
                                // Determine Max Measure Input Level for the Path
                                FloatS nomMsrLevelS = 0.0;
                                //IF_TESTER nomMsrLevelS = RFDIAG.GetMeasureMaxLevel(path, freqS); // TODO replace
                                nomMsrLevelS = GetMsrPathNomLevelIn( path, freqS, RF_HIGH_PRECISION, fCNum); // +4dBm at Digitizer
                            
                                FloatM1D msrPoint1LevelsM1D(numMsrPorts);
                                FloatM1D nomPoint1LevelsM1D(numMsrPorts);
                                FloatM1D srcPoint1LevelsM1D(numMsrPorts);
                                nomPoint1LevelsM1D = double( nomMsrLevelS);
                                double srcdsa;
                                RF_SRC_PATH srcpath;
                                FloatM1D refvalues(REF_ARRAY_SIZE, 0.0);
                                // MK: we overrange dig on incident msr path 6
                                if (isIncident)
                                    Point1BelowMaxMeasLevel_dB = MsrLevelBelowNom + 4;
                                else
                                    Point1BelowMaxMeasLevel_dB = MsrLevelBelowNom; 
                                     
                                // Determine Point1 source Levels .
                                double msrPoint1Level = double( nomMsrLevelS - Point1BelowMaxMeasLevel_dB);  //Point1BelowMax = 0 unless Char Param overrides
                                double srcPoint1Level = msrPoint1Level - nom10dBThru;  //THIS is the Source Level, nom10dB = -10.0
                                if( srcPoint1Level > maxSourceLevel) 
                                    srcPoint1Level = maxSourceLevel;
                                    
                                // MK: we should limit  srcLevel based on PME max spec Level 
                                if (freqS<4_GHz && srcPoint1Level>6_dBm)
                                    srcPoint1Level = 6_dBm;                                                        
                                else if (freqS<6_GHz && srcPoint1Level>5_dBm)   
                                    srcPoint1Level = 5_dBm; 
                                else if (freqS<8.501_GHz && srcPoint1Level>2_dBm)
                                    srcPoint1Level = 2_dBm;    
                                     
                                srcPoint1LevelsM1D = srcPoint1Level;                           
    
    
                                // Get autocal loadboard thru magnitude factors 
                                FloatM1D lb_s12MagsM1D( msrPorts.GetNumPins(), 0.0);
                                if( isIncident )
                                {
                                    // lb_s12MagsM1D is zero
                                }
                                else
                                {
                                    lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                                }
                                                         
                            
                                RFMUX_TRACE_COUT << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                                
                                // Determine Point1 measure levels
                                msrPoint1LevelsM1D = srcPoint1LevelsM1D + lb_s12MagsM1D;
                                
                                // Digitizer Level In
                                pDigitizer->Level = msrPoint1LevelsM1D;
                                
                                
                                //------------------
                                // Set Measure & Dig
                                //------------------
                                
                                // Avoid slamming the input
                                FloatM1D loLevel(1, (IS_SIM) ? -50 : -119.0);
    
                                RFMUX_TRACE_COUT << "RF.SetSource( " << srcPorts << ", " << loLevel << ", " << freqM1D << ");" << endl;
                                RF.SetSource( srcPorts, loLevel, freqM1D);
    
                                // Set Averaging
                                if (discriminator==RF_PORT_DISCRIMINATOR_1_6GHZ && freqS<1.6_GHz)
                                {
                                    if (CableCal){IF_TESTER IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );}      
                                    pDigitizer->Averages = DigAverages1;
                                }
                                else if ( pDigitizer->RFFrequency < 4.0e9)
                                {
                                    if (CableCal){IF_TESTER RFDIAG.UseNominalCalFactor( PORTEXP_NOMINAL_MSR_RF_PATH_GAIN );}                         
                                    pDigitizer->Averages = DigAverages1;
                                    RFMUX_TRACE_VAL(pDigitizer->Averages);
                                }
                                else
                                {
                                    if (CableCal){IF_TESTER RFDIAG.UseNominalCalFactor( PORTEXP_NOMINAL_MSR_RF_PATH_GAIN );} 
                                    pDigitizer->Averages = DigAverages2;
                                    RFMUX_TRACE_VAL(pDigitizer->Averages);
                                }
                
                                // Digitizer Path
                                pDigitizer->Path = path;
                            
                                // Set MeasureUser and SetDigitizer 
                                RFMUX_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
                                pDigitizer->SetDigitizer();
            
                                RFMUX_TRACE_COUT << "pDigitizer->SetMeasureUser();" << endl;
                                pDigitizer->SetMeasureUser();
                                    
                                RFMUX_TRACE_COUT << "pDigitizer->DumpProperties( ExpandedDatalog);" << endl;
                                pDigitizer->DumpProperties(ExpandedDatalog);
            
                                RFMUX_TRACE_COUT << "pDigitizer->Prepare();" << endl;
                                pDigitizer->Prepare();
    
    
                                // Set the discrimator explicitly at the cross over frequency - overrides discriminator selected in prepare
                                IF_TESTER TIME.Wait(SourceDelay);
            
                                if( TaskIsInCalMode )
                                {
                                    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                                    // SetPortRcvRFDiscriminator() is a no-op unless using REDDRAGON
                                    for (int pinIdx = 0; pinIdx < numMsrPorts; pinIdx++)
                                        RFDIAG.SetPortRcvRFDiscriminator(MapPMEpinToRDrefPinXseries(msrPorts[pinIdx]),  discriminator);
                                    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);    
                                }    
                                // Determine actual Point1 Source Levels
                                FloatM1D actualSrcPoint1LevelsM1D = srcPoint1LevelsM1D;
    
                                //-----------
                                // Set Source
                                //-----------
            
                                // set up Point1 levels and frequency                             
                                    RFMUX_TRACE_COUT << "RF.SetSource(" << srcPorts <<","<< srcPoint1LevelsM1D << "," << freqM1D << "); for filterCombo#" << fCNum << endl;
                                    // spr190401- skip refMeasurements now that srcCal includes offsets for HiLNR/HiSNR modes
                                        if((fCNum == 8) || (fCNum == 9) || !DoRefMeasurements)
                                        {
                                            RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqM1D);
                                            //srcPoint1LevelsM1D.Print();freqM1D.Print();      
                                        }
                                        else
                                        {    
                                          RF_BRICK bricksrc;
                                          RF_MODULE modulesrc;                           
                                          GetBrickAndModule(srcPorts, bricksrc, modulesrc);
                                          RFDIAG.SetSource( srcPorts, srcpath, srcPoint1LevelsM1D, freqM1D);
                                          RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                                          RFDIAG.SetPortSrcOutputDSA(bricksrc, modulesrc, RFDIAG.GetPortModuleOutPort(MapPMEpinToRDrefPinXseries(srcPorts[0])), srcdsa);
                                          RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                                        }
                                        
                                    IF_TESTER TIME.Wait(SourceDelay);
                                
                                IF_TESTER TIME.Wait( SrcRefDigSettleDelay );
                                //-----------
                                // Read Power
                                //-----------
                                
                                FloatM1D digPoint1RdgsM1D(numMsrPorts);
                                  
                                FloatS pAvgVal = 0.0;
                                //Power Averaging loop for "noise-like" sigma improvements
                                for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)
                                {                             
    
                                    if( TaskIsInCalMode)
                                    {
                                        RFMUX_TRACE_COUT << "pDigitizer->ReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                        if(CableCal)
                                            digPoint1RdgsM1D = pDigitizer->ReadPower( (f==0) ? SourceDelay : FrequencyDelay, RF_DATA_CALIBRATED, ddcBin);                                       
                                        else
                                            digPoint1RdgsM1D = pDigitizer->ReadPower( (f==0) ? SourceDelay : FrequencyDelay, RF_DATA_RAW, ddcBin);
                                    }
                                    else // Verify
                                    {
                                        RFMUX_TRACE_COUT << "pDigitizer->RFReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                        digPoint1RdgsM1D = pDigitizer->RFReadPower( (f==0) ? SourceDelay : FrequencyDelay );
                                    }
        
                                    // Plot Time Domain and Freq Domain for a single selected Port, Path, Freq 
                                    bool doPlot=false;
                                    if( SelectedPath && SelectedFreq )
                                    {
                                            doPlot=true;
                                    }
                                    
                                  
                                    StringS freqStr(" RFMUXCalScalarMeasurePath freq="+freqS.GetText()+" on msrPath="+IntS(path).GetText()+ " for FC=" +IntS(fCNum).GetText());
                                    TaskPass &= pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, doPlot, freqStr);
                                    //dbm to mW to average
                                    FloatS dbmVal = digPoint1RdgsM1D[SITE_1][0];  //TODO this will break for multiple pins, parallel measurements
                                    
                                    pAvgVal += MATH.Pow(10.0, (dbmVal/10.0)) ;
                            
                                }
                                digPoint1RdgsM1D[SITE_1][0] = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm  //TODO this will break for multiple pins, parallel measurements
    
    //                            if(1)
    //                            {
    //                                //readback dsa settings for debug
    //                                StringS levelStr("srcLevel="+srcPoint1LevelsM1D.GetText());
    //                                StringS debugStr("msrPath="+IntS(path).GetText());
    //                                
    //                                RF_BRICK brickMsr;
    //                                RF_MODULE moduleMsr;                           
    //                                GetBrickAndModule(msrPorts, brickMsr, moduleMsr);
    //                                RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    //                                          
    //    
    //                                
    //                                StringS IFdsaStr("msr IF dsa=" +RFDIAG.GetPortRcvIFDSA(brickMsr, moduleMsr).GetText());
    //                                StringS DUTdsaStr("msr DUT dsa=" + RFDIAG.GetPortSrcOutputDSA(brickMsr, moduleMsr, RFDIAG.GetPortModuleOutPort(MapPMEpinToRDrefPinXseries(msrPorts[0]))).GetText());
    //                                RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    //                                freqS.Print(); levelStr.Print(); debugStr.Print();DUTdsaStr.Print();IFdsaStr.Print();
    //                            }
    
                                //----------
                                // Calculate
                                //----------
    
                                // Calculate the actual Measure Input Level
                                FloatM1D actualMsrPoint1LevelsM1D(numMsrPorts);
                                actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D;
                                
                                RFMUX_TRACE_COUT << "actualSrcPoint1LevelsM1D = " << actualSrcPoint1LevelsM1D << endl;
                                RFMUX_TRACE_COUT << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                                RFMUX_TRACE_COUT << "actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D =" << actualMsrPoint1LevelsM1D << endl;
    
                                // calculate Digitizer Gain Cal Factors
                                FloatM1D digGainFactorsM1D(numMsrPorts);
                                digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D; // dBm
                                //std::cout << "digPoint1RdgsM1D: " << digPoint1RdgsM1D << " - actualMsrPoint1LevelsM1D: " << actualMsrPoint1LevelsM1D << std::endl;
                                //std::cout << " = digGainFactorsM1D: " << digGainFactorsM1D << std::endl;
                                RFMUX_TRACE_COUT << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;
                                RFMUX_TRACE_COUT << "digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D =" << digGainFactorsM1D << endl;
                                
                                // Sim Reading
                                IF_SIM digPoint1RdgsM1D = actualMsrPoint1LevelsM1D;
                                
                                //-------
                                // Limits
                                //-------
                        
                                FloatS dlogTol = 0.0;
                                FloatS dummylo = 0.0;
                                FloatS dummyhi = 0.0;
                                GetTaskLimits( "CFMsrRFPathGainExpectTol_dB", dlogTol, dummylo, dummyhi, 0.0, 0.0, 0.0);
                                
                                //Get the Digitzer Gain cal factor Tolerance from the Nominal at this frequency
                                FloatS dlogTarget = 0.0;
                                if( TaskIsInCalMode)
                                dlogTarget=GetMsrPathNomGain( path, RF_PORT_DISCRIMINATOR(discInt),freqS, fCNum);
                                else                
                                dlogTarget = 0.0;
                                
                                // Adjust the Limits for FC1
                                //TODO: make separate limits for FC1 in xml file
                                if( TaskIsInCalMode && (fCNum == 1))
                                {
                                    dlogTarget -= 10.0;
                                }
                                
                                FloatS dlogLoLim= dlogTarget - dlogTol;
                                FloatS dlogHiLim= dlogTarget + dlogTol;
                                                            
                                // Handle Simulation
                                IF_SIM digGainFactorsM1D = ((double)(dlogTarget));
            
                                
                                // Datalog Comment
                                StringS dlogComment = "";
                                if(isIncident)
                                {
                                    // incident
                                    if( TaskIsInCalMode )
                                        dlogComment ="Msr Cal Incident";
                                    else
                                       dlogComment ="Msr Vrf Incident";  
                                }
                                else
                                {
                                    // scalar
                                    if( TaskIsInCalMode )
                                       dlogComment ="Msr Cal Scalar"; 
                                    else
                                       dlogComment ="Msr Vrf Scalar";                          
                                }
    
                                // Loop through the Ports and Datalog 
                                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                                {
                                    //---------
                                    // Datalog
                                    //---------
                                    
                                    // datalog each port
                                    PinM dlogPort = msrPorts[pinIndex];
                                    int dlogPortNum = GetChanFromPinM( dlogPort ); 
                                    if( dlogPortNum<33 || dlogPortNum>64 ) dlogPortNum = 0;
                                    
                                    double calfactorRD = GetRDMsrPathGainCalfactor(dlogPortNum, int(path), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS));
                                    double dlogValue = digGainFactorsM1D[SITE_1][ pinIndex ];
                                    if(CableCal && !(discriminator==RF_PORT_DISCRIMINATOR_1_6GHZ && freqS<1.6_GHz)) dlogValue+=calfactorRD;
                                    FloatS nomMsrLevelS = nomPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS srclevelS = srcPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS actualSrcS = actualSrcPoint1LevelsM1D[SITE_1][pinIndex];
                                    
                                    FloatS lb_s12MagS = lb_s12MagsM1D[SITE_1][pinIndex];
                                    FloatS msrlevelS = msrPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS actualMsrS = actualMsrPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS digRdgS = digPoint1RdgsM1D[SITE_1][pinIndex]; 
            
                                    // DLog Comment
                                    dlogComment  += 
                                        StringS(" RF Path Gain:")
                                        + StringS(" FC") + fCNumS.GetText()
                                        + StringS(" Path") + UnsignedS(path).GetText() 
                                        + StringS(" Discr") + UnsignedS(discriminator).GetText()
                                        + StringS(" ") + msrlevelS.GetText() + StringS("dBm")
                                        + StringS(" F") + UnsignedS(f+1).GetText() + StringS("=") + UnsignedS(mHzNum).GetText() + StringS("MHz");
            
                                    // DLog Test ID
                                    unsigned int dlogTestID = GetDlogTestID( 1, 0, fCIndex, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzIndex );
    
                                    // DLog
                                    bool thisPass = false;
                                    TaskPass &= thisPass = pDatalogger->DLog
                                    (  
                                        dlogTestID, 
                                        dlogPort, 
                                        dlogValue, 
                                        dlogTarget, 
                                        dlogLoLim, 
                                        dlogHiLim, 
                                        DLOG_SCALE_NONE, 
                                        DLOG_UNIT_DB, 
                                        dlogComment, 
                                        3, 
                                        STDF_RATIO_LINEAR
                                    );
    
    
                                    //------------------
                                    // Expanded Datalog
                                    //------------------
                                    
                                    // show additional info in Factory Mode
                                    if( ExpandedDatalog==true || thisPass==false )
                                    {
                                        StringS dlogMessage = StringS("                                      Nom Path Level    = ") + nomMsrLevelS.GetText() + StringS(" dBm\n")
                                                                  
                                              + StringS("                                      Sourced Level     = ") + srclevelS.GetText() + StringS(" dBm\n")
                                                + StringS("                                      Source Actual     = ") + actualSrcS.GetText() + StringS(" dBm\n")
                                              + StringS("                                      ALB 10dB Thru     = ") + lb_s12MagS.GetText() + StringS(" dBm\n")
                                                + StringS("                                      Actual Level      = ") + actualMsrS.GetText() + StringS(" dBm\n")
                                              + StringS("                                      Digitizer Reading = ") + digRdgS.GetText() + StringS(" dBm\n");                     
                                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                                           
                                        if( TaskIsInCalMode)
                                        {
                                            dlogMessage = StringS("                                      Path Gain Factor  = ") + FloatS(dlogValue).GetText() + StringS(" dBm\n")
                                                + StringS("                                      Discriminator     = ") + IntS(discriminator).GetText() + StringS(" \n") ;  
                                        }                   
                                        else
                                        {
                                            dlogMessage = StringS("                                      Path Gain Error   = ") + FloatS(dlogValue).GetText() + StringS(" dBm\n"); 
                                        }                    
                                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                                        
                                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                                    }
    
                                    //----------
                                    // Plot Data
                                    //----------
                                    
                                    // Collect the digitizer plot data
                                    IntS pathIndex = (IntS)path-1;
            
                                    if(((SelectedFilterCombo == 0) && ((fCNum == 8)|| (fCNum == 9))) || ((SelectedFilterCombo != 0) && (fCNum == SelectedFilterCombo)))
                                    {
                                        if(useDebugFreq == false)
                                        {
                                            // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                                            ArrayOfDigGainPathPlotArrays[pathIndex][0][mHzNum] = double(freqS);  // x-axis frequency
                                            ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum-32][mHzNum] = dlogValue;        // y-axis dig digRdgS factor
                                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 2][mHzNum] = double(dlogLoLim);  // x-axis frequency
                                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 1][mHzNum] = double(dlogHiLim);  // x-axis frequency
                                        }
                                        else
                                        {
                                            // For debug, all of the measurements were made at the same frequency (DebugFreq)
                                            ArrayOfDigGainPathPlotArrays[pathIndex][0][f] = double(f + 1);       // x-axis frequency number
                                            ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum-32][f] = dlogValue;         // y-axis dig digRdgS factor
                                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 2][f] = double(dlogLoLim);  // x-axis frequency
                                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 1][f] = double(dlogHiLim);  // x-axis frequency
                                        }
                                    }                            
                                    RFMUX_TRACE_VAL(useDebugFreq)
                                    // The array has 8000 possible mHzindexes so there will be a place for each possible frequency   
                                    RFMUX_TRACE_COUT << " mHzNum=" << mHzNum << " pathIndex=" << pathIndex << " freqS=" << freqS << " dlogPortNum=" << dlogPortNum 
                                        << " dlogValue=" << dlogValue << " gPlotArrayWidth-1=" << gPlotArrayWidth-1  << " dlogLoLim=" << dlogLoLim << " dlogHiLim=" << dlogHiLim << endl; 
                                    //----------------
                                    // CalFactor Data
                                    //----------------
                                    
                                    if( TaskIsInCalMode )
                                    {
                                        // store delta in the calfile for PME delta gain = dlogValue - RDref
                                        double PMEgain = dlogValue - calfactorRD;
                                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN;
                                        RFMUX_TRACE_COUT << "pRFMUXCalObj->Set( " << factorTypeS << ", " << int(dlogPortNum) << ", " << int(path) << ", " << int(discriminator)+1 << ", " << int(portDiplexer)+1 << ", " << int(portFilter)+1 << ", " << int(msbFilter)+1 << ", " << int(digFilterKey) << ", " << int(digConverterKey) << ", " << double(freqS) << ", " << PMEgain << ");" << endl;
                                        pRFMUXCalObj->Set( factorTypeS, int(dlogPortNum), int(path), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &PMEgain); 

                                        // TODO RFMUX_SCALAR_MEASURE_PATH_GAIN does not appear to be used anymore.  Can save a lot of calfile space + memory by deleting it
                                        // full path gain                                        
                                        RFFactorTypeS factorFullPath = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_PATH_GAIN;                                                                       
                                        pRFMUXCalObj->Set( factorFullPath, int(dlogPortNum), int(path), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &dlogValue); 
                                        
                  
                                        // Path 9 is the same as Path 5
                                        if( path==RF_RCV_PATH_5)
                                        {                                            
                                            pRFMUXCalObj->Set( factorTypeS, int(dlogPortNum), int(RF_RCV_PATH_9), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &PMEgain);
                                            pRFMUXCalObj->Set( factorFullPath, int(dlogPortNum), int(RF_RCV_PATH_9), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &dlogValue);                                       
                                        }
    
                                        
                                        //take RD and PME temperature every 1Ghz
                                        if (freqS == 10.0e6 || freqS == 600.0e6 || freqS == 1.0e9 || freqS == 2.0e9 || freqS == 3.0e9 || freqS == 4.0e9 || freqS == 5.0e9 || freqS == 6.0e9 || freqS == 7.0e9 || freqS == 8.0e9 || freqS == 8.5e9)
                                        {
                                            double temperature[2]; //[RD_temp, PME_temp]
                                            temperature[0] = GetRDtemperature(dlogPort, 5); //RD location 5 = IF amp out
                                            temperature[1] = GetPMEtemperature(dlogPort);                                   
                                            factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_PATH_TEMPERATURE;
                                            pRFMUXCalObj->Set(factorTypeS, dlogPortNum,  int(path), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), temperature);
                                            RFMUX_TRACE_COUT << "RD temperature = " << temperature[0] << "degC. PME temperature = " << temperature[1] << endl;
                                            //add temperature to datalog in factoryMode only in engMode only:
                                            DiagRoles currRole = GetUserRole();
                                            if (FactoryMode && (currRole == UDS::ENG_DEV))
                                            {
                                                IntS refPortRD = MapPMEportToRDrefPort(dlogPortNum);
                                                int tempTestID = dlogTestID + 1001;
                                                FloatS tempTarget = 30.0;
                                                FloatS tempLL = 0.0;
                                                FloatS tempHL = 80.0;
                                                StringS dlogCommentTemp(dlogComment + " RDrefPort"+refPortRD.GetText()+"temperatureDegC");
                                                double dlogTempRD = temperature[0];
                                                IF_SIM dlogTempRD = tempTarget;
    
                                                // DLog RD and PME temperature
                                                bool thisPass = false;
                                                TaskPass &= thisPass = pDatalogger->DLog
                                                (  
                                                    tempTestID, 
                                                    dlogPort, 
                                                    dlogTempRD, 
                                                    tempTarget, 
                                                    tempLL, 
                                                    tempHL, 
                                                    DLOG_SCALE_NONE, 
                                                    DLOG_UNIT_DEGREE, 
                                                    dlogCommentTemp, 
                                                    3, 
                                                    STDF_RATIO_LINEAR
                                                );
                                    
                                                double dlogTempPME = temperature[1];
                                                IF_SIM dlogTempPME = tempTarget;
                                                tempTestID++;
                                                dlogCommentTemp = dlogComment + " PMEtemperatureDegC";      
                                                thisPass = false;
                                                TaskPass &= thisPass = pDatalogger->DLog
                                                (  
                                                    tempTestID, 
                                                    dlogPort, 
                                                    dlogTempPME, 
                                                    tempTarget, 
                                                    tempLL, 
                                                    tempHL, 
                                                    DLOG_SCALE_NONE, 
                                                    DLOG_UNIT_DEGREE, 
                                                    dlogCommentTemp, 
                                                    3, 
                                                    STDF_RATIO_LINEAR
                                                );                                          
                                            } //if (FactoryMode && (currRole == UDS::ENG_DEV))      
                                        } //if (freqS == 10.0e6 || freqS == 1.0e9 || freqS ==                                        
                                    } //end if ( TaskIsInCalMode )
                            
                                    //----------------------
                                    // Characterization Data
                                    //----------------------
                                    
                                    // Set the Characterization Data                      
                                    pcsvFile->SetNextHeadingData( "dlogPortNum ", dlogPortNum); 
                                    pcsvFile->SetNextHeadingData( "path ", path); 
                                    pcsvFile->SetNextHeadingData( "discriminator ", discriminator); 
                                    pcsvFile->SetNextHeadingData( "portDiplexer ", portDiplexer); 
                                    pcsvFile->SetNextHeadingData( "portFilter ", portFilter); 
                                    pcsvFile->SetNextHeadingData( "msbFilter ", msbFilter); 
                                    pcsvFile->SetNextHeadingData( "digFilter ", digFilterKey); 
                                    pcsvFile->SetNextHeadingData( "digConverter ", digConverterKey); 
                                    pcsvFile->SetNextHeadingData( "freqS ", freqS); 
                                    
                                    pcsvFile->SetNextHeadingData( "nomMsrLevelS ", nomMsrLevelS); 
                                    pcsvFile->SetNextHeadingData( "srclevelS ", srclevelS); 
                                    pcsvFile->SetNextHeadingData( "actualSrcS ", actualSrcS); 
                                    pcsvFile->SetNextHeadingData( "lb_s12MagS ", lb_s12MagS); 
                                    pcsvFile->SetNextHeadingData( "msrlevelS ", msrlevelS); 
                                    pcsvFile->SetNextHeadingData( "actualMsrS ", actualMsrS); 
                                    pcsvFile->SetNextHeadingData( "digRdgS ", digRdgS); 
                                                        
                                    pcsvFile->SetNextHeadingData( "Calfactor", dlogValue);   
                                    pcsvFile->SetNextHeadingData( "dlogTarget", dlogTarget);                                 
                                    pcsvFile->SetNextHeadingData( "dlogLoLim", dlogLoLim);                                 
                                    pcsvFile->SetNextHeadingData( "dlogHiLim", dlogHiLim); 
                                    pcsvFile->SetNextHeadingData( "dlogTestID", dlogTestID); 
            
                                    // Write One row of Characterization Data to CSV file, Headings get written once
                                    pcsvFile->WriteHeadings();
                                    pcsvFile->WriteRowData();
    
                            
                                } // for( unsigned int pinIndex=0
    
                                // Repeat the same frequency when at the cross over frequency
                                //DiscrCrossOver_EndFreqLoop( &f); 
                                                  
                                RFMUX_TRACE_COUT << "Next Frequency " << endl;
    
                            } // for( int f=0 ; f < numFreqs ;  process digitizer gain
    
                            pcsvFile->ofs << endl;
                            cout << "."; // Busy Indicator when in Fails Only mode
                            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of frequencies
                            
                            RFMUX_TRACE_COUT << "Next Path " << endl;
    
    
                            RF.Terminate(msrPorts+srcPorts);
    
                    } // for discriminator loop  
    
    
                } // for filter combo index
                    
                RFMUX_TRACE_COUT << "Next Ports " << endl;
                ResetMuxesAndPorts();
    
            } // for freq range num 
    
            cout << "."; // Busy Indicator when in Fails Only mode
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer
                
        } //for( RF_RCV_PATH path 
    
    
      } //For port loop
    
      //----------------
      // Save Calfactors
      //----------------
        if( TaskIsInCalMode==true )
        {
            cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
            pRFMUXCalObj->Save( false );
    
            cout << "Done: Saving Calfactors to Temp Calfile " << endl << endl;
        }
    
        // pRFMUXCalObj->DumpCalfactorMaps(); // enabled by environment variable REDDRAGON_DEBUG_CALOBJECT
    
        //-------
        // Plot
        //-------
    
        cout << "Wait: Plotting" << endl;
    
        for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++)
        {
    
            IntS pathNum  =  pathIndex + 1;
            if( SelectedPath!=0  && SelectedPath!=IntS(pathNum)) continue;                                                                                                           
    
            IntS fCNum = filterComboToPlot;
            if( SelectedFilterCombo!=0)
            {
                fCNum = SelectedFilterCombo;
            }
    
            StringS modeTitleStrS = "";
            StringS modefileNameS ="";
            if( TaskIsInCalMode)
            {
                modefileNameS ="CalGainCalfactor";
                modeTitleStrS = " Gain Calfactor ";
            }
            else
            {
                modefileNameS ="VrfGainError";
                modeTitleStrS = " Vrf Gain Error ";
            }
            // Plot Digitizer Gain CalFactors
            PlotFloatS2DArray( ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
                               modefileNameS + StringS("_Path") + IntS((int)pathNum).GetText() + StringS("_FilterCombo") + fCNum.GetText() + StringS("_LvlBelowNom") + MsrLevelBelowNom.GetText(), // plotFileName,
                               GetExternalName() + modeTitleStrS +StringS(": Path") + pathNum.GetText() + StringS(" FilterCombo") + fCNum.GetText() + StringS(" LvlBelowNom") + MsrLevelBelowNom.GetText(),   // plotTitle,
                               StringS("Frequency(Hz)"),           // XLabel,
                               modeTitleStrS,                      // YLabel,
                               SystemIdentificationString,         // Series Description
                               StringS("RF_"),              // SeriesPrefix,
                               true, 0, gplotGainSuffix, EnablePlotDig ); // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 
            // Statistic
            if( useDebugFreq==true && EnablePlotDig==true )
            {
                cout << endl << "Path = " << pathIndex << endl;
                StatisticsOfFloatS2DArray( ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
            }
        }// for( int pathIndex...
    
        // Close the CSV Characterization file
        pcsvFile->Close();        
    
        // Datalog Message the Task Time
        RFMUX_TRACE_COUT << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;
	}

    RunMeasureOffsetCal();

    pRFMUXCalObj->Save();
} // end DCVTaskExecute

void RFMUXCalScalarMeasurePath::RunMeasureOffsetCal()
{
    //-----------------
    // GET PORT LIST
    //-----------------
    int pinIndex;
    PinML srcPins;
    PinML msrPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); // MapFFFRemoveAboveMaxSourceFreq
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "ScalarSource Cal Port List Has No Ports" << endl;

    FloatS1D testedPorts(RF_PORT_NUM - 1, 0);

    std::map<int, PinM> portNumToPinName;
    std::map<int, PinM> portNumToLoopbackPinName;
    std::map<int, int> loopbackPairs;
    std::vector<double> calFreqs;

    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    int supportedFC[] = { 17, 9, 10, 13 };
    const int numSupportedFCs(sizeof(supportedFC)/sizeof(supportedFC[0]));
    int numFCs(numSupportedFCs);
    if (SelectedFilterCombo!=0)
        numFCs = 1;

    // FC9 and FC17 both have cal points at 600MHz - use separate objects for each FC
    std::vector<RFMUXMeasureAlgs> _measureCalObject(numFCs,
                                                    {   true,
                                                        LEN_PATH,
                                                        RFMUXBase::RfmuxTrace,
                                                        RF_NOMINAL_CAL_FACTOR_NONE,
                                                        PORTEXP_NOMINAL_MSR_RF_PATH_GAIN
                                                    });
    int fcIdx(0);
    for (int idx(0); idx < numSupportedFCs; ++idx)
    {
        if (SelectedFilterCombo==0 || SelectedFilterCombo==supportedFC[idx])
        {
            RFMUXMeasureAlgs& mmm(_measureCalObject[fcIdx++]);
            mmm.SetDatalogger(pDatalogger);
            mmm.SetFilterComboNum(supportedFC[idx]);
        }
    }

    //-----------------
    // LOOP PORTLIST
    //-----------------

    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        TestFreqPortStructure calStruct = (*calListIter);

        srcPins = calStruct.Ports; // srcPins.Print();
        msrPins = calStruct.PairedPort;
        numPins = srcPins.GetNumPins();


        IntS portNum = GetChanFromPinM(srcPins[0]);
        if (testedPorts[portNum - 1] != 0)
        {
            RFMUX_TRACE_COUT << "WARNING: Skipping tested port. " << portNum << endl;
            continue;
        }
        PinM srcPin = srcPins[0];
        PinM msrPin = msrPins[0];

        if (!RFMUXBase::isPortSelected(portNum))
        {
            RFMUX_TRACE_COUT << "Source port " << portNum << " not selected, skipping." << endl;
            continue;
        }

        portNumToPinName[portNum] = srcPin;
        portNumToLoopbackPinName[portNum] = msrPin;
        loopbackPairs[portNum] = GetChanFromPinM(msrPin);

        //-----------------
        // LOOP FREQUENCIES
        //-----------------
        int numFreqs = calStruct.FrequencyList.GetSize();

        //FloatS2D calData(2, numFreqs, 0);
        calFreqs.clear();
        FloatS1D actualSrcPathGainS1D(numFreqs);
        for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
        {
            UnsignedS freqNum = freqIndex + 1;
            FloatM freqM = calStruct.FrequencyList[freqIndex];
            FloatS freqS = freqM[SITE_1];
            FloatS srcFreq = freqS;

            // Skip Frequencies non-selected frequencies
            if((SelectedFreq > 0.1) && (SelectedFreq != freqS))
            {
                cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                continue;
            }

            std::vector<double> msrLevels = GetInputMsrLevels(freqS);

            FloatS nomGain = RFMUX::GetNominalPathLoss(freqS, false);
            FloatS nomGain_RefMode = RFMUX::GetNominalPathLoss(freqS, false, true);
            std::vector<double> msrLimits(LEN_PATH, nomGain - nomGain_RefMode);

            for (int idx(0); idx < numFCs; ++idx)
            {
                RFMUXMeasureAlgs& mmm(_measureCalObject[idx]);
                int fcNum(mmm.GetFilterComboNum());
                //check if frequency is supported by filter combo currently being looped, if not, skip
                if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, (double)freqS, filterComboDecision))
                {
                    continue;
                }

                mmm.InitializeDataTable(portNum,freqS,false);
                mmm.SetInputMsrLevels(portNum, freqS, false, msrLevels);
                mmm.SetMsrLimits(portNum, freqS, false, msrLimits);
            }
            calFreqs.push_back(freqS);
        }
    }

    for (RFMUXMeasureAlgs& mmm : _measureCalObject)
    {
        mmm.SetPortNumToPinNameList(portNumToPinName);
        mmm.SetPortNumToLoopbackPinNameList(portNumToLoopbackPinName);
        mmm.SetLoopbackPairs(loopbackPairs);
        mmm.SetPerfMode(RF_PERFORMANCE_HIGH_SNR);
    }

    for(auto portNum : portNumToPinName)
    {
        int port_num = portNum.first;
        if (TaskIsInCalMode)
            std::cout << " calibrating port...." << loopbackPairs[port_num] << std::endl;
        else
            std::cout << " verifying port...." << loopbackPairs[port_num] << std::endl;

        RFDIAG.UseNominalCalFactor(PORTEXP_NOMINAL_MSR_RF_PATH_GAIN);

        PinM sourcePin = portNum.second;
        PinM measurePin = portNumToLoopbackPinName[port_num];
        RFMUXMeasureCalUtilities::ConnectALB(sourcePin, ALBConnectDelay, UTL_VOID);

        // TODO: Make one reference measurement and copy it to all FCs
        for (RFMUXMeasureAlgs& mmm : _measureCalObject) // for each FC
            mmm.DoReferenceMeasurement(port_num);

        // TODO: Optimize this so both forward and reverse measurements made when the ALB is connected
        RFMUXMeasureCalUtilities::ConnectLoopbackALB(sourcePin, measurePin, ALBConnectDelay, TaskIsInCalMode);
        for (RFMUXMeasureAlgs& mmm : _measureCalObject)
        {
            TaskPass &= mmm.DoLoopbackMeasurement(port_num);
        }
    }

    int num_freqs = calFreqs.size();
    FloatS1D freqList(num_freqs, 0);
    int index = 0;
    for(double freq : calFreqs)
    {
        freqList[index] = freq;
        index++;
    }

    for(auto port : loopbackPairs)
    {
        int source_port = port.first;
        int measure_port = port.second;

        for (int idx(0); idx < numFCs; ++idx)
        {
            RFMUXMeasureAlgs& mmm(_measureCalObject[idx]);
            int fcNum(mmm.GetFilterComboNum());

            for (int discInt = RF_PORT_DISCRIMINATOR_3_2GHZ; discInt < RF_PORT_DISCRIMINATOR_NUM; ++discInt)
            {
                RF_PORT_DISCRIMINATOR discriminator = static_cast<RF_PORT_DISCRIMINATOR>(discInt);
                FloatS1D msrFreqsM1D = GetDiscCalFrequencies(discriminator, freqList, false);
                int numFreqs = msrFreqsM1D.GetSize();

                if (numFreqs == 0)
                {
                    continue;
                }

                IFFilterCombo filterCombo = filterCombos[fcNum-1]; // fCIndex 7 is Filter Combo number 8
                int digFilterKey;
                int digConverterKey = 1; //only 400MHz is used in RD

                if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 300e6)
                {
                    digFilterKey = HB_FILTER_BP_300MHZ;
                }
                else if (filterCombo.dspFilterType == DSP_FILTER_BANDPASS && filterCombo.dspFilterFrequency == 150e6)
                {
                    digFilterKey = HB_FILTER_BP_150MHZ;
                }
                else
                {
                    digFilterKey = HB_FILTER_BYPASS;
                }

                RF_MSB_FILTER msbFilter = filterCombo.msbFilter;
                RF_PORT_FILTER portFilter = filterCombo.portFilter;
                RF_PORT_DIPLEXER portDiplexer = filterCombo.diplexer;

                std::vector<int> measurePaths = {1, 2, 4, 5};
                for (int msrPath : measurePaths)
                {
                    for (int f = 0; f < numFreqs; f++)
                    {
                        double freq = msrFreqsM1D[f];

                        //check if frequency is supported by filter combo currently being looped, if not, skip
                        if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, freq, filterComboDecision))
                        {
                            continue;
                        }

                        double* pCalFactor = mmm.GetCalFactors(source_port, freq);
                        if(pCalFactor == NULL)
                            continue;

                        int measureIndex = GetMeasureIndex(msrPath);
                        double calfactor = pCalFactor[measureIndex];

                        double calFact[1];
                        if (calfactor > -200)
                        {
                            calFact[0] = calfactor;
                            pRFMUXCalObj->Set((RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_PATH_DELTA_GAIN, measure_port, msrPath , discInt + 1, portDiplexer + 1, portFilter + 1, msbFilter + 1, digFilterKey, digConverterKey , freq, calFact);
                        }
                    } // for f
                } // for msrPath
            } // for discInt
        } // for FC idx
    } // for port

    for (RFMUXMeasureAlgs& mmm : _measureCalObject)
        mmm.CleanupDataTable();
}

int RFMUXCalScalarMeasurePath::GetMeasureIndex(int measure_path)
{
    int measure_index = 0;
    switch(measure_path)
    {
        case 1:
            measure_index = 0;
            break;
        case 2:
            measure_index = 1;    
            break;                    
         case 4:
            measure_index = 2;
            break;            
        case 5:
            measure_index = 3;
            break;
        default:
            measure_index = 0;
    }
    
    return measure_index;
}

void RFMUXCalScalarMeasurePath::TaskCleanup(bool is_reset)	// Cleanup hardware setup
{
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace )
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}


    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	RFMUX_TRACE_COUT <<  "pRFMUXCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

}

void RFMUXCalScalarMeasurePath::UpdateCharParams()			// Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


bool RFMUXCalScalarMeasurePath::GetTaskLimitsDigitizer(                       // will return true if found
																							 UTL::FloatS &Expected,				 // Expected value
																							 UTL::FloatS &LoLimit,				 // Low limit returned value
																							 UTL::FloatS &HiLimit,				 // High limit returned value
																							 const UTL::FloatS &ExDef,			 // Expect default value
																							 const UTL::FloatS &LoDef,			 // Low default value
																							 const UTL::FloatS &HiDef,			 // High default value
																							 RF_RCV_PATH path,					 // path enum
																							 const UTL::FloatS &freq			 // frequency Hz
																	 )
{
	bool rtnBool = false;


    switch( path )
    {
        case UTL::RF_RCV_PATH_1:
            rtnBool = GetPWLTaskLimits("CFDigPath1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case UTL::RF_RCV_PATH_2:
            rtnBool = GetPWLTaskLimits("CFDigPath2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case UTL::RF_RCV_PATH_3:
            rtnBool = GetPWLTaskLimits("CFDigPath3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
        case UTL::RF_RCV_PATH_4:
            rtnBool = GetPWLTaskLimits("CFDigPath4_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;

        default:
            rtnBool = GetPWLTaskLimits("CFDigPathDEFAULT_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
            break;
    }

	return( rtnBool);
} // GetTaskLimitsDigitizer()




void RFMUXCalScalarMeasurePath::GetDlogComment( 	UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
												const UTL::StringS &description,    // Describe the test
												RF_RCV_PATH path,                   // path enum
                                                const UTL::UnsignedS &fIndex,       // frequency index
												const UTL::FloatS &freq,            // frequency Hz
                                                const UTL::FloatS &msrlevelS         // msrlevelS in dBm 
                                                )

{
	FloatS freqMhz = freq/1.0e6;
	dlogComment  += 	description 
				+ StringS(" path") + UnsignedS(path).GetText()
                + StringS(" F") + fIndex.GetText() + StringS("=") + freqMhz.GetText() + StringS("MHz")
                + StringS(" L") + (UnsignedS(RF_RCV_PATH_8)-UnsignedS(path)+1).GetText() + StringS("=") + msrlevelS.GetText() + StringS("dBm");
} // GetDlogComment()


//RFDIAG.SetDebug( RF_DEBUG_INFO );
//RFDIAG.SetDebug( RF_DEBUG_OFF);



UDSTASK_CLASS(RFMUXCalScalarMeasurePath)



void RFMUXCalScalarMeasurePath_VrfMode::InitParams()              // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXCalScalarMeasurePath_VrfMode::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter( "SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedFreq", "0 = All Freqs, Num = FreqNum", IntS(0));
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(10));
    AddCharParameter( "EnablePlotDig", "True=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter( "MsrLevelBelowNom", "Measurement Input Level Below the Max Path Level in dB", FloatS(-10.0));
    AddCharParameter( "TaskIsInCalMode", "True=CalMode, False=VerifyMode", BoolS(false) );
    AddCharParameter( "DoSerialScaMsrPath", "False=Parallel", BoolS(true));
    AddCharParameter( "DoRefMeasurements", "True=Do Source Reference Measurements", BoolS(false));
    AddCharParameter( "DoDDC", "True=DDC", BoolS(true));
    AddCharParameter( "SrcRefDigSettleDelay", "Used in MeasureSrcRefLevels", FloatS(0));

    AddCharParameter( "DigAverages1", ">=1, for Frequencies <4GHz", IntS(64));    
    AddCharParameter( "DigAverages2", ">=1, for Frequencies >=4GHz", IntS(1024));  

	ArrayOfDigGainPathPlotArrays[0]=DigGainPath1PlotArray;
	ArrayOfDigGainPathPlotArrays[1]=DigGainPath2PlotArray;
	ArrayOfDigGainPathPlotArrays[2]=DigGainPath3PlotArray;
    ArrayOfDigGainPathPlotArrays[3]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[4]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[5]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[6]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[7]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[8]=DigGainPath4PlotArray;

    RFMUX_TRACE("RFMUXCalScalarMeasurePath_VrfMode::InitParams", "EXIT")
}

 

UDSTASK_CLASS(RFMUXCalScalarMeasurePath_VrfMode)
