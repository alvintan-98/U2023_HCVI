/* @file RFMUXVerifyScalarSource.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          04/27/2023           Created.
 *@author Hussain Valiuddin         05/14/2024           Turned Obsolete and merged into Scalar verify
 *                                                       This version tested limited levels
 *
 */



#include <math.h>
#include "RFMUXVerifyScalarSource.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#include <map>
 
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"


using namespace DCV;
using namespace Plottable;

#define ONE_MHZ 1e6


RFMUXVerifyScalarSource::RFMUXVerifyScalarSource()
{

}

void RFMUXVerifyScalarSource::GenerateSourceLevelTable()
{
	LevelTable.clear();

    NUM_LEVELS = abs((LevelStop - LevelStart) / LevelStep);
    LevelTable.resize(NUM_FREQ);
    for (int freqIndex = 0; freqIndex < NUM_FREQ; freqIndex++)
    {
        LevelTable[freqIndex].resize(NUM_LEVELS + 1);
    }
    
    for (int freqIndex = 0; freqIndex < NUM_FREQ; freqIndex++)
    {
        double level = LevelStart;
        for (int LevelIndex = 0; LevelIndex < NUM_LEVELS; LevelIndex++)
        {
            double tempLevel = level;
            if (freqIndex > LEVEL_BAND_3 && level >= LEVEL_BAND_6)
                tempLevel = UNSUPPORTED_LEVEL;
            else if ((freqIndex >= LEVEL_BAND_4 && freqIndex < LEVEL_BAND_7) && level > LEVEL_BAND_4 )
                tempLevel = UNSUPPORTED_LEVEL;
            else if (freqIndex >= LEVEL_BAND_7 && level >= LEVEL_BAND_4)
                tempLevel = UNSUPPORTED_LEVEL;

            LevelTable[freqIndex][LevelIndex] = tempLevel;
            level -= LevelStep;
        }
    }
}


std::vector<double> RFMUXVerifyScalarSource::GetInputSourceLevels(double frequency, bool isSNR, bool splitMode)
{
    vector<double> SNR_FREQ{0, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 8e9 };
    vector<double> inputSrcLevels;
    vector<double> levels;
    
    if (isSNR)
    {
        //get frequency index
        int frequency_index = NUM_FREQ - 1;
        for (; frequency_index >= 0; --frequency_index)
        if (frequency > SNR_FREQ[frequency_index])
            break;
       
        if(!splitMode)
            levels = LevelTable[frequency_index];
        else
            levels = LevelTable[frequency_index];

    }
    else
    {
        // find frequency index
        unsigned short frequency_index = (unsigned short)((frequency + 1e9) / 1e9) - 1;    
        levels = LevelTable[frequency_index];
    }

    if (!levels.empty())
    {
        for (int i = 0; i < NUM_LEVELS; i++)
        {
            inputSrcLevels.push_back(levels[i]);
        }
    }
    return inputSrcLevels;
}


