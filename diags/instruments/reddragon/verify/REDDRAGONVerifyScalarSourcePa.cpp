// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Craig Vieira
// Date: November 6, 2019
// File: REDDRAGONVerifyScalarSourcePa.cpp
// Description: REDDRAGON DCV source Pa file
//

#include "REDDRAGONVerifyScalarSourcePa.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "REDDRAGONCommonFunctions.h"
#include "GNUplotSV.h"                          // for GNUPlotSV
#include "DiagCommonSupport.h"                  // for WriteSVArray
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h" // GetSplitModePairedPort


using namespace DCV;
using namespace std;
using namespace RFFunctions;
using namespace REDDRAGON;

namespace {
    int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
    int gPlotArrayLength = 9001;    // 9GHz/1MHz = 9000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 9000=9GHz..9.001GHz
    double gPlotArrayEmptyVal = 0.0;
    int numScalarSourceVerifyLevels = 2;

    FloatS3D ScaSrcVerArray(numScalarSourceVerifyLevels, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
    FloatS2D VerDLinArray  (gPlotArrayLength, 10, gPlotArrayEmptyVal);  //We'll resize on the fly

    // characterization parameters defaults
    IntS const SELECTED_FREQ_DEF(0);
    IntS const SELECTED_PA_SRC_MODE_DEF(0);
    IntS const SELECTED_PA_PERF_MODE_DEF(0);
    IntS const SELECTED_PA_TONE_DEF(0);
    BoolS const ENABLE_PLOTS_DEF(false);
    BoolS const ENG_CHARACTERIZATION_DEF(false);
    BoolS const TEST_ONLY_MAX_LEVEL_DEF(false);
    BoolS const ENABLE_SVMCov_DEF(false);
//    BoolS const TEST_ONLY_HIGH_FREQ_DEF(true);
    FloatS const INNER_LEVEL_SWEEP_RANGE_DEF(0.15); // dB
    FloatS const INNER_LEVEL_SWEEP_STEP_DEF (0.05); // dB
    FloatS const OUTER_LEVEL_SWEEP_START_DEF(  0.0); // dBm
    FloatS const OUTER_LEVEL_SWEEP_RANGE_DEF(-23.0); // dB
    FloatS const OUTER_LEVEL_SWEEP_STEP_DEF (-23.0); // dB

    const float ScalarSourceFocusedFrequencyAccuracyTolerance = 1.5;
    const float ScalarSourceDiagnosticFrequencyAccuracyTolerance = 1.5;
    const float ScalarSourceInterpolationFrequencyAccuracyTolerance = 1.0;
    const float DUTDSAMsrRangeLimit = 10.0;

    // Warning: -129dBm is very close to the min limit -120dBm and may issue an out of range error in sim if non default cal factors are applied (i.e ver run after cal that store bogus calfactors)
    // TODO IS_SIM to minimize out of range. delete when SPR179702 and SPR179701 are fixed
    FloatM const levelOffM((IS_SIM) ? -50.0 : -119);
    const float waitTime = 3.0e-3; //Wait time after "set"

    int numInnerLevels = 1;
}

REDDRAGONVerifyScalarSourcePa::REDDRAGONVerifyScalarSourcePa()
{
    ScalarSourceVerifyLevels.Resize(numScalarSourceVerifyLevels);
    ScalarSourceVerifyLevels[0] =   0.0; //dBm, exercises ranges 1:3
    ScalarSourceVerifyLevels[1] = -23.0; //dBm, exercises ranges 3:4 in High_Snr
    
    m_Freq2ToneSpaceFM = 1e6; 
}

void REDDRAGONVerifyScalarSourcePa::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::InitParams", "ENTER");
    // characterization parameters added here.
    
    AddCharParameter("SelectedFreq", "0 = All, Num = the selected frequency index per FFF only", SELECTED_FREQ_DEF);    
    AddCharParameter("SelectedPa_SrcMode", "0 = All Modes, Num = Mode (1=Gen per port, 2=Gen split NOT adj, 3=Gen split adj)", SELECTED_PA_SRC_MODE_DEF);  //Mode 1 : Not Integrated
    AddCharParameter("SelectedPa_PerfMode", "0 = All Performance Modes, Num = (1=HIGH_LIN or 2=HIGH_SNR)", SELECTED_PA_PERF_MODE_DEF);
    AddCharParameter("SelectedPa_Tone", "0 = All Tones, Num = Tone (1 or 2)", SELECTED_PA_TONE_DEF);

    AddCharParameter("EnablePlot", "TRUE = Enable Plotting, FALSE = Disable Plotting", ENABLE_PLOTS_DEF);

    AddCharParameter("EngCharacterization", "TRUE = Engineering Characterization, extensive testing, FALSE = Limited Testing", ENG_CHARACTERIZATION_DEF);
    AddCharParameter("TestOnlyMaxLevel", "TRUE = DLin spec, only test ML, FALSE = Test non-max level too", TEST_ONLY_MAX_LEVEL_DEF);

    AddCharParameter("InnerLevelSweepRange", "Range sweep in dB", INNER_LEVEL_SWEEP_RANGE_DEF);
    AddCharParameter("InnerLevelSweepStep" , "Step size in dB"  , INNER_LEVEL_SWEEP_STEP_DEF);
    
    AddCharParameter("OuterLevelSweepStart", "Sweep start point dBm", OUTER_LEVEL_SWEEP_START_DEF);
    AddCharParameter("OuterLevelSweepRange", "Range sweep in dB"    , OUTER_LEVEL_SWEEP_RANGE_DEF);
    AddCharParameter("OuterLevelSweepStep" , "Step size in dB"      , OUTER_LEVEL_SWEEP_STEP_DEF);
    
