// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 20 2023
// File: RFMUXCalScalarSource.cpp
// Description: RFMUX DCV source file



#include <math.h>
#include "RFMUXCalScalarSource.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]
#include <map>
 
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"
#include "common/RFMUXSourceAlgs.h"
#include "rfmux_config.h"


using namespace DCV;

const int LEN_LNR_FREQ = 9;
const int LEN_SNR_FREQ = 10;
const int LEN_PATH = 4;

static double Level_LNR[LEN_LNR_FREQ][LEN_PATH] =
{
	//path1 path2 path3  path4
   {  0,   -5,  -200,  -23 },// 0 frequency (> GHz)
   {  0,   -5,  -200,  -30}, // 1
   {  0,   -10, -200,  -30},  // 2
   {  0,   -20, -200,  -35},  // 3
   {  0,   -20, -200,  -35},  // 4
   {  0,   -24, -200,  -40},  // 5
   {  0,   -24, -200,  -45},  // 6
   {  0,   -30, -200,  -45},  // 7
   {  0,   -30, -200,  -50},  // 8

};

static double Level_SNR[LEN_SNR_FREQ][LEN_PATH] =
{
	//path1 path2  path3  path4
	{-200, -200, 	5,  -15},// 0 frequency (> GHz)
	{-200, -200,  -10,  -30},// 1
	{-200, -200,  -0,  -30},// 2
	{-200, -200,  -10,  -30},// 3
	{-200,	6,   -10,  -30},// 4
	{-200, 4,   -10,  -30},// 5
	{-200, 4,   -5,  -30},// 6
	{-200, 4,   -10,  -30},// 7
	{ 6,  -200,  -10,  -30},// 7.2
	{ 6,	-2,    -20,  -30},// 8

};

static double Level_SNR_SPLIT[LEN_SNR_FREQ][LEN_PATH] =
{
	//path1 path2  path3  path4
	{-200, -200, 	5,  -15},// 0 frequency (> GHz)
	{-200, -200,  -10,  -30},// 1
	{-200, -200,  -0,  -30},// 2
	{-200, -200,  -10,  -30},// 3
	{-200,	9,   -10,  -30},// 4
	{-200, 8,   -10,  -30},// 5
	{-200, 4,   -5,  -30},// 6
	{-200, 4,   -10,  -30},// 7
	{ 6,  -200,  -10,  -30},// 7.2
	{ 6,	-2,    -20,  -30},// 8

};

const double LNR_FREQ[LEN_LNR_FREQ] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };  
const double SNR_FREQ[LEN_SNR_FREQ] = {0, 1e9, 2e9, 3e9, 4e9, 5e9, 6e9, 7e9, 7.2e9, 8e9 };
    

RFMUXCalScalarSource::RFMUXCalScalarSource()
{

}

std::vector<double> RFMUXCalScalarSource::GetInputSourceLevels(double frequency, bool isSNR, bool splitMode)
{
    vector<double> inputSrcLevels;
    double* levels = NULL;
    
    if (isSNR)
    {
        //get frequency index
        int frequency_index = LEN_SNR_FREQ - 1;
        for (; frequency_index >= 0; --frequency_index)
        if (frequency > SNR_FREQ[frequency_index])
            break;
       
        if(!splitMode)
            levels = Level_SNR[frequency_index];
        else
            levels = Level_SNR_SPLIT[frequency_index];

    }
    else
    {
        // find frequency index
        unsigned short frequency_index = (unsigned short)((frequency + 1e9) / 1e9) - 1;    
        levels = Level_LNR[frequency_index];
    }

    if (levels)
    {
        for (int i = 0; i < LEN_PATH; i++)
        {
            inputSrcLevels.push_back(levels[i]);
        }
    }
    return inputSrcLevels;
}


void RFMUXCalScalarSource::InitParams() 
{             
    // Used to initialize Task data
    // characterization parameters added here.
    RFMUX_TRACE("RFMUXCalScalarSource::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedRFMUXpath", "0 = Both paths (mux+split), Num=Path (1=mux,2=split)", IntS(0));
    AddCharParameter("SelectedFreq", "0 = All, Value=Freq(Hz); for example enter 7.2e9 for 7.2GHz", FloatS(0.0));
    AddCharParameter("DatalogTemperature", "True = Datalog Temperature Readings", BoolS(false));
    

    RFMUX_TRACE("RFMUXCalScalarSource::InitParams", "EXIT")
}

void RFMUXCalScalarSource::TaskSetup() 
{                                                                     
    RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT( SelectedRFMUXpath, 0, 0, 2)
    GET_CHAR_PARAM_FLOAT( SelectedFreq, 0.0, 0.0, 8.5e9)
    GET_CHAR_PARAM_BOOL( DatalogTemperature, false);
    
    RFMUX_TRACE("TaskPass",  TaskPass)

    RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "EXIT")
}