void RFMUXVerifyScalarSource::InitParams() 
{              
     // Used to initialize Task data
     // characterization parameters added here.
    RFMUX_TRACE("RFMUXCalScalarSource2::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedRFMUXpath", "0 = Both paths (mux+split), Num=Path (1=mux,2=split)", IntS(0));
    AddCharParameter("SelectedPerformanceMode", "0 = Both Modes (High SNR+High Linearity), Num=PerfMode(1=High SNR,2=High Linearity)", IntS(0));    
    AddCharParameter("SelectedFreq", "0 = All, Value=Freq(Hz); for example enter 7.2e9 for 7.2GHz", FloatS(0.0));
    AddCharParameter("FreqStart", "Frequency Start MHz , should be >= 10MHz", FloatS(0.0));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, should be <= 8.5GHz", FloatS(0.0));
    AddCharParameter("FreqStep", "Frequency Step  MHz, use FFF freqs when StepFreq = 0 otherwise run  freq sweep from StartFreq to StopFreq", FloatS(0.0));
    AddCharParameter("LevelStart", "0 = Default, Value = Use Selected Start Level", FloatS(2));
    AddCharParameter("LevelStop", "0 = Default, Value = Use Selected Stop Level", FloatS(-26));  
    AddCharParameter("LevelStep", "0 = Default, Value = Use Selected Stop Level", FloatS(2));    
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("RunSource", "TRUE = Run Source Verify.", BoolS(true));
    AddCharParameter("RunSourceSplit", "TRUE = Run Source Split Verify.", BoolS(true));
    AddCharParameter("ExtendedSplitVerify", "TRUE = Test more source level combinations.", BoolS(false));
    AddCharParameter("SplitPortsLevelDiff", "Level difference between split Ports in SrcLvlMode 2", FloatS(1.0));
    AddCharParameter("Selected_SrcLvlMode", "0 = All Modes, Num = Mode (1=Same Level all Ports, 2=Different levels per port). Both tested in Default", IntS(0));  
    AddCharParameter("MaxDSAs", "TRUE = Terminate ports not connected to the power sensor using Max DSA in Split Verify.", BoolS(true));
    AddCharParameter("DatalogTemperature", "True = Datalog Temperature Readings", BoolS(false));

    RFMUX_TRACE("RFMUXCalScalarSource::InitParams", "EXIT")
}

void RFMUXVerifyScalarSource::TaskSetup() 
{                                                                     
    RFMUX_TRACE("RFMUXVerifyScalarSource::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarSource2::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT( SelectedRFMUXpath, 0, 0, 2)
    GET_CHAR_PARAM_INT(SelectedPerformanceMode, 0, 0, 2);
    GET_CHAR_PARAM_FLOAT( SelectedFreq, 0.0, 0.0, 8.5e9)
    GET_CHAR_PARAM_FLOAT(FreqStart, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStop, 10e9, (10 - 0.1), 8500);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0, 1.0e9);
    GET_CHAR_PARAM_FLOAT(LevelStart, 0.0, -26.0, 6.0);
    GET_CHAR_PARAM_FLOAT(LevelStop, 0.0, -26.0, 6.0);    
    GET_CHAR_PARAM_FLOAT(LevelStep, 0.0, -26.0, 6.0);
    GET_CHAR_PARAM_BOOL( EnablePlot, false);
    GET_CHAR_PARAM_BOOL( RunSource, true);
    GET_CHAR_PARAM_BOOL( RunSourceSplit, true);
    GET_CHAR_PARAM_BOOL( ExtendedSplitVerify, false);
    GET_CHAR_PARAM_FLOAT(SplitPortsLevelDiff, 1.0, 0.0, 8.0);
    GET_CHAR_PARAM_BOOL( MaxDSAs, true);
    GET_CHAR_PARAM_INT( Selected_SrcLvlMode, 1, 0, 2);
    GET_CHAR_PARAM_BOOL( DatalogTemperature, false);
    
    RFMUX_TRACE("TaskPass",  TaskPass)

    RFMUX_TRACE("RFMUXVerifyScalarSource::TaskSetup", "EXIT")
}