    AddCharParameter("EnableCovMode", "TRUE = Enable SVMCov, FALSE = Disable SVMCov", ENABLE_SVMCov_DEF);

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::InitParams", "EXIT");
}

void REDDRAGONVerifyScalarSourcePa::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::TaskSetup", "ENTER");
    // Hardware setup should be done here.
    
    IF_SIM REDDRAGONBase::AutoCalLbStatus = RF_AUTOCAL_OK;

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::TaskSetup", "EXIT");
}

void REDDRAGONVerifyScalarSourcePa::GetCharParameters()
{
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::GetCharParameters", "ENTER");
 
    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT(SelectedFreq,        SELECTED_FREQ_DEF, 0, 9999);
    GET_CHAR_PARAM_INT(SelectedPa_SrcMode,  SELECTED_PA_SRC_MODE_DEF, 0, 3);
    GET_CHAR_PARAM_INT(SelectedPa_PerfMode, SELECTED_PA_PERF_MODE_DEF, 0, 2);
    GET_CHAR_PARAM_INT(SelectedPa_Tone,     SELECTED_PA_TONE_DEF, 0, 2);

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
      REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::GetCharParameters", "In EnableCovMode");
      SelectedFreq = 0;
      OuterLevelSweepStart = 10.0;
      OuterLevelSweepRange = 21.0;
      OuterLevelSweepStep = -1.0;
      InnerLevelSweepRange = 4.0;
      InnerLevelSweepStep = 0.05;
      SelectedPa_PerfMode = RF_PERFORMANCE_HIGH_SNR + 1;//0 based plus 1 to select individual mode.
      SelectedPa_Tone = 1;
      SelectedPa_SrcMode = SRC_MODE_GEN_SPLIT_ADJ + 1;//0 based plus 1 to select individual mode.
      EnablePlot = false;
      EngCharacterization = true;
      TestOnlyMaxLevel = true;
    }
    
    //Inner Level Resizing
    numInnerLevels = InnerLevelSweepRange/ InnerLevelSweepStep + 1;
    
    ScalarSourceVerifyInnerLevels.Resize(numInnerLevels);
    ScalarSourceVerifyInnerLevels[0] = 0.0;
    for (int lvlIdx = 1; lvlIdx<numInnerLevels; ++lvlIdx)
        ScalarSourceVerifyInnerLevels[lvlIdx] = ScalarSourceVerifyInnerLevels[lvlIdx-1] + InnerLevelSweepStep;
        
    VerDLinArray.Resize(gPlotArrayLength, numInnerLevels*numScalarSourceVerifyLevels);
    
    //Outer Level Resizing
    numScalarSourceVerifyLevels = MATH.Abs(OuterLevelSweepRange/ OuterLevelSweepStep) + 1;
    
    ScalarSourceVerifyLevels.Resize(numScalarSourceVerifyLevels);

    ScalarSourceVerifyLevels[0] = OuterLevelSweepStart;
    for (int lvlIdx = 1; lvlIdx<numScalarSourceVerifyLevels; ++lvlIdx)
    {
        ScalarSourceVerifyLevels[lvlIdx] = ScalarSourceVerifyLevels[lvlIdx-1] + OuterLevelSweepStep;
    }

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSourcePa::GetCharParameters", "EXIT");
}

void REDDRAGONVerifyScalarSourcePa::DCVTaskExecute()        // Used to execute a Task
{
    if( TaskSetupPassed==false ) return;

    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::DCVTaskExecute", "ENTER");

    TaskPass = true;
    
    GetCharParameters();

    // Basic task attributes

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

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    if( DCVTrace ){
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Turn off the 6-8 GHz source in the RF32AutoLoadBoard
    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && IS_TESTER) RF.SetAutoCalLoadBoardExternalSourceOff();

    pDatalogger->DLogTestTitle("REDDRAGONVerifyScalarSourcePa");
    // Verify for Diagnostic frequencies
    REDDRAGON_TRACE_COUT << "\tScalar Source Pa Verify Core: DIAGNOSTIC_FREQUENCY_LIST " << endl;
    ScalarSourceVerifyPaCore();
    ScalarSourceMaxLevelSyntax();
    
    REDDRAGON_TRACE("REDDRAGONVerifyScalarSource::DCVTaskExecute", "EXIT");
}

void REDDRAGONVerifyScalarSourcePa::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    pREDDRAGONCalObj->LoadEngineeringCalMode( PreviousCalMode );

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER TIME.Wait(InitializeDelay);

    REDDRAGON_TRACE_COUT << "RF_NOMINAL_CAL_FACTOR_NONE." << endl;
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
}

void REDDRAGONVerifyScalarSourcePa::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
    
    GetCharParameters();
}

unsigned int REDDRAGONVerifyScalarSourcePa::GetTestID(FloatS freqS, IntS srcMode, IntS toneMode, IntS perfMode, IntS maxLvlMode, IntS outerLvl, IntS innerLvl, IntS absPower) 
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

BoolM1D REDDRAGONVerifyScalarSourcePa::CheckForOverrange(const PinML &msrPins)
{
    // check overrangeM1D
    BoolM1D overrangeM1D, overrangeSimM1D(UTL_VOID);
    IF_SIM overrangeSimM1D.Resize(msrPins.GetNumPins(), false);
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, overrangeSimM1D);
    REDDRAGON_TRACE("overrangeM1D",  overrangeM1D)
    if (overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
    } 

    return(overrangeM1D);
}

