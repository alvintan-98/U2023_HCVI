// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
/*
 * @file RFMUXVerifyScalarSourceMultiPort.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Hussain Vali Uddin        10/24/2023           Created.
 *
 */

#include "RFMUXVerifyScalarSourceMultiPort.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                          // for GNUPlotSV
#include "DiagCommonSupport.h"                  // for WriteSVArray
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"

using namespace DCV;
using namespace std;
using namespace RFFunctions;
using namespace RFMUX;
using namespace REDDRAGON;

namespace {
    int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
    int gPlotArrayLength = 9001;    // 9GHz/1MHz = 9000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 9000=9GHz..9.001GHz
    double gPlotArrayEmptyVal = 0.0;
    int numScalarSourceVerifyLevels = 2;

    FloatS3D ScaSrcVerArray(numScalarSourceVerifyLevels, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
    FloatS2D VerDLinArray  (gPlotArrayLength, 10, gPlotArrayEmptyVal);  //We'll resize on the fly

    // characterization parameters defaults
    IntS const SELECTED_SRC_MODE_DEF(0);
    IntS const SELECTED_PERF_MODE_DEF(0);  
    IntS const SELECTED_TONE_DEF(1);
    BoolS const ENABLE_PLOTS_DEF(false);
    BoolS const ENG_CHARACTERIZATION_DEF(false);
    BoolS const TEST_ONLY_MAX_LEVEL_DEF(false);
    BoolS const ENABLE_SVMCov_DEF(false);
//    BoolS const TEST_ONLY_HIGH_FREQ_DEF(true);
    FloatS const INNER_LEVEL_SWEEP_RANGE_DEF(0.15); // dB
    FloatS const INNER_LEVEL_SWEEP_STEP_DEF (0.05); // dB
    FloatS const OUTER_LEVEL_SWEEP_START_DEF(0.0);
    FloatS const OUTER_LEVEL_SWEEP_RANGE_DEF(-27.0); 
    FloatS const OUTER_LEVEL_SWEEP_STEP_DEF (-27.0); 

    const float ScalarSourceFocusedFrequencyAccuracyTolerance = 1.5;
    const float ScalarSourceDiagnosticFrequencyAccuracyTolerance = 1.5;
    const float ScalarSourceInterpolationFrequencyAccuracyTolerance = 1.0;
    const float DUTDSAMsrRangeLimit = 10.0;

    FloatM const levelOffM((IS_SIM) ? -50.0 : -119);
    const float waitTime = 1.0e-3; //Wait time after "set"
    UnsignedS numGenerators = 1;
    int numInnerLevels = 1;
}

RFMUXVerifyScalarSourceMultiPort::RFMUXVerifyScalarSourceMultiPort()
{
    ScalarSourceVerifyLevels.Resize(numScalarSourceVerifyLevels);
    ScalarSourceVerifyLevels[0] = OUTER_LEVEL_SWEEP_START_DEF;//  0.0; //dBm, exercises ranges 1:3
    ScalarSourceVerifyLevels[1] = OUTER_LEVEL_SWEEP_START_DEF + OUTER_LEVEL_SWEEP_STEP_DEF;//-25.0; -27.0 for two tone
    
    m_Freq2ToneSpaceFM = 1e6; 
}


void RFMUXVerifyScalarSourceMultiPort::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::InitParams", "ENTER");
    // characterization parameters added here.
    
    AddCharParameter("SelectedFreq", "0 = All, Value=Freq(Hz); for example enter 7.2e9 for 7.2GHz", FloatS(0.0));
    AddCharParameter("FreqStart", "Frequency Start MHz , should be >= 10MHz", FloatS(0.0));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, should be <= 8.5GHz", FloatS(0.0));
    AddCharParameter("FreqStep", "Frequency Step  MHz, use FFF freqs when StepFreq = 0 otherwise run  freq sweep from StartFreq to StopFreq", FloatS(0.0));    
    AddCharParameter("Selected_SrcMode", "0 = All Modes, Num = Mode (1=Gen split adj, 2=Gen split non-adj).", SELECTED_SRC_MODE_DEF);  
    AddCharParameter("Selected_PerfMode", "0 = All Performance Modes, Num = (1=HIGH_LIN or 2=HIGH_SNR)", SELECTED_PERF_MODE_DEF);
    AddCharParameter("Selected_Tone", "0 = All Tones, Num = Tone (1 or 2)", SELECTED_TONE_DEF);
    AddCharParameter("EnablePlot", "TRUE = Enable Plotting, FALSE = Disable Plotting", ENABLE_PLOTS_DEF);
    AddCharParameter("EngCharacterization", "TRUE = Engineering Characterization, extensive testing, FALSE = Limited Testing", ENG_CHARACTERIZATION_DEF);
    AddCharParameter("TestOnlyMaxLevel", "TRUE = DLin spec, only test ML, FALSE = Test non-max level too", TEST_ONLY_MAX_LEVEL_DEF);
    AddCharParameter("InnerLevelSweepRange", "Range sweep in dB", INNER_LEVEL_SWEEP_RANGE_DEF);
    AddCharParameter("InnerLevelSweepStep" , "Step size in dB"  , INNER_LEVEL_SWEEP_STEP_DEF);
    AddCharParameter("OuterLevelSweepStart", "Sweep start point dBm", OUTER_LEVEL_SWEEP_START_DEF);
    AddCharParameter("OuterLevelSweepRange", "Range sweep in dB"    , OUTER_LEVEL_SWEEP_RANGE_DEF);
    AddCharParameter("OuterLevelSweepStep" , "Step size in dB"      , OUTER_LEVEL_SWEEP_STEP_DEF);
    AddCharParameter("EnableCovMode", "TRUE = Enable SVMCov, FALSE = Disable SVMCov", ENABLE_SVMCov_DEF);

    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::InitParams", "EXIT");
}