void RFMUXVerifyScalarSource::DCVTaskExecute()        // Used to execute a Task
{ 
    RFMUX_TRACE("RFMUXVerifyScalarSource::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyScalarSource::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }


    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXVerifyScalarSource");


    //-----------
    // Initialize
    //-----------
        
    //-------------------
    // RD Init & Nominal RD Calfactors
    //-------------------
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);        
    //-------------------------------
    // RFDIAGDigitizer Class instantiation doesn't work in RF_SYSTEM_RFMUX, so do it here
    //-------------------------------
    if( RFFunctions::pRFDiagDig==NULL)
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

    //---------------
    // Open Loadboard
    //---------------
    RFMUX_TRACE( "RFMUXFunctions::LoadboardOpen", "CALL" )
    BoolS isSuccess(true);
    if (AutoCalLbStatus!=RF_AUTOCAL_OK)
    {
        RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
        IF_TESTER isSuccess = RFFunctions::LoadboardOpen( true); // BoolS openLB: true=open, false=close
        RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    IF_TESTER if (!isSuccess)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");
        
        
    GenerateSourceLevelTable();
    if (RunSourceSplit)
        RunSourceSplitVerify();


    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through
    RFMUX_TRACE("TaskIncomplete",  TaskIncomplete)
    RFMUX_TRACE("TaskPass",  TaskPass)
    RFMUX_TRACE("CalPass",  CalPass)
    
    RFMUX_TRACE("RFMUXVerifyScalarSource::DCVTaskExecute",  "EXIT")      
}

void RFMUXVerifyScalarSource::SetSourceLevels(int portNum, double freq, bool isSNR, bool splitMode, RFMUXSourceAlgs& _sourceCalObject, LevelList& _levelList)
{
    std::vector<double> srcLevels = GetInputSourceLevels(freq, isSNR, splitMode); 
    std::vector<double> srcLimits(NUM_LEVELS, 1);
    for(int index = 0; index < NUM_LEVELS; index++)
    {
        double tol = RFMUXSourceVerifyGetTolerance(true, freq, srcLevels[index], splitMode);
        srcLimits[index] = tol;
        if(_levelList.size() <= NUM_LEVELS)
            _levelList.typedLevels.emplace_back(TypedLevel::LevelNormalize, srcLevels[index]);
    }
    _sourceCalObject.SetInputSrcLevels(portNum, freq, isSNR, srcLevels, splitMode);
    _sourceCalObject.SetSrcLimits(portNum, freq, isSNR, srcLimits, splitMode);
}


void RFMUXVerifyScalarSource::RunSourceVerify()
{
   //-----------------
    // GET PORT LIST
    //-----------------
    int pinIndex;
    PinML _srcPins;
    PinML _msrPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;

    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); // MapFFFRemoveAboveMaxSourceFreq
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "ScalarSource Cal Port List Has No Ports" << endl;
        
    FloatS1D testedPorts(RF_PORT_NUM - 1, 0);
    
    std::map<int, PinM> portNumToPinName;
    std::map<int, PinM> portNumToLoopbackPinName;    
    std::map<int, int> loopbackPairs;
    
    RFMUXSourceAlgs _sourceCalObject(false,
                                    SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2,
                                    NUM_LEVELS,
                                    RFMUXBase::RfmuxTrace,
                                    RF_NOMINAL_CAL_FACTOR_NONE,
                                    RF_NOMINAL_CAL_FACTOR_NONE, 
                                    DatalogTemperature);
    _sourceCalObject.SetDatalogger(pDatalogger);
    std::vector<double> _freqList;
    LevelList _levelList;


    //-----------------
    // LOOP PORTLIST
    //-----------------
    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        
        PinML srcPins;
        PinML msrPins;
        {
            PinML srcPins_ = calStruct.Ports;
            PinML msrPins_ = calStruct.PairedPort;
            IntS  numPins = srcPins_.GetNumPins();

            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                PinM srcPin = srcPins_[pinIdx];
                IntS Port1NumI = IntS(GetChanFromPinM(srcPin));
                if (!RFMUXBase::isPortSelected(Port1NumI))
                {
                    std::cout << "Source port " << Port1NumI << " not selected, skipping." << std::endl;
                    continue;
                }
                srcPins += srcPin;
                msrPins += msrPins_[pinIdx];
                _srcPins += srcPin;
                _msrPins += msrPins_[pinIdx];
            }
        }
        int numPins = srcPins.GetNumPins();
        if (!numPins)
            continue;        

        PinM srcPin = srcPins[0];
        PinM msrPin = msrPins[0];
        IntS portNum = GetChanFromPinM(srcPin);        
  
        portNumToPinName[portNum] = srcPin;
        portNumToLoopbackPinName[portNum] = msrPin;
        loopbackPairs[portNum] = GetChanFromPinM(msrPin);

        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);

        //-----------------
        // LOOP FREQUENCIES
        //-----------------
        int numFreqs = calStruct.FrequencyList.GetSize();
        
        // Build the freq List based on the FreqStart, FreqStop and FreqStep.
        // Use FFF freqList if FreqStep = 0 otherwise run the freqsweep from FreqStart to FreqStop
        std::vector<double> freqList;
        if (FreqStep > 0)
        {
            const double fstart = FreqStart * ONE_MHZ;
            const double fstop = FreqStop * ONE_MHZ;
            const double fstep = FreqStep * ONE_MHZ;

            if (fstart < 10e6 || fstop > 8.5e9)
                throw TaskIncompleteException("Start and Stop freqs are out of range!!!");
                
            for (double freq = fstart; freq <= fstop; freq += fstep)
            {
                freqList.push_back(freq);
            }
        }
        else
        {
            for (freqIndex = 0; freqIndex < numFreqs; freqIndex++)
            {
                double freq = calStruct.FrequencyList[freqIndex][SITE_1];
                freqList.push_back(freq);
            }
        }
        
        if(_freqList.empty())
            _freqList = freqList;
        
        for(double freqS  : freqList)
        {
            // Skip Frequencies non-selected frequencies
            if ((SelectedFreq > 0.1) && (SelectedFreq != freqS))
            {
                cout << "WARNING: Skipping non-selected Freq " << freqS << endl;
                continue;
            }
           _sourceCalObject.InitializeDataTable(portNum, freqS, false);
            
            std::vector<double> srcLevels;
            std::vector<double> srcLimits(NUM_LEVELS, 1);
     
            if (SelectedPerformanceMode == 0 || SelectedPerformanceMode == 1)
            {
                if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 1)            
                    SetSourceLevels(portNum, freqS, true, false, _sourceCalObject, _levelList);
                
                if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2)            
                    SetSourceLevels(portNum, freqS, true, true, _sourceCalObject, _levelList);
                
           }
           
           if (SelectedPerformanceMode == 0 || SelectedPerformanceMode == 2)
           {
                if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 1)            
                    SetSourceLevels(portNum, freqS, false, false, _sourceCalObject, _levelList);
                
                if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2)            
                    SetSourceLevels(portNum, freqS, false, true, _sourceCalObject, _levelList);
            }
        }
    } 
    _sourceCalObject.SetPortNumToPinNameList(portNumToPinName);
    _sourceCalObject.SetPortNumToLoopbackPinNameList(portNumToLoopbackPinName);
    _sourceCalObject.SetLoopbackPairs(loopbackPairs);    
    _sourceCalObject.StartSourceAlgs();
    
    if(EnablePlot)
    {   
        if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 1)
            EnablePlots(_srcPins, _msrPins, _freqList, _levelList, false, _sourceCalObject); //mux mode
            
        if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2)
            EnablePlots(_srcPins, _msrPins, _freqList, _levelList, true, _sourceCalObject); //split mode
     
    }
         
    _sourceCalObject.CleanupDataTable();
   
}

