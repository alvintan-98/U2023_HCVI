// Copyright (C) Cohu, Inc. 2024
//               All Rights Reserved
// Author: MK
// Date: Jan 8, 2024
// File: RFMUXCalScalarMeasureDUTDSA.cpp
// Description: RFMUX DCV source file to bring in DUT DSA cal from RD into PME
// 

#include <math.h>
#include "RFMacrosFunctions.h"
#include "RFCommonFunctions.h"
#include "RFMUXCalScalarMeasureDUTDSA.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;  // DCV Namespace
using namespace std;
using namespace REDDRAGON;
using namespace RFMUX;

static int ddcBin = 0;
static int numDSACodes = 128;
static int numIncidentDSACodes = 61;  // vector DSA restricted to max attenuation of 15dB (code 60)

static int gPlotArrayWidth = 67;//35;	   // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = numDSACodes;
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 8;

static FloatS2D DigGainPath1PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath2PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath3PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath4PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath5PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath6PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath7PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath8PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(gNumPlotArrays);


void RFMUXCalScalarMeasureDUTDSA::InitParams() {               // Used to initialize Task data
    if (DCVTrace)
        cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter("SelectedPath", "0 = All Paths, Num = Msr Path 1-4", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All Freqs, Num = FreqNum", IntS(0));
    AddCharParameter("SelectedFreqRange", "0 = AllFreqRanges, 1 = 10MHz..8.5GHz(12GHzGen), 1 = 10MHz..6.0GHz(6GHzGen), 2 = >6.0GHz..8.0GHz(6GHzGen+ExtSrc)", IntS(0));
    AddCharParameter("SelectedDSACode", "0 = All Codes, Num = DSA Code (1-128)", IntS(0));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Number of times to measure at the DebugFreq.", IntS(10));
    AddCharParameter("EnablePlotDig", "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(0.0));
    AddCharParameter("OverrideCalMode", "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0));
    AddCharParameter("DoSerialScaMsrPath", "FALSE=Parallel", BoolS(true));
    AddCharParameter("DoDDC", "True=DDC", BoolS(true));
    //AddCharParameter("UseExtSourceAbove6GHz", "True=Cal like 6GHz Genenerator", BoolS(false));


    ArrayOfDigGainPathPlotArrays[0] = DigGainPath1PlotArray;
    ArrayOfDigGainPathPlotArrays[1] = DigGainPath2PlotArray;
    ArrayOfDigGainPathPlotArrays[2] = DigGainPath3PlotArray;
    ArrayOfDigGainPathPlotArrays[3] = DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[4] = DigGainPath5PlotArray;
    ArrayOfDigGainPathPlotArrays[5] = DigGainPath6PlotArray;
    ArrayOfDigGainPathPlotArrays[6] = DigGainPath7PlotArray;
    ArrayOfDigGainPathPlotArrays[7] = DigGainPath8PlotArray;

}


void RFMUXCalScalarMeasureDUTDSA::TaskSetup() {                // Hardware setup
	// Hardware setup should be done here.
    if (DCVTrace)
        cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasureDUTDSA::TaskSetup", "EXIT");
        return;
    }

    GET_CHAR_PARAM_INT(SelectedFilterCombo, 0, 0, 14)
    GET_CHAR_PARAM_INT(SelectedPath, 0, 0, 8);
    GET_CHAR_PARAM_INT(SelectedFreq, 0, 0, 1000);
    GET_CHAR_PARAM_INT(SelectedFreqRange, 0, 0, 2)
    GET_CHAR_PARAM_INT(SelectedDSACode, 0, 0, 128);
    GET_CHAR_PARAM_INT(NumDebugFreqs, 1, 1, 100);
    GET_CHAR_PARAM_FLOAT(DebugFreq, 0.0, 0.0, 10.0e9);
    GET_CHAR_PARAM_FLOAT(MsrLevelBelowMax, 0.0, -100.0, 100.0);
    GET_CHAR_PARAM_BOOL(EnablePlotDig, false);
    GET_CHAR_PARAM_INT(OverrideCalMode, 0, 0, 2);
    GET_CHAR_PARAM_BOOL(DoSerialScaMsrPath, true)
    GET_CHAR_PARAM_BOOL(DoDDC, false)
    //GET_CHAR_PARAM_BOOL(UseExtSourceAbove6GHz, false)
    UseExtSourceAbove6GHz = false;
        // Override TaskIsInCalMode
        TaskIsInCalMode = true;
    if (OverrideCalMode == 1)
    {
        TaskIsInCalMode = true;
    } else
        if (OverrideCalMode == 2)
        {
            TaskIsInCalMode = false;
    }

    // Setup and Open a CSV characterization file
    pcsvFile->Open("/tmp/RFMUX_Cal_MsrDUTDSA_Characterization_Data.csv");
    pcsvFile->Clear();
}


void RFMUXCalScalarMeasureDUTDSA::DCVTaskExecute() {        // Used to execute a Task
    bool pathCalibrated[8];
    int firstFCTested = 0;
    
    pathCalibrated[0] = false;
    pathCalibrated[1] = false;
    pathCalibrated[2] = false;
    pathCalibrated[3] = false;
    pathCalibrated[4] = false;
    pathCalibrated[5] = false;
    pathCalibrated[6] = false;
    pathCalibrated[7] = false;
	// trace Internal Task Name 
    if (DCVTrace)
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarMeasureDUTDSA::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

	// Note: Global Options are set by REDDRAGONCalSetup task
	// Note:  ReddragonTrace and DoSerialMeasure are set by REDDRAGONCalSetup task
	// Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_START
	// Note: UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in REDDRAGONCalSetup task.
	// Note: CalObject is configured by REDDRAGONCalSetup task
	// Note: REDDRAGON AutoCalLoadBoard is opened by the REDDRAGONCalSetup task

	// Use generic datalogger
	pDatalogger->useRegistry(RFMUXCalRegistry);//localRegistry);
    pDatalogger->DLogTestTitle("RFMUXCalMeasure_RF_Scalar_DUT_DSA");

    // Additional measurements for ModTest
    BoolS modTest = RFMUXBase::FactoryMode;

    //------------------------------------------------
    // Set All RF Hardware to a known default condition
    //------------------------------------------------

    RF.Initialize();
    IF_TESTER TIME.Wait(InitializeDelay);

    //------------------------------------------------
    // Set Serial/Parallel measurement mode
    //------------------------------------------------

	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup

    RFMUX_TRACE_COUT << "DoSerialScaMsrPath = " << DoSerialScaMsrPath << endl;
    if (DoSerialScaMsrPath)
    {
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
        pDatalogger->DLogTestMessage(1, "SERIAL");
    } else
    {
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_PARALLEL);
        pDatalogger->DLogTestMessage(1, "PARALLEL");
    }

    //------------------------------------------------
    // DLog for DDC vs NON-DDC
    //------------------------------------------------

    if (DoDDC) 
        pDatalogger->DLogTestMessage(1, "DDC");
    else 
        pDatalogger->DLogTestMessage(1, "Non-DDC");

    //------------------------------------------------
    // Get Characterization parameters
    //------------------------------------------------

    bool useDebugFreq = (DebugFreq >= 10.0e6 && DebugFreq <= 10.0e9);
    RFMUX_TRACE("useDebugFreq", useDebugFreq);

    Point1BelowMaxMeasLevel_dB = MsrLevelBelowMax;	 // dB  
    RFMUX_TRACE("Point1BelowMaxMeasLevel_dB", Point1BelowMaxMeasLevel_dB);

    // Set the REDDRAGON drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    if (TaskIsInCalMode)
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    //-------------------------
	// Get Cal Factor Tolerance
    //-------------------------

    FloatS dlogTol = 0.0;
    FloatS dummyLo = 0.0;
    FloatS dummyHi = 0.0;
    GetTaskLimits("CFMsrRFDSAExpectTol_dB", dlogTol, dummyLo, dummyHi, 0.0, 0.0, 0.0);

    //---------------
    // FreqRange Loop
    //---------------
    
    // Use Vaunix ALB source?
    BoolS is8GHzMeasure = false;
    BoolS useVaunix = false; // true on freqRngNum=2
    IntS maxFreqRngNum = 1;

    // Is6GHzGen
    FloatS maxFreqRng1 = 6.0e9;
    FloatS maxSrcFreq = maxFreqRng1;
    RFMUX_TRACE_VAL(maxFreqRng1)
    
    RFMUX_TRACE_COUT << "RFDIAG.GetMaxSourceFrequency();" << endl;
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    IF_TESTER maxSrcFreq = RFDIAG.GetMaxSourceFrequency();
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);    

    RFMUX_TRACE_VAL(maxSrcFreq)

    if( !REDDRAGON_SUPPORT::isRD6() && ((maxSrcFreq <= maxFreqRng1) || UseExtSourceAbove6GHz))
    {
        is8GHzMeasure = true; 
        RFMUX_TRACE_COUT << "Get_6GhzTo8GhzSourceFactors();" << endl;
        Get_6GhzTo8GhzSourceFactors(ForceExternalSourceCal, -30, 10, 1, 1, false); // calibrates the Vaunix starting at -30dBm to +10dBm in 1dB steps average 1. later GetVaunixCalFactor() is called to program the Vaunix accurately
    }
    RFMUX_TRACE_VAL(is8GHzMeasure)

    if(is8GHzMeasure)
        maxFreqRngNum = 2;
    RFMUX_TRACE_VAL(maxFreqRngNum)

    // freqRng1 is 10MHz to 8.5GHz using 12GHz Gen
    // freqRng1 is 10MHz to 6.0GHz using 6GHZ Gen
    // freqRng2 is >6GHz to 8.0GHz using Vaunix Gen
    
    int pwrAvgs = 1;  //Power Averaging is required when using the Vaunix
    
    //object containing rules to select a filter combo
    const FCParams *filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    for (IntS freqRngNum = 1; freqRngNum <= maxFreqRngNum; ++freqRngNum)
        {
        // Vaunix
        if (freqRngNum == 2)
        {
            useVaunix = true; // eauivalent to freqRngNum==2
            pwrAvgs = 4;
        } else
        {
            useVaunix = false; // eauivalent to freqRngNum==1
            pwrAvgs = 1;
        }
        RFMUX_TRACE_VAL(freqRngNum)
        RFMUX_TRACE_VAL(useVaunix)

        // Skip non-selected Freq Ranges
        RFMUX_TRACE_VAL(SelectedFreqRange)
        bool isSelectedFreqRange = (SelectedFreqRange == freqRngNum);
        RFMUX_TRACE_VAL(isSelectedFreqRange)
        if (SelectedFreqRange != 0  && !isSelectedFreqRange)  // 0 = do all freq ranges
        {
            cout << "Skipping Non-Selected Frequency Range " << freqRngNum << endl;
            continue;
        }

    //---------------
	// Get Port List
    //---------------
    RFMUX_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP);", "CALL");
    pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts); 

	UnsignedS numPinSets = pCalList->size();
        RFMUX_TRACE("numPinSets", numPinSets);
        if(numPinSets < 1) {
            cout << "Cal Port List Has No Ports\n";
            continue;
        }
        //---------------------------
        // Open the AutoCalLoadBoard 
    //---------------------------
        RFMUX_TRACE("AutoCalLbStatus", AutoCalLbStatus);
        if (AutoCalLbStatus != RF_AUTOCAL_OK && IS_TESTER)
	{
        RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard()" << endl;
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		RFMUX_TRACE("AutoCalLbStatus", AutoCalLbStatus);
	}
        if (AutoCalLbStatus != RF_AUTOCAL_OK && IS_TESTER)
            throw TaskIncompleteException("CalScaMeasRFDSA Auto Cal Loadboard Not Open");