void REDDRAGONVerifyScalarSourcePa::ScalarSourceVerifyPaCore()
{
    int srcMode, perfMode, toneMode, maxLevelMode, freqIter, levelIter, innerLevelIter, testIter, portIter;  //For loop indices
    SRC_MODES srcModeEnum;
    RFPerformanceS perfModeEnum;
    RFSetupModeS RFToneSetup;
    RFCalPortFreqList *pCalList;
    StringS SourceSetupName;
    StringS commentString, srcModeComment, perfModeComment, toneModeComment, maxlvlModeComment;
    StringS baseComment, runtimeComment;
    string traceTabs;
    int testId = 1;
    int plotFreqs = 0;
    int portNum, portNumPair;
    int lasttestIter = 1;
    
    std::vector <int> tested_frqs;  //Running list of the tested freqs
    tested_frqs.clear();
    
    REDDRAGON_TRACE_COUT << "ScalarSourceVerifyPaCore():Begin\n";
    
    //object containing rules to select a filter combo
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    RF.Initialize(RF_INITIALIZE_FULL);
    
    // are we on a RD system with PME
    BoolS portExpInstalled = REDDRAGONBase::IsPortExpanderInstalled();
    
    //*********************************************************************************
    //** Tones
    //*********************************************************************************
    traceTabs = "\t"; //This is just to make a readable trace output
    for (toneMode = 1; toneMode <=2; ++toneMode)
    {                    
        if (SelectedPa_Tone!=0 && (SelectedPa_Tone!=toneMode))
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
        }
        
        REDDRAGON_TRACE_COUT << traceTabs << toneModeComment << "ToneMode\n";
        
    //*********************************************************************************
        //** Source Mode
    //*********************************************************************************
        traceTabs = "\t\t"; //This is just to make a readable trace output
        //ToDo CSV: Once Gen Per Port contains Pa Cal implementation, we can start the loop from there
        for (srcMode = SRC_MODE_GEN_SPLIT; srcMode <= SRC_MODE_GEN_SPLIT_ADJ; ++srcMode)
        {            
            if (SelectedPa_SrcMode!=0 && (SelectedPa_SrcMode!=srcMode+1))
            {
                cout << "WARNING: Skipping non-selected Source Mode " << srcMode << endl;
                continue;
            }
            
            if (srcMode == SRC_MODE_GEN_PP)
            {
                // Do not verify Gen PP mode if there is only one generator
                if((RFDIAG.GetNumGeneratorOptions() < 2))
                    continue;
                    
                // Do not verify 2-tone mode without enough generators
                if (toneMode == 2)  //Parallel test, we can't use this mode for 2-tone
                    continue;
                    
                srcModeComment = "GenPerPort_";
            }
            else if (srcMode == SRC_MODE_GEN_SPLIT )
            {
                srcModeComment = "GenSplit_";
                
                if( toneMode ==2 )
                {
                    if((RFDIAG.GetNumGeneratorOptions() < 2))
                        continue;
                 }
            }
            else
            {
                srcModeComment = "GenSplitAdj_";

                if ( toneMode== 2)
                {
                    if((RFDIAG.GetNumGeneratorOptions() < 2))
                        continue;
                }
            }
                
            REDDRAGON_TRACE_COUT << traceTabs << srcModeComment << "SourceMode\n";
        
    //*********************************************************************************
            //** Ports
    //*********************************************************************************
            PinML srcPins;
            PinML adjPins;
            PinML pairPins;
            IntS numPins;
            
            std::vector <int> tested_ports;  //Running list of the tested ports
            tested_ports.clear();
            
            pCalList = pREDDRAGONCalObj->GetPortList(RFToneSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &MapFFFRemoveAboveMaxSourceFreq);
            UnsignedS numPinSets = pCalList->size();
            if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;             
            traceTabs = "\t\t\t"; //This is just to make a readable trace output
            
            for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); ++calListIter )
            {
                TestFreqPortStructure calStruct = (*calListIter);
    
                srcPins = calStruct.Ports;
                numPins = srcPins.GetNumPins();
                adjPins = calStruct.AdjacentPorts;
                pairPins = calStruct.PairedPort;
        
                PinM srcPin = srcPins[0];
                portNum = getChanFromPinM(srcPin);
                
                if (!isPortSelected(portNum)) {
                    cout << "Source Port " << portNum << " not selected, skipping." << endl;
                    continue;
                }
    
                //Check that we haven't already tested that port in another pairing
                std::vector<int>::iterator searchIter; 
                searchIter = std::find( tested_ports.begin(), tested_ports.end(), portNum );
                if (searchIter != tested_ports.end())
                {
                    REDDRAGON_TRACE_COUT << traceTabs << "Tested previously as a pair - Skipping port" << portNum << "\n";
                    continue; //In the list, pass and move to next port
                }
                
                PinM srcPinPair = adjPins[0];
                portNumPair = REDDRAGON::REDDRAGON_SUPPORT::
                    GetSplitModePairedPort(portNum);
    
                //Port Pairings are tested differently depending on config
                if (srcMode != SRC_MODE_GEN_SPLIT_ADJ)
                    srcPinPair = GetGabPin(portNumPair);
                PinML testPins(srcPin + srcPinPair);
                portNumPair = getChanFromPinM(srcPinPair);

                //Setups
                if (srcMode == SRC_MODE_GEN_PP)
                {
                    //**CV_TODO Check that config can support Gen PP in dual site mode
                    SourceSetupName = "GenPP";
                    RFDIAG.DefineSetup( SourceSetupName, testPins, RFToneSetup, RF_GEN_PER_PORT, 1);
                }
                else 
                {
                    if (srcMode == SRC_MODE_GEN_SPLIT)
                        SourceSetupName = "GenSplit";
                    else if (srcMode == SRC_MODE_GEN_SPLIT_ADJ)
                        SourceSetupName = "GenSplitAdj";
                    RFDIAG.DefineSetup( SourceSetupName, testPins, RFToneSetup, RF_GEN_SPLIT, 1);
                }
                RF.ResolveSetup ( SourceSetupName );
                RF.SelectSetup  ( SourceSetupName );
                REDDRAGON_TRACE_COUT << traceTabs << "Testing ports " << portNum << "," << portNumPair << " in mode " << SourceSetupName << "\n";
                
                //Connect ALB ports to Power Sensor
                if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && IS_TESTER) {
                    RFDIAG.ConnectAutoCalLoadBoard(testPins, RF_AUTOCAL_POWER_SENSOR);
                    TIME.Wait(ALBConnectDelay);
                }
        
    //*********************************************************************************
                //** Performance Mode
    //*********************************************************************************
                traceTabs = "\t\t\t\t"; //This is just to make a readable trace output
                for (perfMode = RF_PERFORMANCE_HIGH_LINEARITY; perfMode <=RF_PERFORMANCE_HIGH_SNR; ++perfMode )
                {                
                    if (SelectedPa_PerfMode!=0 && (SelectedPa_PerfMode!=perfMode+1))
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
                        
                    REDDRAGON_TRACE_COUT << traceTabs << perfModeComment << "PerformanceMode\n";
                        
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

                        REDDRAGON_TRACE_COUT << traceTabs << "MaxLevelMode? " << maxLevelMode << "\n";

    //*********************************************************************************
                        //** Freqs
    //*********************************************************************************
                        int numFreqs = calStruct.FrequencyList.GetSize();
                        //FloatS1D actualSrcPathGainS1D(numFreqs);

                        traceTabs = "\t\t\t\t\t\t"; //This is just to make a readable trace output

                        for( freqIter = 0; freqIter < numFreqs; freqIter++ )
                        {
                            UnsignedS freqNum = freqIter + 1;
                            FloatM freqM = calStruct.FrequencyList[freqIter];
                            FloatS freqS = freqM[SITE_1];
                            FloatS srcFreq = freqS;
                            IntS tp_num = 1;

                            // Skip Frequencies non-selected frequencies
                            if((SelectedFreq != 0) && (SelectedFreq != freqNum))
                            {
                                cout << "WARNING: Skipping non-selected Freq Num " << freqNum << endl;
                                continue;
                            }
                            
                            if ((REDDRAGONBase::IsDIGHB) && (freqS < REDDRAGON_DIGHB_MIN_FC8_FREQ))
                            {
                                REDDRAGON_TRACE_COUT << "ScalarSourcePa: Skipping <600MHz for DIGHB " << freqNum << endl;
                                continue;
                            }
                            
                            if ((srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC) &&  EnableCovMode)   
                            {
                                REDDRAGON_TRACE_COUT << "ScalarSourcePa: Skipping >8.5GHz for eng char " << freqNum << endl;
                                continue;                           
                            }
                                
                            if ((EnableCovMode) && (freqS >= 6e9))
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
                            
                            REDDRAGON_TRACE_COUT << traceTabs << "Freq: " << srcFreq << "\n";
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
                            FloatS targetLvl = 11;
                            for (levelIter=0; levelIter<numScalarSourceVerifyLevels; ++levelIter)
                            {                                
                                REDDRAGON_TRACE_COUT << traceTabs << "Outer Level: " << ScalarSourceVerifyLevels[levelIter] << "dBm\n";
                            
                                if ((!EngCharacterization) || (EnableCovMode))
                                {
                                  InnerLevelSweepStep = REDDRAGONSourceDlinGetTolerance(srcFreq, ScalarSourceVerifyLevels[levelIter]);// Check step size
                                  //recreate level array if step size changes
                                  if (laststepsize != InnerLevelSweepStep) 
                                  {
                                      //Inner Level Resizing
                                      numInnerLevels = InnerLevelSweepRange/ InnerLevelSweepStep + 1;
                                      if (InnerLevelSweepStep >= InnerLevelSweepRange) numInnerLevels = 2;
    
                                      ScalarSourceVerifyInnerLevels.Resize(numInnerLevels);
                                      ScalarSourceVerifyInnerLevels[0] = 0.0;
                                      for (int lvlIdx = 1; lvlIdx<numInnerLevels; ++lvlIdx)
                                        ScalarSourceVerifyInnerLevels[lvlIdx] = ScalarSourceVerifyInnerLevels[lvlIdx-1] + InnerLevelSweepStep;
                                      laststepsize = InnerLevelSweepStep;
                                  }
                                }
                                if (EnableCovMode) 
                                {
                                  targetLvl = REDDRAGON_SUPPORT::GetSourceTargetLevel(ScalarSourceVerifyLevels[levelIter], srcFreq, perfModeEnum);

                                            if (portExpInstalled && (portNumPair>=REDDRAGON_FIRST_REF_PORT || portNum>=REDDRAGON_FIRST_REF_PORT))
                                            {  // PME mux mode spec max level = 6dBm
                                                FloatS maxLevelPME(6_dBm);
                                                if(targetLvl > maxLevelPME)
                                                     targetLvl += REDDRAGONBase::GetNominalExtraLossRefPortWithPortExp(srcFreq);
                                            }
                                            
                                  if ((targetLvl == lasttargetLvl) || ((targetLvl-16 < ScalarSourceVerifyLevels[levelIter]-DUTDSAMsrRangeLimit) && (testIter == 1)))
                                    continue; //Skip if target level is the same as last one, or over the 10dB range, no need to test the same level again
                                }
    //*********************************************************************************
                                //** Inner Levels
    //*********************************************************************************
                                traceTabs = "\t\t\t\t\t\t\t\t"; //This is just to make a readable trace output
                                FloatM1D lastLevel;
                                for (innerLevelIter=0; innerLevelIter<numInnerLevels; ++innerLevelIter)
                                {                                    
                                    //If we aren't using Max Level syntax and in Split Mode don't validate inner step resolution as improper use mode
                                    if ((srcMode != SRC_MODE_GEN_PP) && !(maxLevelMode) && (innerLevelIter>0))
                                        continue;
                                        
                                    if (!EngCharacterization)
                                    {
                                        //No need to test split mode/ Adj in 2-tone, all code and cfs exercised elsewhere
                                        if ((toneMode == 2) && (srcMode == SRC_MODE_GEN_SPLIT_ADJ) && (innerLevelIter>0))
                                            continue;
                                            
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
                                    
                                    FloatS maxLevel = ScalarSourceVerifyLevels[levelIter];
                                    
                                    // above 8.5Ghz we can't use the same levels since source doesn't go much higher than -10dBm @10.6GHz
                                    if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
                                    {                                    
                                        FloatS maxPo = -10_dBm;
                                        
                                        if (maxLevel > maxPo)
                                            maxLevel = maxPo;
                                                                                
                                        if (levelIter==0 && innerLevelIter==0)                                        
                                          sourceLvl = maxPo;  
                                        else
                                          sourceLvl = maxLevel - ScalarSourceVerifyInnerLevels[innerLevelIter];
                                        
                                        // can't always use -10dBm or -23dBm at 10.6GHz:
                                        if ((levelIter > 0) && (toneMode == 1))
                                        {
                                            sourceLvl-=3;  // -26dBm forces path2 in hiLin mode instead of -23dBm path1
                                            maxLevel-=3;                                       
                                        }
                                        else if (toneMode == 2)
                                        {
                                            sourceLvl-=5; // gen2 path has additional loss so back off level some more (start @-15dBm instead of -10dBm)
                                            maxLevel-=5;
                                        }
                                        
                                        // RD ports 25-32 go through PME and have additional loss:
                                        if (portExpInstalled && (portNumPair>=REDDRAGON_FIRST_REF_PORT || portNum>=REDDRAGON_FIRST_REF_PORT))
                                        {
                                            sourceLvl-=5;
                                            maxLevel-=5;
                                        }
                                            
                                        // hiSNR mode above 8.5GHz isn't optimized (all src path 1, so noise is too high for lower level power sensor measurements)
                                        if ((levelIter > 0) && (perfMode == RF_PERFORMANCE_HIGH_SNR)) 
                                            continue;
                                    }
                                   
                                    //Setup the source now
                                    REDDRAGON_TRACE_COUT << traceTabs << "RF.SetSource Inner Level: " << sourceLvl << "dBm" << endl;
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
                                             RF.SetSource(testPins, sourceLvl, srcFreq, perfModeEnum, maxLevel);
                                        }
                                        else
                                            RF.SetSource(testPins, sourceLvl, srcFreq, perfModeEnum);
                                    }
                                    else //2-Tone
                                    {
                                        float multFspace = 1.0;  //First freq in the list we want to allow interpolation so push tone space above
                                        if (srcFreq <= 600e6)
                                            multFspace = -1.0;
                                            
                                        if (maxLevelMode){
                                             RF.SetSource(testPins, sourceLvl-3.0, srcFreq, sourceLvl-3.0, srcFreq-multFspace*m_Freq2ToneSpaceFM, perfModeEnum, maxLevel);
                                        }
                                        else
                                            RF.SetSource(testPins, sourceLvl-3.0, srcFreq, sourceLvl-3.0, srcFreq-multFspace*m_Freq2ToneSpaceFM, perfModeEnum);
                                    }                                    
                                    RF.Prepare();
                                    IF_TESTER TIME.Wait(waitTime);

                                    //Measurement
                                    /*
                                    FloatM pMain, pPair, pMainSimM(UTL_VOID), pPairSimM(UTL_VOID);
                                    IF_SIM { pMainSimM = defPower; pPairSimM = defPower; }
                                    RF.MeasureAutoCalLoadBoardPower( srcPin    , sourceLvl, srcFreq, pMain, pMainSimM);
                                    RF.MeasureAutoCalLoadBoardPower( srcPinPair, sourceLvl, srcFreq, pPair, pPairSimM);
                                    */
                                    
                                    FloatM defPower (sourceLvl);
                                    FloatM1D measPower, measPowerSimM1D(UTL_VOID);
                                    IF_SIM measPowerSimM1D.Resize(2, defPower);
                                    FloatM1D refLevel (2, defPower);
                                    FloatM defFrq (srcFreq);
                                    FloatM1D testFrqs (2, defFrq);
                                    if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK)
                                        RF.MeasureAutoCalLoadBoardPower (testPins, refLevel, testFrqs, measPower, measPowerSimM1D);
                                    REDDRAGON_TRACE_COUT << traceTabs << "Measured powers[0][1]:\t" << measPower[SITE_1][0] << "\t" << measPower[SITE_1][1] << "\tdBm\n";

    //*********************************************************************************
                                    //** DATALOG
    //*********************************************************************************
                                    baseComment = srcModeComment + perfModeComment + toneModeComment + maxlvlModeComment;
                                    FloatS outerLevel = ScalarSourceVerifyLevels[levelIter];
                                    
                                    //Specifiy sig figs as the calculated numbers get goofy as String otherwise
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
                                    float testTol = REDDRAGONSourceVerifyGetTolerance( (toneMode == 1), freq, level, (RF_ADJACENT_PORT_MODULE)AdjacentPortModuleState);
                                    float targetVal = sourceLvl; //check and reuse sourceLvl 
                                    
                                    //ToDo: HACK for Split Mode, follow up
                                    if ((srcMode != SRC_MODE_GEN_PP) && (toneMode==2) && (perfMode==RF_PERFORMANCE_HIGH_SNR)) 
                                        testTol += 1.0; //Issue with 2-tone High Snr and relax all limits above 8.5GHz (RD spec)
 

                                    float llim = targetVal - testTol; //ScalarSourceAccuracyTolerance;
                                    float hlim = targetVal + testTol; //ScalarSourceAccuracyTolerance;
        
                                    // spr194092 - limits wide open for freq > 8.5GHz
                                    if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
                                    {
                                        targetVal = TR_NO_FLOAT;
                                        llim = TR_NO_FLOAT;
                                        hlim = TR_NO_FLOAT;
                                    }
                                    //DCV datalogger is only single site
                                    testId = GetTestID(freq, srcMode, toneMode-1, perfMode, maxLevelMode, levelIter, innerLevelIter, 1);
                                    TaskPass &= pDatalogger->DLog(testId, testPins[0], measPower[SITE_1][0], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
                                    TaskPass &= pDatalogger->DLog(testId, testPins[1], measPower[SITE_1][1], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DBM, commentString, 3, STDF_RATIO_LINEAR);
                                    
                                    //**Plotting Logs
                                    if ((EnablePlot) &&
                                        (SelectedPa_SrcMode  && (srcMode+1==SelectedPa_SrcMode) ) &&
                                        (SelectedPa_PerfMode && (perfMode+1==SelectedPa_PerfMode) ) &&
                                        (SelectedPa_Tone     && (toneMode==SelectedPa_Tone) )
                                    )
                                    {
                                        REDDRAGON_TRACE_COUT << traceTabs << "Stuffing measured powers array\n";                                                      
                                        ScaSrcVerArray[levelIter][0]                [freqNum] = freq;  // x-axis frequency
                                        ScaSrcVerArray[levelIter][portNum]          [freqNum] = measPower[SITE_1][0];
                                        ScaSrcVerArray[levelIter][portNumPair]      [freqNum] = measPower[SITE_1][1];
                                        ScaSrcVerArray[levelIter][gPlotArrayWidth-2][freqNum] = llim;
                                        ScaSrcVerArray[levelIter][gPlotArrayWidth-1][freqNum] = hlim;
                                    }
                                    
                                    //Differential Linearity
                                    FloatM1D dLin;
                                    if ((innerLevelIter>0)&&(lasttestIter == testIter))  //Can only log DLin for iters 1+ and on the same DSA(8db/16db)
                                    {
                                        dLin = measPower - lastLevel;
                                        commentString = "DiffLin_" + runtimeComment + baseComment;
                                        targetVal = -1.0*InnerLevelSweepStep; //Sweeping down in power
                                        testTol   =  REDDRAGONSourceDlinGetTolerance(freq, level);
                                        
                                        if (toneMode == 2)
                                            testTol = 8.0*testTol;  //ToDo: Linearity with 2-tone/ max level needs new syntax
                                        llim = targetVal - 1.0*testTol;
                                        hlim = targetVal + 1.0*testTol;

                                        testId = GetTestID(freq, srcMode, toneMode-1, perfMode, maxLevelMode, levelIter, innerLevelIter, 0);

                                        // spr187813 - open limits for freq<300Mhz and hiLin mode 
                                        if (freq < 300_MHz || perfMode == RF_PERFORMANCE_HIGH_LINEARITY)
                                        {
                                            llim = targetVal - 5.0*testTol;  
                                            hlim = targetVal + 5.0*testTol;
                                        }
                                        
                                        // spr194092 - limits wide open for freq > 8.5GHz
                                        if (srcFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
                                        {
                                            targetVal = TR_NO_FLOAT;
                                            llim = TR_NO_FLOAT;  
                                            hlim = TR_NO_FLOAT;
                                        }

                                        TaskPass &= pDatalogger->DLog(testId, testPins[0], dLin[SITE_1][0], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
                                        TaskPass &= pDatalogger->DLog(testId, testPins[1], dLin[SITE_1][1], targetVal, llim , hlim, DLOG_SCALE_NONE,DLOG_UNIT_DB, commentString, 3, STDF_RATIO_LINEAR);
                                        
                                        //**Plotting Logs
                                        if ((EnablePlot) &&
                                            (SelectedPa_SrcMode  && (srcMode+1==SelectedPa_SrcMode) ) &&
                                            (SelectedPa_PerfMode && (perfMode+1==SelectedPa_PerfMode) ) &&
                                            (SelectedPa_Tone     && (toneMode==SelectedPa_Tone) ) 
                                        )
                                        {
                                            REDDRAGON_TRACE_COUT << traceTabs << "Stuffing measured diff lin array\n";                                                      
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

                        RF.Terminate(testPins);

                        tested_ports.push_back( portNum     ); //Add the last tested ports to the running list
                        tested_ports.push_back( portNumPair );
                    
                    }  //end for maxLevelMode
                
                }  // end for perfMode (HIGH_LIN/ HIGH_SNR)
            
            } // end for ports
        
        } // end for srcMode (Gen Per Port/ Split/ Split Adj)
        
    }  // end for toneMode (CW/ 2-Tone)
    
    //**Plot
    if( EnablePlot)
    {
        //**Plotting Logs
        if( SelectedPa_SrcMode && SelectedPa_PerfMode && SelectedPa_Tone )
        {
            for (IntS outerIdx = 0; outerIdx< numScalarSourceVerifyLevels; ++outerIdx)
            {
                REDDRAGON_TRACE_COUT << "Plotting measured powers array\n";                                                      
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
                           
        if( SelectedPa_SrcMode && SelectedPa_PerfMode && SelectedPa_Tone )
        {
            // Plot the DLin array: here we want X,Y format where X is output power
            REDDRAGON_TRACE_COUT << "Plotting diff lin array\n";                                                      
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
        
            REDDRAGON_TRACE_COUT << "PlotFreqs: " << plotFreqs << "\n";                                                      
            for( IntS i = 0; i < plotFreqs; ++i ) 
            {
                for (int r = 0; r<rowCount; ++r)
                    plotArray[i][r] = VerDLinArray[i][r];
                seriesLabels[i] = "Lvl" + i.GetText();
                REDDRAGON_TRACE_COUT << "labels: " << seriesLabels[i] << "\n";                                                      
            }
        
            for (int r = 0; r<rowCount; ++r)
            {
                plotArray[plotFreqs+0][r] = VerDLinArray[gPlotArrayLength-1][r];
                plotArray[plotFreqs+1][r] = VerDLinArray[gPlotArrayLength-2][r];
            }
                
            seriesLabels[plotFreqs + 1] = "LoLimit";
            seriesLabels[plotFreqs + 0] = "HiLimit";
            
            if ( ReddragonTrace )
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

void REDDRAGONVerifyScalarSourcePa::ScalarSourceMaxLevelSyntax()
{
    //This routine doesn't make any actual measurements
    //It sets max Level, and "sweeps" over large range, which without maxLevel API would select a different Path/ Gen Level
    //   We read back source path and generator level over the sweep.  Provided it matches across the sweep, max level is working as expected.
    int srcMode, perfMode, toneMode, maxLevelMode, freqIter, levelIter, innerLevelIter, testIter, portIter;  //For loop indices
    RFPerformanceS perfModeEnum;
    RFSetupModeS RFToneSetup;
    RFCalPortFreqList *pCalList;
    StringS SourceSetupName;
    StringS commentString, srcModeComment, perfModeComment;
    StringS baseComment;
    int portNum, portNumPair;
    
    FloatS maxLevel   = 10.0;
    FloatS sweepRange = -30.0;
    FloatS stepLevel  = -10.0;
    
    FloatM startLevel = maxLevel;
    FloatM stopLevel  = maxLevel + sweepRange;
    
    //Source Algorithm has 2 main sections: Split and Gen Per Port
    for (srcMode = SRC_MODE_GEN_PP; srcMode <= SRC_MODE_GEN_SPLIT; ++srcMode)
    {            
        if (srcMode == SRC_MODE_GEN_PP)
            srcModeComment = "GenPerPort_";
        else if (srcMode == SRC_MODE_GEN_SPLIT )
            srcModeComment = "GenSplit_";
        else
            srcModeComment = "GenSplitAdj_";
        REDDRAGON_TRACE_COUT << "MaxLevel Algorithm Check: " << srcModeComment << "\n";                                                      

        PinML srcPins;
        PinML adjPins;
        PinML pairPins;
        IntS numPins;
        
        std::vector <int> tested_ports;  //Running list of the tested ports
        tested_ports.clear();
        
        pCalList = pREDDRAGONCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &MapFFFRemoveAboveMaxSourceFreq);
        UnsignedS numPinSets = pCalList->size();
        if(numPinSets < 1) cout << "CalScalarSource Cal Port List Has No Ports" << endl;             
        
        bool testedOnce = false;  //We are just testing syntax, just do first pair per source mode
        for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); ++calListIter )
        {
            if(testedOnce)
                continue;
            else
                testedOnce = true;

            REDDRAGON_TRACE_COUT << "MaxLevel Algorithm Check: Port List Enter\n";                                                      
            
            TestFreqPortStructure calStruct = (*calListIter);

            srcPins = calStruct.Ports;
            numPins = srcPins.GetNumPins();
            adjPins = calStruct.AdjacentPorts;
            pairPins = calStruct.PairedPort;
    
            PinM srcPin = srcPins[0];
            portNum = getChanFromPinM(srcPin);
            
            PinM srcPinPair = adjPins[0];
            portNumPair = REDDRAGON::REDDRAGON_SUPPORT::GetSplitModePairedPort(portNum);

            if (!isPortSelected(portNum)) {
                cout << "Source Port " << portNum << " not selected, skipping." << endl;
                continue;
            }

            //Port Pairings are tested differently depending on config
            if (srcMode != SRC_MODE_GEN_SPLIT_ADJ)
                srcPinPair = GetGabPin(portNumPair);
            PinML testPins(srcPin + srcPinPair);
            portNumPair = getChanFromPinM(srcPinPair);

            if (srcMode == SRC_MODE_GEN_PP)
            {
                if((RFDIAG.GetNumGeneratorOptions() < 2))
                    continue;

                SourceSetupName = "GenPP";
                RF.DefineSetup( SourceSetupName, testPins, RF_SOURCE_CW, RF_GEN_PER_PORT);
            }
            else 
            {
                if (srcMode == SRC_MODE_GEN_SPLIT)
                    SourceSetupName = "GenSplit";
                else if (srcMode == SRC_MODE_GEN_SPLIT_ADJ)
                    SourceSetupName = "GenSplitAdj";
                RF.DefineSetup( SourceSetupName, testPins, RF_SOURCE_CW, RF_GEN_SPLIT);
            }
            RF.ResolveSetup ( SourceSetupName );
            RF.SelectSetup  ( SourceSetupName );
            
            //Connect ALB ports to Power Sensor
            if (REDDRAGONBase::AutoCalLbStatus == RF_AUTOCAL_OK && IS_TESTER) 
            {
                RFDIAG.ConnectAutoCalLoadBoard(testPins, RF_AUTOCAL_POWER_SENSOR);
                TIME.Wait(ALBConnectDelay);
            }
            
            for (perfMode = RF_PERFORMANCE_HIGH_LINEARITY; perfMode <=RF_PERFORMANCE_HIGH_SNR; ++perfMode )
            {                
                perfModeEnum = (RFPerformanceS) perfMode;
                if (perfMode == RF_PERFORMANCE_HIGH_LINEARITY)
                    perfModeComment = "HighLin_";
                else
                    perfModeComment = "HighSnr_";

                REDDRAGON_TRACE_COUT << "\tMaxLevel Algorithm Check: Performance Mode " << perfModeComment << "\n";                                                      
                
                FloatM freqM = 4.0e9;  //4GHz is guaranteed cal point, will give most path changes
                FloatS srcFreq = freqM[SITE_1];
                
                RF.SetSource(testPins, startLevel-0.01, srcFreq, perfModeEnum, maxLevel );  //0.01 avoids any goofy rounding issues in possbily excedding maxLevel
                TIME.Wait(1.0e-3);
                
                //We have set the source to maxLevel; get the Source Path
                RFSrcPathM1D maxLevelPath = RFDIAG.GetSourcePath(testPins);

                //We have set the source to maxLevel; get the Generator Level
                FloatM1D    maxLevelGenCompare(2);
                StringS sendStr (":SOUR:POW:LEVEL?");
                
                UnsignedM1D maxLevelPathCompare(2);
                for (int idx=0; idx<=1; ++idx)
                {
                    UnsignedS pathFound = maxLevelPath[SITE_1][idx];
                    maxLevelPathCompare.SetValue(idx, pathFound);
                    REDDRAGON_TRACE_COUT << "\t\tMaxLevel Algorithm Check: ML Paths Found\n";                                                      
                    
                    RF.SendGeneratorCommand( testPins[idx], sendStr);
    
                    FloatM typeCastMe;
                    StringM genReply;
                    genReply = RF.ReadGeneratorResponse(testPins[idx]);
                    typeCastMe[SITE_1] = (FloatS)genReply[SITE_1];
                    maxLevelGenCompare.SetValue(idx,typeCastMe);
                    REDDRAGON_TRACE_COUT << "\tMaxLevel Algorithm Check: ML Gen Levels Found/n";                                                      
                }
                                               
                FloatM sweepLvl = startLevel + stepLevel;
                //Now sweep
                IntS testIdSweep = 0;
                for(FloatM sweepLvl; sweepLvl >= stopLevel; sweepLvl+=stepLevel)
                {
                    RF.SetSource(testPins, sweepLvl, srcFreq, perfModeEnum, maxLevel );
                    RFSrcPathM1D sourcePath = RFDIAG.GetSourcePath(testPins);
                    
                    UnsignedM1D sourcePathCompare(2);
                    FloatM1D    genCompare(2);
                    for (int idx=0; idx<=1; ++idx)
                    {
                        UnsignedS pathFound = sourcePath[SITE_1][idx];
                        sourcePathCompare.SetValue(idx, pathFound);

                        RF.SendGeneratorCommand( testPins[idx], sendStr);
        
                        FloatM typeCastMe;
                        StringM genReply;
                        genReply = RF.ReadGeneratorResponse(testPins[idx]);
                        typeCastMe[SITE_1] = (FloatS)genReply[SITE_1];
                        genCompare.SetValue(idx,typeCastMe);
                    }
                    
                    //Datalog against the max level path/ gen level
                    StringS baseComment = srcModeComment + perfModeComment;
                    
                    StringS outerLevelStr = "";
                    IO.Print(outerLevelStr, "%.3f", sweepLvl);
                    StringS maxLevelStr = "";
                    IO.Print(maxLevelStr, "%.3f", maxLevel);
                    StringS runTimeComment = "_SweepLevel_" + outerLevelStr + "_MaxLevel_" + maxLevelStr;
                    
                    StringS maxLevelPathComment     = "maxLevelSourcePath_" + baseComment + runTimeComment;
                    StringS maxLevelGenLevelComment = "maxLevelGenLevel_" + baseComment + runTimeComment;

                    REDDRAGON_TRACE_COUT << "\t\tMaxLevel Algorithm Check: Sweep Iter " << testIdSweep << "/n";                                                      
                    
                    //Ran out of logical test IDs, so force unique by hijacking highest innerLvl
                    for (int idx=0; idx<=1; ++idx)
                    {
                        IntS testId = GetTestID(srcFreq, srcMode, 1, perfMode, 1, 8, 80+testIdSweep+idx, 1) ;
                        TaskPass &= pDatalogger->DLog(testId, testPins[idx], sourcePathCompare[SITE_1][idx], maxLevelPathCompare[SITE_1][idx], maxLevelPathCompare[SITE_1][idx] , maxLevelPathCompare[SITE_1][idx], DLOG_SCALE_NONE,DLOG_UNIT_INT, maxLevelPathComment, 1);

                        testId = GetTestID(srcFreq, srcMode, 1, perfMode, 1, 8, 82+testIdSweep+idx, 1) ;
                        TaskPass &= pDatalogger->DLog(testId, testPins[idx], genCompare[SITE_1][idx], maxLevelGenCompare[SITE_1][idx], maxLevelGenCompare[SITE_1][idx] , maxLevelGenCompare[SITE_1][idx], DLOG_SCALE_NONE,DLOG_UNIT_NONE, maxLevelGenLevelComment, 3, STDF_RATIO_LINEAR);
                    }                    
                    testIdSweep+=4;
                }//for (sweepLvl)
                
            } //for(performanceMode)
            
            RF.SetSource(testPins, -119.0, 1.0e9, RF_PERFORMANCE_HIGH_LINEARITY);
            RF.Terminate(testPins);
        }// for(portList)

    }//for (srcMode)

} //ScalarSourceMaxLevelSyntax()

UDSTASK_CLASS(REDDRAGONVerifyScalarSourcePa)