void RFMUXVerifyScalarSourceMultiPort::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::TaskSetup", "ENTER");
    // Hardware setup should be done here.
    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "EXIT");
        return;
    }
     // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_FLOAT(SelectedFreq, 0.0, 0.0, 8.5e9)
    GET_CHAR_PARAM_FLOAT(FreqStart, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStop, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0, 1.0e9);
    GET_CHAR_PARAM_INT(Selected_SrcMode,  SELECTED_SRC_MODE_DEF, 0, 2);
    GET_CHAR_PARAM_INT(Selected_PerfMode, SELECTED_PERF_MODE_DEF, 0, 2);
    GET_CHAR_PARAM_INT(Selected_Tone,     SELECTED_TONE_DEF, 0, 2);
    GET_CHAR_PARAM_BOOL(EnablePlot, ENABLE_PLOTS_DEF);
    GET_CHAR_PARAM_BOOL(EngCharacterization, ENG_CHARACTERIZATION_DEF);
    GET_CHAR_PARAM_BOOL(TestOnlyMaxLevel, TEST_ONLY_MAX_LEVEL_DEF);
    GET_CHAR_PARAM_FLOAT(InnerLevelSweepRange, INNER_LEVEL_SWEEP_RANGE_DEF,   0.0 ,  20.0);
    GET_CHAR_PARAM_FLOAT(InnerLevelSweepStep,  INNER_LEVEL_SWEEP_STEP_DEF ,   0.02,   1.0);
    GET_CHAR_PARAM_FLOAT(OuterLevelSweepStart, OUTER_LEVEL_SWEEP_START_DEF, -120.0,  10.0);
    GET_CHAR_PARAM_FLOAT(OuterLevelSweepRange, OUTER_LEVEL_SWEEP_RANGE_DEF, -120.0, 120.0);
    GET_CHAR_PARAM_FLOAT(OuterLevelSweepStep,  OUTER_LEVEL_SWEEP_STEP_DEF,   -10.0,  10.0);
    GET_CHAR_PARAM_BOOL(EnableCovMode, ENABLE_SVMCov_DEF);
        
    //*********************************************************************************
    //** SVM Coverage
    //*********************************************************************************
    if (EnableCovMode) 
    {
      RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::GetCharParameters", "In EnableCovMode");
      OuterLevelSweepStart = 10.0;
      OuterLevelSweepRange = 21.0;
      OuterLevelSweepStep = -1.0;
      InnerLevelSweepRange = 4.0;
      InnerLevelSweepStep = 0.05;
      Selected_PerfMode = RF_PERFORMANCE_HIGH_SNR + 1;//0 based plus 1 to select individual mode.
      Selected_Tone = 1;
      Selected_SrcMode = SRC_MODE_GEN_SPLIT_ADJ + 1;//0 based plus 1 to select individual mode.
      EnablePlot = false;
      EngCharacterization = true;
      TestOnlyMaxLevel = true;
    }
    
    //Inner Level Resizing
    numInnerLevels = std::floor(InnerLevelSweepRange/InnerLevelSweepStep) + 1;
    
    ScalarSourceVerifyInnerLevels.Resize(numInnerLevels);
    ScalarSourceVerifyInnerLevels[0] = 0.0;
    for (int lvlIdx = 1; lvlIdx<numInnerLevels; ++lvlIdx)
        ScalarSourceVerifyInnerLevels[lvlIdx] = ScalarSourceVerifyInnerLevels[lvlIdx-1] + InnerLevelSweepStep;
        
    
    //Outer Level Resizing
    numScalarSourceVerifyLevels = MATH.Abs(OuterLevelSweepRange/ OuterLevelSweepStep) + 1;//same size regardless of outer level
    
    ScalarSourceVerifyLevels.Resize(numScalarSourceVerifyLevels);
    VerDLinArray.Resize(gPlotArrayLength, numInnerLevels*numScalarSourceVerifyLevels);

    ScalarSourceVerifyLevels[0] = OuterLevelSweepStart;
    for (int lvlIdx = 1; lvlIdx<numScalarSourceVerifyLevels; ++lvlIdx)
    {
        ScalarSourceVerifyLevels[lvlIdx] = ScalarSourceVerifyLevels[lvlIdx-1] + OuterLevelSweepStep;
    }
    
    
    RFMUX_TRACE_COUT <<  "ScalarSourceVerifyInnerLevels: " << ScalarSourceVerifyInnerLevels << endl;
    RFMUX_TRACE_COUT <<  "ScalarSourceVerifyLevels: " << ScalarSourceVerifyLevels << endl;

    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::TaskSetup", "EXIT");
}


void RFMUXVerifyScalarSourceMultiPort::DCVTaskExecute()        // Used to execute a Task
{

    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::DCVTaskExecute", "ENTER")
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); // RF_SYSTEM_RFMUX


    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXVerifyScalarSourceMultiPort");

    //-------------------
    // RD Init & Nominal RD Calfactors
    //-------------------
    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    numGenerators = RFDIAG.GetNumGeneratorOptions();  //Needs to be in REDDRAGON context

    //-------------------------------
    // RFDIAGDigitizer Class instantiation doesn't work in RF_SYSTEM_RFMUX, so do it here
    //-------------------------------
    if (RFFunctions::pRFDiagDig == NULL)
        RFFunctions::pRFDiagDig = new RFFunctions::RFDIAGDigitizer;

    RFFunctions::Initialize(
        RF_SYSTEM_RFMUX,            // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
        RF_INITIALIZE_FULL,         // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
        false,                      // BoolS inCalMode:               True=CalMode, False=VerifyMode
        RF_NOMINAL_CAL_FACTOR_NONE, // RFNominalCalFactorS nomCalFac: RF_NOMINAL_CAL_FACTOR_NONE ...
        1.0,                        // FloatS rfInitDelay:            Delay after RFInitialize
        5.0,                        // FloatS dspTimeOut:             Delay in seconds
        false,                      // BoolS resumeCal:               True=resume current cal, False=start new cal
        false /* intentionally */,  // BoolS forceFullCal:            True=FullCal, False=IncrementalCal
        UseServiceFFF,              // BoolS useServiceFFF:           True=Use the ServiceFFF, False=Use DefaultFFF plus customerFFFs
        UseDefaultFFF,              // BoolS useDefaultFFF:           True=Use the DefaultFFF only, False=Use DefaultFFF plus customerFFFs
        UseIncrementalFFF,
        DoSerialMeasure, // BoolS doSerialMeasure:         True=Get one pin at a time from the CalObject, False=multiple pins
        ExpandedDatalog, // BoolS expandedDatalog:         True=datalog supporting information, False=do not
        RfmuxTrace,      // BoolS dcvTrace:                True=call trace macros, False= don't call trace macros
        RFDumpTrace,     // BoolS drvTrace:                True=setup driver debug tracing, False=turn off drive debug tracing
        false            // BoolS useAppsDlog:             True=Apps datalogger, False=DCV datalogger
    );
    
    // Clear the plot array when plotting
    if( EnablePlot==true)
    {
        for (int outerIdx = 0; outerIdx < numScalarSourceVerifyLevels; ++outerIdx)
        {
            for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; ++plotWidthIndex)
                for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; ++plotLenIndex)
                {
                    ScaSrcVerArray[outerIdx][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
                }
        }
        for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; ++plotLenIndex)
            for( int powers=0; powers<numInnerLevels*numScalarSourceVerifyLevels; ++powers)
            {
                VerDLinArray[plotLenIndex][powers] = gPlotArrayEmptyVal;
            }

    }
    
    //---------------
    // Open Loadboard
    //---------------
    if (AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RFMUX_TRACE("opening Autocal LB", "CALL")
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        RFMUX_TRACE("Autocal LB Status", RFMUXBase::AutoCalLbStatus)
    }
    IF_TESTER if (AutoCalLbStatus != RF_AUTOCAL_OK)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");


    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXVerifyScalarSourceMultiPort");
    
    VerifyScalarSourceSplit();

    TaskIncomplete = false; // reset to false at the end of the task, when the task runs all the way through
    RFMUX_TRACE("TaskIncomplete", TaskIncomplete)
    RFMUX_TRACE("TaskPass", TaskPass)
    RFMUX_TRACE("CalPass", CalPass)
    
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::DCVTaskExecute", "EXIT");
}