//        // Vaunix
//        if (!useVaunix)
//        {
//            // Vaunix Off
//            IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();    
//        } 
//        else // useVaunix
//        {
//            // Vaunix Parked
//            IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();         
//            IF_TESTER RF.SetAutoCalLoadBoardExternalSource(RFMUXBase::parkVaunixLevel, 6.0e9);
//        }
        IF_TESTER TIME.Wait(ExtSourceDelay);


        //------------
        // Port Loop 
        //------------
    FloatM1D msrFreqsM1D;

	RFMUX_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
	unsigned int portsIndex = 0;
    for (RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++, portsIndex++)
	{
		TestFreqPortStructure calStruct = (*calListIter);
		PinML msrPorts = calStruct.Ports;
		PinML srcPorts = calStruct.PairedPort;   // port that drives the above measure port
		msrFreqsM1D = calStruct.FrequencyList;
		
		UnsignedS numMsrPorts = msrPorts.GetNumPins();
		UnsignedS numSrcPorts = srcPorts.GetNumPins();
		
		PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if (numMsrPorts > 1)
            msrPort2 = msrPorts[1];
            
        IntS Port1NumI = IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI = IntS(GetChanFromPinM(msrPort2));
        
        if(!RFMUXBase::isPortSelected(Port1NumI)){
            cout << "Measure port " << Port1NumI << " not selected, skipping." << endl;
            continue;
        }
        if(!RFMUXBase::isPortSelected(Port2NumI)){
            cout << "Measure port " << Port2NumI << " not selected, skipping." << endl;
            continue;
        }      
          
        if (numMsrPorts > 1)
            cout << "Calibrating measure ports " << Port1NumI << "," << Port2NumI << endl;
        else
            cout << "Calibrating measure port " << Port1NumI << endl;
        
		

        FloatS1D origFreqList = msrFreqsM1D[SITE_1];
        //discr loop
        for (int discInt = RF_PORT_DISCRIMINATOR_3_2GHZ; discInt < RF_PORT_DISCRIMINATOR_NUM; ++discInt)
        {
            RF_PORT_DISCRIMINATOR discriminator = static_cast<RF_PORT_DISCRIMINATOR>(discInt);
            msrFreqsM1D =   GetDiscCalFrequencies(discriminator, origFreqList, useVaunix);
            int numFreqs = msrFreqsM1D.GetSize();
            RFMUX_TRACE("numFreqs", numFreqs);
            RFMUX_TRACE("msrFreqsM1D", msrFreqsM1D);


            // allow for selecting an individual port (skip non-selected port)
           
    
            // debug
                    if (0)
            {
                cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ msrPorts=" << msrPorts << " @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                        for (unsigned brickNum = 1; brickNum <= 2; ++brickNum) if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) != -1)
                            IF_TESTER RFDIAG.Dump(brickNum);
                cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
            }
    
            // Replace freq list with debug frequency
                    if (useDebugFreq)
            {
                        msrFreqsM1D.Resize(NumDebugFreqs);
                numFreqs = msrFreqsM1D.GetSize();
                        for (int fIndex = 0; fIndex < NumDebugFreqs; fIndex++)
                {
                            msrFreqsM1D.SetValue(fIndex, DebugFreq);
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
    
            //------------------
            // FilterCombo Loop
            //------------------
    
            // Get the appropriate filter combo indexs for WDSP or DIGHB
            FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
                    bool isWdsp = RFMUXBase::GetDigSlots(WdspHwType).any();
    
            for(auto fCIndex : calibratedFilterCombos)
            {
              FCDigSettings fcDigSettings = GetFilterComboSetups(fCIndex);
    
              int fCNum = fCIndex + 1;
              IntS fCNumS = fCNum;
    
              // Skip FC1 unless in Factory Mode
              if(!modTest && fCNum == 1){
                  
                  RFMUX_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
                  continue;
              }
              
    
              if (isWdsp && ((fCNum == 1) || (fCNum == 10) || (fCNum == 13) )) continue;
              RFMUX_TRACE_VAL(fCNum)
    
                // Skip Non-selected Filter combos
                if ((SelectedFilterCombo != 0 && SelectedFilterCombo != fCNum))
                {
                    RFMUX_TRACE_COUT << "Skipping FilterCombo Number " << IntS(fCNum) << endl;
                    continue;
                }
                
                //---------------------------
                // Set up the digitizer class
                //---------------------------
                
                IFFilterCombo filterCombo = REDDRAGON::filterCombos[fCIndex]; // fCIndex 7/8 is Filter Combo number 8/9
    
                FloatS sampleRateS       = fcDigSettings.ConverterRate; 
                UnsignedS numSamplesS    = fcDigSettings.Samples;
                double LOOffsetFreq     = fcDigSettings.LOOffset;
                FloatS LOOffsetFreqS     = fcDigSettings.LOOffset;
                UnsignedS decimationRatioS = fcDigSettings.DecimationRatio;
                UnsignedS numDeciSamplesS =  fcDigSettings.DeciSamples;
                RFMUX_TRACE_VAL(sampleRateS)
                RFMUX_TRACE_VAL(numSamplesS)
                RFMUX_TRACE_VAL(LOOffsetFreqS)
                RFMUX_TRACE_VAL(decimationRatioS)
                RFMUX_TRACE_VAL(numDeciSamplesS)
               
                RF_FILTER_TYPE msbFilterType;
                FloatS msbFilterFreq;
      
                GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
                DSP_FILTER_TYPE hbFilterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombo.dspFilterType;
                FloatS hbFilterFreq = isWdsp ? msbFilterFreq : (FloatS)filterCombo.dspFilterFrequency;
    
                //Only 400MHz converter used in Reddragon
                DSPConverterSelectionS hbConverterSelection = DSP_CONVERTER_HIGH_SPEED;
                FloatS hbConverterFrequency = 400.0e6;
    
                UnsignedS loops = 1;
                UnsignedS UTPaverages = 256; //16;
            
                FloatM1D measureLevel(numMsrPorts);  // gets overridden based on freq
                FloatM1D dummyFreq(numMsrPorts);  // gets overridden
                FloatM1D LOOffsetFreqM1D(numMsrPorts, LOOffsetFreq);
    
                PinML pairedSrcPorts = srcPorts;
                //for (RF_RCV_PATH path = RF_RCV_PATH_1; path <= RF_RCV_PATH_4; path = RF_RCV_PATH(path + 1))
                for (RF_RCV_PATH path = RF_RCV_PATH_2; path <= RF_RCV_PATH_4; path = RF_RCV_PATH(path + 2))
                {
                            // skip incident paths with external source
                            bool isIncident = (path == RF_RCV_PATH_6) || (path == RF_RCV_PATH_7);
                            if (useVaunix && isIncident)
                                continue;
    
//                    //only cal DSA on paths 1 and 4 in PME
//                    if ((path == RF_RCV_PATH_2) || (path == RF_RCV_PATH_3))
//                        continue;
    
                    // skip non-selected paths
                    bool isSelectedPath = SelectedPath == IntS((int)path);
                    if (SelectedPath != 0  && !isSelectedPath)
                    {
                        cout << "Skipping Non-selected Path " << IntS((int)path) << endl;
                        continue;
                    }
    
                    // Skip paths 6,7,8 for Filter Combo 1
                    if (((path == RF_RCV_PATH_6) || (path == RF_RCV_PATH_7) || (path == RF_RCV_PATH_8)) && (fCNum == 1))
                        continue;
    
                    RFMUX_TRACE_COUT << "---------------------------path" << path << "----------------------- " << endl;
    
                    pDigitizer->Path = path;
                    
                
                    double maxSourceLevel = MaxSourceLevel;
                        double nomThru = -10.0;
                            if (useVaunix)
                        {
                            maxSourceLevel = -6.0;
                            nomThru = -2.5;
                        }
    
                    // Paths 6 and 7 are incident measurements and are handled differently
                    if (isIncident)
                    {
                        // source on the same port as measure                   
                        srcPorts = msrPorts;
                        
                        // incident measurement does not go through the ALB     
                            nomThru = 0.0;
                            } else
                    {
                        srcPorts = pairedSrcPorts;
                    }
                    RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
                    RF.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE);
                    RF.ResolveSetup("ScaMeasRFSetup");
                            if (RFDIAG.GetSetupResolved() == false)      //if valid digitizer
                                throw TaskIncompleteException("ScaMeasRFSetup is invalid");
                    RF.SelectSetup("ScaMeasRFSetup");                    
    
    
    
                    // Not sure I need this block
                    double lockLevel = -119.0;
                    double lockFreq = 600.0e6;
                            FloatM1D lockLevelM1D(numSrcPorts, lockLevel);
                            FloatM1D lockFreqM1D(numSrcPorts, lockFreq);
                            if (!useVaunix)
                        {
                                RF.SetPathMode(srcPorts, RF_PATH_NORMAL);
                                RF.SetSource(srcPorts, lockLevelM1D, lockFreqM1D);
                        }
    
                    //--------------------------------------
                    // Make the AutoCalLoadBoard connections
                    //--------------------------------------
                    
    
                        // ALB Connection
                    RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU_10DB;
                            if (!useVaunix)
                        {
                            // Loopback Connection
                            bool isWdsp = RFMUXBase::GetDigSlots(WdspHwType).any();
                                if (isWdsp && ((path == RF_RCV_PATH_5) || (path == RF_RCV_PATH_7)))
                            {
                      autocalConnect = RF_AUTOCAL_THRU;
                              nomThru = 0.0;
                    }
                    if (isIncident)
                      autocalConnect = RF_AUTOCAL_50OHM;
                                IF_TESTER RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, autocalConnect);
                                IF_TESTER TIME.Wait(ALBConnectDelay);
                            } else
                        {
                            // Vaunix Connec{tion
                            autocalConnect = RF_AUTOCAL_EXTERNAL_SOURCE;
                            IF_TESTER RF.ConnectAutoCalLoadBoard(msrPorts, autocalConnect); // only one Vaunix per ALB - serial only
                            IF_TESTER TIME.Wait(ALBConnectDelay);
                        }
    
                    //---------------
                    // Frequency Loop
                    //---------------
                            for (int fIndex = 0; fIndex < numFreqs; fIndex++)
                    {
                            RFMUX_TRACE_COUT << "---------------------------fIndex" << fIndex << "------Measures with Digitizer ----------- " << endl;
    
                        // Skip non-selected frequencies
                                bool isSelectedFreq = (SelectedFreq == fIndex + 1);
                                if (SelectedFreq != 0 && !isSelectedFreq)
                        {
                                    cout << "Skipping Freq " << (fIndex + 1) << endl;
                            continue; 
                        }
                  
                        // determine the frequencies 
                            FloatS freqS = msrFreqsM1D[SITE_1][fIndex]; 
    
                                //check if current frequency can be used with current filter combo, if not, skip
                                if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, freqS, filterComboDecision))
                                    continue;
    
    
    
                                if ((isWdsp) && (fCIndex == 0))
                                    continue;
    
                                
                                firstFCTested = fCNum;
    
                                double tmpFilterFreq;
                                RF_FILTER_TYPE filterType;
                                double tmpDiplexerFreq;
                                REDDRAGON_SUPPORT::GetIFParamsFromFC(fCIndex + 1, tmpFilterFreq, filterType, tmpDiplexerFreq);
    
                                FloatM1D filterFreqM1D(numMsrPorts, (double)tmpFilterFreq);
                                FloatM1D diplexerFreqM1D(numMsrPorts, (double)tmpDiplexerFreq);
    
                                if (DoDDC && (ddcBin != 0))
                                {
                                    //SetDigitizer
                                    FloatS rbw = (sampleRateS/decimationRatioS) / numDeciSamplesS;
                                    FloatS ddcFreq = rbw * ddcBin;
                                    
                                    pDigitizer->SetProperties(
                                        msrPorts,                                 // PinML Pins,
                                        sampleRateS,                              // ConverterRate,
                                        decimationRatioS, //DecimationRatio
                                        numDeciSamplesS, // Samples,
                                        hbFilterFreq,                             // FloatS FilterFrequency,
                                        hbFilterType,                             // DSPFilterTypeS
                                        RFPrecisionS(RF_HIGH_PRECISION),          // RFPrecisionS Precision,
                                        loops,                                    // Loops,
                                        UTPaverages,                              // Averages,
                                        RFAverageModeS(RF_AVERAGE_UTP),           // RFAverageModeS AverageMode,
                                        BoolS(false),                             // LowSampling,
                                        LOOffsetFreqS,        // FloatS Carrier,
        
                                        RFFrequencyTypeS(RF_IF_FREQUENCY),        // RFFrequencyTypeS FrequencyType,
                                        ddcFreq,                            // FloatS Frequency,
                                        BoolS(false),                             // SyncDDC,
                                        BoolS(false),                             // UTPSync,
                                        hbConverterSelection,                     // DSPConverterSelectionS ConverterSelection,
        
                                                 //SetMeasureUser                                
                                        RFRcvPathS(RF_RCV_PATH_1),                // RFRcvPathS Path,
                                        RFMeasureModeS(RF_SCALAR),                // RFMeasureModeS Mode,
                                        measureLevel,                             // dummy Level, replace in the frequency loop
                                        dummyFreq,                                // dummy RFFrequency, replace in the frequency loop
                                        LOOffsetFreqM1D,                          // FloatM1D(loOffset),
                                        RFFilterTypeS(filterType),                // RFFilterTypeS FilterType,
                                        filterFreqM1D,
                                        diplexerFreqM1D,                          // FloatM1D DiplexerFrequency,
                                        RFIFPathS(RF_IF_PATH_AUTO),               // RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
                                        UnsignedS(1));                             // Harmonic // default = 1
                                          
                                }
                                else
                                    //SetDigitizer
                                    pDigitizer->SetProperties(
                                        msrPorts,                                 // PinML Pins,
                                        sampleRateS,                              // ConverterRate,
                                        (DoDDC ? decimationRatioS : UnsignedS(1)), //DecimationRatio
                                        (DoDDC ? numDeciSamplesS : numSamplesS), // Samples,
                                        hbFilterFreq,                             // FloatS FilterFrequency,
                                        hbFilterType,                             // DSPFilterTypeS
                                        RFPrecisionS(RF_HIGH_PRECISION),          // RFPrecisionS Precision,
                                        loops,                                    // Loops,
                                        UTPaverages,                              // Averages,
                                        RFAverageModeS(RF_AVERAGE_UTP),           // RFAverageModeS AverageMode,
                                        BoolS(false),                             // LowSampling,
                                        (DoDDC ? LOOffsetFreqS : UTL_VOID),        // FloatS Carrier,
        
                                        RFFrequencyTypeS(RF_LO_FREQUENCY),        // RFFrequencyTypeS FrequencyType,
                                        LOOffsetFreqS,                            // FloatS Frequency,
                                        BoolS(false),                             // SyncDDC,
                                        BoolS(false),                             // UTPSync,
                                        hbConverterSelection,                     // DSPConverterSelectionS ConverterSelection,
        
                                                 //SetMeasureUser                                
                                        RFRcvPathS(RF_RCV_PATH_1),                // RFRcvPathS Path,
                                        RFMeasureModeS(RF_SCALAR),                // RFMeasureModeS Mode,
                                        measureLevel,                             // dummy Level, replace in the frequency loop
                                        dummyFreq,                                // dummy RFFrequency, replace in the frequency loop
                                        LOOffsetFreqM1D,                          // FloatM1D(loOffset),
                                        RFFilterTypeS(filterType),                // RFFilterTypeS FilterType,
                                        filterFreqM1D,
                                        diplexerFreqM1D,                          // FloatM1D DiplexerFrequency,
                                        RFIFPathS(RF_IF_PATH_AUTO),               // RFIFPathS if_path, // default = RF_IF_PATH_AUTO,
                                        UnsignedS(1));                             // Harmonic // default = 1
        
        
    
                                pDigitizer->Path = path;
    
                        FloatM1D freqM1D(numMsrPorts);
                        freqM1D = double(freqS);  // each port is at the same frequency
                        RFMUX_TRACE("freqS", freqS);
    
                                unsigned int mHzNum = (unsigned int)(freqS / 1.0e6);
                        unsigned int mHzIndex = mHzNum - 1; 
    
                        pDigitizer->RFFrequency = freqM1D;
    
                        // Determine Max Measure Input Level for the Path
                        FloatS nomMsrLevelS = 0.0;
                                IF_TESTER nomMsrLevelS = GetMsrPathNomLevelIn(path, freqS, RF_HIGH_PRECISION);
                                if (useVaunix && (path == RF_RCV_PATH_5))
                              nomMsrLevelS = nomMsrLevelS - 15.0;
    
                        FloatM1D msrPoint1LevelsM1D(numMsrPorts);
                        FloatM1D nomPoint1LevelsM1D(numMsrPorts);
                        FloatM1D srcPoint1LevelsM1D(numMsrPorts);
                                nomPoint1LevelsM1D = double(nomMsrLevelS);
    
                        // Determine Point1 source Levels .
                                double msrPoint1Level = double(nomMsrLevelS - Point1BelowMaxMeasLevel_dB);
                            double srcPoint1Level = msrPoint1Level - nomThru;
                                if (srcPoint1Level > maxSourceLevel)
                                    srcPoint1Level = maxSourceLevel;
                        srcPoint1LevelsM1D = srcPoint1Level;
                 
    
                            // ALB Calfactors
                        FloatM1D lb_s12MagsM1D(msrPorts.GetNumPins(), 0.0);
                                if (!useVaunix)
                            {
                                // Get ALB thru factors
                                if (!isIncident)
                                {
                                    // Thru or Thru_10dB factors 
                                        lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, autocalConnect, freqM1D);
                                    } else
                                {
                                    // Incident factors are 0
                                }
                                } else
                            {
                                // Ext Source Vaunix to measure ports factors
                                FloatM2D lb_factorsM2D;
                                double lb_s12Mag = 0.0;
                                IF_TESTER RF.ReadAutoCalLoadBoardFactors( msrPorts, autocalConnect, freqM1D, lb_factorsM2D, UTL_VOID ); 
                                IF_TESTER lb_s12Mag = 10.0*MATH.Log((FloatS)(lb_factorsM2D[SITE_1][0][2] * lb_factorsM2D[SITE_1][0][2] + lb_factorsM2D[SITE_1][0][3] * lb_factorsM2D[SITE_1][0][3]));
                                lb_s12MagsM1D = lb_s12Mag;
                            }
                        RFMUX_TRACE("lb_s12MagsM1D", lb_s12MagsM1D);
    
                        // Determine Point1 measure levels
                        msrPoint1LevelsM1D = srcPoint1LevelsM1D + lb_s12MagsM1D;
    
                        RFMUX_TRACE("srcPoint1LevelsM1D ", srcPoint1LevelsM1D);
                        RFMUX_TRACE("msrPoint1LevelsM1D ", msrPoint1LevelsM1D);
                    
                        pDigitizer->Level = msrPoint1LevelsM1D;
                            
                            FloatM1D actualSrcPoint1LevelsM1D(numMsrPorts);
    
                            double genProgLevel = 0.0; // used to program the Vaunix
                            double genCalFactor = 0.0;
                            double genProgError = 0.0; 
                            double genDesiredLevel = srcPoint1LevelsM1D[SITE_1][0];
    //                        bool foundVaunixCF = false;
    //                        if (useVaunix)
    //                        {
    //                            // Vaunix error could be quite far off, so account for the error
    //                            RFMUX_TRACE_COUT << "GetVaunixCalFactor( " << genDesiredLevel << ", " << freqS << ", " << genProgLevel << ", " << genProgError << ");" << endl;
    //                                foundVaunixCF = GetVaunixCalFactor(genDesiredLevel, freqS, genProgLevel, genCalFactor); // returned genCalfactor is actually the inverse of the error
    //                            genProgError = -genCalFactor; 
    //                                if (!foundVaunixCF)
    //                            {
    //                                genProgLevel = genDesiredLevel;
    //                                genProgError = 0.0;
    //                                cout << "WARNING: No External Source Calfactor for " << genDesiredLevel << "dBm at " << freqS << "Hz (using nominals)" << endl;
    //                            }
    //                            actualSrcPoint1LevelsM1D = srcPoint1LevelsM1D + genProgError;
    //                       }
    //                       else
                               // RS Gen have no need to correct source levels since it is close enoughwe are measuring deltas not absolute gains
                               actualSrcPoint1LevelsM1D = srcPoint1LevelsM1D;
                           
    
                        // Calculate the Corrected Measure Input Level
                            FloatM1D actualMsrPoint1LevelsM1D(numMsrPorts);
    
                            IF_TESTER actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D;
    
                        // The simulated readback value will be equal to the target, so no correction
                            IF_SIM actualMsrPoint1LevelsM1D = 0.0;
    
                            RFMUX_TRACE("actualSrcPoint1LevelsM1D", actualSrcPoint1LevelsM1D);
                        RFMUX_TRACE("lb_s12MagsM1D", lb_s12MagsM1D);
                            RFMUX_TRACE("actualMsrPoint1LevelsM1D = actualSrcPoint1LevelsM1D + lb_s12MagsM1D", actualMsrPoint1LevelsM1D);
    
                                if (RFDumpTrace)
                                    RFDIAG.SetDebug(RF_DEBUG_INFO);
    
                        // ------------------
                        // Set up the measure
                        // ------------------
    
                        // Measure NON-DDC 
                        RFMUX_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
                        pDigitizer->SetDigitizer();
                        RFMUX_TRACE_COUT << "pDigitizer->SetMeasureUser();" << endl;
                        pDigitizer->SetMeasureUser();
                        pDigitizer->Prepare();
    
                        // -----------------
                        // Set up the source
                        // -----------------
                                //adjust source level
                                if (discriminator == RF_PORT_DISCRIMINATOR_1_6GHZ)
                                {
                                    if (freqS <= 1.4e9)
                                    {
                                        if (path < 5) //(path == RF_RCV_PATH_1) || (path == RF_RCV_PATH_3) || (path == RF_RCV_PATH_4))
                                            srcPoint1LevelsM1D += -1e-7 * freqS + 141;
                                        else
                                            srcPoint1LevelsM1D += -2e-8 * freqS + 24;
                                    }
                                }
                                if (discriminator == RF_PORT_DISCRIMINATOR_BYPASS)
                                {
                                    if (freqS <= 60e6)
                                    {
                                        if (path < 4) //(path == RF_RCV_PATH_1) || (path == RF_RCV_PATH_3))
                                            srcPoint1LevelsM1D += -2e-7 * freqS + 22; //34
                                        else if (path == RF_RCV_PATH_4)
                                            srcPoint1LevelsM1D += -2e-7 * freqS + 18; //34 
                                        else
                                            srcPoint1LevelsM1D = 19; //18;
                                    } else
                                        if (freqS < 600e6)
                                        {
                                            if (path == RF_RCV_PATH_1)
                                                srcPoint1LevelsM1D = -40;
                                            else
                                                if (path < 4)
                                                    srcPoint1LevelsM1D = -20;
                                                else
                                                    srcPoint1LevelsM1D = 0;//18;
                                        }
                                } //end of adjust source level
    

                                RFMUX_TRACE_COUT << "RF.SetSource(" << srcPorts << "," << srcPoint1LevelsM1D << "," << freqM1D << ");" << endl;
                                IF_TESTER RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqM1D);
                                TIME.Wait(3.0e-3);
   
    
                        // Hold the zero values
                        FloatM1D digGainFactorsDSAZero(numMsrPorts);
    
                        // Hold the cal factors for later plotting.  Initialize since we don't go all the way through the dsa loop for incident paths.
                        // See Functional Spec section 5.2.2
                        FloatS2D digGainFactorsS2D(numMsrPorts, numDSACodes, 999);
    
                        //---------
                        // DSA Loop
                        //---------
    
                        // Restrict incident paths (6 and 7)
                        unsigned int prevDsaCode = -1;
                              
                        for (unsigned int dsa = 0; dsa < (isIncident ? numIncidentDSACodes : numDSACodes); dsa++)
                        {
                            // Skip non-selected codes
                                    bool isSelectedCode = (SelectedDSACode == dsa + 1);
                                    if (SelectedDSACode != 0 && !isSelectedCode)
                                    {
                                        cout << "Skipping Code " << (dsa + 1) << endl;
                                continue; 
                            }
                                RFMUX_TRACE_VAL(dsa)
    
                            // Set the DSA
                            // Paths 1-4 use the RF DSA aka DUT DSA aka Port Output DSA
                            // Paths 5-8 use the Vector DSA
                            bool isVectorDSA = (path == RF_RCV_PATH_5) || (path == RF_RCV_PATH_6) || (path == RF_RCV_PATH_7) || (path == RF_RCV_PATH_8); 
                            UnsignedM1D dsaM1D(numMsrPorts, dsa);
                            PinML RDmsrPins(msrPorts);
                            for (UnsignedS i = 0; i < numMsrPorts; ++i)
                            {
                                //grab RD pin behind PME
                                RDmsrPins[i] = MapPMEpinToRDrefPinXseries(msrPorts[i]);
                            
                            }
                            // set RD DSAs using RF_SYSTEM_REDDRAGON 
                            RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);    
                                if (isVectorDSA)
                                {
                                    RFMUX_TRACE_COUT << "RFDIAG.SetPortVectorDSA( " << msrPorts << ", " << dsaM1D << ");" << endl;
                                    IF_TESTER RFDIAG.SetPortVectorDSA(RDmsrPins, dsaM1D);
                                    } else
                                {
                                    RFMUX_TRACE_COUT << "RFDIAG.SetPortOutputDSA( " << msrPorts << ", " << dsaM1D << ");" << endl;
                                    IF_TESTER RFDIAG.SetPortOutputDSA(RDmsrPins, dsaM1D);
                                }
                            RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                            
                            // dlog
                            FloatS dlogTarget = dsa * -0.25;  // the target is the expected gain
                            FloatS dlogLoLim = dlogTarget - dlogTol;
                            FloatS dlogHiLim = dlogTarget + dlogTol;
    
                            // FC1 Limits widened
                            // TODO: Add FC1 limits to xml file
                                    if (fCNum == 1)
                            {
                                        dlogLoLim = dlogTarget - 2.0 * dlogTol;
                                        dlogHiLim = dlogTarget + 2.0 * dlogTol;
                            }
    
                            // --------------------
                            // Make the measurement
                            // --------------------
                                    int averages = GetNumAverages(discriminator, path, dsa, freqS);
                            pDigitizer->Averages = averages;
    
                            RFMUX_TRACE_COUT << "pDigitizer->SetDigitizer();" << endl;
                            pDigitizer->SetDigitizer();
    
                            RFMUX_TRACE_COUT << "pDigitizer->DumpProperties( ExpandedDatalog);" << endl;
                                    pDigitizer->DumpProperties(ExpandedDatalog);
    
                            RFMUX_TRACE_COUT << "pDigitizer->Prepare();" << endl;
                            pDigitizer->Prepare();
                            
                                if( TaskIsInCalMode )
                                {
                                    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                                    // SetPortRcvRFDiscriminator() is a no-op unless using REDDRAGON
                                    for (int pinIdx = 0; pinIdx < numMsrPorts; pinIdx++)
                                        RFDIAG.SetPortRcvRFDiscriminator(MapPMEpinToRDrefPinXseries(msrPorts[pinIdx]),  discriminator);
                                    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);    
                                }  
    
                           //-----------
                            // Read Power
                            //-----------
                               FloatS pAvgVal = 0.0;
                            FloatM1D digPoint1RdgsM1D(numMsrPorts);
                               
                               for (int avgIter = 0; avgIter < pwrAvgs; ++avgIter)
                               {
                                        if (DoDDC)
                                        {
                                            RFMUX_TRACE_COUT << "pDigitizer->ReadPower(" << ((fIndex == 0) ? SourceDelay : DSADelay) << ", RF_DATA_RAW, ddcBin);" << endl;
                                            IF_TESTER digPoint1RdgsM1D = pDigitizer->ReadPower((fIndex == 0) ? SourceDelay : DSADelay, RF_DATA_RAW, ddcBin);
                                        } else
                                        {
                                            RFMUX_TRACE_COUT << "pDigitizer->ReadPower(" << ((fIndex == 0) ? SourceDelay : DSADelay) << ");" << endl;
                                            IF_TESTER digPoint1RdgsM1D = pDigitizer->ReadPower((fIndex == 0) ? SourceDelay : DSADelay);
                                        }
                                    
                                    //dbm to mW to average
                                    FloatS dbmVal = digPoint1RdgsM1D[SITE_1][0];
                                        FloatS mWVal  = MATH.Pow(10.0, (dbmVal / 10.0));
                                    pAvgVal += mWVal; //MATH.Pow(10.0, (dbmVal/10.0)) ;
                                } //Power Averaging
                                digPoint1RdgsM1D[SITE_1][0] = 10.0 * MATH.Log(pAvgVal / pwrAvgs);  //mW to dBm
    
    //cout<<"Discriminator: "<< discriminator<<"\tPath: " << path << "\tFrequency: " << freqS <<"\tNum Averages: " <<averages <<"\tDSA: "<< dsa <<"\tSource Level: " << srcPoint1LevelsM1D[SITE_1][0] <<"\tMeasure Val: " << digPoint1RdgsM1D[SITE_1][0] <<endl;
                            
                            IF_SIM digPoint1RdgsM1D = (double)dlogTarget;
                                RFMUX_TRACE("digPoint1RdgsM1D", digPoint1RdgsM1D);
                           
                                    bool doPlot = false;
                                    if (SelectedPath && SelectedFreq && SelectedDSACode)
                            {
                                        doPlot = true;
                            }
                                    IF_TESTER pDigitizer->ReadOverRangeTimeDomainFreqDomain(ExpandedDatalog, ExpandedDatalog, doPlot);
    
                            // ------------------------------------
                            // Calculate DSA Factors
                            // ------------------------------------
    
                            FloatM1D digGainFactorsM1D(numMsrPorts);
                                IF_TESTER digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D; // dBm
                                IF_SIM digGainFactorsM1D = (double)dlogTarget;
    
                            // Subtract out the zero value
                                if (dsa == 0) 
                                {
                                    digGainFactorsDSAZero = digGainFactorsM1D;
                                    RFMUX_TRACE_VAL(digGainFactorsDSAZero)
                                }
                            digGainFactorsM1D -= digGainFactorsDSAZero;
    
                                RFMUX_TRACE_VAL(actualMsrPoint1LevelsM1D)
                                RFMUX_TRACE("digGainFactorsM1D = digPoint1RdgsM1D - actualMsrPoint1LevelsM1D", digGainFactorsM1D);
                            
                            //--------------------------------------------
                            // CONDITIONAL DATALOG DIFFERENTIAL DSA CODES
                            //--------------------------------------------
                            float delta = digGainFactorsM1D[SITE_1][0];
                                    if (dsa > 0 && (dsa - prevDsaCode == 1))
                            {
                                        delta -= digGainFactorsS2D[0][dsa - 1]; //DLin code
    
                                FloatS dlogTargetS = -0.25;
                                FloatS dlogLoLimS  = dlogTargetS - 1.2;  //Call it a glitch if we exceed 1.2dB between codes (monotonicity forces such a large val)
                                FloatS dlogHiLimS  = dlogTargetS + 1.2;
    
                                        if (delta > dlogHiLimS || delta < dlogLoLimS)  // code pop, we want to fail this cal
                                {
                                    //Debug hooks to dump the info for glitches
                                    FloatM2D timeDPrior_pwrAvgs = pDigitizer->digGetTdAryPrior_pwrAvgs();
                                    FloatM2D timeDLast_pwrAvgs  = pDigitizer->digGetTdAryLast_pwrAvgs();
                                    
                                    //Validate that the size of the TD arrays is correct before printing them
                                    BoolS contDbg = true;
                                    
                                    if (timeDPrior_pwrAvgs.GetSize(2) == 0)
                                        contDbg = false;
                                    if (timeDLast_pwrAvgs.GetSize(2) == 0)
                                        contDbg = false;                                    
                                    
                                    if (contDbg)
                                    {
                                        //Write TD and Spec arrays for debug analysis
                                                for (int p = 0; p < 1; ++p)  //No power averaging support currently in RX DSA cal
                                        {
                                            IntS    codeInt  = dsa;
                                            StringS codeStr = codeInt.GetText();
                                            
                                            IntS    pwrInt  = p;
                                            StringS pAvgStr = pwrInt.GetText();
        
                                            StringS myFname = "/tmp/rxDsaGlitch_code_" + codeStr + "_pAvg_" + pAvgStr;
                                            
                                            StringS  fNameTdPrior = myFname + "_tdPrior.txt";
                                            FloatS1D tdPriors1d   = timeDPrior_pwrAvgs[SITE_1][p];
                                            WriteSVArray(tdPriors1d, fNameTdPrior, false, 0, 4); //binary? debug? precision
        
                                            StringS  fNameTdLast = myFname + "_tdLast.txt";
                                            FloatS1D tdLasts1d   = timeDLast_pwrAvgs[SITE_1][p];
                                            WriteSVArray(tdLasts1d, fNameTdLast, false, 0, 4); //binary? debug? precision
        
                                            FloatS1D specPriors1d = MATH.ComplexPowerFFT(tdPriors1d);
                                                    FloatS1D specPriordBm = CONV.VoltsTodBm(MATH.Sqrt(specPriors1d / 2.0), 50.0);
        
                                            StringS  fNamespecPrior = myFname + "_specPrior.txt";
                                            WriteSVArray(specPriordBm, fNamespecPrior, false, 0, 4); //binary? debug? precision
        
                                            FloatS1D specLasts1d = MATH.ComplexPowerFFT(tdLasts1d);
                                                    FloatS1D specLastdBm = CONV.VoltsTodBm(MATH.Sqrt(specLasts1d / 2.0), 50.0);
        
                                            StringS  fNameSpecLast = myFname + "_specLast.txt";
                                            WriteSVArray(specLastdBm, fNameSpecLast, false, 0, 4); //binary? debug? precision
                                            
                                        }
                                    }
    
                                    FloatS msrlevelS = msrPoint1LevelsM1D[SITE_1][0];
                                    StringS dlogComment = "";
                                    dlogComment  =  
                                        StringS("Msr Cal Scalar RF DSA DLin:") 
                                        + StringS(" FC") + fCNumS.GetText()
                                        + StringS(" Path") + UnsignedS(path).GetText()
                                        + StringS(" Discr") + UnsignedS(discriminator).GetText()
                                        + StringS(" ") + msrlevelS.GetText() + StringS("dBm")
                                                + StringS(" F") + UnsignedS(fIndex + 1).GetText() + StringS("=") + UnsignedS(mHzNum).GetText() + StringS("MHz")
                                                + StringS(" DSA=") + (isVectorDSA ? StringS("VectorDSA") : StringS("DutDSA")) + StringS(" Code=") + UnsignedS(dsa + 1).GetText();
        
                                    // DLog Test ID
                                            unsigned int dlogTestID = GetDlogTestID(0, 0, dsa, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzIndex); // for CPK purposes fCNumS needs to be in the DLog Comment so data from different filtercombos aren't combined for analysis
    
                                    bool thisPass = false;
                                            TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                                msrPorts[0], 
                                                                delta, 
                                                                dlogTargetS, 
                                                                dlogLoLimS, 
                                                                dlogHiLimS, 
                                                                DLOG_SCALE_NONE, 
                                                                DLOG_UNIT_DB, 
                                                                dlogComment, 
                                                                3, 
                                                                STDF_RATIO_LINEAR);
                                
                                }
                                
                            }  //Check for DSA DLin pops
                            
    
                            // --------------------------------------------------
                            // Loop through the Ports and Datalog the Cal Factors  
                            // --------------------------------------------------
    
                            for (unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++)
                            {
                                // datalog each port
                                PinM dlogPort = msrPorts[pinIndex];
                                        int dlogPortNum = GetChanFromPinM(dlogPort); if (dlogPortNum < 33 || dlogPortNum > 64)
                                            dlogPortNum = 0;
                                            
                                if(!RFMUXBase::isPortSelected(dlogPortNum)){
                                    continue;
                                }
                                
                                double dlogValue = digGainFactorsM1D[SITE_1][pinIndex];
                                digGainFactorsS2D[pinIndex][dsa] = dlogValue;  // store for plotting
                                FloatS nomMsrLevelS = nomPoint1LevelsM1D[SITE_1][pinIndex];
                                FloatS srclevelS = srcPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS actualSrcS = actualSrcPoint1LevelsM1D[SITE_1][pinIndex];
                           
                                FloatS lb_s12MagS = lb_s12MagsM1D[SITE_1][pinIndex];
                                FloatS msrlevelS = msrPoint1LevelsM1D[SITE_1][pinIndex];
                                    FloatS actualMsrS = actualMsrPoint1LevelsM1D[SITE_1][pinIndex];
                                FloatS digRdgS = digPoint1RdgsM1D[SITE_1][pinIndex]; 
    
                                // DLog Comment
                                StringS dlogComment = "";
                                dlogComment  =  
                                    StringS("Msr Cal Scalar RF DSA dGain:") 
                                    + StringS(" FC") + fCNumS.GetText()
                                    + StringS(" Path") + UnsignedS(path).GetText()
                                    + StringS(" Discr") + UnsignedS(discriminator).GetText()
                                    + StringS(" ") + msrlevelS.GetText() + StringS("dBm")
                                            + StringS(" F") + UnsignedS(fIndex + 1).GetText() + StringS("=") + UnsignedS(mHzNum).GetText() + StringS("MHz")
                                            + StringS(" DSA=") + (isVectorDSA ? StringS("VectorDSA") : StringS("DutDSA")) + StringS(" Code=") + UnsignedS(dsa + 1).GetText();
    
                                // DLog Test ID
                                        unsigned int dlogTestID = GetDlogTestID(0, 0, dsa, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzIndex); // for CPK purposes fCNumS needs to be in the DLog Comment so data from different filtercombos aren't combined for analysis
    
                                bool thisPass = false;
                                        TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
                                                                dlogPort, 
                                                                dlogValue, 
                                                                dlogTarget, 
                                                                dlogLoLim, 
                                                                dlogHiLim, 
                                                                DLOG_SCALE_NONE, 
                                                                DLOG_UNIT_DB, 
                                                                dlogComment, 
                                                                3, 
                                                                STDF_RATIO_LINEAR);
    
                                // show additional info in Factory Mode
                                        if (ExpandedDatalog == true || thisPass == false)
                                {
                                    StringS dlogMessage =  
                                          StringS("                                      Max Path Level    = ") + nomMsrLevelS.GetText() + StringS(" dBm\n")
                                                + StringS("                                      Discriminator     = ") + IntS(discriminator + 1).GetText() + StringS(" \n")
                                            + StringS("                                      Max Src Level     = ") + FloatS(maxSourceLevel).GetText() + StringS(" dBm\n")
                                            + StringS("                                      Prog Src Level    = ") + srclevelS.GetText() + StringS(" dBm\n")
                                            + StringS("                                      Actual Src Level  = ") + actualSrcS.GetText() + StringS(" dBm\n")
                                            + StringS("                                      ALB Thru          = ") + lb_s12MagS.GetText() + StringS(" dBm\n")
                                            + StringS("                                      Actual Msr Level  = ") + actualMsrS.GetText() + StringS(" dBm\n")
                                        + StringS("                                      Digitizer Reading = ") + digRdgS.GetText() + StringS(" dBm\n")                     
                                            + StringS("                                      DSA0 DeltaGain    = ") + digGainFactorsDSAZero.GetText() + StringS(" dBm\n")                     
                                            + StringS("                                      DSAcode DeltaGain = ") + digGainFactorsM1D.GetText() + StringS(" dB\n"); 
                                            if (useVaunix)
                                        {
                                            dlogMessage += 
                                              StringS("                                      Vaunix SrcLvl     = ") + FloatS(genDesiredLevel).GetText() + StringS(" dBm\n")
                                            + StringS("                                      Vaunix SrcErr     = ") + FloatS(genProgError).GetText() + StringS(" dBm\n")
                                            + StringS("                                      Vaunix ProgLvl    = ") + FloatS(genProgLevel).GetText() + StringS(" dBm\n");  
                                        }
                                            pDatalogger->DLogTestMessage(0, dlogMessage);
                                }
    
                                // -------------------------------
                                // Collect the digitizer plot data
                                // -------------------------------
    
                                        IntS pathIndex = (IntS)path - 1;
    
                                        if (((SelectedFilterCombo == 0) && ((fCNum == 8) || (fCNum == 9))) ||
                                            ((SelectedFilterCombo != 0) && (fCNum == SelectedFilterCombo)))
                                {
    
                                    // plot the dsa values for the debug frequency, if specified
                                            if (((SelectedFreq == 0) && (fIndex == 0)) || ((SelectedFreq > 0) && (fIndex + 1 == SelectedFreq)))
                                    {
                                        
                                        // For debug, all of the measurements were made at the same frequency (DebugFreq)
                                                ArrayOfDigGainPathPlotArrays[pathIndex][0][dsa] = dsa + 1;       // x-axis dsa code
                                        ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum][dsa]       = dlogValue; // y-axis dsa value
                                                ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 2][dsa] = double(dlogLoLim);  // x-axis
                                                ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth - 1][dsa] = double(dlogHiLim);  // x-axis
                                    }
                                }
    
                                RFMUX_TRACE_COUT << "Next Frequency " << endl;
    
                                //----------------------
                                // Characterization Data
                                //----------------------
                                        double filterFreq;
                                        RF_FILTER_TYPE tmpFilterType;
                                        double diplexerFreq;
                                        REDDRAGON_SUPPORT::GetIFParamsFromFC(fCIndex + 1, filterFreq, tmpFilterType, diplexerFreq);
    
    
                                         
                                // Set the Characterization Data                      
                                        pcsvFile->SetNextHeadingData("dlogPortNum ", dlogPortNum);
                                        pcsvFile->SetNextHeadingData("path ", path);
                                        pcsvFile->SetNextHeadingData("discriminator ", discriminator);
                                        pcsvFile->SetNextHeadingData("diplexerFreq ", diplexerFreq);
                                        pcsvFile->SetNextHeadingData("filterFreq ", filterFreq);
                                        pcsvFile->SetNextHeadingData("hbFilterFreq ", hbFilterFreq);
                                        pcsvFile->SetNextHeadingData("hbConverterFrequency ", hbConverterFrequency);
                                        pcsvFile->SetNextHeadingData("freqS ", freqS);
    
                                        pcsvFile->SetNextHeadingData("nomMsrLevelS ", nomMsrLevelS);
                                        pcsvFile->SetNextHeadingData("srclevelS ", srclevelS);
                                        pcsvFile->SetNextHeadingData("actualSrcS ", actualSrcS);
                                        pcsvFile->SetNextHeadingData("lb_s12MagS ", lb_s12MagS);
                                        pcsvFile->SetNextHeadingData("msrlevelS ", msrlevelS);
                                        pcsvFile->SetNextHeadingData("actualMsrS ", actualMsrS);
                                        pcsvFile->SetNextHeadingData("digRdgS ", digRdgS);
    
                                        pcsvFile->SetNextHeadingData("Calfactor", dlogValue);
                                        pcsvFile->SetNextHeadingData("dlogTarget", dlogTarget);
                                        pcsvFile->SetNextHeadingData("dlogLoLim", dlogLoLim);
                                        pcsvFile->SetNextHeadingData("dlogHiLim", dlogHiLim);
                                        pcsvFile->SetNextHeadingData("dlogTestID", dlogTestID);
    
                                // Write One row of Characterization Data to CSV file, Headings get written once
                                pcsvFile->WriteHeadings();
                                pcsvFile->WriteRowData();
    
                            } // for( unsigned int pinIndex=0  dlog pin loop
                            prevDsaCode = dsa;
                        } // for (dsa...  dsa loop
    
                        // -----------------------------
                        // Add cal factors to cal object
                        // -----------------------------
    
                                if (TaskIsInCalMode == true)
                        {
                            for (unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++)
                            {
                                RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_MEASURE_DUT_DSA; //REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN;
                                unsigned int msrPortNum = GetChanFromPinM(msrPorts[pinIndex]);
                                //RF_PORT_DISCRIMINATOR discriminator = GetDiscriminator(freqS);
    
                                if(!RFMUXBase::isPortSelected(msrPortNum)){
                                    continue;
                                }
                                
                                FloatS1D dsaData = digGainFactorsS2D[pinIndex];
                                double *calData, *dummy;
                                dsaData.GetPointers(calData, dummy);
                                
                                if (RFMUXBase::PostProcessCalFactors)
                                {
                                    int calDataSize = isIncident ? numIncidentDSACodes : numDSACodes;
                                    FloatS2D calDataOut(2, calDataSize, 0);
                                    for (int i = 0; i < calDataSize; i++)
                                    {
                                        calDataOut[0][i] = i;
                                        calDataOut[1][i] = dsaData[i];
                                    }
                                
                                    FloatS2D badCalPoints = RFFunctions::GetOutlierPoints(calDataOut, 4, 0.7, false, StringS("Measure DSA"));
        
                                    if (badCalPoints.GetSize() != 0)
                                    {
                                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "ScalarMeasureRFDSA: Outliers in Calfactors", NO_SITES, badCalPoints, __FILE__, __LINE__);
                                        /*
                                        printf("Outliers:\n");
                                    
                                        for (int j = 0; j < badCalPoints.GetSize(1); j++) 
                                        {
                                            printf("RFDSA (index, dsa value) = (%g, %g)\n" , badCalPoints[0][j], badCalPoints[1][j]);
                                        }*/
                                    }
                                }
                                        RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << path << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                        pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(path), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                //Merge Path 1 and 2 calfactors to save cal time because they share similar impedence.
                                if (path == RF_RCV_PATH_1)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_2) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_2), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }
                                if (path == RF_RCV_PATH_2)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_1) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_1), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }                                
                                //Merge Path 3 and 4 calfactors to save cal time because they share similar impedence.
                                if (path == RF_RCV_PATH_3)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_4) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_4), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }
                                if (path == RF_RCV_PATH_4)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_3) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_3), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }                            
                                // Set calfactors for path 8 and 9 to same as path 5
                                if (path == RF_RCV_PATH_5)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_9) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_9), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_8), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }
                                //Merge incident paths 6 and 7 to save cal time. They have similair calfactors, RF LNA is the only difference.
                                if (path == RF_RCV_PATH_7)
                                {
                                            RFMUX_TRACE_COUT << "pRFMUXCalObj->Set(" << factorTypeS << ", " << msrPortNum << ", " << int(RF_RCV_PATH_6) << ", " << discriminator + 1 << ", " << freqS << ", calData); " << endl;
                                            pRFMUXCalObj->Set(factorTypeS, msrPortNum, int(RF_RCV_PATH_6), int(discriminator) + 1, 1 /* RF DSA# */, 0, 0, 0, 0, double(freqS), calData);
                                    RFMUX_TRACE_COUT << "pRFMUXCalObj->Set() Done" << endl;
                                }
                            }
                        }
                        
                        
                        
                        pcsvFile->ofs << endl;  // add blank line to characterization data
                        
                        cout << "."; // Busy Indicator when in Fails Only mode
                                pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
                        
                        // Repeat the same frequency when at the cross over frequency
                                DiscrCrossOver_EndFreqLoop(& fIndex);
                        
                        RFMUX_TRACE_COUT << "Next Frequency " << endl;
                        
                        }  // for( fIndex  - frequency loop
                    
                    pcsvFile->ofs << endl;  // add blank line to characterization data
                    
                    cout << "."; // Busy Indicator when in Fails Only mode
                            pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
                    
                    RFMUX_TRACE_COUT << "Next Path " << endl;
                    
                        IF_TESTER RF.Terminate(msrPorts+srcPorts);
                        
                            if (useVaunix)   //Set level low for next test
                                IF_TESTER RF.SetAutoCalLoadBoardExternalSource(-30.0, 6.0e9);
                    
                        //Reset Ports to fix skipping paths
                        srcPorts = pairedSrcPorts;
    
                } //for( RF_RCV_PATH path  - path loop
                
                pcsvFile->ofs << endl;  // add blank line to characterization data
                
                cout << "."; // Busy Indicator when in Fails Only mode
                        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
    
            } //for rfpath
    
            pcsvFile->ofs << endl;  // add blank line to characterization data
            
            cout << "\n"; // Busy Indicator when in Fails Only mode
                    pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer
    
            } //For FC
            RFMUX_TRACE_COUT << "Next Ports " << endl;
    
        } // for discriminator
    
    //----------------
    // Save Calfactors
    //----------------

        if (TaskIsInCalMode == true)
    {
        cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
            pRFMUXCalObj->Save(false);
        cout << "Done: Saving Calfactors to Temp Calfile " << endl;
    }

    // Delete Setup
    RF.DeleteSetup("ScaMeasRFSetup");
    // ----
    // Plot
    // ----

    cout << "Wait: Plotting" << endl;

        for (int pathIndex = 0; pathIndex < gNumPlotArrays; pathIndex++)
    {
            if(!pathCalibrated[pathIndex]) continue;
            IntS pathNum  = pathIndex + 1;

            if (SelectedPath != 0  && SelectedPath != IntS(pathNum))
                continue;

        // Plot the selected filter combo if there is one, or #8 if not
        IntS fCNum = (SelectedFilterCombo != 0) ? SelectedFilterCombo : (IntS)firstFCTested;
            
        // Plot the selected frequency if there is one, or the first in the list if not
            unsigned int fIndex = ((SelectedFreq != 0) ? (unsigned int)SelectedFreq - 1  : (unsigned int)0);
            FloatS freqS = msrFreqsM1D[SITE_1][fIndex]; 

        // Plot Digitizer Gain CalFactors
            PlotFloatS2DArray(ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                              StringS("CalRFDDSA") + StringS("_Path") + IntS((int)pathNum).GetText() + StringS("_Freq") + freqS.GetText() + StringS("_FC") + fCNum.GetText(), // plotFileName,
                           GetExternalName() + StringS(" Cal: RFDSA - Path") + pathNum.GetText() + StringS(" Freq ") + freqS.GetText(),	 // plotTitle,
                           StringS("DSA value"),					// XLabel,
                           StringS("Cal Factor(dB)"),				// YLabel,
                           SystemIdentificationString,				// Series Description
                           StringS("RD"),					// SeriesPrefix,
                              true, 0, UTL_VOID, EnablePlotDig);      // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

        // Statistic
            if (useDebugFreq == true && EnablePlotDig == true)
        {
            cout << endl << "Path = " << pathIndex << endl;
                StatisticsOfFloatS2DArray(ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
        }
    }  // for( int pathIndex...

    cout << "Done: Plotting " << endl;
        
//        if (useVaunix)
//        {
//            IF_TESTER RF.SetAutoCalLoadBoardExternalSource(RFMUXBase::parkVaunixLevel, 6.0e9);
//            IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();         
//        }
        

    } // for Freq Range



    // Close the CSV Characterization file                                       
    pcsvFile->Close();

	// Datalog Message the Task Time
	RFMUX_TRACE_COUT << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;

} // end DCVTaskExecute