void RFMUXCalScalarSource::DCVTaskExecute()        // Used to execute a Task
{ 
    RFMUX_TRACE("RFMUXCalScalarSource::DCVTaskExecute",  "ENTER") 

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarSource::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }


    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXCalScalarSource");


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
 
    RFMUX_TRACE( "RFFunctions::Initialize", "CALL" )
    RFFunctions::Initialize( 
                        RF_SYSTEM_RFMUX,       // RFSystemS rfSysType:           RF_SYSTEM_DRAGON, RF_SYSTEM_REDDRAGON, RF_SYSTEM_CARDINAL
                        RF_INITIALIZE_FULL,        // RFInitializeS initType:        RF_INITIALIZE_FULL, RF_INITIALIZE_PARTIAL
                        true,                 // BoolS inCalMode:               True=CalMode, False=VerifyMode
                        RF_NOMINAL_CAL_FACTOR_ALL, // RFNominalCalFactorS nomCalFac: RF_NOMINAL_CAL_FACTOR_NONE ...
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
        
    RunSourceCal(SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2);    
    
    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through
    RFMUX_TRACE("TaskIncomplete",  TaskIncomplete)
    RFMUX_TRACE("TaskPass",  TaskPass)
    RFMUX_TRACE("CalPass",  CalPass)
    
    RFMUX_TRACE("RFMUXCalScalarSource::DCVTaskExecute",  "EXIT")      
}


void RFMUXCalScalarSource::RunSourceCal(bool splitMode)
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

    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_CW, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts)); // MapFFFRemoveAboveMaxSourceFreq
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        cout << "ScalarSource Cal Port List Has No Ports" << endl;
        
    FloatS1D testedPorts(RF_PORT_NUM - 1, 0);
    
    std::map<int, PinM> portNumToPinName;
    std::map<int, PinM> portNumToLoopbackPinName;    
    std::map<int, int> loopbackPairs;
   
    RFMUXSourceAlgs _sourceCalObject(true,
                                    splitMode,
                                    LEN_PATH,
                                    RFMUXBase::RfmuxTrace,
                                    PORTEXP_NOMINAL_SRC_RF_PATH_GAIN,
                                    PORTEXP_NOMINAL_MSR_RF_PATH_GAIN, 
                                    DatalogTemperature);
    _sourceCalObject.SetDatalogger(pDatalogger);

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
            cout << "Source port " << portNum << " not selected, skipping." << endl;
            continue;
        }
  
        portNumToPinName[portNum] = srcPin;
        portNumToLoopbackPinName[portNum] = msrPin;
        loopbackPairs[portNum] = GetChanFromPinM(msrPin);

        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);

        //-----------------
        // LOOP FREQUENCIES
        //-----------------
        int numFreqs = calStruct.FrequencyList.GetSize();
        
        //FloatS2D calData(2, numFreqs, 0);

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
            
            _sourceCalObject.InitializeDataTable(portNum, freqS, splitMode);
            
            std::vector<double> srcLevels  ;
                     
            if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 1) //mux mode
            {
                FloatS nomGain = RFMUX::GetNominalPathLoss(freqS, false);
                FloatS nomGain_RefMode = RFMUX::GetNominalPathLoss(freqS, false, true);
                
                std::vector<double> srcLimits(LEN_PATH, nomGain - nomGain_RefMode);

                 srcLevels = GetInputSourceLevels(freqS, true, false);
                _sourceCalObject.SetInputSrcLevels(portNum, freqS,true, srcLevels);
                _sourceCalObject.SetSrcLimits(portNum, freqS,true, srcLimits);
               
                srcLevels = GetInputSourceLevels(freqS, false, false);
                _sourceCalObject.SetInputSrcLevels(portNum, freqS,false, srcLevels);
                _sourceCalObject.SetSrcLimits(portNum, freqS,false, srcLimits);
            
            }
            
            if (SelectedRFMUXpath == 0 || SelectedRFMUXpath == 2) //split mode
            {      
                FloatS nomGain = RFMUX::GetNominalPathLoss(freqS, true);
                FloatS nomGain_RefMode = RFMUX::GetNominalPathLoss(freqS, true, true);
                
                std::vector<double> srcLimits(LEN_PATH, nomGain - nomGain_RefMode);  
                                            
                 srcLevels = GetInputSourceLevels(freqS, true, true);
                _sourceCalObject.SetInputSrcLevels(portNum, freqS,true, srcLevels, true);  
                _sourceCalObject.SetSrcLimits(portNum, freqS,true, srcLimits, true);
                
                 srcLevels = GetInputSourceLevels(freqS, false, true);
                _sourceCalObject.SetInputSrcLevels(portNum, freqS,false, srcLevels, true);  
                _sourceCalObject.SetSrcLimits(portNum, freqS,false, srcLimits, true);            
           } 
       }  
     }
     
    _sourceCalObject.SetPortNumToPinNameList(portNumToPinName);
    _sourceCalObject.SetPortNumToLoopbackPinNameList(portNumToLoopbackPinName);
    _sourceCalObject.SetLoopbackPairs(loopbackPairs);
   
    _sourceCalObject.StartSourceAlgs();
    _sourceCalObject.SaveCalFactorsToFile(false);
    pRFMUXCalObj->Save(false);
    _sourceCalObject.CleanupDataTable();
   
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCalScalarSource::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXCalScalarSource::TaskCleanup", "EXIT")
}

void RFMUXCalScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXCalScalarSource::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCalScalarSource::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXCalScalarSource)
