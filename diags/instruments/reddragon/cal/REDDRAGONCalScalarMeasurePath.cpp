// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 12, 2019
// File: REDDRAGONCalScalarMeasurePath.cpp
// Description: REDDRAGON DCV source file
// 

#include <math.h>
#include "REDDRAGONCalScalarMeasurePath.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]


using namespace DCV;  // DCV Namespace
using namespace std;
using namespace REDDRAGON;

static int gPlotArrayWidth = 35;	   // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 10601;	   // 10.6GHz/1MHz = 10600, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 10600=10.6GHz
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


void REDDRAGONCalScalarMeasurePath::InitParams()				// Used to initialize Task data
{
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedFreq", "0 = All Freqs, Num = FreqNum", IntS(0));
    AddCharParameter( "SelectedFreqRange", "0 = AllFreqRanges, 1 = 10MHz..8.5GHz(12GHzGen), 1 = 10MHz..6.0GHz(6GHzGen), 2 = >6.0GHz..8.0GHz(6GHzGen+ExtSrc)", IntS(0));
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(10));
    AddCharParameter( "EnablePlotDig", "True=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter( "MsrLevelBelowNom", "Measurement Input Level Below the Max Path Level in dB", FloatS(0.0));
    AddCharParameter( "TaskIsInCalMode", "True=CalMode, False=VerifyMode", BoolS(true) );
    AddCharParameter( "DoSerialScaMsrPath", "False=Parallel", BoolS(true));
    AddCharParameter( "DoRefMeasurements", "True=Do Source Reference Measurements", BoolS(true));
    AddCharParameter( "DoDDC", "True=DDC", BoolS(true));
    AddCharParameter( "SrcRefDigSettleDelay", "Digitizer Settle Delay (seconds), Used in MeasureSrcRefLevels as a method of Scalar Measure", FloatS(0));
    AddCharParameter( "UseExtSourceAbove6GHz", "True=Cal using 6GHz Genenerator with External Source", BoolS(false));    

    AddCharParameter( "DigAverages1", ">=1, for Frequencies <4GHz", IntS(64));    
    AddCharParameter( "DigAverages2", ">=1, for Frequencies >=4GHz", IntS(1024));    

    AddCharParameter( "PwrAveragesExt", ">=1, for use with Ext Gen", IntS(1));    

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


void REDDRAGONCalScalarMeasurePath::TaskSetup()				// Hardware setup
{
	// Hardware setup should be done here.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
	
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarMeasurePath::TaskSetup", "EXIT");
        return;
    }

    GET_CHAR_PARAM_INT( SelectedFilterCombo, 0, 0, 17)
    GET_CHAR_PARAM_INT( SelectedPath, 0, 0, 9)
    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 1000)
    GET_CHAR_PARAM_INT( SelectedFreqRange, 0, 0, 2)
    GET_CHAR_PARAM_FLOAT( DebugFreq, 0, 0, REDDRAGON_MAX_FREQUENCY_SPEC)
    GET_CHAR_PARAM_INT( NumDebugFreqs, 10, 2, 100)
    GET_CHAR_PARAM_BOOL( EnablePlotDig, false)
    GET_CHAR_PARAM_FLOAT( MsrLevelBelowNom, 0, -100, +100)
    GET_CHAR_PARAM_BOOL( TaskIsInCalMode, true)
    GET_CHAR_PARAM_BOOL( DoSerialScaMsrPath, true)
    GET_CHAR_PARAM_BOOL( DoDDC, true)
    GET_CHAR_PARAM_BOOL( DoRefMeasurements, true)
    GET_CHAR_PARAM_BOOL( UseExtSourceAbove6GHz, false) 

    GET_CHAR_PARAM_FLOAT( SrcRefDigSettleDelay, 0, 0, 100.0)

    GET_CHAR_PARAM_INT( DigAverages1, 64, 1, 4096)
    GET_CHAR_PARAM_INT( DigAverages2, 1024, 1, 4096)

    GET_CHAR_PARAM_INT( PwrAveragesExt, 1, 1, 16)

    //GET_TASK_PARAM_BOOL( TaskIsInCalMode, true)
    //GET_TASK_PARAM_FLOAT( MsrLevelBelowNom, 0, -100, +100)
    
    // Setup and Open a CSV characterization file
    StringS charactrizationFileName = "";
    if( TaskIsInCalMode)
    {
        charactrizationFileName = "/tmp/RedDragon_Cal_MsrPath_Characterization_Data.csv";
    }
    else
    {
        charactrizationFileName = "/tmp/RedDragon_Vrf_MsrPath_Characterization_Data.csv";
    }
    pcsvFile->Open( charactrizationFileName); 
    pcsvFile->Clear();

}