void RFMUXCalScalarMeasureDUTDSA::TaskCleanup(bool is_reset) { // Cleanup hardware setup
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
    if (DCVTrace)
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	RFMUX_TRACE_COUT <<  "pRFMUXCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

}

void RFMUXCalScalarMeasureDUTDSA::UpdateCharParams() {         // Used to update Char parameters
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
    if (DCVTrace)
        cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


void RFMUXCalScalarMeasureDUTDSA::GetDlogComment(UTL::StringS& dlogComment,          // returned with Description, path, and frequency in the string
                                                    const UTL::StringS& description,    // Describe the test
                                                    const UTL::IntS& filterCombo,       // Filter combo, 1 based
                                                     RF_RCV_PATH path,                   // path enum
                                                    const UTL::FloatS& freq,            // frequency Hz
                                                    const UTL::FloatS& msrlevelS,       // msr level in dBm
                                                    const UTL::IntS& dsaNum             // DSA number
                                                   )
{
    FloatS freqMhz = freq / 1.0e6;
	dlogComment  = 	description 
        + StringS(" FC") + filterCombo.GetText()
        + StringS(" path") + UnsignedS(path).GetText()
        + StringS(" ") + freqMhz.GetText() + StringS("MHz")
        + StringS(" ") + msrlevelS.GetText() + StringS("dBm")
        + StringS(" dsa") + dsaNum.GetText();
    
} // GetDlogComment()











int RFMUXCalScalarMeasureDUTDSA::GetNumAverages(RF_PORT_DISCRIMINATOR disc, RF_RCV_PATH path, int dsa, double freq)
{
    int averages = 2;
    switch (disc)
    {
    case RF_PORT_DISCRIMINATOR_3_2GHZ:
        {
            averages = 2;
            break;
        }
    case  RF_PORT_DISCRIMINATOR_1_6GHZ:
        {
            switch (path)
            {
            case  RF_RCV_PATH_1:
                {
                    if (freq < 1.4e9)
                        averages = 16 * dsa + 4;
                    else
                        if (dsa < 64)
                            averages = 2;
                        else
                            averages = int(0.333 * dsa - 17);
                    break;
                }
            case  RF_RCV_PATH_3:
                {
                    if (freq < 1.4e9)
                        averages = int(3.11 * dsa + 4);
                    else
                        averages = 2;
                    break;
                }
            case  RF_RCV_PATH_5:
                {
                    if (freq < 1.4e9)
                        averages = int(16 * dsa + 4);
                    else
                        averages = 2;
                    break;
                }
            case  RF_RCV_PATH_7:
                {
                    averages = 2;
                    break;
                }
            default:
                {
                    averages = 2;
                    break;
                }
            } //path
            break;
        } //RF_PORT_DISCRIMINATOR_1_6GHZ

    case  RF_PORT_DISCRIMINATOR_BYPASS:
        {
            switch (path)
            {
            case  RF_RCV_PATH_5:
                {
                    if (freq <= 50e6)
                    {
                        if (dsa > 16)
                            averages = int(18.5 * dsa - 292);
                    } else
                        if (freq < 600e6)
                            if (dsa > 64)
                                averages = int(0.22 * dsa - 12);
                    break;
                }
            case  RF_RCV_PATH_7:
                {
                    if (freq <= 50e6)
                    {
                        if (dsa > 16)
                            averages = int(5 * dsa + -71);
                    } 
                    else if (freq < 600e6)
                        if (dsa > 64)
                            averages = int(0.22 * dsa - 12);
                    break;
                }
            default:
                {
                    averages = 4;
                    break;
                }
            } //path
            break;
        } //RF_PORT_DISCRIMINATOR_BYPASS
    default:
            break;
    } //Discriminator
    if ((RFMUXBase::IsDIGHB) && (averages > 1024))  averages = 1024;
    
    return averages;
}

UDSTASK_CLASS(RFMUXCalScalarMeasureDUTDSA)