void RFMUXVerifyScalarSourceMultiPort::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::TaskCleanup", "EXIT")
}

void RFMUXVerifyScalarSourceMultiPort::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::UpdateCharParams", "ENTER");
    
 
    RFMUX_TRACE("RFMUXVerifyScalarSourceMultiPort::UpdateCharParams", "EXIT");

    
}

BoolM1D RFMUXVerifyScalarSourceMultiPort::CheckForOverrange(const PinML &msrPins)
{
    // check overrangeM1D
    BoolM1D overrangeM1D, overrangeSimM1D(UTL_VOID);
    IF_SIM overrangeSimM1D.Resize(msrPins.GetNumPins(), false);
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, overrangeSimM1D);
    RFMUX_TRACE("overrangeM1D",  overrangeM1D)
    if (overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
    } 

    return(overrangeM1D);
}

void RFMUXVerifyScalarSourceMultiPort::VerifyScalarSourceSplit()
{
    int srcMode, perfMode, toneMode, maxLevelMode, freqIter, levelIter, innerLevelIter, testIter, portIter;  //For loop indices
    SRC_MODES srcModeEnum;
    RFPerformanceS perfModeEnum;
    RFSetupModeS RFToneSetup;
    StringS SourceSetupName;
    StringS commentString, srcModeComment, perfModeComment, toneModeComment, maxlvlModeComment;
    StringS baseComment, runtimeComment;
    string traceTabs;
    int testId = 1;
    int plotFreqs = 0;
    IntS portNum, portNumPair;
    int lasttestIter = 1;
    
    std::vector <int> tested_frqs;  //Running list of the tested freqs
    tested_frqs.clear();
    
    RFMUX_TRACE_COUT << "VerifyScalarSourceSplit():Begin\n";
    
    RF.Initialize(RF_INITIALIZE_FULL);
    
    //*********************************************************************************
    //** Tones
    //*********************************************************************************
    traceTabs = "\t"; //This is just to make a readable trace output
    for (toneMode = 1; toneMode <=2; ++toneMode)
    {                    
        if (Selected_Tone!=0 && (Selected_Tone!=toneMode))
        {
            cout << "WARNING: Skipping non-selected Tone Mode " << toneMode << endl;
            continue;
        }

        if (toneMode == 1)
        {
            RFToneSetup = RF_SOURCE_CW;
            toneModeComment = "CW_";
        }
        else
        {
            RFToneSetup = RF_SOURCE_2TONE;
            toneModeComment = "2Tone_";
            ScalarSourceVerifyLevels[1] = -27;//Only two levels under test, change lower level to -27 to avoid path 1 at 8GHz
        }
        
        RFMUX_TRACE_COUT << traceTabs << toneModeComment << "ToneMode\n";
        
    //*********************************************************************************
        //** Source Mode
    //*********************************************************************************
        traceTabs = "\t\t"; //This is just to make a readable trace output
        for (srcMode = SRC_MODE_GEN_SPLIT_ADJ; srcMode <= SRC_MODE_GEN_SPLIT; ++srcMode)
        {            
            if (Selected_SrcMode!=0 && (Selected_SrcMode!=srcMode+1))
            {
                cout << "WARNING: Skipping non-selected Source Mode " << srcMode << endl;
                continue;
            }
            
            if (srcMode == SRC_MODE_GEN_SPLIT_ADJ)
            {
                srcModeComment = "GenSplitAdj_";
                
                if( toneMode ==2 )
                {
                    if((numGenerators < 2))
                        continue;
                 }
            }
            else if (srcMode == SRC_MODE_GEN_SPLIT )
            {
                srcModeComment = "GenSplit_";
                
                if( toneMode ==2 )
                {
                    if((numGenerators < 2))
                        continue;
                 }
            }
            else
            {
                cout << "WARNING: Invalid Source Mode " << srcMode << endl;
                continue;

            }
                
            RFMUX_TRACE_COUT << traceTabs << srcModeComment << "SourceMode\n";
        
    //*********************************************************************************
            //** Ports
    //*********************************************************************************
            PinML srcPins;
            PinML pairPins;
            IntS numPins;
            
            std::vector <int> tested_ports;  //Running list of the tested ports
            tested_ports.clear();
            
            RFMUX_TRACE_COUT << traceTabs << "RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RFToneSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));\n";
            RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
            // this is required for proper src port pairs on dual brick system:
            pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
            
            RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RFToneSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); // MapFFFRemoveAboveMaxSourceFreq

            UnsignedS numPinSets = pCalList->size();
            if(numPinSets < 1) cout << "ScalarSplit Vrf Port List Has No Ports" << endl;             
            traceTabs = "\t\t\t"; //This is just to make a readable trace output
            
            for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); ++calListIter )
            {
                TestFreqPortStructure calStruct = (*calListIter);
    
                srcPins = calStruct.Ports;
                pairPins = calStruct.AdjacentPorts;
        
                PinM srcPin = srcPins[0];
                PinM srcPinPair = pairPins[0];
                IntS portNum = IntS(GetChanFromPinM(srcPin));
                IntS portNumPair = IntS(GetChanFromPinM(srcPinPair));
                               
                if (!isPortSelected(portNum)) {
                    cout << "Source Port " << portNum << " not selected, skipping." << endl;
                    continue;
                }

                //Check that we haven't already tested that port in another pairing
                std::vector<int>::iterator searchIter; 
                searchIter = std::find( tested_ports.begin(), tested_ports.end(), portNum );
                if (searchIter != tested_ports.end())
                {
                    RFMUX_TRACE_COUT << traceTabs << "Tested previously as a pair - Skipping port" << portNum << "\n";
                    continue; //In the list, pass and move to next port
                }
    
                //Port Pairings are tested differently depending on config
                if (srcMode == SRC_MODE_GEN_SPLIT)
                {
                    portNumPair = 32 + REDDRAGON::REDDRAGON_SUPPORT::GetSplitModePairedPort(portNum - 32);               
                    srcPinPair = GetGabPin(portNumPair);                            
                }
                // src pins
                PinML testPins(srcPin + srcPinPair);
                numPins = testPins.GetNumPins();   
                            
                // msr pins
                IntS portNumMsr(portNum + 1);
                IntS portNumPairMsr(portNumPair + 1);
                
                if ((portNum%2) == 0)
                {
                    portNumMsr = portNum - 1;
                    portNumPairMsr = portNumPair - 1;
                }
                
                PinM msrPin     = GetGabPin(portNumMsr);     
                PinM msrPinPair = GetGabPin(portNumPairMsr);     
                PinML msrPins(msrPin + msrPinPair);
                
                //Setups
                if (srcMode == SRC_MODE_GEN_SPLIT_ADJ)
                    SourceSetupName = "GenSplitAdj";
                else
                    SourceSetupName = "GenSplit";
                    
                // to show progress in FailsOnly mode:
                (testPins.GetText()+"_"+SourceSetupName+"_"+RFToneSetup.GetText()).Print();
                
                RFDIAG.DefineSetup( SourceSetupName, testPins, RFToneSetup, RF_GEN_SPLIT, 1);
                RF.DefineSetup( SourceSetupName, msrPins, RF_MEASURE);
                RF.ResolveSetup ( SourceSetupName );
                RF.SelectSetup  ( SourceSetupName );
                RFMUX_TRACE_COUT << traceTabs << "Testing ports " << portNum << "," << portNumPair << " in mode " << SourceSetupName << "\n";
   
    //*********************************************************************************
                //** Performance Mode
    //*********************************************************************************
                traceTabs = "\t\t\t\t"; //This is just to make a readable trace output
                for (perfMode = RF_PERFORMANCE_HIGH_LINEARITY; perfMode <=RF_PERFORMANCE_HIGH_SNR; ++perfMode )
                {                
                    if (Selected_PerfMode!=0 && (Selected_PerfMode!=perfMode+1))
                    {
                        cout << "WARNING: Skipping non-selected Performance Mode " << perfMode << endl;
                        continue;
                    }
                    
                    //SPR178635: Remove this mode until SPR resolved
                    if (( perfMode == RF_PERFORMANCE_HIGH_SNR ) && (toneMode==2))
                        continue;
        
                    perfModeEnum = (RFPerformanceS) perfMode;
                    
                    if (perfMode == RF_PERFORMANCE_HIGH_LINEARITY)
                        perfModeComment = "HighLin_";
                    else
                        perfModeComment = "HighSnr_";
                        
                    RFMUX_TRACE_COUT << traceTabs << perfModeComment << "PerformanceMode\n";
                        
    //*********************************************************************************
                    //** Max-Level Mode
    //*********************************************************************************
                    traceTabs = "\t\t\t\t\t"; //This is just to make a readable trace output
                    for (maxLevelMode = 0; maxLevelMode<=1; ++maxLevelMode)
                    {
                        if (maxLevelMode)
                            maxlvlModeComment = "MaxLevelUsed";
                        else
                            maxlvlModeComment = "NoMaxLevel";

                        if (TestOnlyMaxLevel && (maxLevelMode == 0))
                            continue;

                        RFMUX_TRACE_COUT << traceTabs << "MaxLevelMode? " << maxLevelMode << "\n";
                        
                        // MK: stick to hiSNR in maxLevel mode for now until maxLevel in hiLin mode is fixed to prevent rf genLevel changes
                        if (maxLevelMode && (perfMode == RF_PERFORMANCE_HIGH_LINEARITY))
                            continue;
                            
    //*********************************************************************************
                        //** Freqs
    //*********************************************************************************
                        //FloatS1D actualSrcPathGainS1D(numFreqs);

                        traceTabs = "\t\t\t\t\t\t"; //This is just to make a readable trace output
                        
                        int numFreqs = calStruct.FrequencyList.GetSize();
                        // Build the freq List based on the FreqStart, FreqStop and FreqStep.
                        // Use FFF freqList if FreqStep = 0 otherwise run the freqsweep from FreqStart to FreqStop
                        std::vector<FloatS> freqList;
                        if (FreqStep > 0)
                        {
                            const FloatS fstart = FreqStart * 1e6;
                            const FloatS fstop = FreqStop * 1e6;
                            const FloatS fstep = FreqStep * 1e6;
                
                            if (fstart < 10e6 || fstop > 8.5e9)
                                throw TaskIncompleteException("Start and Stop freqs are out of range!!!");
                                
                            for (FloatS freq = fstart; freq <= fstop; freq += fstep)
                            {
                                freqList.push_back(freq);
                            }
                        }
                        else
                        {
                            for (int freqIndex = 0; freqIndex < numFreqs; freqIndex++)
                            {
                                FloatS freq = calStruct.FrequencyList[freqIndex][SITE_1];
                                freqList.push_back(freq);
                            }
                        }

                        // TBD: ref measurements for all freqs first, but don't need to do it more than once
                        
                        // now loopback for all freqs
                        IntS freqNum = 0;
                        for (FloatS srcFreq : freqList)
                        {
                            freqNum += 1;
                            freqIter = freqNum-1;
                            // Skip Frequencies non-selected frequencies
                            if ((SelectedFreq > 0.1) && (SelectedFreq != srcFreq))
                            {
                                cout << "WARNING: Skipping non-selected Freq " << srcFreq << endl;
                                continue;
                            }
                            IntS tp_num = 1;
                            //Rerange the source level for portmux
                            if (!EnableCovMode)
                            {
                                ScalarSourceVerifyLevels[0] = OuterLevelSweepStart;
                                if (srcFreq < 4e9 && ScalarSourceVerifyLevels[0] > 6)
                                {
                                    ScalarSourceVerifyLevels[0] = 6;
                                }
                                if (srcFreq >= 4e9 && srcFreq < 6e9 && ScalarSourceVerifyLevels[0] > 5)
                                {
                                    ScalarSourceVerifyLevels[0] = 5;
                                }
                                if (srcFreq >= 6e9 && srcFreq < 8.5e9 && ScalarSourceVerifyLevels[0] > 0)
                                {
                                    ScalarSourceVerifyLevels[0] = 0;
                                }
                                if (srcFreq >= 8.5e9 && ScalarSourceVerifyLevels[0] > -2)
                                {
                                    ScalarSourceVerifyLevels[0] = -2;
                                }
                            }


                            if ((EnableCovMode) && (srcFreq >= 6e9))
                                tp_num = 2;

                            
                            if (!EngCharacterization)
                            {
                                //Gen Split Adj only test standard freq list
                                if( (srcMode == SRC_MODE_GEN_SPLIT_ADJ) && !((srcFreq == 10.0e6) || (srcFreq == 600.0e6) || (srcFreq == 1000.0e6) || (srcFreq == 2000.0e6) || (srcFreq == 4000.0e6) || (srcFreq == 6.0e9) || (srcFreq == 8.0e9) || (srcFreq == 9.0e9)) )
                                    continue;
                                    
                                //Only check Gen Split Adj/ Non-max level first frequency
                                if ( (srcMode == SRC_MODE_GEN_SPLIT_ADJ) && (!maxLevelMode) && (freqIter>1))
                                    continue; 
                            }
                            
                            RFMUX_TRACE_COUT << traceTabs << "Freq: " << srcFreq << "\n";
                            
                            // make a ref measurement with PS and DIG first to come up with digMsrError 
                            FloatM1D digMsrError(numPins, 0);
                            FloatM defFrq (srcFreq);
                            FloatM1D testFrqs (numPins, defFrq); 
                            // don't use loopback below 300MHz
                            BoolS usePowerSensor((srcFreq < 300_MHz) || RFDIAG.GetNumBricks());
                            if (usePowerSensor)
                            {
                                RFDIAG.ConnectAutoCalLoadBoard(testPins, RF_AUTOCAL_POWER_SENSOR);
                                TIME.Wait(ALBConnectDelay);
                            }
                            else
                            {
                                digMsrError = RFMUXVerifyScalarSourceMultiPort::MeasureDigError(testPins, msrPins, testFrqs);
                              //digMsrError.Print();
                            }
                            RFMUX_TRACE_COUT << traceTabs << "Freq: " << srcFreq << "   digMsrError: " << digMsrError << "\n";

    //*********************************************************************************
                            //** High Freq Test Point Iterations
    //*********************************************************************************
                            
                            for (testIter = 1; testIter <= tp_num; testIter++) {
                            
    //*********************************************************************************
                            //** Outer Levels
    //*********************************************************************************
                            traceTabs = "\t\t\t\t\t\t\t"; //This is just to make a readable trace output
                            float laststepsize = InnerLevelSweepStep;
                            FloatS lasttargetLvl = -99; //initilize to random value so that it does not equal to targetLvl in the first loop
                            FloatS targetLvl = 6;
                            for (levelIter=0; levelIter<numScalarSourceVerifyLevels; ++levelIter)
                            {
                                if (EnableCovMode)
                                {
                                    ScalarSourceVerifyLevels[0] = OuterLevelSweepStart;
                                    if (srcFreq < 4e9 && ScalarSourceVerifyLevels[levelIter] > 6)
                                    {
                                        continue;
                                    }
                                    if (srcFreq >= 4e9 && srcFreq < 6e9 && ScalarSourceVerifyLevels[levelIter] > 5)
                                    {
                                        continue;
                                    }
                                    if (srcFreq >= 6e9 && srcFreq < 8.5e9 && ScalarSourceVerifyLevels[levelIter] > 0)
                                    {
                                        continue;
                                    }
                                    if (srcFreq >= 8.5e9 && ScalarSourceVerifyLevels[levelIter] > -2)
                                    {
                                        continue;
                                    }
                                }
                                RFMUX_TRACE_COUT << traceTabs << "Outer Level: " << ScalarSourceVerifyLevels[levelIter] << "dBm\n";
                                                                                       
                                if ((!EngCharacterization) || (EnableCovMode))
                                {
                                  InnerLevelSweepStep = REDDRAGONSourceDlinGetTolerance(srcFreq, ScalarSourceVerifyLevels[levelIter]);// Check step size
                                  //recreate level array if step size changes
                                  if (laststepsize != InnerLevelSweepStep) 
                                  {
                                      //Inner Level Resizing
                                      numInnerLevels = std::floor(InnerLevelSweepRange/ InnerLevelSweepStep) + 1;
                                      if (InnerLevelSweepStep >= InnerLevelSweepRange) numInnerLevels = 2;
                                      RFMUX_TRACE_COUT << traceTabs << "numInnerLevels: " << numInnerLevels << "\n";
    
                                      ScalarSourceVerifyInnerLevels.Resize(numInnerLevels);
                                      ScalarSourceVerifyInnerLevels[0] = 0.0;
                                      for (int lvlIdx = 1; lvlIdx<numInnerLevels; ++lvlIdx)
                                      {
                                          RFMUX_TRACE_COUT << traceTabs << "ScalarSourceVerifyInnerLevels[" << lvlIdx << "]: " << ScalarSourceVerifyInnerLevels[lvlIdx] << "\n";
                                        ScalarSourceVerifyInnerLevels[lvlIdx] = ScalarSourceVerifyInnerLevels[lvlIdx-1] + InnerLevelSweepStep;
                                      }
                                      RFMUX_TRACE_COUT << traceTabs << "ScalarSourceVerifyInnerLevels: " << ScalarSourceVerifyInnerLevels<< "\n";
                                      laststepsize = InnerLevelSweepStep;
                                  }
                                }
                                if (EnableCovMode)
                                {
                                    targetLvl = REDDRAGON_SUPPORT::GetSourceTargetLevel(ScalarSourceVerifyLevels[levelIter], srcFreq, perfModeEnum);
                                    if (srcFreq < 4e9 && targetLvl > 6)
                                    {
                                        targetLvl = 6;
                                    }
                                    if (srcFreq >= 4e9 && srcFreq < 6e9 && targetLvl > 5)
                                    {
                                        targetLvl = 5;
                                    }
                                    if (srcFreq >= 6e9 && srcFreq < 8.5e9 && targetLvl > 0)
                                    {
                                        targetLvl = 0;
                                    }
                                    if (srcFreq >= 8.5e9 && targetLvl > -2)
                                    {
                                        targetLvl = -2;
                                    }
                                    if ((targetLvl == lasttargetLvl) || ((targetLvl-16 < ScalarSourceVerifyLevels[levelIter]-DUTDSAMsrRangeLimit) && (testIter == 1)))
                                    {
                                        RFMUX_TRACE_COUT << "Skipping target level: " << targetLvl << endl;
                                        continue; //Skip if target level is the same as last one, or over the 10dB range, no need to test the same level again
                                    }
                                }
    //*********************************************************************************
                                //** Inner Levels
    //*********************************************************************************
                                traceTabs = "\t\t\t\t\t\t\t\t"; //This is just to make a readable trace output
                                FloatM1D lastLevel;
                                FloatS lastSourceLevel;
                                for (innerLevelIter=0; innerLevelIter<numInnerLevels; ++innerLevelIter)
                                {    
                                    //If we aren't using Max Level syntax and in Split Mode don't validate inner step resolution as improper use mode
                                    if (!(maxLevelMode) && (innerLevelIter>0))
                                        continue;
                                        
                                    if (!EngCharacterization)
                                    {
                                        //2-Tone High Lin just tester outer level; code otherwise exercised elsewhere
                                        if ((toneMode == 2) && (perfMode == RF_PERFORMANCE_HIGH_LINEARITY) && (levelIter >0 ) && (innerLevelIter>0))
                                            continue;
                                    }
                             
                                    FloatS sourceLvl = ScalarSourceVerifyLevels[levelIter] - ScalarSourceVerifyInnerLevels[innerLevelIter];
                                    if (EnableCovMode) 
                                    {
                                      sourceLvl = targetLvl - 16.0/testIter + InnerLevelSweepRange/2 - ScalarSourceVerifyInnerLevels[innerLevelIter]; 
                                      //The new source level is set to test around 8db/16dB below target level, sweep through Inner Level Sweep Range.
                                    }
                                    
                                    //Setup the source now
                                    RFMUX_TRACE_COUT << traceTabs << "RF.SetSource Level: " << sourceLvl << "dBm" << endl;
                                    if (toneMode == 1) //CW
                                    {
                                        if (maxLevelMode) 
                                        {
                                           if (EnableCovMode) 
                                           {
                                             RF.SetSource(testPins, sourceLvl, srcFreq, perfModeEnum, targetLvl-0.001);
                                             //minus 0.001 to make sure the target level is the same as desired, not equal to one level above.
                                           }
                                           else
                                             RF.SetSource(testPins, sourceLvl, srcFreq, perfModeEnum, ScalarSourceVerifyLevels[levelIter]);
                                            
                                        }
                                        else
                                            RF.SetSource(testPins, sourceLvl, srcFreq, perfModeEnum);
                                    }
                                    else //2-Tone
                                    {
                                        //Not tested in EnableCovMode
                                        
                                        float multFspace = 1.0;  //First freq in the list we want to allow interpolation so push tone space above
                                        if (srcFreq <= 600e6)
                                            multFspace = -1.0;
                                            
                                        if (maxLevelMode){
                                             RF.SetSource(testPins, sourceLvl-3.0, srcFreq, sourceLvl-3.0, srcFreq-multFspace*m_Freq2ToneSpaceFM, perfModeEnum, ScalarSourceVerifyLevels[levelIter]);
                                        }
                                        else
                                            RF.SetSource(testPins, sourceLvl-3.0, srcFreq, sourceLvl-3.0, srcFreq-multFspace*m_Freq2ToneSpaceFM, perfModeEnum);
                                    }                                    
                                    RF.Prepare();
                                    IF_TESTER TIME.Wait(waitTime);

                                    FloatM defPower (sourceLvl);
                                    FloatM1D measPower, measPowerSimM1D(UTL_VOID);                                   
                                    IF_SIM measPowerSimM1D.Resize(numPins, defPower);
                                    FloatM1D refLevel (numPins, defPower);

                                    if (usePowerSensor)
                                        measPower = RFMUXVerifyScalarSourceMultiPort::MeasureALBPowerSensors(testPins, refLevel, testFrqs);
                                    else
                                    {
                                        measPower = RFMUXVerifyScalarSourceMultiPort::MeasureDig(testPins, msrPins, testFrqs, digMsrError);
                                    }     
                                    RFMUX_TRACE_COUT << traceTabs << "Measured powers[0][1]:\t" << measPower[SITE_1][0] << "\t" << measPower[SITE_1][1] << "\tdBm\n";

    //*********************************************************************************
                                    //** DATALOG
    //*********************************************************************************
                                    baseComment = srcModeComment + perfModeComment + toneModeComment + maxlvlModeComment;
                                    FloatS outerLevel = ScalarSourceVerifyLevels[levelIter];
                                    
                                    //Specifiy sig figs for proper dlog
                                    StringS outerLevelStr = "";
                                    IO.Print(outerLevelStr, "%.3f", outerLevel);
                                    StringS absLevelStr = "";
                                    IO.Print(absLevelStr, "%.3f", sourceLvl);

                                    runtimeComment = "FreqGHz_" + srcFreq/1e9 + "_LeveldBm_" + absLevelStr + "_" + "OuterLeveldBm_" + outerLevelStr + "_";
                                    commentString = "AbsPower_" + runtimeComment + baseComment;
                                    float freq = srcFreq;
                                    float level = sourceLvl;
                                    int AdjacentPortModuleState = 0;
                                    if (srcMode == SRC_MODE_GEN_SPLIT_ADJ)
                                        AdjacentPortModuleState = 1;                                    

                                    //float testTol = RFMUXSourceVerifyGetTolerance( (toneMode == 1), freq, level, (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState);
                                    float testTol = RFMUXSourceVerifyGetTolerance( (toneMode == 1), freq, level, false);

                                    float targetVal = sourceLvl; //check and reuse sourceLvl 
                                    
                                    //ToDo: HACK for Split Mode, follow up
                                    if ((toneMode==2) && (perfMode==RF_PERFORMANCE_HIGH_SNR))
                                        testTol += 1.0; //Issue with 2-tone High Snr split
                                    
                                    float llim = targetVal - testTol; //ScalarSourceAccuracyTolerance;
                                    float hlim = targetVal + testTol; //ScalarSourceAccuracyTolerance;
                                    
                                    //DCV datalogger is only single site
                                    testId = GetTestID(freq, srcMode, toneMode-1, perfMode, maxLevelMode, levelIter, innerLevelIter, 1);
                                    TaskPass &= pDatalogger->DLog(testId, testPins[0], measPower[SITE_1][0], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
                                    if(numPins>1) TaskPass &= pDatalogger->DLog(testId, testPins[1], measPower[SITE_1][1], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);

                                        if (!TaskPass && ExpandedDatalog)  
                                        {
                                            FloatM minLevel = RF.GetSourceLevelRange(testPins[0], RF_LEVEL_RANGE_LOWER); 
                                            RFSrcPathM1D sourcePath = RFDIAG.GetSourcePath(testPins);
                                            cout << " SrcPin = " << testPins[0] <<  ",  sourceLvl = " << sourceLvl<<  ",  srcPath = " << sourcePath << ",  measuredLvl = " << measPower<< ",  minLevel = "<< minLevel <<",  perfMode:" <<  perfModeEnum << "\n"<< endl; 
                                        }
                                    
                                    //**Plotting Logs
                                    if ((EnablePlot) &&
                                        (Selected_SrcMode  && (srcMode+1==Selected_SrcMode) ) &&
                                        (Selected_PerfMode && (perfMode+1==Selected_PerfMode) ) &&
                                        (Selected_Tone     && (toneMode==Selected_Tone) )
                                    )
                                    {
                                        RFMUX_TRACE_COUT << traceTabs << "Stuffing measured powers array\n";                                                      
                                        ScaSrcVerArray[levelIter][0]                [freqNum] = freq;  // x-axis frequency
                                        ScaSrcVerArray[levelIter][portNum-32]          [freqNum] = measPower[SITE_1][0];
                                        ScaSrcVerArray[levelIter][portNumPair-32]      [freqNum] = measPower[SITE_1][1];
                                        ScaSrcVerArray[levelIter][gPlotArrayWidth-2][freqNum] = llim;
                                        ScaSrcVerArray[levelIter][gPlotArrayWidth-1][freqNum] = hlim;
                                    }
                                    
                                    //Differential Linearity
                                    FloatM1D dLin;
                                    if ((innerLevelIter>0)&&(lasttestIter == testIter))  //Can only log DLin for iters 1+ and on the same DSA(8db/16db)
                                    {
                                        dLin = measPower - lastLevel;
                                        commentString = "DiffLin_" + runtimeComment + baseComment;
                                        //targetVal = -1.0*InnerLevelSweepStep; //Sweeping down in power
                                        targetVal = sourceLvl - lastSourceLevel; 
                                        testTol   = REDDRAGONSourceDlinGetTolerance(freq, level);
                                        
                                        llim = targetVal - 1.0*testTol;
                                        hlim = targetVal + 1.0*testTol;

                                        testId = GetTestID(freq, srcMode, toneMode-1, perfMode, maxLevelMode, levelIter, innerLevelIter, 0);

                                        bool pin0_Passed = pDatalogger->DLog(testId, testPins[0], dLin[SITE_1][0], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
                                        TaskPass &= pin0_Passed; //pDatalogger->DLog(testId, testPins[0], dLin[SITE_1][0], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
                                        bool pin1_Passed = true;
                                        if(numPins > 1) 
                                        {
                                            pin1_Passed = pDatalogger->DLog(testId, testPins[1], dLin[SITE_1][1], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);                                        
                                            TaskPass &= pin1_Passed;
                                        }
                                        //a little more info for failures:
                                        if ((!pin0_Passed || !pin1_Passed) && maxLevelMode && ExpandedDatalog)  
                                        {
                                            FloatM minLevel = RF.GetSourceLevelRange(testPins[0], RF_LEVEL_RANGE_LOWER); 
                                            cout << " SrcPin = " << testPins[0]<< ",  previousIterSourceLevel = "  <<lastSourceLevel << ",  previousIterMeasuredLevel = "  <<lastLevel[0]<< ",  sourceLvl = " << sourceLvl << ",  measuredLvl = " << measPower<< ",  maxLevel = "<< ScalarSourceVerifyLevels[levelIter] << ",  minLevel = "<< minLevel <<",  perfMode:" <<  perfModeEnum << "\n"<< endl; 
                                            if(numPins>1)
                                            {
                                                minLevel = RF.GetSourceLevelRange(testPins[1], RF_LEVEL_RANGE_LOWER); 
                                                cout << " SrcPin = " << testPins[1]<< ",  sourceLvl = " << sourceLvl << ",  maxLevel = "<< ScalarSourceVerifyLevels[levelIter] << ",  minLevel = "<< minLevel <<",  perfMode:" <<  perfModeEnum << "\n"<< endl; 
                                            }
                                        }
                                        
                                        
                                        //**Plotting Logs
                                        if ((EnablePlot) &&
                                            (Selected_SrcMode  && (srcMode+1==Selected_SrcMode) ) &&
                                            (Selected_PerfMode && (perfMode+1==Selected_PerfMode) ) &&
                                            (Selected_Tone     && (toneMode==Selected_Tone) ) 
                                        )
                                        {
                                            RFMUX_TRACE_COUT << traceTabs << "Stuffing measured diff lin array\n";                                                      
                                            int aryIdx = 0;
                                            int lvlIdx = (levelIter*numInnerLevels) + innerLevelIter;    
                                                
                                            VerDLinArray[0]                 [lvlIdx] = measPower[SITE_1][aryIdx];  // x-axis level
                                            VerDLinArray[freqNum]           [lvlIdx] = dLin[SITE_1][aryIdx];
                                            VerDLinArray[gPlotArrayLength-2][lvlIdx] = llim;
                                            VerDLinArray[gPlotArrayLength-1][lvlIdx] = hlim;
                                            
                                            if (innerLevelIter==1)
                                            {
                                                //Stuff the 0 index for viewability
                                                lvlIdx = (levelIter*numInnerLevels) + 0;
                                                VerDLinArray[0]                 [lvlIdx] = measPower[SITE_1][aryIdx];  // x-axis level
                                                VerDLinArray[freqNum]           [lvlIdx] = VerDLinArray[freqNum][lvlIdx+1];
                                                VerDLinArray[gPlotArrayLength-2][lvlIdx] = llim;
                                                VerDLinArray[gPlotArrayLength-1][lvlIdx] = hlim;
                                            }
                                            
                                            std::vector<int>::iterator searchIterFreqs; 
                                            searchIterFreqs = std::find( tested_frqs.begin(), tested_frqs.end(), freqNum );
                                            if (searchIterFreqs == tested_frqs.end())
                                            {
                                                tested_frqs.push_back( freqNum );
                                                ++plotFreqs;      
                                            }                                      
                                        }
                                    }
                                    lastLevel = measPower;
                                    lastSourceLevel = sourceLvl;
                                    lasttestIter = testIter;
                                } //end for Inner level iter
                                lasttargetLvl = targetLvl;    
                            } //end for Outer level iter
                            } //end for Test point iter
                        }//end for Freqs

                        if (toneMode == 1) //CW
                            RF.SetSource(testPins, levelOffM, 1.0e9, RF_PERFORMANCE_HIGH_LINEARITY);
                        else
                            RF.SetSource(testPins, levelOffM, 1.0e9, levelOffM, 1.001e9, RF_PERFORMANCE_HIGH_LINEARITY);

                        RF.Terminate(testPins + msrPins);

                    
                    }  //end for maxLevelMode
                
                }  // end for perfMode (HIGH_LIN/ HIGH_SNR)
                
                tested_ports.push_back( portNum     ); //Add the last tested ports to the running list
                if(numPins>1) tested_ports.push_back( portNumPair );
            
            } // end for ports
        
        } // end for srcMode (Gen Per Port/ Split)
        
    }  // end for toneMode (CW/ 2-Tone)
    
    //**Plot
    if( EnablePlot)
    {
        //**Plotting Logs
        if( Selected_SrcMode && Selected_PerfMode && Selected_Tone )
        {
            for (IntS outerIdx = 0; outerIdx< numScalarSourceVerifyLevels; ++outerIdx)
            {
                RFMUX_TRACE_COUT << "Plotting measured powers array\n";                                                      
                StringS idxAsString = outerIdx.GetText();
                PlotFloatS2DArray( ScaSrcVerArray[outerIdx], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                                   StringS("AbsolutePower") + idxAsString,  // plotFileName,
                                   GetExternalName() + "User Level",        // plotTitle,
                                   StringS("Frequency(Hz)"),                // XLabel,
                                   StringS("Measured Power(dBm)"),          // YLabel,
                                   StringS("Tester,Time&Date"),             // Series Description
                                   StringS("RD"),                   // SeriesPrefix,
                                   true, 0 );
            }
        }
                           
        if( Selected_SrcMode && Selected_PerfMode && Selected_Tone )
        {
            // Plot the DLin array: here we want X,Y format where X is output power
            RFMUX_TRACE_COUT << "Plotting diff lin array\n";                                                      
            StringS TesterNameString = getenv("LTX_TESTER");
            GNUPlotSV  plotSV("DLin" + StringS("_") + TesterNameString);
            plotSV.SetTitle("DLin_v_UserLevel");
            plotSV.SetBinaryDataFileMode(false);  // Hardware engineers have scripts to analyze the text files that are generated
            plotSV.SetPersist(true);
            plotSV.SetXLabel("UserLevel(dBm)");
            plotSV.SetYLabel("Dlin(dB)");
            StringS1D seriesLabels(plotFreqs+2);
            seriesLabels[0] = "Lvl";
    
            int rowCount = numInnerLevels * numScalarSourceVerifyLevels;
            FloatS2D plotArray(plotFreqs+2, rowCount);
        
            RFMUX_TRACE_COUT << "PlotFreqs: " << plotFreqs << "\n";                                                      
            for( IntS i = 0; i < plotFreqs; ++i ) 
            {
                for (int r = 0; r<rowCount; ++r)
                    plotArray[i][r] = VerDLinArray[i][r];
                seriesLabels[i] = "Lvl" + i.GetText();
                RFMUX_TRACE_COUT << "labels: " << seriesLabels[i] << "\n";                                                      
            }
        
            for (int r = 0; r<rowCount; ++r)
            {
                plotArray[plotFreqs+0][r] = VerDLinArray[gPlotArrayLength-1][r];
                plotArray[plotFreqs+1][r] = VerDLinArray[gPlotArrayLength-2][r];
            }
                
            seriesLabels[plotFreqs + 1] = "LoLimit";
            seriesLabels[plotFreqs + 0] = "HiLimit";
            
            if ( DCVTrace )
            {
                for (int yy=0; yy<plotFreqs+2; ++yy)
                {
                    for (int zz=0; zz<rowCount; ++zz)
                         cout << "Vals: " << yy << " " << zz << " " << plotArray[yy][zz] << " " << seriesLabels[yy] << "\n"; 
                }
            }

            plotSV.SetGrid(true);
            plotSV.SetLinesPointsStyle(2); // 0=line, 1=point, 2=linepoint
            plotSV.PlotXY(plotArray, seriesLabels, "", "", true, false);
            WriteSVArray (plotArray, seriesLabels, StringS("/tmp/") + "DiffLin" + StringS("_") + TesterNameString  + ".txt");
            plotSV.Close();
        }
    }//if enablePlot 
}

