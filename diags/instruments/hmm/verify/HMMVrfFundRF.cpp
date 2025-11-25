// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfFundRF.cpp
// Description: HMM DCV source file
// 

#include "HMMVrfFundRF.h"
#include "HMMVrfHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// Developement temporary code
#define RF_RCV_PATH_HMM RF_RCV_PATH_1

namespace
{
    // Plot Arrays
    constexpr int plotArrayWidth = 11;        // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
    constexpr int plotArrayLength = 10001;    // (18GHz-10GHz)/1MHz = 10000, 0=8MHz, 1000=9GHz, 10000=18GHz..
    constexpr double plotArrayEmptyVal = 0.0;
    constexpr int numPlotArrays = 1; //  HMM has just one RF path
    
    FloatS2D DigGainPath1PlotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(numPlotArrays);
    
    FloatS2D DetGainPath1PlotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    ArrayOfFloatS2D ArrayOfDetGainPathPlotArrays(numPlotArrays);


    const std::vector<double> frequencies = { 100e6, 1000e6, 2000e6, 4000e6, 6000e6, 8000e6};
}

//--------------------------------------------------------------------------------------------------------------
// This method is where parameters are initialized.
void HMMVrfFundRF::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.
    AddCharParameter("SelectedPort",     "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedLevel",    "0 = All Levels, Num = Level 1..31 is +23 to -70dBm in 3dB steps.", IntS(0));
    AddCharParameter("SelectedFreq",     "0.0=All, >0.0 the selected frequency only.", FloatS(0.0));
    AddCharParameter("DebugFreq",        "Single Frequency in Hertz to replace the FFF frequencies.", FloatS(0.0));
    AddCharParameter("NumDebugFreqs",    "Number of times to measure at the DebugFreq. Min=2.", IntS(10));
    AddCharParameter("DebugFreqStep",    "Single Frequency in Hertz to add to DebugFreq.", FloatS(0.0));
    AddCharParameter("DebugFreqLoops",    "Number of Loops of frequencies.", IntS(1));
    AddCharParameter("EnableDig",        "TRUE=Enable Digitizer Subtask.", BoolS(true));
    AddCharParameter("EnableDet",        "TRUE=Enable Detector Subtask.", BoolS(false));
    AddCharParameter("EnablePlotDig",    "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDet",    "TRUE=Enable Detector Plotting.", BoolS(false));

    ArrayOfDigGainPathPlotArrays[0] = DigGainPath1PlotArray;
    ArrayOfDetGainPathPlotArrays[0] = DetGainPath1PlotArray;

    HMM_TRACE_END("InitParams")
}

//--------------------------------------------------------------------------------------------------------------
// This method is where Hardware setup is done.
void HMMVrfFundRF::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get CharParameters and Opvars here

    if( !GetCharParameter("EnableDig", EnableDig) ) cout << "Internal Error: Characaterization Parameter EnableDig not found, defaulting to " << EnableDig << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DIG_ENABLE"; EnableDig = GetBoolOpVar(OpVarName);
    }
    if( DCVTrace || EnableDig != true ) cout << "EnableDig = " << EnableDig <<  endl;

    if( !GetCharParameter("EnablePlotDig", EnablePlotDig) ) cout << "Internal Error: Characaterization Parameter EnablePlotDig not found, defaulting to " << EnablePlotDig << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DIG_ENABLE_PLOT"; EnablePlotDig = GetBoolOpVar(OpVarName);
    } 
    if( DCVTrace || EnablePlotDig != false ) cout << "EnablePlotDig = " << EnablePlotDig <<  endl;

    if( !GetCharParameter("EnableDet", EnableDet) ) cout << "Internal Error: Characaterization Parameter EnableDet not found, defaulting to " << EnableDet << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DET_ENABLE"; EnableDet = GetBoolOpVar(OpVarName);
    } 
    if( DCVTrace || EnableDet != false ) cout << "EnableDet = " << EnableDet <<  endl;

    if( !GetCharParameter("EnablePlotDet", EnablePlotDet) ) cout << "Internal Error: Characaterization Parameter EnablePlotDet not found, defaulting to " << EnablePlotDet << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DET_ENABLE_PLOT"; EnablePlotDet = GetBoolOpVar(OpVarName);
    } 
    if( DCVTrace || EnablePlotDet != false ) cout << "EnablePlotDet = " << EnablePlotDet <<  endl;

    if( !GetCharParameter("SelectedPort", SelectedPort) ) cout << "Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_PORT"; SelectedPort = GetInt_OpVar(OpVarName);
    } 
    if( SelectedPort < 0 || SelectedPort > 32 ) SelectedPort = 1;
    if( DCVTrace || SelectedPort != 0 ) cout << "SelectedPort = " << SelectedPort <<  endl;

    if( !GetCharParameter("SelectedLevel", SelectedLevel) ) cout << "Internal Error: Characaterization Parameter SelectedLevel not found, defaulting to " << SelectedLevel << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_LEVEL"; SelectedLevel = GetInt_OpVar(OpVarName);
    } 
    if( SelectedLevel < 0 || SelectedLevel > 32 ) SelectedLevel = 0;
    if( DCVTrace || SelectedLevel != 0 ) cout << "SelectedLevel = " << SelectedLevel <<  endl;

    if( !GetCharParameter("SelectedFreq", SelectedFreq) ) cout << "Internal Error: Characaterization Parameter SelectedFreq not found, defaulting to " << SelectedFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_FREQ"; SelectedFreq = GetFloatOpVar(OpVarName);
    } 
    if( SelectedFreq < 0.0 || SelectedFreq > 6.0e9 ) SelectedFreq = 0.0;
    if( DCVTrace || SelectedFreq != 0.0 ) cout << "SelectedFreq = " << SelectedFreq <<  endl;

    if( !GetCharParameter("NumDebugFreqs", NumDebugFreqs) ) cout << "Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_NUM_DEBUG_FREQS"; NumDebugFreqs = GetInt_OpVar(OpVarName);
    } 
    if( NumDebugFreqs < 0 ) NumDebugFreqs = 10;
    if( DCVTrace || NumDebugFreqs != 10 ) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

    if( !GetCharParameter("DebugFreq", DebugFreq) ) cout << "Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DEBUG_FREQ"; DebugFreq = GetFloatOpVar(OpVarName);
    } 
    if( DCVTrace || DebugFreq != 0.0 ) cout << "DebugFreq = " << DebugFreq <<  endl;
    
    if( !GetCharParameter("DebugFreqStep", DebugFreqStep) ) cout << "Internal Error: Characaterization Parameter DebugFreqStep not found, defaulting to " << DebugFreqStep << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DEBUG_FREQ_STEP"; DebugFreqStep = GetFloatOpVar(OpVarName);
    } 
    if( DCVTrace || DebugFreqStep != 0.0 ) cout << "DebugFreqStep = " << DebugFreqStep <<  endl;
    
    if( !GetCharParameter("DebugFreqLoops", DebugFreqLoops) ) cout << "Internal Error: Characaterization Parameter DebugFreqLoops not found, defaulting to " << DebugFreqLoops << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DEBUG_FREQ_LOOPS"; DebugFreqLoops = GetInt_OpVar(OpVarName);
    } 
    if( DCVTrace || DebugFreqLoops != 1.0 ) cout << "DebugFreqLoops = " << DebugFreqLoops <<  endl;

    // Get Task Parameters
    // None

    // Clear the plot arrays

    int pathIndex = 0;
    for( int plotWidthIndex = 0; plotWidthIndex < plotArrayWidth; plotWidthIndex++ ) 
        for( int plotLenIndex = 0; plotLenIndex < plotArrayLength; plotLenIndex++ )
        {
            ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;
            ArrayOfDetGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;
        }

    HMM_TRACE_END("TaskSetup")
}