void RFMUXVerifyScalarSource::RunSourceSplitVerify()
{
   //-----------------
    // GET PORT LIST
    //-----------------
    int pinIndex;
    PinML _srcPins;
    PinML _msrPins;
    IntS numPins;
    int freqIndex;
    double freq;
    int testID = 0;
    int numPerfModes = 2;
    int numSrcLvlModes = 2;
    
    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    
    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); // MapFFFRemoveAboveMaxSourceFreq
    UnsignedS numPinSets = pCalList->size();
    RFCalPortFreqList::iterator calListIter = pCalList->begin();
    TestFreqPortStructure calStruct = (*calListIter);
    
    if (numPinSets < 1)
        cout << "ScalarSource Cal Port List Has No Ports" << endl;
    
    int numFreqs = calStruct.FrequencyList.GetSize();
    
    // Build the freq List based on the FreqStart, FreqStop and FreqStep.
    // Use FFF freqList if FreqStep = 0 otherwise run the freqsweep from FreqStart to FreqStop
    std::vector<double> freqList;
    if (FreqStep > 0)
    {
        const double fstart = FreqStart * ONE_MHZ;
        const double fstop = FreqStop * ONE_MHZ;
        const double fstep = FreqStep * ONE_MHZ;

        if (fstart < 10e6 || fstop > 8.5e9)
            throw TaskIncompleteException("Start and Stop freqs are out of range!!!");
            
        for (double freq = fstart; freq <= fstop; freq += fstep)
        {
            freqList.push_back(freq);
        }
    }
    else
    {
        for (freqIndex = 0; freqIndex < numFreqs; freqIndex++)
        {
            double freq = calStruct.FrequencyList[freqIndex][SITE_1];
            freqList.push_back(freq);
        }
    }
    numFreqs = freqList.size();
    RFMUX_TRACE_COUT << "NumFreqs: " << numFreqs <<  endl;
                
    
    //-----------------
    // LOOP Pins
    //-----------------
    int numBaseBricks = RFDIAG.GetNumModules(RF_BRICK_1) > 2? 2 : 1;
    int numPorts = 16* numBaseBricks;
    RFMUX_TRACE_COUT << "NumPorts:" << numPorts << endl;
    StringS pinName("Slot230_RF_");
    StringS1D testedPorts(numPorts);
    
    int numLevels = 1;
    double SplitLvlStart = 0;
    double SplitLvlStop = -12;
    double SplitLvlStep = -4;
    if (ExtendedSplitVerify) {
        numLevels = floor((SplitLvlStop - SplitLvlStart) / SplitLvlStep) + 1; //Num of Levels tested
    }
        
    RFMUX_TRACE_COUT << "NumLevels:" << numLevels << endl;
    FloatS1D srcLvl(numLevels);
    for (int i = 0; i  < numLevels; i++)
    {
        srcLvl[i] = SplitLvlStart + (i*SplitLvlStep);
    }
    
    FloatS2D lowLim(numLevels, numFreqs);
    FloatS2D highLim(numLevels, numFreqs);
    
    double SplitVrfErrors[numSrcLvlModes][numPerfModes][numLevels][numPorts][numFreqs];
    double SplitVrfSourceLevels[numSrcLvlModes][numPerfModes][numLevels][numPorts];
    
    int numPinsTested = 0;
    //--------------------------------------
    // Iterate through all Split Pin pairs
    //--------------------------------------
    for (IntS port = 33; port < 41; port+= 1)
    {
        //Skip even brick ports on a single brick system
        if (numBaseBricks == 1 && port%2 == 0)
            continue;
        //Get Pin List
        PinM pin1(pinName + port.GetText());
        PinM pin2(pinName + (port + 8).GetText());
        PinM pin3(pinName + (port + 16).GetText());
        PinM pin4(pinName + (port + 24).GetText());
        PinML testPins = pin1 + pin2 + pin3 + pin4;
        PinML srcPins;
        
        //Remove non-selected ports
        IntS  numPins = testPins.GetNumPins();
        numPins = 4;
        for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
            IntS Port1NumI = IntS(GetChanFromPinM(testPins[pinIdx]));
            if (!RFMUXBase::isPortSelected(Port1NumI))
            {
                std::cout << "Source port " << Port1NumI << " not selected, skipping." << std::endl;
                continue;
            }
            srcPins += testPins[pinIdx];
        }
        numPins = srcPins.GetNumPins();
        if(numPins == 0)
            continue;
                
        RF.DefineSetup("SrcSplitSetup", srcPins, RF_SOURCE_CW,RF_PORTEXP_SPLIT);
        RF.ResolveSetup("SrcSplitSetup");          
        RF.SelectSetup("SrcSplitSetup");
        
        //-----------------
        // LOOP Src Pins
        //-----------------
        for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) 
        {
            RF.ConnectAutoCalLoadBoard(srcPins[pinIdx], RF_AUTOCAL_POWER_SENSOR);
            TIME.Wait(ALBConnectDelay);
            if(EnablePlot)
            {
                testedPorts[numPinsTested] = srcPins[pinIdx].GetChannelName(SITE_1);
            }
            
            //-----------------
            // LOOP Source Modes
            //-----------------
            for(int srcLvlMode = 0; srcLvlMode < numSrcLvlModes; ++srcLvlMode) //0 = All ports same level, 1 = all ports different levels
            {
                StringS srcLvlModeStr;
                if (srcLvlMode) {
                    srcLvlModeStr = "DiffLvls";
                } else {
                    srcLvlModeStr = "SameLvls";
                }
                if (Selected_SrcLvlMode!=0 && (Selected_SrcLvlMode!=(srcLvlMode + 1)))
                {
                    cout << "Skipping non-selected Source Level Mode " << srcLvlModeStr << endl;
                    continue;
                }
                
                //------------------------
                // LOOP Performance Modes
                //------------------------
                for(int perfmode = 0; perfmode < numPerfModes; perfmode++)
                {
                    RF_PERFORMANCE perf = RF_PERFORMANCE_HIGH_SNR;
                    StringS perfMode = "SNR";
                    if (perfmode == 1)
                    {
                        perf = RF_PERFORMANCE_HIGH_LINEARITY;
                        perfMode = "LIN";
                    }
                    if (SelectedPerformanceMode!=0 && (SelectedPerformanceMode!=(perfmode + 1)))
                    {
                        cout << "Skipping non-selected Performance Mode: " << perfMode << endl;
                        continue;
                    }
                    
                    //-----------------
                    // LOOP FREQUENCIES
                    //-----------------
                    for(int freqIdx=0; freqIdx < numFreqs; ++freqIdx)
                    {
                        FloatM1D freqM1D(numPins, freqList[freqIdx]);
                        StringS freqString("_");
                        if(freqList[freqIdx] < 100e6){
                            freqString = "100MHz_";
                        } else if (freqList[freqIdx] < 300e6) {
                            freqString = "300MHz_";
                        } else if (freqList[freqIdx] < 600e6) {
                            freqString = "600MHz_";
                        } else if (freqList[freqIdx] < 1000e6) {
                            freqString = "1000MHz_";
                        } else if (freqList[freqIdx] < 3000e6) {
                            freqString = "3000MHz_";
                        } else if (freqList[freqIdx] < 4200e6) {
                            freqString = "4200MHz_";
                        } else if (freqList[freqIdx] < 5500e6) {
                            freqString = "5500MHz_";
                        } else if (freqList[freqIdx] < 6000e6) {
                            freqString = "6000MHz_";
                        } else if (freqList[freqIdx] <= 8500e6) {
                            freqString = "8500MHz_";
                        }
                        
                        //--------------------
                        // LOOP Source Levels
                        //--------------------
                        for( int srcLvlIdx = 0; srcLvlIdx < numLevels; ++srcLvlIdx)
                        {
                            FloatM1D srcLvlM1D(numPins, srcLvl[srcLvlIdx]);
                            if(srcLvlMode) // == Using Different Levels for Source
                            {
                                for (int iii = 1; iii<numPins; ++iii)
                                {
                                    srcLvlM1D.SetValue(iii,(srcLvl[srcLvlIdx]-iii*SplitPortsLevelDiff));
                                }
                                
                            }
                            StringS lvlString("_");
                            if(srcLvlM1D[pinIdx] < -20){
                                lvlString = "M20dBm";
                            } else if (srcLvlM1D[pinIdx] < -10) {
                                lvlString = "M10dBm";
                            } else if (srcLvlM1D[pinIdx] < 0) {
                                lvlString = "0dBm";
                            } else if (srcLvlM1D[pinIdx] < 4) {
                                lvlString = "4dBm";
                            } else if (srcLvlM1D[pinIdx] < 7) {
                                lvlString = "7dBm";
                            } else if (srcLvlM1D[pinIdx] < 10) {
                                lvlString = "10dBm";
                            }
                            
                            //Set Source
                            RF.SetSource(srcPins, srcLvlM1D, freqM1D, perf);
                            
                            //If we want to see actual isolation issues, skip maxing DSAs
                            if(MaxDSAs){
                                //SetMux Parameters
                                RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                                RF_BRICK brickNum = RFDIAG.GetBrick( srcPins[pinIdx]);
                                RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPins[pinIdx]);
                                RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
                            
                                //Max out the DSAs on the other src ports to improve isolation.
                                for(int pinItr = 0; pinItr<numPins; ++pinItr)
                                {
                                    if (pinIdx == pinItr) //Do not max out DSA on Msr Port
                                        continue;
                                        
                                    UnsignedS brick = (port % 2 == 0)? 2 : 1;
                                    int rfport = GetChanFromPinM(srcPins[pinItr]);
                                    RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, 31.5); 
                                }
                            }
                            
                            //Measure
                            FloatM pwr;
                            RF.MeasureAutoCalLoadBoardPower(srcPins[pinIdx], srcLvlM1D[pinIdx], freqM1D[0], pwr, srcLvlM1D[pinIdx]);
                            FloatM error = pwr - srcLvlM1D[pinIdx];
                            int testID  = 2e7 + 100000*((srcLvlMode*2) + (perfmode+1)) + (10000 * (srcLvlIdx+1)) + int(freqList[freqIdx] / 1e6);
                            RFMUXBase::Limit_struct lvlAccLims(RFMUXBase::GetLimits(StringS("ScaSrcSplit_") + freqString + lvlString));
                            
                            //--------
                            //DataLog
                            //--------
                            StringS commentString = "RFMUXSourceSplitVerify_srcLevel_" + srcLvlM1D[pinIdx][SITE_1] + "_PerfMode_" + perfMode + "_srcLvlMode_" + srcLvlModeStr + "_Freq_" + (freqM1D[0][SITE_1] / 1e6) + StringS("MHz");
                            pDatalogger->DLog(testID, srcPins[pinIdx],  error[SITE_1],  lvlAccLims.dlogTargetS, lvlAccLims.dlogLoLimS, lvlAccLims.dlogHiLimS, DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString, 3,STDF_RATIO_LINEAR);
                            if(EnablePlot) 
                            {
                                if(numPinsTested == 0) { //Just store Limits from 1st Port for each srcLvl and Freq combo
                                    lowLim[srcLvlIdx][freqIdx] = lvlAccLims.dlogLoLimS;
                                    highLim[srcLvlIdx][freqIdx] = lvlAccLims.dlogHiLimS;
                                }
                                //Store Errors for Plotting
                                SplitVrfErrors[srcLvlMode][perfmode][srcLvlIdx][numPinsTested][freqIdx] = error[SITE_1];
                                SplitVrfSourceLevels[srcLvlMode][perfmode][srcLvlIdx][numPinsTested] = srcLvlM1D[pinIdx][SITE_1];
                            }
                        }//Loop SrcLvl
                        RF.SetSource(srcPins, -99.0, freqM1D[0]);
                    }//Loop Freqs
                }//PerfMode
            }// Src Lvl Mode
            ++numPinsTested;
        }//Pin Loop
        RF.DeleteSetup("SrcSplitSetup");      
        
    }// Port loop 
    
    //---------
    //Plotting
    //---------
    FloatS2D plotArraySourceError;
    int numPlots = (numPinsTested * numLevels/*Num Levels*/) + 2*numLevels  + 1; //+High and low limits +1 for offset
    plotArrayMeasureError.Resize(numPlots, numFreqs);
    plotLables.Resize(numPlots);
    
    if(EnablePlot)
    {                          
        //Setting once
        plotLables[0] = "Frequencies";
        structMeasureError.xLabel = "Frequency (MHz)";
        structMeasureError.yLabel = "Error (dB)";
        for( int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
        {
            plotArrayMeasureError[0][freqIdx] = freqList[freqIdx];
        }

        for(int srcLvlMode = 0; srcLvlMode <= 1; ++srcLvlMode) //0 = All ports same level, 1 = all ports different levels
        {
            if (Selected_SrcLvlMode!=0 && (Selected_SrcLvlMode!=(srcLvlMode + 1)))
            {
                continue;
            }
            StringS srcLvlModeStr;
            if (srcLvlMode) {
                srcLvlModeStr = "_DiffLvls";
            } else {
                srcLvlModeStr = "_SameLvls";
            }
            for(int perfmode = 0; perfmode <= 1; perfmode++)
            {
                if (SelectedPerformanceMode!=0 && (SelectedPerformanceMode!=(perfmode + 1)))
                {
                    continue;
                }
                StringS perfMode= "_High_SNR";
                if (perfmode == 1)
                {
                    perfMode = "_High_LIN";
                }
                for( int srcLvlIdx = 0; srcLvlIdx < numLevels; ++srcLvlIdx)
                {
                    for (int portIdx = 0; portIdx < numPinsTested; ++portIdx)
                    {
                        for( int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
                        {
                            plotArrayMeasureError[portIdx + 1 + numPinsTested*srcLvlIdx][freqIdx] = SplitVrfErrors[srcLvlMode][perfmode][srcLvlIdx][portIdx][freqIdx];
                        }
                        plotLables[portIdx + 1 + numPinsTested*srcLvlIdx] = testedPorts[portIdx] + "_SrcLvl_" + CONV.FloatToString(SplitVrfSourceLevels[srcLvlMode][perfmode][srcLvlIdx][portIdx]);
                    }
                    plotLables[numPinsTested * numLevels + srcLvlIdx + 1] = "LowLimit_SrcLvl_" + CONV.FloatToString(srcLvl[srcLvlIdx]);
                    plotLables[numPinsTested * numLevels + numLevels + srcLvlIdx + 1] = "HighLimit_SrcLvl_" + CONV.FloatToString(srcLvl[srcLvlIdx]);  
                    plotArrayMeasureError[numPinsTested * numLevels + srcLvlIdx + 1] = lowLim[srcLvlIdx];
                    plotArrayMeasureError[numPinsTested * numLevels + numLevels + srcLvlIdx + 1] = highLim[srcLvlIdx];        
                }
                StringS testerName = getenv("LTX_TESTER");
                structMeasureError.name = testerName + srcLvlModeStr + perfMode + "_SourceError.";
                plotResults(structMeasureError, plotArrayMeasureError, plotLables);
            }
        }
    }
}

void RFMUXVerifyScalarSource::EnablePlots(PinML& srcPins, PinML& msrPins, std::vector<double>& freqList, Plottable::LevelList& levelList,  bool splitMode, RFMUXSourceAlgs& sourceCalObject)
{
    string snrText = "Src Vrf: Freq Response Err: SNR ";
    string lnrText = "Src Vrf: Freq Response Err: LNR ";
    if(!splitMode)
    {
        snrText.append("Mux:");
        lnrText.append("Mux:");
    }
    else
    {
        snrText.append("Split:");
        lnrText.append("Split:");        
    }
    
    
    PlotTable* srcPlotTable(nullptr);
    srcPlotTable = new PlotTable(srcPins, msrPins, freqList, levelList, nullptr);

    Plottable::AdditionalTraces limitLines;
    double absMaxLevel = levelList[0].level;
    double absMinLevel = levelList[levelList.size()-1].level;    
    int numFreqs = freqList.size();

    ScalarVerifyGetFreqErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], true/*isSrc*/, 1, splitMode);
    
    if (SelectedPerformanceMode == 0 || SelectedPerformanceMode == 1)
    {      
        sourceCalObject.FillPlotData(srcPlotTable, true, splitMode);        
        srcPlotTable->plotLevelErrVsFreq(limitLines, snrText.c_str(), "/tmp/VerifyScalarFreqSrc_");
    }
    
    if (SelectedPerformanceMode == 0 || SelectedPerformanceMode == 2)
    {      
        sourceCalObject.FillPlotData(srcPlotTable, false, splitMode);        
        srcPlotTable->plotLevelErrVsFreq(limitLines, lnrText.c_str(), "/tmp/VerifyScalarFreqSrc_");
    }
    limitLines.clear();
    delete srcPlotTable;
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXVerifyScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifyScalarSource::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    RFMUX_TRACE("RFMUXVerifyScalarSource::TaskCleanup", "EXIT")
}

void RFMUXVerifyScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXVerifyScalarSource::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXVerifyScalarSource::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXVerifyScalarSource)