unsigned int RFMUXVerifyScalarSourceMultiPort::GetTestID(FloatS freqS, IntS srcMode, IntS toneMode, IntS perfMode, IntS maxLvlMode, IntS outerLvl, IntS innerLvl, IntS absPower) 
{
    //max Test ID is 4 byte unsigned int = 4.2xxe9
    unsigned int TestID;

    TestID  = freqS/10e6;      //4 digits 10GHz; can't have 1MHz resolution too many modes
    TestID += outerLvl*1e4;    //Outer level 1:9
    TestID += innerLvl*1e5;    //Inner level 1:99
    
    // T S S P M
    // 4 3 2 1 0
    //Tone Mode 1:2
    //Src Mode  0:2
    //Perf Mode 0:1
    //Max Level 0:1
    int tempBinCode = maxLvlMode;
    tempBinCode    += perfMode << 1;
    tempBinCode    += (srcMode & 3) << 2;
    tempBinCode    += toneMode << 4;
    
    tempBinCode    += (absPower)*32;
    
    TestID += tempBinCode * 1e7;

    return TestID;
}

FloatM1D RFMUXVerifyScalarSourceMultiPort::MeasureALBPowerSensors(const PinML &pins, const FloatM1D &level, const FloatM1D &frequency)
{

        FloatM1D power(pins.GetNumPins(), -99);
    
        RF.MeasureAutoCalLoadBoardPower(pins, level, frequency, power, level);

        if (power.AnyLess(-99.0)) RF.MeasureAutoCalLoadBoardPower(pins, level, frequency, power, level);
        if (power.AnyLess(-99.0)) RF.MeasureAutoCalLoadBoardPower(pins, level, frequency, power, level);
        if (power.AnyLess(-99.0)) power = NAN;

        return power;  
}