//--------------------------------------------------------------------------------------------------------------
// This method is where the task is performed.
void HMMVrfFundRF::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

    unsigned int dlogTestID(0);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMVrfFundRF" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Turn off the use of nominal cal factors
    HMM_TRACE_STR("RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );")            
    IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); 

    const bool useDebugFreq = (DebugFreq > 0.0);
    HMM_TRACE("useDebugFreq",useDebugFreq)

    // Set All RF Hardware to a know default condition
    HMM_TRACE_STR("RF.Initialize();") 
    IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

    const std::string rfType(getRfType());

    // Set Serial/Parallel measurement mode
    if( DoSerialMeasure == true )
    {
        IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
        pDatalogger->DLogTestMessage(1, "SERIAL");
    }
    else
    {
        IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_PARALLEL);
        pDatalogger->DLogTestMessage(1, "PARALLEL");
    }
    pDatalogger->DLogTestMessage(1, "Non-DDC");

    /////////////////////////////////////
    // Scalar Measure RF Gain Verification
    /////////////////////////////////////

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Determine the CalList of ports and freqM1D from the CalObject
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------

    HMM_TRACE_STR( "pHMMCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow50MHzAbove8Ghz)")  
    pCalList = getHMMCalObj()->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow50MHzAbove8Ghz );  

    //TODO: must get only frequencies <=8GHz    FFFcallback?

    const unsigned int numPinSets = pCalList->size();
    HMM_TRACE("numPinSets",numPinSets)
    if( numPinSets < 1 ) 
        throw TaskIncompleteException("HMMVrfFundRF Cal Port List Has No Ports", __FILE__, __LINE__);

    // Open the CalLoadBoard for use if it is not open
    HMM_TRACE("CalLbStatus",CalLbStatus);
    if( HMMBase::CalLbStatus!=RF_AUTOCAL_OK )
    {
        HMM_TRACE_STR("RF.OpenAutoCalLoadBoard")
        IF_TESTER HMMBase::CalLbStatus = RF.OpenAutoCalLoadBoard();    
        HMM_TRACE("CalLbStatus",CalLbStatus);
    }
    if( IS_TESTER && CalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "HMMVrfHarmIF Cal Loadboard Not Open", __FILE__, __LINE__ );

    // Determine Max Levels of the Measure Ranges ( highest levels first in the array)
    // Note that freq = 1.0 GHz is passed into RFDIAG.GetMeasureMaxLevel(path, freq) in order to build a levels array
    // so that each path will be excercised when RF.SetMeasure is called because each path has a unique max level at 1.0 GHz
    constexpr int numMsrPaths = 8;
    constexpr int maxNumMsrFreqs = 6;
    FloatS2D maxMsrPathLevelS2D(numMsrPaths, maxNumMsrFreqs);
    int pathIndex = 0;

    for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )
    {
        pathIndex = (int)(RF_RCV_PATH_8) - (int)(path);
        for(int freqIndex = 0; freqIndex<frequencies.size(); freqIndex++)
        {
            maxMsrPathLevelS2D[pathIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel(path, frequencies[freqIndex]);
            HMM_TRACE("pathIndex",pathIndex)
            HMM_TRACE("freqIndex",freqIndex)
            HMM_TRACE("maxMsrPathLevelS2D[pathIndex][freqIndex]",maxMsrPathLevelS2D[pathIndex][freqIndex])
        }
    }

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Calculate Source Levels based on Measure SubLevels and max that the source can provide
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    const int numMsrLevels = numMsrPaths;

    const FloatS msrLevelBelowMaxS = MeasureLevelBelowMax;
    FloatS2D srcLevelS2D(numMsrLevels, maxNumMsrFreqs);
    int levelIndex = 0;
    const FloatS maxSrcLevelS = MaxSourceLevel; 
    const FloatS minSrcLevelS = MinSourceLevel; 
    constexpr double nomThruLbS = 0.0;
    for( int pathIndex = 0; pathIndex<numMsrPaths; pathIndex++ )
    {
        FloatS maxMsrLevelThruLB = maxSrcLevelS - nomThruLbS;
        for( int freqIndex = 0; freqIndex<maxNumMsrFreqs; freqIndex++ )
        {
            srcLevelS2D[levelIndex][freqIndex] = maxMsrPathLevelS2D[pathIndex][freqIndex] - msrLevelBelowMaxS + nomThruLbS;
            if(  srcLevelS2D[levelIndex][freqIndex] > maxSrcLevelS )
            {
                srcLevelS2D[levelIndex][freqIndex] = maxSrcLevelS;
            }
            if(  srcLevelS2D[levelIndex][freqIndex] < minSrcLevelS )
            {
                srcLevelS2D[levelIndex][freqIndex] = minSrcLevelS;
            }
            HMM_TRACE("pathIndex",pathIndex)
            HMM_TRACE("levelIndex",levelIndex)
            HMM_TRACE("freqIndex",freqIndex)
            HMM_TRACE("srcLevelS2D[levelIndex][freqIndex]",srcLevelS2D[levelIndex][freqIndex])
        }
        levelIndex++;
    }
    
    for (int freqLoopIndex = 0;  freqLoopIndex < DebugFreqLoops; freqLoopIndex++) {

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Loop through list of port/freq list
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    HMM_TRACE_STR("-------------------------------Loop Through the CalList----------------------- ")
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        HMM_TRACE_STR("---------------------------msrPorts----------------------- ")

        const TestFreqPortStructure calStruct = (*calListIter);
        const PinML msrPorts = calStruct.Ports;
        HMM_TRACE("msrPorts",msrPorts)

        const unsigned int numMsrPorts = msrPorts.GetNumPins();
        HMM_TRACE("numMsrPorts",numMsrPorts)

        FloatM1D msrFreqM1D = calStruct.FrequencyList;
        HMM_TRACE("msrFreqM1D",msrFreqM1D)

        int numFreqs = msrFreqM1D.GetSize();
        HMM_TRACE("numFreqs",numFreqs)

        // Allow for selecting an individual port (skip non-selected port)
        const PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        PinM msrPort3 = msrPorts[0];
        PinM msrPort4 = msrPorts[0];
        if( numMsrPorts>1 ) msrPort2 = msrPorts[1];
        if( numMsrPorts>2 ) msrPort3 = msrPorts[2];
        if( numMsrPorts>3 ) msrPort4 = msrPorts[3];
        const int Port1Num = GetChanFromPinM(msrPort1);
        const int Port2Num = GetChanFromPinM(msrPort2);
        const int Port3Num = GetChanFromPinM(msrPort3);
        const int Port4Num = GetChanFromPinM(msrPort4);
        const bool isSelectedPort = ( SelectedPort == GetChanFromPinM(msrPort1) || 
                                      SelectedPort == GetChanFromPinM(msrPort2) ||
                                      SelectedPort == GetChanFromPinM(msrPort3) ||
                                      SelectedPort == GetChanFromPinM(msrPort4) 
                                    );
        HMM_TRACE("isSelectedPort",isSelectedPort)
        if( SelectedPort!=0  && !isSelectedPort )
        {
            HMM_TRACE("Skipping Ports ",msrPorts)
            continue;
        }
        
        if (!hmmPortValid((RF_PORT)(int)Port1Num)) continue;
        

        // Add some freqM1D to the list for debug purposes
        if( useDebugFreq )
        {
            if(NumDebugFreqs<2)
            {
                NumDebugFreqs = 2;
            }
            msrFreqM1D.Resize( NumDebugFreqs );
            numFreqs = msrFreqM1D.GetSize();
            for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
            {
                msrFreqM1D.SetValue( fIndex, DebugFreq+fIndex*DebugFreqStep );
            }
        }
        HMM_TRACE("msrFreqM1D",msrFreqM1D)
        HMM_TRACE("numFreqs",numFreqs)

        // Check freqM1D to make sure they are between 10MHz and 8GHz
        for( int fIndex=0; fIndex<numFreqs; fIndex++ )
        {
            if( msrFreqM1D[fIndex] < 10.0e6 )
            {
                msrFreqM1D.SetValue(fIndex,  10.0e6 );
                if( ExpandedDatalog ) cout << "Frequency " << msrFreqM1D[fIndex] << " is Out of 10MHz to 8GHz Range on Ports "<< msrPorts << endl;
            }
            if( msrFreqM1D[fIndex] > 8.0e9 )
            {
                msrFreqM1D.SetValue(fIndex, 8.0e9 );
                if( ExpandedDatalog ) cout << "Frequency " << msrFreqM1D[fIndex] << " is Out of 10MHz to 8GHz Range on Ports "<< msrPorts << endl;
            }
        }
        HMM_TRACE("msrFreqM1D",msrFreqM1D)
        HMM_TRACE("numFreqs",numFreqs)

        // Define Setup the source and digitizer measure ports
        IF_TESTER RF.DefineSetup("SetupMsrDig", msrPorts, RF_MEASURE);
        IF_TESTER RF.ResolveSetup("SetupMsrDig");
        if( IS_TESTER && RFDIAG.GetSetupResolved() == false )      //if valid digitizer
            throw TaskIncompleteException("HMMVrfFundRF Setup Digitizer is invalid", __FILE__, __LINE__);

        // Define Setup the source and detector measure ports
        IF_TESTER RF.DefineSetup("SetupMsrDet", msrPorts, RF_MEASURE_LOG_AMP);
        IF_TESTER RF.ResolveSetup("SetupMsrDet");
        if( IS_TESTER && RFDIAG.GetSetupResolved() == false )      //if valid detector
            throw TaskIncompleteException("HMMVrfFundRF Setup Detector is invalid", __FILE__, __LINE__);

        IF_TESTER RF.SelectSetup("SetupMsrDig");

        constexpr int levelIndex(0);
        const RFRcvPathS rcvPath(RF_RCV_PATH_8);

        HMM_TRACE("rcvPath",rcvPath)

        // Skip LevelNum setting if not selected
        constexpr int levelNum(1);
        const bool isSelectedLevel = (SelectedLevel == IntS(levelIndex + 1));
        if( SelectedLevel != 0 && !isSelectedLevel )
        {
            HMM_TRACE("Skipping levelNum ",IntS((int)levelNum))
            continue;
        }

        constexpr RF_PORT_DISCRIMINATOR discriminator(RF_PORT_DISCRIMINATOR_BYPASS);

        HMM_TRACE_STR("---------------------------DISCR----------------------- " )
        HMM_TRACE("discriminator",discriminator)
        
        // Arrays to hold measurement data until the measurements are processed
        ArrayOfFloatM1D digRdgArrayM1D(numFreqs);
        ArrayOfFloatM1D detRdgArrayM1D(numFreqs);
        ArrayOfFloatM1D simArrayM1D(numFreqs);
        ArrayOfFloatM1D srcLevelArrayM1D(numFreqs);
        ArrayOfFloatM1D maxLevelArrayM1D(numFreqs);
        ArrayOfFloatM1D msrLevelArrayM1D(numFreqs);
        ArrayOfFloatM1D freqArrayM1D(numFreqs);
        
        IntS plotIndex;
        
        FloatM resBand = 1.0e3;
        const int freq1GHzIndex = 1;
        double maxLockMsrLevel =  (maxMsrPathLevelS2D[levelIndex][freq1GHzIndex]);
        FloatM1D maxLockMsrLevelM1D(numMsrPorts, maxLockMsrLevel);
        FloatM1D nomLOOffsetM1D(numMsrPorts, 1.101e6);
        FloatM1D filterFreqM1D(numMsrPorts, 1.0e6);
        FloatM1D diplexFreqM1D(numMsrPorts, 7.0e6);
        
        double maxSrcLevelS = MaxSourceLevel; // 4.0;
        double nom10dBThru = -10.0;
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Loop through freqM1D and make the measurements (process the measurements later)
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        for( unsigned int f = 0; f < numFreqs; f++ )
        {
        HMM_TRACE_STR("---------------------------FREQ MEAS DIG & DET----------------------- " )
        HMM_TRACE("f",f)
        
        // Determine the freqM1D
        FloatS freqS = msrFreqM1D[SITE_1][f];
        FloatM1D freqM1D(numMsrPorts);
        freqM1D = double(freqS);  // each port is at the same frequency
        freqArrayM1D[f] = freqM1D;
        
        if (rfType.find("RED_DRAGON") != std::string::npos)
        {
            if(  freqS>8.5e9  || freqS < 600.0e6 ) continue;
        }
        else
        {
            if ( freqS>7.9e9 ) continue;
        }
        
        // Skip Frequency if not selected
        bool isSelectedFreq = (SelectedFreq == freqS);
        if( SelectedFreq != 0.0 && !isSelectedFreq )
        {
            HMM_TRACE("Skipping Frequency ",freqS )
            continue;
        }
        HMM_TRACE("freqS",freqS)                    
        
        // Determine Max Measure Input Level for the Path
        FloatS maxMsrLevelS = RFDIAG.GetMeasureMaxLevel(rcvPath, freqS);
        HMM_TRACE("maxMsrLevelS",maxMsrLevelS)                    
        
        FloatM1D actualMsrLevelM1D(numMsrPorts);
        FloatM1D maxMsrLevelM1D(numMsrPorts);
        FloatM1D setSrcLevelM1D(numMsrPorts);
        maxMsrLevelM1D = double(maxMsrLevelS);
        maxLevelArrayM1D[f] = maxMsrLevelM1D;
        
        // Determine source Levels .
        int scaMsrFreqIndex = GetScaMsrFreqIndex(freqS);
        HMM_TRACE("scaMsrFreqIndex",scaMsrFreqIndex) 
                           
        setSrcLevelM1D = srcLevelS2D[levelIndex][scaMsrFreqIndex];
        HMM_TRACE("setSrcLevelM1D",setSrcLevelM1D)                    
        
        // Get autocal loadboard thru  magnitude factors
        FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
        lb_s12MagsM1D = GetCalLbS12Mag( msrPorts, freqM1D); 
        HMM_TRACE("lb_s12MagsM1D",lb_s12MagsM1D)                    
        
        // Determine measure levels
        actualMsrLevelM1D = setSrcLevelM1D + lb_s12MagsM1D;
        HMM_TRACE("setSrcLevelM1D",setSrcLevelM1D)                                       
        HMM_TRACE("actualMsrLevelM1D",actualMsrLevelM1D)                    
        
        srcLevelArrayM1D[f] = setSrcLevelM1D;
        msrLevelArrayM1D[f] = actualMsrLevelM1D;

        // Set the LB Source
        IF_TESTER RFDIAG.SetAutoCalLoadBoardExternalSource( setSrcLevelM1D, freqM1D );
        IF_TESTER TIME.Wait(0.2);

        if( EnableDig )
        {
            //-------Measures with Digitizers -----------
            IF_TESTER RF.SelectSetup("SetupMsrDig");
            
            UnsignedS avgNum = 64;//16;
                
            // Use SetMeasure
            double msrLevel = -40;
            const FloatM resBand = 1e3;
     
            HMM_TRACE("msrPorts",msrPorts)
            HMM_TRACE("msrLevel",msrLevel)
            HMM_TRACE("freqS",freqS)
            HMM_TRACE("resBand",resBand)
            HMM_TRACE("avgNum",avgNum)
                               
            HMM_TRACE_STR("RF.SetMeasure( msrPorts, RF_SCALAR, msrLevel, freqS, resBand, avgNum);") 
            IF_TESTER RF.SetMeasure( msrPorts, RF_SCALAR, msrLevel, freqS, resBand, avgNum);
            IF_TESTER RF.Prepare();
            IF_TESTER TIME.Wait(0.2);
        
            if( DRVTrace )
                for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick )
                    IF_TESTER RFDIAG.Dump(brick);   
        
            IF_TESTER RF.StartMeasure(msrPorts);
        
            FloatM1D digRdgM1D(numMsrPorts);
            FloatM1D simsM1D = actualMsrLevelM1D; 
            IF_TESTER RF.ReadPower( msrPorts, digRdgM1D, simsM1D);
            IF_SIM digRdgM1D = simsM1D;
            HMM_TRACE("digRdgM1D",digRdgM1D);
            digRdgArrayM1D[f] = digRdgM1D;
        }
        
         // check overrangeM1D
         BoolM1D overrangeM1D;
         IF_TESTER RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
         if(overrangeM1D.AnyEqual(true))
         {
             int overRangeCount = 0;
             for( int i = 0; i < overrangeM1D.GetSize(); ++i )
             {
                 if(overrangeM1D[i] == true) ++overRangeCount;
             }
             //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
             cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
         }
        
         // Read Time domain
         FloatM2D dataM2D; // (numMsrPorts,numSamples, 0.0);
         IF_TESTER RF.ReadTimeDomain(msrPorts, RF_DATA_RAW, dataM2D, UTL_VOID);
         DCV_TRACE_VAR("Time Domain: dataM2D",  dataM2D)
        
         // measure frequency domain
         FloatM2D frequency_domain;
         IF_TESTER RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
         DCV_TRACE_VAR("frequency_domain", frequency_domain)
        
        if( EnableDet )
        {
            //-------Measures with Detector -----------
            IF_TESTER RF.SelectSetup("SetupMsrDet");
            int  numReads = 1;

            UnsignedS avgNum = 64;//16;
                
            // Use SetMeasure
            double msrLevel = -40;
            const FloatM resBand = 1e3;
     
            HMM_TRACE("msrPorts",msrPorts)
            HMM_TRACE("msrLevel",msrLevel)
            HMM_TRACE("freqS",freqS)
            HMM_TRACE("resBand",resBand)
            HMM_TRACE("avgNum",avgNum)
                               
            HMM_TRACE_STR("RF.SetMeasure( msrPorts, RF_SCALAR, msrLevel, freqS, resBand, avgNum);") 
            IF_TESTER RF.SetMeasure( msrPorts, RF_SCALAR, msrLevel, freqS, resBand, avgNum);
            IF_TESTER RF.Prepare();

            if( DRVTrace ) 
                for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick ) 
                    IF_TESTER RFDIAG.Dump(brick);
        
            FloatM1D detRdgM1D(numMsrPorts, 0.0);
            const FloatM1D simsM1D(numMsrPorts, 0.0);
        
            // average detector readings
            FloatM1D detPowerM1D(numMsrPorts, 0.0);
            const FloatM1D sims1M1D(numMsrPorts, 0.0);
            for( int a = 0; a < numReads; a++ )
            {
        
                IF_TESTER RF.StartMeasure(msrPorts);
        
                IF_TESTER RF.ReadPower(msrPorts, detRdgM1D, sims1M1D);
                IF_SIM detRdgM1D = sims1M1D;
                HMM_TRACE("detRdgM1D",detRdgM1D)                    
                detPowerM1D += detRdgM1D;
            }
            detPowerM1D /= (double)numReads;
            HMM_TRACE("detPowerM1D",detPowerM1D) 
        
            detRdgArrayM1D[f] = detPowerM1D;
        
        } // end  if( EnableDet
        
        IF_TESTER RF.SelectSetup("SetupMsrDig");
        
        // FactoryMode Plot of Time Domain data using the digitizers for single level/freq setting
        StringS condStr = "";
        StringS condPrefix = StringS(" ");
        GetDlogComment(condStr, condPrefix,  freqS, discriminator, levelIndex + 1,  actualMsrLevelM1D[SITE_1][0]);
        ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDig  && isSelectedLevel && isSelectedFreq, msrPorts, condStr);
        
        HMM_TRACE_STR("Next Frequency")
        
        } // for( f
        
        if( useDebugFreq ) cout << "SelectedLevel = " << SelectedLevel << endl;
        if( useDebugFreq ) cout << "levelIndex+1  = " << levelIndex + 1 << endl;
        if( useDebugFreq ) cout << "SelectedFreq  = " << SelectedFreq << endl;
        if( useDebugFreq ) cout << "DebugFreq     = " << DebugFreq << endl;
        if( useDebugFreq ) cout << "numFreqs      = " << numFreqs << endl;
        
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Loop through freqM1D and process digitizer measurements
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        for( unsigned int f = 0; f < numFreqs && EnableDig; f++ )
        {
            HMM_TRACE_STR("---------------------------FREQ PROCESS DIG ----------------------- " )
            HMM_TRACE("f",f)
            
            // Get readings from frequency loop arrays
            FloatM1D freqM1D(numMsrPorts);
                     freqM1D = freqArrayM1D[f]; // Hz
            const FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports
            
            if (rfType.find("RED_DRAGON") != std::string::npos)
            {
                if(  freqS>8.5e9 || freqS < 600.0e6 ) continue;
            }
            else
            {
                if( freqS > 7.9e9 ) continue;
            }
            
            // Skip Frequency if not selected
            const bool isSelectedFreq = (SelectedFreq == freqS);
            if( SelectedFreq != 0 && !isSelectedFreq )
            {
                HMM_TRACE("Skipping Frequency: Processing Digitizer ",freqS)
                continue;
            }
            
            unsigned int mHzNum = (unsigned int)(freqS / 1.0e6); if( mHzNum > 7999 ) mHzNum = 7999;
            HMM_TRACE("mHzNum",mHzNum)
            
            // Get the measurement data from the arrays for each frequency
            FloatM1D setSrcLevelM1D(numMsrPorts);
                     setSrcLevelM1D = srcLevelArrayM1D[f]; //dBm
            FloatM1D maxMsrLevelM1D(numMsrPorts);
                     maxMsrLevelM1D = maxLevelArrayM1D[f]; //dBm
            FloatM1D actualMsrLevelM1D(numMsrPorts);
                     actualMsrLevelM1D = msrLevelArrayM1D[f]; //dBm
            FloatM1D digRdgM1D(numMsrPorts);
                     digRdgM1D = digRdgArrayM1D[f];
            
            HMM_TRACE("setSrcLevelM1D",setSrcLevelM1D)
            HMM_TRACE("digRdgM1D",digRdgM1D)
            
            
            // Calculate Digitizer Gain Error
            FloatM1D digGainErrorM1D(numMsrPorts);
            digGainErrorM1D = digRdgM1D - actualMsrLevelM1D; //dB
            HMM_TRACE("digGainErrorM1D",digGainErrorM1D)
            
            //Get the Digitzer Error limits
            const float freq = freqS;
            HMM_TRACE("freq",freq)
            const float msrLvl =   actualMsrLevelM1D[SITE_1][0];
            HMM_TRACE("msrLvl",msrLvl)
            const FloatS ScaMsrTol = HMMMeasureVerifyGetTolerance(freq, msrLvl);
            HMM_TRACE("ScaMsrTol",ScaMsrTol)
            
            FloatS dlogTargetS = 0.0;
            FloatS dlogLoLimS  = -ScaMsrTol ;
            HMM_TRACE("dlogLoLimS",dlogLoLimS)
            FloatS dlogHiLimS  = +ScaMsrTol ;
            HMM_TRACE("dlogHiLimS",dlogHiLimS)
            
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through the Ports and Datalog the Digitizer Error
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            StringS dlogComment = "";
            for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
            {
                HMM_TRACE("pinIndex",pinIndex)
            
                // datalog digitizer on each port
                PinM dlogPort = msrPorts[pinIndex];
                HMM_TRACE("dlogPort",dlogPort)
            
                int dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                HMM_TRACE("dlogPortNum",dlogPortNum)
            
                unsigned int mHzindex = (unsigned int)(freqS / 1.0e6); if( mHzindex > 8000 ) mHzindex = 7999;
                HMM_TRACE("mHzindex",mHzindex)
            
                dlogTestID = GetDlogTestID(0, 0, 0, discriminator, levelIndex, 0, 0, 0, mHzindex);
                HMM_TRACE("dlogTestID",dlogTestID)
            
                double dlogValue = digGainErrorM1D[SITE_1][pinIndex];
                HMM_TRACE("dlogValue",dlogValue)
            
                FloatS dlogValueS = dlogValue;
                HMM_TRACE("dlogValueS",dlogValueS)
            
                FloatS actualSrcLevelS = setSrcLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("actualSrcLevelS",actualSrcLevelS)
            
                FloatS actualMsrLevelS = actualMsrLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("actualMsrLevelS",actualMsrLevelS)
            
                FloatS maxInLevel = maxMsrLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("maxInLevel",maxInLevel)
            
                FloatS digReading = digRdgM1D[SITE_1][pinIndex];
                HMM_TRACE("digReading",digReading)
            
                GetDlogComment(dlogComment, "HMMVrfFundRF DigGainError",   freqS, discriminator, levelIndex + 1, actualSrcLevelS );
                HMM_TRACE("dlogComment",dlogComment)
            
                TaskPass &= pDatalogger->DLog(dlogTestID,
                                              dlogPort,
                                              dlogValueS,
                                              dlogTargetS,
                                              dlogLoLimS,
                                              dlogHiLimS,
                                              DLOG_SCALE_NONE,
                                              DLOG_UNIT_DB,
                                              dlogComment,
                                              3,
                                              STDF_RATIO_LINEAR);
            
                // Show additional info in Factory Mode
                if( ExpandedDatalog  )
                {
                    StringS dlogMessage =        
                         StringS("                                      Actual Source Level     = ") + actualSrcLevelS.GetText() + StringS(" dBm\n")
                       + StringS("                                      Loadboard Attenuation   = ") + (actualSrcLevelS - actualMsrLevelS).GetText() + StringS(" dB\n")
                       + StringS("                                      Actual Input Level      = ") + actualMsrLevelS.GetText() + StringS(" dBm\n")
                       + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                       + StringS("                                      Digitizer Reading       = ") + digReading.GetText() + StringS(" dBm\n");
            
                    pDatalogger->DLogTestMessage(0, dlogMessage);
                }
            
                // Collect the digitizer plot data
                IntS plotIndex = 0;
                HMM_TRACE("plotIndex",plotIndex)
            
                int portPlotIndex = dlogPortNum - 9; if(portPlotIndex<0 || portPlotIndex>8) portPlotIndex = 0;
                HMM_TRACE("portPlotIndex",portPlotIndex)
            
            
                if( useDebugFreq == false )
                {
                    // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                    ArrayOfDigGainPathPlotArrays[plotIndex][0][mHzindex] = double(freqS);  // x-axis frequency
                    ArrayOfDigGainPathPlotArrays[plotIndex][portPlotIndex][mHzindex] = dlogValue;          // y-axis dig power error
                    ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                    ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                }
                else
                {
                    // For debug, all of the measurements were made at the same frequency (DebugFreq)
                    ArrayOfDigGainPathPlotArrays[plotIndex][0][f] = double(f + 1);       // x-axis frequency number
                    ArrayOfDigGainPathPlotArrays[plotIndex][portPlotIndex][f] = dlogValue;         // y-axis dig power error
                    ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 2][f] = double(dlogLoLimS);  // x-axis frequency
                    ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 1][f] = double(dlogHiLimS);  // x-axis frequency
                }
            
                HMM_TRACE_STR("Next Frequency" ) 
            
            } // for( unsigned int pinIndex=0
        
            // Check for reset until generic datalogger or system throws an exception
            if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();
        
        } // for( f  process digitizer gain
        
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Loop through freqM1D and process detector measurements
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        for( unsigned int f = 0; (f < numFreqs && EnableDet) ; f++ )
        {
            HMM_TRACE_STR("---------------------------FREQ PROCESS DET ----------------------- " )
            HMM_TRACE("f",f)
            
            // Get readings from frequency loop arrays
            FloatM1D freqM1D(numMsrPorts); freqM1D = freqArrayM1D[f]; // Hz
            FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports
            
            // Skip Frequency if not selected
            const bool isSelectedFreq = (SelectedFreq == freqS);
            if( SelectedFreq != 0 && !isSelectedFreq )
            {
               HMM_TRACE("Skipping Frequency: Processing Detector ",freqS)
                continue;
            }
            
            unsigned int mHzNum = (unsigned int)(freqS / 1.0e6); if( mHzNum > 7999 ) mHzNum = 7999;
            HMM_TRACE("mHzNum",mHzNum)
            
            // Get the measurement data from the arrays for each frequency
            FloatM1D setSrcLevelM1D(numMsrPorts);
                     setSrcLevelM1D = srcLevelArrayM1D[f]; //dBm
            FloatM1D maxMsrLevelM1D(numMsrPorts);
                     maxMsrLevelM1D = maxLevelArrayM1D[f]; //dBm
            FloatM1D actualMsrLevelM1D(numMsrPorts);
                     actualMsrLevelM1D = msrLevelArrayM1D[f]; //dBm
            FloatM1D detRdgM1D(numMsrPorts);
                     detRdgM1D = detRdgArrayM1D[f];
            
            HMM_TRACE("setSrcLevelM1D",setSrcLevelM1D)
            HMM_TRACE("detRdgM1D",detRdgM1D)
            
            
            // Calculate Digitizer Gain Error
            FloatM1D detGainErrorM1D(numMsrPorts);
                     detGainErrorM1D = detRdgM1D - actualMsrLevelM1D; //dB
            HMM_TRACE("detGainErrorM1D",detGainErrorM1D)
            
            //Get the detector Error limits
            FloatS dlogTargetS = 0.0;
            FloatS dlogLoLimS = -100.0;
            FloatS dlogHiLimS = +100.0;
            GetTaskLimits("DetScaRFError_dB", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
            
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through the Ports and Datalog the Detector Error
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            StringS dlogComment = "";
            for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
            {
                HMM_TRACE("pinIndex",pinIndex)
            
                // datalog detector on each port
                PinM dlogPort = msrPorts[pinIndex];
            
                int dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                HMM_TRACE("dlogPortNum",dlogPortNum)
            
                unsigned int mHzindex = (unsigned int)(freqS / 1.0e6); if( mHzindex > 7999 ) mHzindex = 7999;
                HMM_TRACE("mHzindex",mHzindex)
            
                dlogTestID = GetDlogTestID(0, 1, 0, discriminator, levelIndex, 0, 0, 0, mHzindex);
                HMM_TRACE("dlogTestID",dlogTestID)
            
                double dlogValue = detGainErrorM1D[SITE_1][pinIndex];
                HMM_TRACE("dlogValue",dlogValue)
            
                FloatS dlogValueS = dlogValue;
                HMM_TRACE("dlogValueS",dlogValueS)
            
                FloatS actualSrcLevelS = setSrcLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("actualSrcLevelS",actualSrcLevelS)
            
                FloatS actualMsrLevelS = actualMsrLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("actualMsrLevelS",actualMsrLevelS)
            
                FloatS maxInLevel = maxMsrLevelM1D[SITE_1][pinIndex];
                HMM_TRACE("maxInLevel",maxInLevel)
            
                FloatS detReading = detRdgM1D[SITE_1][pinIndex];
                HMM_TRACE("detReading",detReading)
            
                UnsignedS pathN = 0;
                HMM_TRACE("pathN",pathN)
            
                GetDlogComment(dlogComment, "HMMVrfFundRF DetGainError", freqS, discriminator, levelIndex + 1, actualSrcLevelS );
                HMM_TRACE("dlogComment",dlogComment)
            
                TaskPass &= pDatalogger->DLog(dlogTestID,
                                              dlogPort,
                                              dlogValueS,
                                              dlogTargetS,
                                              dlogLoLimS,
                                              dlogHiLimS,
                                              DLOG_SCALE_NONE,
                                              DLOG_UNIT_DB,
                                              dlogComment,
                                              3,
                                              STDF_RATIO_LINEAR);
            
                // Show additional info in Factory Mode
                if( ExpandedDatalog )
                {
                    StringS dlogMessage =      
                         StringS("                                      Actual Source Level     = ") + actualSrcLevelS.GetText() + StringS(" dBm\n")
                       + StringS("                                      Loadboard Attenuation   = ") + (actualSrcLevelS - actualMsrLevelS).GetText() + StringS(" dB\n")
                       + StringS("                                      Actual Input  Level     = ") + actualMsrLevelS.GetText() + StringS(" dBm\n")
                       + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                       + StringS("                                      Detector Reading        = ") + detReading.GetText() + StringS(" dBm\n");
                    pDatalogger->DLogTestMessage(0, dlogMessage);
                }
            
                // Collect the detector plot data
                IntS plotIndex = 0;
                HMM_TRACE("plotIndex",plotIndex)
            
                int portPlotIndex = dlogPortNum - 9; if(portPlotIndex<0 || portPlotIndex>8) portPlotIndex = 0;
                HMM_TRACE("portPlotIndex",portPlotIndex)
            
                if( useDebugFreq == false )
                {
                    // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                    ArrayOfDetGainPathPlotArrays[plotIndex][0][mHzindex] = double(freqS);  // x-axis frequency
                    ArrayOfDetGainPathPlotArrays[plotIndex][portPlotIndex][mHzindex] = dlogValue;          // y-axis det power error
                    ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                    ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                }
                else
                {
                    // For debug, all of the measurements were made at the same frequency (DebugFreq)
                    ArrayOfDetGainPathPlotArrays[plotIndex][0][f] = double(f + 1);       // x-axis frequency number
                    ArrayOfDetGainPathPlotArrays[plotIndex][portPlotIndex][f] = dlogValue;         // y-axis det power error
                    ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 2][f] = double(dlogLoLimS);  // x-axis frequency
                    ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 1][f] = double(dlogHiLimS);  // x-axis frequency
                }
            
                HMM_TRACE_STR("Next Frequency" )
            
            } // for( unsigned int pinIndex=0
            
            // Check for reset until generic datalogger or system throws an exception
            if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

        } // for( f  process detector gain

        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of freqM1D


        HMM_TRACE_STR("Next Ports" )

        IF_TESTER RFDIAG.SetAutoCalLoadBoardExternalSource( IS_SIM ? 0.0 : -20.0, 10.0e6 );

        IF_TESTER RF.Terminate(msrPorts);
        RF.DeleteSetup("SetupMsrDig");
        RF.DeleteSetup("SetupMsrDet");

    } // for( RFCalPortFreqList
    } // for( freqLoopIndex

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Plot
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------


    int numMsrPlotArrays = 1;
    for( int plotLevelIndex = 0; plotLevelIndex < numMsrPlotArrays; plotLevelIndex++ )
    {

        IntS levelNum  =  (plotLevelIndex/3)+ 1;
        IntS discriminatorNum =  (plotLevelIndex%3) + 1;

        if( SelectedLevel!=0  && SelectedLevel!=IntS(levelNum)) continue;
        if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminatorNum)) continue;

        IntS levelIndex =  levelNum - 1;
        IntS freq1GHzIndex = 1;
        FloatS actualDBLevel = 0.0;

        actualDBLevel =  srcLevelS2D[levelIndex][freq1GHzIndex];

        // Plot Digitizer Gain Errors
        StringS plotFileName = "";
        plotFileName = StringS("HMMVrfFundDigRFError") +  StringS("_lvl") + levelNum.GetText() + StringS("_path") + (-levelNum + 9).GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");

        PlotFloatS2DArray(ArrayOfDigGainPathPlotArrays[plotLevelIndex], plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                          plotFileName,                                                                     // plotFileName,
                          GetExternalName() + plotFileName,                                                 // plotTitle,
                          StringS("RF Frequency(Hz)"),                                                      // XLabel,
                          StringS("Errors(dB)"),                                                            // YLabel,
                          StringS(SysIdStr),                                                                // Series Description
                          StringS("HMM_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDig);                                                // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                            
        if( useDebugFreq == true && EnablePlotDig == true ) StatisticsOfFloatS2DArray(ArrayOfDigGainPathPlotArrays[plotLevelIndex], plotArrayWidth, plotArrayLength, plotArrayEmptyVal);

        // Plot Digitizer Gain Errors
        plotFileName = "";
        plotFileName = StringS("HMMVrfFundDetRFError_") +  StringS("_lvl") + levelNum.GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");
 
        PlotFloatS2DArray(ArrayOfDetGainPathPlotArrays[plotLevelIndex], plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                          plotFileName,                                                                     // plotFileName,
                          GetExternalName() + plotFileName,                                                 // plotTitle,
                          StringS("RF Frequency(Hz)"),                                                      // XLabel,
                          StringS("Errors(dB)"),                                                            // YLabel,
                          StringS(SysIdStr),                                                                // Series Description
                          StringS("HMM_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDet);                                                // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                            
        if( useDebugFreq == true && EnablePlotDet == true ) StatisticsOfFloatS2DArray(ArrayOfDetGainPathPlotArrays[plotLevelIndex], plotArrayWidth, plotArrayLength, plotArrayEmptyVal);

    } // for( int plotLevelIndex

    //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
    IntS testID (dlogTestID+10);
    dlogHmmSlot( TaskPass, testID);

    HMM_TRACE_END("DCVTaskExecute")
} // DCVTaskExecute

//--------------------------------------------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfFundRF::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    HMM_TRACE_END("TaskCleanup")
}

//--------------------------------------------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMVrfFundRF::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}

//--------------------------------------------------------------------------------------------------------------
void HMMVrfFundRF::GetDlogComment( UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
                                   const UTL::StringS &description,    // Describe the test
                                   const UTL::FloatS &freq,            // frequency Hz
                                   const UTL::IntS &discr,             // Discriminator index
                                   const UTL::IntS &levelNum,          // level number
                                   const UTL::FloatS &msrlevel         // msrlevel in dBm
                                 )
{
    HMM_TRACE_BEGIN("GetDlogComment")

    FloatS freqMhz = freq/1.0e6;
    dlogComment  =  description 
                    + StringS(" discr") + discr.GetText() 
                    + StringS(" lvl") + levelNum.GetText() 
                    + StringS(" ") + msrlevel.GetText() + StringS("dBm")
                    + StringS(" ") + freqMhz.GetText() + StringS("MHz");

    HMM_TRACE_END("GetDlogComment")
} // GetDlogComment()


//--------------------------------------------------------------------------------------------------------------
int HMMVrfFundRF::GetScaMsrFreqIndex(FloatS freqS)
{
    HMM_TRACE_BEGIN("GetScaMsrFreqIndex")
    int freqIndex;

    // find frequency index
    for( freqIndex = 0 ; freqIndex < frequencies.size() ; freqIndex++ )
        if( freqS <= frequencies[freqIndex] )
            break;
    if( freqIndex >= frequencies.size() ) freqIndex = frequencies.size() - 1;

    HMM_TRACE("freqS",freqS)
    HMM_TRACE("freqIndex",freqIndex)
    HMM_TRACE_END("GetDlogComment")
    return freqIndex;
} // GetScaMsrFreqLevelIndex

UDSTASK_CLASS(HMMVrfFundRF)