void REDDRAGONCalScalarMeasurePath::DCVTaskExecute()		 // Used to execute a Task
{
	// trace Internal Task Name 
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
	
	//skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarMeasurePath::DCVTaskExecute", "EXIT");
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
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle( "REDDRAGONCalMeasure_RF_Scalar_RF_ABS" );

    int pwrAvgs = 1;

    //------------------------------------------------
    // Set All RF Hardware to a know default condition
    //------------------------------------------------

    RF.Initialize();
    IF_TESTER TIME.Wait( InitializeDelay );
    ResetMuxesAndPorts(); 


    //------------------------------------------------
    // Set Serial/Parallel measurement mode
    //------------------------------------------------

    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup

    REDDRAGON_TRACE_COUT << "DoSerialScaMsrPath = " << DoSerialScaMsrPath << endl;
    if( DoSerialScaMsrPath==true)
    {
        pREDDRAGONCalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
        pDatalogger->DLogTestMessage(1, "SERIAL" );
    }
    else
    {
        pREDDRAGONCalObj->LoadEngineeringCalMode( RF_ENG_CAL_PARALLEL );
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
    bool useDebugFreq = ( DebugFreq>=10.0e6 && DebugFreq<=10.6e9);
    REDDRAGON_TRACE_COUT << "useDebugFreq = " << useDebugFreq << endl;

    Point1BelowMaxMeasLevel_dB = MsrLevelBelowNom;	 // dB  
    REDDRAGON_TRACE_COUT << "Point1BelowMaxMeasLevel_dB = " << Point1BelowMaxMeasLevel_dB << endl;

    int filterComboToPlot(8);
    
    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
   
    // discriminator is determined by path and frequency
    // path is looped
    // port is looped

    //---------------
    // FreqRange Loop
    //---------------
    
    // Use Vaunix ALB source?
    BoolS useVaunix = false; // true on freqRngNum=2
    IntS maxFreqRngNum = 1;

    FloatS maxFreqRng2 = 8.0e9; // Max Freq for freqRng2 (Vaunix)
    FloatS maxMsrFreq = maxFreqRng2;
    REDDRAGON_TRACE_VAL(maxFreqRng2)
    
    REDDRAGON_TRACE_COUT << "RFDIAG.GetMaxMeasureFrequency();" << endl;
    IF_TESTER maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
    REDDRAGON_TRACE_VAL(maxMsrFreq)

    if( (maxMsrFreq == maxFreqRng2) || UseExtSourceAbove6GHz)
    {
        maxFreqRngNum = 2;
    }
    REDDRAGON_TRACE_VAL(maxFreqRngNum)

    // freqRng1 is 600MHz to 8.5GHz using 12GHz Gen
    // freqRng1 is 600MHz to 6.0GHz using 6GHZ Gen
    // freqRng2 is >6GHz to 8.0GHz using Vaunix Gen
    for( IntS freqRngNum = 1; freqRngNum<=maxFreqRngNum; ++freqRngNum)
    {
        // Vaunix
        if( freqRngNum==2)
        {
            useVaunix=true; // equivalent to freqRngNum==2
            DoRefMeasurements = false;
            pwrAvgs = PwrAveragesExt; 
        }
        else
        {
            useVaunix=false; // equivalent to freqRngNum==1
            pwrAvgs = 1;
        }
        REDDRAGON_TRACE_VAL(freqRngNum)
        REDDRAGON_TRACE_VAL(useVaunix)

        // Skip non-selected Freq Ranges
        REDDRAGON_TRACE_VAL(SelectedFreqRange)
        bool isSelectedFreqRange = (SelectedFreqRange == freqRngNum);
        REDDRAGON_TRACE_VAL(isSelectedFreqRange)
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
        BoolS isFactory = REDDRAGONBase::FactoryMode;

        for(auto fCIndex : calibratedFilterCombos)
        {
            //FCDigSettings fcDigSettings = GetAllDigParams().srcRef_DigSettings[1];//GetFilterComboSetups(fCIndex);
            
            int fCNum = fCIndex +1;
            
            REDDRAGON_TRACE_COUT << "**FilterCombo Cal Loop " << IntS(fCNum) << endl;
            
            filterComboToPlot = fCNum; // Filter Combo data to plot, last one wins
            IntS fCNumS = fCNum;
            REDDRAGON_TRACE_VAL(fCNum)

            // Skip FC1 unless in Factory Mode
            if(!isFactory && fCNum == 1){

                REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
                continue;
            }

            // Skip Non-selected Filter combos
            if( (SelectedFilterCombo!=0 && SelectedFilterCombo!=fCNum) )
            {
                REDDRAGON_TRACE_COUT << "Skipping FilterCombo Number " << IntS(fCNum) << endl;
                continue;
            }
            
            //cout << "measuring filter combo: " << fCNum << endl;
            
            //-----------------------------------
            // Scalar Source RF Ref Measurements
            //-----------------------------------
            //Skip ref measurements when using DIGHB and filter combo 1
            if(( DoRefMeasurements) && !((REDDRAGONBase::IsDIGHB) && (fCNum == 1)))
            {
                cout << "Doing Reference Measurements" << endl;
                if(TaskIsInCalMode)
                {
                    // CalMode
                    cout << "Applying Nominal Msr Calfactors" << endl;
                    
                    //The switch here is because we are attempting not to break FC8/9 which is RTM'd
                    if ((fCNum == 8) || (fCNum == 9))
                    {
                       IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );
                       MeasureSrcRefLevels( MsrLevelBelowNom, fCNum, 0.0, 10.0e6, true);
                    }
                    else 
                    {
                       RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL );
                       CalibrateRx_SourceLevels(fCNum);   //TODO Using 1 msrLevelTable for both FC1 and FC17
                    }
                }
                else
                {
                    // Verify Mode - only one RF Frequency if SelectedFreq!=0
                    int rfFreqNum = 0;
                    if(SelectedFreq>0)
                    {
                        rfFreqNum = SelectedFreq;
                    }
                    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
                    REDDRAGON_TRACE("VERFIY MODE",  "")
                    REDDRAGON_TRACE("MeasureSrcRefLevels( MsrLevelBelowMax, lockLevel, lockFreq, true, int(SelectedPort), false);",  "CALL")
                    MeasureSrcRefLevels( MsrLevelBelowNom, fCNum, 0.0, 10.0e6, /*useDigCorrection*/true, int(rfFreqNum+1), /*doIFRefRFDiagFreqOnly*/false); // TODO: selectedfreq number
                    cout << "Applying Actual Calfactors" << endl;
                    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); // turn off the use of nominal cal factors
               }
            }
            else
            {        
                if( TaskIsInCalMode )
                {
                    // CalMode        
                    cout << "Applying Nominal Msr Calfactors" << endl;
                    IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );
                }
                else
                {
                    // Verify Mode
                    cout << "Applying Actual Msr Calfactors" << endl;
                    IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );
                }
            }
    
            //---------------
            // Get Port List
            //---------------
        
            if(useVaunix)
            {
                //Get_6GhzTo8GhzSourceFactors(); // calibrates the Vaunix using defaults. later GetVaunixCalFactor() is called to program the Vaunix accurately
                Get_6GhzTo8GhzSourceFactors(ForceExternalSourceCal, -30, 10, 1, 1, false); // calibrates the Vaunix starting at -30dBm to +10dBm in 1dB steps average 1. later GetVaunixCalFactor() is called to program the Vaunix accurately
                REDDRAGON_TRACE_COUT << "Get_6GhzTo8GhzSourceFactors();" << endl;
                
                REDDRAGON_TRACE_COUT << "GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);" << endl;
                pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);
                
                //Once and only once, park the Vaunix low, turn it on.  Turn it off when done with all testing.
                IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6e9);
                IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();
            }
            else
            {
                //determine the CalList of ports and freqM1D from the CalObject
                REDDRAGON_TRACE_COUT << "GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);" << endl;
                pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq); 
                
                IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
            }
            
            IF_TESTER TIME.Wait(ALBConnectDelay);
    
            UnsignedS numPinSets = pCalList->size();
            REDDRAGON_TRACE_COUT << "numPinSets = " << numPinSets <<  endl;
            if(numPinSets < 1) {
                cout << "CalScaMeasRFDSA Cal Port List Has No Ports\n";
                continue;
            }
            //---------------------------
            // open the AutoCalLoadBoard 
            //---------------------------
        
            REDDRAGON_TRACE_COUT << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
            if( AutoCalLbStatus!=RF_AUTOCAL_OK)
            {
                REDDRAGON_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
                IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
                REDDRAGON_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
            }
            IF_TESTER if( AutoCalLbStatus!=RF_AUTOCAL_OK )
                throw TaskIncompleteException( "CalScaMeasRFDDC Auto Cal Loadboard Not Open" );
    
            //-----------
            // Port Loop
            //-----------
        
            REDDRAGON_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
            unsigned int portsIndex = 0;
            for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
               calListIter != pCalList->end();
               calListIter++, portsIndex++ )
            {
                TestFreqPortStructure calStruct = (*calListIter);
                PinML msrPorts = calStruct.Ports;
                PinML srcPorts = calStruct.PairedPort;
                FloatM1D msrFreqsM1D = calStruct.FrequencyList;
                RF_BRICK brick;
                RF_MODULE module; 
                UnsignedS numbricks = RFDIAG.GetNumBricks();                          
                GetBrickAndModule(msrPorts, brick, module);
                
                UnsignedS numMsrPorts = msrPorts.GetNumPins();
                UnsignedS numSrcPorts = srcPorts.GetNumPins();
                
                // allow for selecting an individual path (skip non-selected paths)
                PinM msrPort1 = msrPorts[0];
                PinM msrPort2 = msrPorts[0];
                if(numMsrPorts>1) msrPort2 = msrPorts[1];
                IntS Port1NumI=IntS(GetChanFromPinM(msrPort1));
                IntS Port2NumI=IntS(GetChanFromPinM(msrPort2));
                
                if(!REDDRAGONBase::isPortSelected(Port1NumI)){
                    cout << "Measure port " << Port1NumI << " not selected, skipping." << endl;
                    continue;
                }
                if(!REDDRAGONBase::isPortSelected(Port2NumI)){
                    cout << "Measure port " << Port2NumI << " not selected, skipping." << endl;
                    continue;
                }

                // XY: When the first port or selected port is run, setmux on adjacent brick to avoid loading issue. 
                //     Otherwise LO generator level is off for the first port. Remove after this is root caused.
                if(portsIndex == 0 && numbricks == 2)
                  RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_INPUT_A, (FloatS)0.0 /*Input DSA */, module, (FloatS)0.0 /* Output DSA */, false /* Gain */);
                
                FloatM1D validFreqs;
                int numValidFreqs = 0;
                
                //check if frequency is supported by filter combo currently being looped, if not, skip and remove from freq list
                for(int i = 0; i < msrFreqsM1D.GetSize(); ++i)
                { 
                    if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, msrFreqsM1D[SITE_1][i], filterComboDecision))
                    {
                        REDDRAGON_TRACE_COUT << "freq not supported by filter combo " << fCNum << ", removing " << msrFreqsM1D[SITE_1][i] << endl;  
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
                    REDDRAGON_TRACE_COUT << "filter combo " << fCNum << " has no supported freqs, skipping port " << msrPorts << endl;
                    continue;
                }
                
                msrFreqsM1D = validFreqs;

                FloatS1D origFreqList = msrFreqsM1D[SITE_1];
                for (int discInt = RF_PORT_DISCRIMINATOR_3_2GHZ; discInt < RF_PORT_DISCRIMINATOR_NUM; ++discInt)
                {
                
                    RF_PORT_DISCRIMINATOR discriminator = static_cast<RF_PORT_DISCRIMINATOR>(discInt);
                    msrFreqsM1D =   GetDiscCalFrequencies(discriminator, origFreqList, useVaunix);
                    int numFreqs = msrFreqsM1D.GetSize();
                    
                    if(numFreqs == 0)
                        continue;
                    
                    REDDRAGON_TRACE("numFreqs", numFreqs);
                    REDDRAGON_TRACE("msrFreqsM1D", msrFreqsM1D);
    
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
                            REDDRAGON_TRACE_COUT << "msrFreqsM1D[" << fIndex << "] = " << msrFreqsM1D[fIndex] << endl;
                        }
                    }
                    REDDRAGON_TRACE_COUT << "numFreqs = " << numFreqs << endl;
                    REDDRAGON_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
                    REDDRAGON_TRACE_COUT << endl;
                    REDDRAGON_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
                    REDDRAGON_TRACE_COUT << "---------------------------msrPorts" << msrPorts << "----------------------- " << endl;
                    REDDRAGON_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
                    REDDRAGON_TRACE_COUT << "msrPorts = " << msrPorts << endl << "srcPorts = " << srcPorts << endl;
    
                    

                    //-------------------------
                    // Set Digitizer Properties
                    //-------------------------
                    
                    IFFilterCombo filterCombo = REDDRAGON::filterCombos[fCIndex]; // fCIndex 7 is Filter Combo number 8
                    SetDigProperties(pDigitizer, msrPorts, fCNum);
                    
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
                    // hb_filterType, // DSPFilterTypeS DSPFilterType,
                    
                    //-----------
                    // Path Loop
                    //-----------

                    PinML pairedSrcPorts = srcPorts;
                    for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )  
                    //for( int iPath = 0 ; iPath <8; iPath++ )  
                    {
                        bool isIncident = (path==RF_RCV_PATH_6) || (path==RF_RCV_PATH_7);
                        if (useVaunix && isIncident)
                            continue;
                        int levelIndex = (int)(RF_RCV_PATH_8) - (int)(path);
                        int levelNum = levelIndex+1;
                            
                        //RF_RCV_PATH path = paths[iPath];
                        //REDDRAGON_TRACE_COUT << "paths[" << iPath << "] = " << paths[iPath] << endl;
                        
                        // allow for selecting an individual path (skip non-selected paths)
                        bool isSelectedPath = SelectedPath==IntS((int)path);
                        if( SelectedPath!=0  && !isSelectedPath ) 
                        {
                            cout << "Skipping Path " << IntS((int)path) << endl;
                            continue;
                        }
                
                        /*
                        // Skip paths 6,7,8 for Filter Combo 1
                        if (((path == RF_RCV_PATH_6) || (path == RF_RCV_PATH_7) || (path == RF_RCV_PATH_8)) && (fCNum == 1))
                        {
                            cout << "skipping path " << path << endl;
                            continue;
                        }
                        */
                        
                        // Digitizer Path
                        pDigitizer->Path = path;
                        
                        REDDRAGON_TRACE_COUT << "---------------------------path" << path << "----------------------- " << endl;
                        
                        // Scalar Conditions
                        double maxSourceLevel = MaxSourceLevel;  
                        
                        if ( fCNum ==1 || fCNum== 17 )
                            maxSourceLevel = 15.0; //added loss in FC1/17
                        
                        double nom10dBThru = -10.0;
                        if (useVaunix)
                            nom10dBThru = -2.5;
                        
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
                        
                        if (!useVaunix)
                            RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
                        RF.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE);
                        RF.ResolveSetup("ScaMeasRFSetup");
                        
                        IF_TESTER if( RFDIAG.GetSetupResolved()==false )  //if valid digitizer
                            throw TaskIncompleteException( "CalScaMeasRFDDC Setup is invalid" );
                            
                        RF.SelectSetup("ScaMeasRFSetup");
                        
                        // Avoid slamming digitizer input
                        if (useVaunix) // useVaunix
                        {
                            REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource (" << parkVaunixLevel << "," << 6e9 << ") "  << std::endl;
                            IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6e9);
                            TIME.Wait(0.1);
                        }
                        else
                        {
                            REDDRAGON_TRACE_COUT << "RF.SetSource( srcPorts, -119.0, 600.0e6) " << endl;
                            IF_TESTER RF.SetSource( srcPorts, -119.0, 600.0e6);
                            TIME.Wait(0.001);
                        }


                        //-----------------------------
                        // AutoCalLoadBoard connections
                        //-----------------------------
                        
                        if(useVaunix)
                        {
                        
                            REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard(msrPorts,RF_AUTOCAL_EXTERNAL_SOURCE) " << endl;
                            IF_TESTER RF.ConnectAutoCalLoadBoard(msrPorts,RF_AUTOCAL_EXTERNAL_SOURCE);
                        }
                        else if( isIncident )
                        {
                            REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_50OHM) " << endl;
                            IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_50OHM);
                        }
                        else
                        {
                            REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB) " << endl;
                            IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU); 
                        }
                        
                        
                        IF_TESTER TIME.Wait( ALBConnectDelay ); 


                        //------------------------------------
                        // Frequency Loop - Fill Measure Array
                        //------------------------------------
        
                        //DiscrCrossOver_PreFreqLoop();
                        for( int f=0 ; f < numFreqs ; f++)
                        {
                            REDDRAGON_TRACE_COUT << "---------------------------f" << f << "------Measures with Digitizer ----------- " << endl;
        
                            // Skip non-selected frequencies
                            bool isSelectedFreq = (SelectedFreq==f+1);
                            if( SelectedFreq!=0 && !isSelectedFreq)
                            {
                               cout << "Skipping Freq " << (f+1) << endl;
                               continue; 
                            }
                    
                            //------
                            // Freq
                            //------
        
                            // determine the frequencies 
                            FloatS freqS = msrFreqsM1D[SITE_1][f]; 
        
                            //check if frequency is supported by filter combo currently being looped, if not, skip
                            if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, freqS, filterComboDecision))
                            {
                                REDDRAGON_TRACE_COUT << "freq not supported by filter combo " << fCNum << ", skipping " << freqS << endl;
                                continue;
                            }
                            
                            if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                                maxSourceLevel = -10_dBm;
                            else
                                maxSourceLevel = MaxSourceLevel;      
                            
                            FloatM1D freqM1D(numMsrPorts) ;
                            freqM1D = double(freqS);  // each port is at the same frequency
                            //frequencyArrayM1D[f] = freqM1D;
                            REDDRAGON_TRACE_COUT << "freqS = " << freqS << endl;
        
                            unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); 
                            unsigned int mHzIndex = mHzNum -1;
        
                            // Digitizer RF Frequency
                            pDigitizer->RFFrequency = freqM1D;
								
				
                            // Discriminator for path
                            // RF_PORT_DISCRIMINATOR discriminator = DiscrCrossOver_StartFreqLoop( freqS);
                            // REDDRAGON_TRACE_COUT << "discriminator = " << discriminator << endl;
        
                            //------
                            // Level
                            //------
        
                            // Determine Max Measure Input Level for the Path
                            FloatS nomMsrLevelS = 0.0;
                            //IF_TESTER nomMsrLevelS = RFDIAG.GetMeasureMaxLevel(path, freqS); // TODO replace
                            nomMsrLevelS = GetMsrPathNomLevelIn( path, freqS, RF_HIGH_PRECISION, fCNum); // +4dBm at Digitizer
                            if (useVaunix && (path == RF_RCV_PATH_5))
                                nomMsrLevelS = nomMsrLevelS - 15.0;

                        
                            FloatM1D msrPoint1LevelsM1D(numMsrPorts);
                            FloatM1D nomPoint1LevelsM1D(numMsrPorts);
                            FloatM1D srcPoint1LevelsM1D(numMsrPorts);
                            nomPoint1LevelsM1D = double( nomMsrLevelS);
                            double srcdsa;
                            RF_SRC_PATH srcpath;
                            FloatM1D refvalues(REF_ARRAY_SIZE, 0.0);
                            
                            //maxPoint1LevelsArrayM1D[f] = nomPoint1LevelsM1D;
                            
                            // Determine Point1 source Levels .
                            double msrPoint1Level = double( nomMsrLevelS - Point1BelowMaxMeasLevel_dB);  //Point1BelowMax = 0 unless Char Param overrides
                            double srcPoint1Level = msrPoint1Level - nom10dBThru;  //THIS is the Source Level, nom10dB = -10.0
                            if( srcPoint1Level > maxSourceLevel) 
                                srcPoint1Level = maxSourceLevel;
                                
                            srcPoint1LevelsM1D = srcPoint1Level;  
                                                     

                            //if(freqS < 600e9)
                            //    srcPoint1LevelsM1D += 10;
                            double programLevel = 0;
                            double programCalFactor = 0;
                            //FloatM1D vaunixLevelsM1D(numMsrPorts);
                            //FloatM1D vaunixCalFactorsM1D(numMsrPorts);
                            if (useVaunix)
                            {
                                GetVaunixCalFactor(srcPoint1Level, double(freqS), programLevel, programCalFactor);
                                //vaunixLevelsM1D = programLevel;
                                //vaunixCalFactorsM1D = programCalFactor;
                            }
                            
                            FloatM1D vaunixLevelsM1D(numMsrPorts,programLevel);
                            REDDRAGON_TRACE_VAL(vaunixLevelsM1D)
                            FloatM1D vaunixCalFactorsM1D(numMsrPorts,programCalFactor);
                            REDDRAGON_TRACE_VAL(vaunixCalFactorsM1D)

                            // Get autocal loadboard thru magnitude factors 
                            FloatM1D lb_s12MagsM1D( msrPorts.GetNumPins(), 0.0);
                            if( isIncident )
                            {
                                // lb_s12MagsM1D is zero
                            }
                            else if (useVaunix)
                            {
                                FloatM2D lb_factorsM2D;
                                double lb_s12Mag = 0.0;
                                IF_TESTER RF.ReadAutoCalLoadBoardFactors(msrPorts, RF_AUTOCAL_EXTERNAL_SOURCE, freqM1D, lb_factorsM2D, UTL_VOID ); 
                                IF_TESTER lb_s12Mag = 10.0*MATH.Log((FloatS)(lb_factorsM2D[SITE_1][0][2] * lb_factorsM2D[SITE_1][0][2] + lb_factorsM2D[SITE_1][0][3] * lb_factorsM2D[SITE_1][0][3]));
                                lb_s12MagsM1D = lb_s12Mag;
                            }
                            else
                            {
                                lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                            }
                            
                            
                        
                            REDDRAGON_TRACE_COUT << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                            
                            // Determine Point1 measure levels
                            msrPoint1LevelsM1D = srcPoint1LevelsM1D + lb_s12MagsM1D;
                            
                            // Digitizer Level In
                            pDigitizer->Level = msrPoint1LevelsM1D;
                            
                            
                            //------------------
                            // Set Measure & Dig
                            //------------------
                            
                            // Avoid slamming the input
                            FloatM1D loLevel(1, (IS_SIM) ? -50 : -119.0);
                            
                            if (useVaunix)// useVaunix
                            {
                                REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource (" << parkVaunixLevel << "," << freqS << ") "  << std::endl;
                                IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,freqS);
                                IF_TESTER TIME.Wait(0.1);
                            }
                            else
                            {
                                REDDRAGON_TRACE_COUT << "RF.SetSource( " << srcPorts << ", " << loLevel << ", " << freqM1D << ");" << endl;
                                RF.SetSource( srcPorts, loLevel, freqM1D);
                                TIME.Wait(0.001);
                            }

                            // Set Averaging
                            if( pDigitizer->RFFrequency < 4.0e9 )
                            {
                                pDigitizer->Averages = DigAverages1;
                                REDDRAGON_TRACE_VAL(pDigitizer->Averages);
                            }
                            else
                            {
                                pDigitizer->Averages = DigAverages2;
                                REDDRAGON_TRACE_VAL(pDigitizer->Averages);
                            }
        
                            // Set MeasureUser and SetDigitizer 
                            REDDRAGON_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
                            pDigitizer->SetDigitizer();
        
                            REDDRAGON_TRACE_COUT << "pDigitizer->SetMeasureUser();" << endl;
                            pDigitizer->SetMeasureUser();
                                
                            REDDRAGON_TRACE_COUT << "pDigitizer->DumpProperties( ExpandedDatalog);" << endl;
                            pDigitizer->DumpProperties( ExpandedDatalog);
        
                            REDDRAGON_TRACE_COUT << "pDigitizer->Prepare();" << endl;
                            pDigitizer->Prepare();

                            // Set the discrimator explicitly at the cross over frequency - overrides discriminator selected in prepare
                            //if( TaskIsInCalMode )
                            //   DiscrCrossOver_AfterPrepare( msrPorts);
                            IF_TESTER TIME.Wait(0.001);    
        
                            if( TaskIsInCalMode )
                                RFDIAG.SetPortRcvRFDiscriminator(msrPorts,  discriminator); 
                            // Determine actual Point1 Source Levels
                            FloatM1D actualSrcPoint1LevelsM1D(numMsrPorts);
                            if(( DoRefMeasurements) && !((REDDRAGONBase::IsDIGHB) && (fCNum == 1)))
                            {
                                // Get the actual source level from the reference table
                                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                                {
                                    // Get the actual Source level for each Port
                                    PinM srcPort = srcPorts[pinIndex];
                                    PinM msrPort = msrPorts[pinIndex];
                                    unsigned int srcPortNum = GetChanFromPinM( srcPort ); 
                                    unsigned int msrPortNum = GetChanFromPinM( msrPort );
                                     
                                     if(!REDDRAGONBase::isPortSelected(msrPortNum)){
                                        continue;
                                     }
                                    
                                    int srcLevelNum = (int)(srcPoint1LevelsM1D[SITE_1][pinIndex]);
                                    FloatM actualSrcLevel;
                                    
                                    REDDRAGON_TRACE_COUT << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << levelNum << ", FC" << fCNum << ");" << endl;
                                    if((fCNum == 8) || (fCNum == 9))
                                    {
                                      actualSrcLevel = GetScaSrcRefTable(srcPortNum,mHzNum,levelNum);
                                    }
                                    else
                                    {
                                      refvalues = GetScaSrcRefTableNew(srcPortNum,mHzNum,levelNum);
                                      actualSrcLevel = refvalues[SITE_1][ACTUAL_SRC_INDEX];
                                      srcPoint1LevelsM1D = refvalues[SITE_1][LEVEL_INDEX];
                                      srcpath = (RF_SRC_PATH)refvalues[SITE_1][PATH_INDEX];
                                      srcdsa = refvalues[SITE_1][DSA_INDEX];
                                      REDDRAGON_TRACE_COUT << "Measure Path srcdsa: " << srcdsa << "srclevel: " << refvalues[SITE_1][LEVEL_INDEX] << "srcpath:" << srcpath << "actualSrcLevel: "<< refvalues[SITE_1][ACTUAL_SRC_INDEX] << endl;
                                    }
                                    
                                    actualSrcPoint1LevelsM1D.SetValue(pinIndex, actualSrcLevel);
                                }
                            }                    
                            else
                            {
                                // For development assume that the calibrated source is accurate enough
                                if (useVaunix)
                                actualSrcPoint1LevelsM1D = srcPoint1LevelsM1D - vaunixCalFactorsM1D;  // actual level minus the vaunix cal factors
                                else
                                actualSrcPoint1LevelsM1D = srcPoint1LevelsM1D;
                            }
                            //-----------
                            // Set Source
                            //-----------
        
                            // set up Point1 levels and frequency 
                            if (useVaunix)// useVaunix
                            {
                                REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource (" << vaunixLevelsM1D << "," << freqM1D << ") "  << std::endl;
                                IF_TESTER RF.SetAutoCalLoadBoardExternalSource (vaunixLevelsM1D,freqM1D);
                                REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOn "  << std::endl;
                                //IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();  Vaunix is turned on in FreqRange loop once, and only once
                                IF_TESTER TIME.Wait( ExtSourceDelay );
                            }
                            else
                            {
                                REDDRAGON_TRACE_COUT << "RF.SetSource(" << srcPorts <<","<< srcPoint1LevelsM1D << "," << freqM1D << ");"<< " forFC" << fCNum << endl;
                                if((fCNum == 8) || (fCNum == 9))
                                  RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqM1D);
                                else
                                {    
                                  RF_BRICK bricksrc;
                                  RF_MODULE modulesrc;                           
                                  GetBrickAndModule(srcPorts, bricksrc, modulesrc);
                                  RFDIAG.SetSource( srcPorts, srcpath, srcPoint1LevelsM1D, freqM1D);
                                  RFDIAG.SetPortSrcOutputDSA(bricksrc, modulesrc, RFDIAG.GetPortModuleOutPort(srcPorts[0]), srcdsa);
                                }
                                IF_TESTER TIME.Wait(SourceDelay);
                            }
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
                                    REDDRAGON_TRACE_COUT << "pDigitizer->ReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                    digPoint1RdgsM1D = pDigitizer->ReadPower( (f==0) ? SourceDelay : FrequencyDelay );
                                    /*
                                    if( DoDDC)
                                    {
                                        REDDRAGON_TRACE_COUT << "pDigitizer->RFReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                        digPoint1RdgsM1D = pDigitizer->RFReadPower( (f==0) ? SourceDelay : FrequencyDelay );
                                    }
                                    else
                                    {
                                        REDDRAGON_TRACE_COUT << "pDigitizer->ReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                        digPoint1RdgsM1D = pDigitizer->ReadPower( (f==0) ? SourceDelay : FrequencyDelay );
                                    }
                                    */
                                }
                                else // Verify
                                {
                                    REDDRAGON_TRACE_COUT << "pDigitizer->RFReadPower(" << ((f==0) ? SourceDelay : FrequencyDelay) << ");" << endl;
                                    digPoint1RdgsM1D = pDigitizer->RFReadPower( (f==0) ? SourceDelay : FrequencyDelay );
                                }
    
                                // Plot Time Domain and Freq Domain for a single selected Port, Path, Freq 
                                bool doPlot=false;
                                if( SelectedPath && SelectedFreq )
                                {
                                        doPlot=true;
                                }
                                pDigitizer->ReadOverRangeTimeDomainFreqDomain( ExpandedDatalog, ExpandedDatalog, doPlot);
        
                                //dbm to mW to average
                                FloatS dbmVal = digPoint1RdgsM1D[SITE_1][0];  //TODO this will break for multiple pins, parallel measurements
                                
                                pAvgVal += MATH.Pow(10.0, (dbmVal/10.0)) ;
                        
                            }
                            digPoint1RdgsM1D[SITE_1][0] = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm  //TODO this will break for multiple pins, parallel measurements

                            //----------
                            // Calculate
                            //----------

                            // Calculate the actual Measure Input Level
                            FloatM1D actualMsrPoint1LevelsM1D(numMsrPorts);
                            actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D;
                            
                            REDDRAGON_TRACE_COUT << "actualSrcPoint1LevelsM1D = " << actualSrcPoint1LevelsM1D << endl;
                            REDDRAGON_TRACE_COUT << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                            REDDRAGON_TRACE_COUT << "actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D =" << actualMsrPoint1LevelsM1D << endl;

                            // calculate Digitizer Gain Cal Factors
                            FloatM1D digGainFactorsM1D(numMsrPorts);
                            digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D; // dBm
                            //std::cout << "digPoint1RdgsM1D: " << digPoint1RdgsM1D << " - actualMsrPoint1LevelsM1D: " << actualMsrPoint1LevelsM1D << std::endl;
                            //std::cout << " = digGainFactorsM1D: " << digGainFactorsM1D << std::endl;
                            REDDRAGON_TRACE_COUT << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;
                            REDDRAGON_TRACE_COUT << "digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D =" << digGainFactorsM1D << endl;
                            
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
                            // Handle freqs out of spec
                            if (freqS > REDDRAGON_MAX_FREQUENCY_SPEC)
                            {
                                    dlogTarget = TR_NO_FLOAT;
                                    dlogLoLim  = TR_NO_FLOAT;
                                    dlogHiLim  = TR_NO_FLOAT;
                            }
                                    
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
                                int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
        
                                double dlogValue = digGainFactorsM1D[SITE_1][ pinIndex ];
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
                                            + StringS("                                      Discriminator     = ") + IntS(discriminator+1).GetText() + StringS(" \n") ;  
                                    }                   
                                    else
                                    {
                                        dlogMessage = StringS("                                      Path Gain Error   = ") + FloatS(dlogValue).GetText() + StringS(" dBm\n"); 
                                    }                    
                                    pDatalogger->DLogTestMessage( 0, dlogMessage );
                                    
                                    if ( useVaunix)
                                    {
                                        dlogMessage = StringS("                                      Vaunix Error      = ") + FloatS(programCalFactor).GetText() + StringS(" dBm\n")
                                            + StringS("                                      Vaunix Level      = ") + IntS(programLevel).GetText() + StringS(" dBm\n") ;  
                                    }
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
                                        ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum][mHzNum] = dlogValue;        // y-axis dig digRdgS factor
                                        ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 2][mHzNum] = double(dlogLoLim);  // x-axis frequency
                                        ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 1][mHzNum] = double(dlogHiLim);  // x-axis frequency
                                    }
                                    else
                                    {
                                        // For debug, all of the measurements were made at the same frequency (DebugFreq)
                                        ArrayOfDigGainPathPlotArrays[pathIndex][0][f] = double(f + 1);       // x-axis frequency number
                                        ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum][f] = dlogValue;         // y-axis dig digRdgS factor
                                        ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 2][f] = double(dlogLoLim);  // x-axis frequency
                                        ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 1][f] = double(dlogHiLim);  // x-axis frequency
                                    }
                                }                            
                                REDDRAGON_TRACE_VAL(useDebugFreq)
                                // The array has 8000 possible mHzindexes so there will be a place for each possible frequency   
                                REDDRAGON_TRACE_COUT << " mHzNum=" << mHzNum << " pathIndex=" << pathIndex << " freqS=" << freqS << " dlogPortNum=" << dlogPortNum 
                                    << " dlogValue=" << dlogValue << " gPlotArrayWidth-1=" << gPlotArrayWidth-1  << " dlogLoLim=" << dlogLoLim << " dlogHiLim=" << dlogHiLim << endl; 
                                //----------------
                                // CalFactor Data
                                //----------------
                                
                                if( TaskIsInCalMode )
                                {
                                    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN;
                                    REDDRAGON_TRACE_COUT << "pREDDRAGONCalObj->Set( " << factorTypeS << ", " << int(dlogPortNum) << ", " << int(path) << ", " << int(discriminator)+1 << ", " << int(portDiplexer)+1 << ", " << int(portFilter)+1 << ", " << int(msbFilter)+1 << ", " << int(digFilterKey) << ", " << int(digConverterKey) << ", " << double(freqS) << ", " << &dlogValue << ");" << endl;
                                    pREDDRAGONCalObj->Set( factorTypeS, int(dlogPortNum), int(path), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &dlogValue); 
                                    
                                    // Path 9 is the same as Path 5
                                    if( path==RF_RCV_PATH_5)
                                        pREDDRAGONCalObj->Set( factorTypeS, int(dlogPortNum), int(RF_RCV_PATH_9), int(discriminator)+1, int(portDiplexer)+1, int(portFilter)+1, int(msbFilter)+1, int(digFilterKey), int(digConverterKey), double(freqS), &dlogValue); 
                                }
                        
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
                                              
                            REDDRAGON_TRACE_COUT << "Next Frequency " << endl;

                        }// for( f  process digitizer gain

                        pcsvFile->ofs << endl;
                        cout << "."; // Busy Indicator when in Fails Only mode
                        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of frequencies
                        
                        REDDRAGON_TRACE_COUT << "Next Path " << endl;


                        RF.Terminate(msrPorts+srcPorts);

                        if (useVaunix)
                        {
                            IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6.0e9);
                            IF_TESTER TIME.Wait( ExtSourceDelay );
                            //RF.SetAutoCalLoadBoardExternalSourceOff ();  Turn off outside of FreqRange loop                    
                        }

                    } //for( RF_RCV_PATH path  


                } // for discriminator loop


            }//For port loop

            cout << "."; // Busy Indicator when in Fails Only mode
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer
            
            REDDRAGON_TRACE_COUT << "Next Ports " << endl;
            ResetMuxesAndPorts();


        } // for filter combo index

        if (useVaunix)
        {
          IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6.0e9);
          IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
        }
    }// for freq range num

    //----------------
    // Save Calfactors
    //----------------

    if( TaskIsInCalMode==true )
    {
        cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        pREDDRAGONCalObj->Save( false );

        cout << "Done: Saving Calfactors to Temp Calfile " << endl << endl;
    }

    // pREDDRAGONCalObj->DumpCalfactorMaps(); // enabled by environment variable REDDRAGON_DEBUG_CALOBJECT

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
            modeTitleStrS = " Cal Gain Calfactor ";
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
                           StringS("Frequency(Hz)"),							    // XLabel,
                           modeTitleStrS,										            // YLabel,
                           SystemIdentificationString,									// Series Description
                           StringS("RD"),														// SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDig );	// ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 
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
	REDDRAGON_TRACE_COUT << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;


} // end DCVTaskExecute


void REDDRAGONCalScalarMeasurePath::TaskCleanup(bool is_reset)	// Cleanup hardware setup
{
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace )
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}


    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	REDDRAGON_TRACE_COUT <<  "pREDDRAGONCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

}

void REDDRAGONCalScalarMeasurePath::UpdateCharParams()			// Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


bool REDDRAGONCalScalarMeasurePath::GetTaskLimitsDigitizer(                       // will return true if found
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




void REDDRAGONCalScalarMeasurePath::GetDlogComment( 	UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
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



UDSTASK_CLASS(REDDRAGONCalScalarMeasurePath)



void REDDRAGONCalScalarMeasurePath_VrfMode::InitParams()              // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalScalarMeasurePath_VrfMode::InitParams", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalScalarMeasurePath_VrfMode::InitParams", "EXIT")
}

 

UDSTASK_CLASS(REDDRAGONCalScalarMeasurePath_VrfMode)