FloatM1D RFMUXVerifyScalarSourceMultiPort::MeasureDig(const PinML &srcPins, const PinML &msrPins, const FloatM1D &frequency, const FloatM1D &digError)
{
        int numPins(srcPins.GetNumPins());
        FloatM1D power(numPins, -99);  

        RF.StartMeasure (msrPins);
        FloatM1D MeasPower(numPins, 999), MySimMeasData(numPins, 0);
        RF.Wait(msrPins);
        if (!CheckForOverrange(msrPins).AnyEqual(true))
            RF.ReadPower (msrPins, MeasPower, MySimMeasData);
         
        // get ALB loss
        FloatM1D albLoss = -1.0 * RFMUXBase::GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU_10DB, frequency);

        power = MeasPower + albLoss - digError;
        
        return power;  
}

FloatM1D RFMUXVerifyScalarSourceMultiPort::MeasureDigError(const PinML &srcPins, const PinML &msrPins, const FloatM1D &frequency)
{
        int numPins(srcPins.GetNumPins());
        FloatM1D power(numPins, -99);
        FloatM1D msrPS(numPins, -99);
        
        // measure src with PS
        IF_TESTER RFDIAG.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
        FloatM1D srcLevel(numPins, 0.0);
        RF.SetSource(srcPins, srcLevel, frequency);
        TIME.Wait(ALBConnectDelay);
        msrPS = MeasureALBPowerSensors(srcPins, srcLevel, frequency);

        // measure the same src with dig
        UnsignedS numUTPavgs(128);
        RF.SetMeasure (msrPins, RF_SCALAR, -10.0_dBm, frequency[0], 0_Hz, numUTPavgs, RF_AVERAGE_UTP);
        RF.Prepare(); 
        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPins, msrPins, RF_AUTOCAL_THRU_10DB);            
        TIME.Wait(ALBConnectDelay);                         
        RF.StartMeasure (msrPins);
        FloatM1D MeasPower(numPins, 999), MySimMeasData(numPins, 0);
        RF.Wait(msrPins);
        if (!CheckForOverrange(msrPins).AnyEqual(true))
            RF.ReadPower (msrPins, MeasPower, MySimMeasData);
         
        // get ALB loss
        FloatM1D albLoss = -1.0 * RFMUXBase::GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU_10DB, frequency);

        power = MeasPower + albLoss ;
        FloatM1D msrError = power - msrPS;
        
        return msrError;  
}


UDSTASK_CLASS(RFMUXVerifyScalarSourceMultiPort)