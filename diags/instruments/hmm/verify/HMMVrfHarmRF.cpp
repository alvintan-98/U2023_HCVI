// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfHarmRF.cpp
// Description: HMM DCV source file
//

#include "HMMVrfHarmRF.h"
#include "HMMVrfHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

namespace
{
    // Plot Arrays
    constexpr int plotArrayWidth = 11;        // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
    constexpr int plotArrayLength = 10001;    // (18GHz-8GHz)/1MHz = 10000, 0=8MHz, 1000=9GHz, 10000=18GHz.
    constexpr double plotArrayEmptyVal = 0.0;
    constexpr int numPlotArrays = 1; //  HMM has just one RF path
    
    FloatS2D DigGainPath1PlotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(numPlotArrays);
    
    FloatS2D DetGainPath1PlotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    ArrayOfFloatS2D ArrayOfDetGainPathPlotArrays(numPlotArrays);
}

// This method is where parameters are initialized.
void HMMVrfHarmRF::InitParams()
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.
    AddCharParameter("SelectedPort",     "0 = All Ports, Num = PortNum 9..16", IntS(0));
    AddCharParameter("SelectedLevel",    "0 = All Levels, Num = Level 1..7", IntS(0));
    AddCharParameter("SelectedFreq",     "0.0=All, >0.0 the selected frequency only.", FloatS(0.0));
    AddCharParameter("DebugFreq",        "Single Frequency in Hertz to replace the FFF frequencies.", FloatS(0.0));
    AddCharParameter("NumDebugFreqs",    "Number of times to measure at the DebugFreq. Min=2.", IntS(10));
    AddCharParameter("EnableDig",        "TRUE=Enable Digitizer Subtask.", BoolS(true));
    AddCharParameter("EnableDet",        "TRUE=Enable Detector Subtask.", BoolS(false));
    AddCharParameter("EnablePlotDig",    "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDet",    "TRUE=Enable Detector Plotting.", BoolS(false));
    AddCharParameter("MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(15.0));

    ArrayOfDigGainPathPlotArrays[0] = DigGainPath1PlotArray;
    ArrayOfDetGainPathPlotArrays[0] = DetGainPath1PlotArray;

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMVrfHarmRF::TaskSetup()
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get Characterization Parameters and Opvars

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
       if( SelectedPort < 0 || SelectedPort > 16 || (SelectedPort>0 && SelectedPort<9) ) 
    {
        cout << endl 
            << "------------------------------------------------------------------------------" << endl
            << "Invalid Port Selection: Select port between 9 and 16, defaulting to 0 for All." << endl
            << "------------------------------------------------------------------------------" << endl << endl;
        SelectedPort = 0;
        cout << "SelectedPort = " << SelectedPort <<  endl;
    }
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
    if( SelectedFreq < 0.0 || SelectedFreq > 18.0e9 ) SelectedFreq = 0.0;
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

    MsrLevelBelowMax = MeasureLevelBelowMax;
    if( !GetCharParameter("MsrLevelBelowMax", MsrLevelBelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevelBelowMax not found, defaulting to " << MsrLevelBelowMax << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_LEVEL_BELOW_MAX"; MsrLevelBelowMax = GetFloatOpVar(OpVarName);
    } 
    if( DCVTrace || MsrLevelBelowMax != 15.0 ) cout << "MsrLevelBelowMax = " << MsrLevelBelowMax <<  endl;



    // Get Task Parameters
	if (!GetTaskParameter("Run_In_High_SNR_Mode", Run_In_High_SNR_Mode, false)) cout << "Shouldn't get here: Task parameter Run_In_High_SNR_Mode missing from XML file." << endl;
	if (DCVTrace) cout << "Run_In_High_SNR_Mode = " << Run_In_High_SNR_Mode << endl;

    // Clear the plot arrays

    constexpr int pathIndex = 0;
    for( int plotWidthIndex = 0; plotWidthIndex < plotArrayWidth; plotWidthIndex++ ) 
        for( int plotLenIndex = 0; plotLenIndex < plotArrayLength; plotLenIndex++ )
        {
            ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;
            ArrayOfDetGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;
        }

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMVrfHarmRF::DCVTaskExecute()
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

    unsigned int dlogTestID (0);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
	if( Run_In_High_SNR_Mode==false)
	{
		pDatalogger->DLogTestTitle("HMMVrfHarmRF_HighLIN");
	}
	else
	{
		pDatalogger->DLogTestTitle("HMMVrfHarmRF_HighSNR");
	}
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Turn off the use of nominal cal factors
    HMM_TRACE_STR("RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );")            
    IF_TESTER RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); 

    const bool useDebugFreq = (DebugFreq > 0.0);
    HMM_TRACE("useDebugFreq",useDebugFreq)            

    // Set All RF Hardware to a know default condition
    HMM_TRACE_STR("RF.Initialize();")            
    IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);



    //Read Temperature and dlog it. use brick 3(HMM) module 1 temp 1 for now
    HMM_TRACE_STR("Read HMM Module Temperature")
    double temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
    const PinM TemperaturePin = "Slot230_HMM_1";
    const IntS temperatureTestID = 2000000;
    HMM_TRACE_STR("Dlog HMM Module Temperature")
    if (IS_SIM) temp = 30.0;
    TaskPass &= pDatalogger->DLog(temperatureTestID, TemperaturePin, temp, 25.0, 0.0, 100.0, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Brick 3 Module 1 Temperature 1", 4);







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


    HMM_TRACE_STR( "pHMMCalObj->GetPortList(RF_MEASURE_EXTENEDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow8GHzAbove18Ghz)")
    pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_WITH_DIAGNOSTIC, &MapFFFRemoveBelow8GHzAbove18Ghz);  


    HMM_TRACE_STR("numPinSets = pCalList->size();")
    UnsignedS numPinSets = pCalList->size();
    HMM_TRACE("numPinSets",numPinSets)
    if( numPinSets < 1 ) 
        throw TaskIncompleteException("HMMVrfHarmRF Cal Port List Has No Ports", __FILE__, __LINE__);

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Open the CalLoadBoard for use if it is not open
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    HMM_TRACE("CalLbStatus",CalLbStatus);
    if( HMMBase::CalLbStatus!=RF_AUTOCAL_OK )
    {
        HMM_TRACE_STR("RF.OpenAutoCalLoadBoard")
        IF_TESTER HMMBase::CalLbStatus = RF.OpenAutoCalLoadBoard();    
        HMM_TRACE("CalLbStatus",CalLbStatus);
    }
    if( IS_TESTER && CalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "HMMVrfHarmIF Cal Loadboard Not Open", __FILE__, __LINE__ );

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Determine Max Levels of the Measure Ranges ( highest levels first in the array)
    // Note that freq = 8.0 GHz is passed into RFDIAG.GetMeasureMaxLevel(path, freq) in order to build a levels array
    // so that each path will be excercised when RF.SetMeasure is called because each path has a unique max level at 1.0 GHz
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    constexpr int numScaMsrPaths = 1;
    constexpr int numMaxScaMsrFreq = 6;
    FloatS2D maxScaMsrPathLevelsS2D(numScaMsrPaths, numMaxScaMsrFreq, 0.0);
    const double frequencies[numMaxScaMsrFreq] = { 8.0e9, 10.0e9, 12.0e9, 14.0e9, 16.0e9, 18.0e9 };

    int scaIndex = 0;
    for( int freqIndex = 0; freqIndex < numMaxScaMsrFreq; freqIndex++ )
    {
        IF_TESTER maxScaMsrPathLevelsS2D[scaIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel(RF_RCV_PATH_HMM_HARM, frequencies[freqIndex]);
        IF_SIM    maxScaMsrPathLevelsS2D[scaIndex][freqIndex] = freqIndex;
        HMM_TRACE("scaIndex",scaIndex)
        HMM_TRACE("freqIndex",freqIndex)
        HMM_TRACE("maxScaMsrPathLevelsS2D[scaIndex][freqIndex]",maxScaMsrPathLevelsS2D[scaIndex][freqIndex])
    }

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Calculate Levels based on SubLevels and max that the source can provide (+??dBm to -70dBm)
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    constexpr int numScaMsrLevels = numScaMsrPaths;

    FloatS2D scalarMsrLevelsS2D(numScaMsrLevels, numMaxScaMsrFreq);
    const double msrLevelBelowMaxS = MsrLevelBelowMax;
    int levelIndex = 0;
    const FloatS maxSourceLevel = MaxSourceLevel; // +15
    const FloatS minSourceLevel = MinSourceLevel; // -10

    for( int scaIndex = 0; scaIndex < numScaMsrPaths; scaIndex++ )
    {
        const FloatS maxMsrLevelThruLB = maxSourceLevel ;
        for( int freqIndex = 0; freqIndex < numMaxScaMsrFreq; freqIndex++ )
        {
            scalarMsrLevelsS2D[levelIndex][freqIndex] = maxScaMsrPathLevelsS2D[scaIndex][freqIndex] - msrLevelBelowMaxS;
            if(  scalarMsrLevelsS2D[levelIndex][freqIndex] > maxMsrLevelThruLB )
            {
                scalarMsrLevelsS2D[levelIndex][freqIndex] = maxMsrLevelThruLB;
            }
            HMM_TRACE("scaIndex",scaIndex)
            HMM_TRACE("levelIndex",levelIndex)
            HMM_TRACE("freqIndex",freqIndex)
            HMM_TRACE("scalarMsrLevelsS2D[levelIndex][freqIndex]",scalarMsrLevelsS2D[levelIndex][freqIndex])
        }
        levelIndex++;
    }

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Loop through list of port/freq list
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);
        HMM_TRACE_STR("---------------------------msrPorts Loop----------------------- ")

        TestFreqPortStructure calStruct = (*calListIter);
        const PinML msrPorts = calStruct.Ports;
        HMM_TRACE("msrPorts",msrPorts)

        const unsigned int numMsrPorts = msrPorts.GetNumPins();
        HMM_TRACE("numMsrPorts",numMsrPorts)

        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        HMM_TRACE("msrFreqsM1D",msrFreqsM1D)

        int numFreqs = msrFreqsM1D.GetSize();
        HMM_TRACE("numFreqs",numFreqs)

        // Allow for selecting an individual port (skip non-selected port)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        PinM msrPort3 = msrPorts[0];
        PinM msrPort4 = msrPorts[0];
        if( numMsrPorts>1 ) msrPort2 = msrPorts[1];
        if( numMsrPorts>2 ) msrPort3 = msrPorts[2];
        if( numMsrPorts>3 ) msrPort4 = msrPorts[3];
        const IntS Port1Num=IntS(GetChanFromPinM(msrPort1));
        const IntS Port2Num=IntS(GetChanFromPinM(msrPort2));
        const IntS Port3Num=IntS(GetChanFromPinM(msrPort3));
        const IntS Port4Num=IntS(GetChanFromPinM(msrPort4));
        const bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(msrPort1)) || 
                                SelectedPort==IntS(GetChanFromPinM(msrPort2)) ||
                                SelectedPort==IntS(GetChanFromPinM(msrPort3)) ||
                                SelectedPort==IntS(GetChanFromPinM(msrPort4)) 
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
            msrFreqsM1D.Resize( NumDebugFreqs );
            numFreqs = msrFreqsM1D.GetSize();
            for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
            {
                msrFreqsM1D.SetValue( fIndex, DebugFreq );
            }
        }
        HMM_TRACE("msrFreqsM1D",msrFreqsM1D)
        HMM_TRACE("numFreqs",numFreqs)

        // Check freqM1D to make sure they are between 8GHz and 18GHz
        for( int fIndex=0; fIndex<numFreqs; fIndex++ )
        {
            if( msrFreqsM1D[fIndex] < 8.5e9 )
            {
                if ( msrFreqsM1D[fIndex] < 8.0e9 ) {
                    msrFreqsM1D.SetValue(fIndex,  8.5e9 );
                    if( ExpandedDatalog ) cout << "Frequency " << msrFreqsM1D[fIndex] << " is Out of 8.5GHz to 18GHz Range on Ports "<< msrPorts << endl;
                }
            }
            if( msrFreqsM1D[fIndex] > 18.0e9 )
            {
                msrFreqsM1D.SetValue(fIndex, 18.0e9 );
                if( ExpandedDatalog ) cout << "Frequency " << msrFreqsM1D[fIndex] << " is Out of 8.5GHz to 18GHz Range on Ports "<< msrPorts << endl;
            }
        }
        HMM_TRACE("msrFreqsM1D",msrFreqsM1D)
        HMM_TRACE("numFreqs",numFreqs)

        // Define Setup the source and digitizer measure ports
        IF_TESTER RF.DefineSetup("SetupMsrDig", msrPorts, RF_MEASURE_EXTENDED);
        IF_TESTER RF.ResolveSetup("SetupMsrDig");
        if( IS_TESTER && RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException("HMMVrfHarmRF Setup Digitizer is invalid", __FILE__, __LINE__);

        // Define Setup the source and detector measure ports
        IF_TESTER RF.DefineSetup("SetupMsrDet", msrPorts, RF_MEASURE_LOG_AMP);
        IF_TESTER RF.ResolveSetup("SetupMsrDet");
        if( IS_TESTER && RFDIAG.GetSetupResolved() == false )      //if valid detector
            throw TaskIncompleteException("HMMVrfHarmRF Setup Detector is invalid", __FILE__, __LINE__);

        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Loop through Levels
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        constexpr int numMsrLevels = numScaMsrLevels;
        for( int levelIndex = 0; levelIndex < numMsrLevels; levelIndex++ )
        {
 
            const RFRcvPathS rcvPath = RF_RCV_PATH_HMM_HARM ; 

            HMM_TRACE_STR("---------------------------Measure Level Loop----------------------- " )
            HMM_TRACE("levelIndex+1",levelIndex+1)

            // Skip LevelNum setting if not selected
            const int levelNum = levelIndex + 1;
            const bool isSelectedLevel = (SelectedLevel == IntS(levelIndex + 1));
            if( SelectedLevel != 0 && !isSelectedLevel )
            {
                HMM_TRACE("Skipping levelNum ",IntS((int)levelNum))
                continue;
            }

            // Arrays to hold measurement data until the measurements are processed
            ArrayOfFloatM1D digRdgsArrayM1D(numFreqs);
            ArrayOfFloatM1D detRdgsArrayM1D(numFreqs);
            ArrayOfFloatM1D simsArrayM1D(numFreqs);
            ArrayOfFloatM1D srcSetLevelsArrayM1D(numFreqs);
            ArrayOfFloatM1D maxMsrLevelsArrayM1D(numFreqs);
            ArrayOfFloatM1D msrExpectLevelsArrayM1D(numFreqs);
            ArrayOfFloatM1D msrActualLevelsArrayM1D(numFreqs);
            ArrayOfFloatM1D freqArrayM1D(numFreqs);

            IntS plotIndex;
            //FloatM resBandM1D = 1.0e3;
            constexpr int freq1GHzIndex = 1;
            const double maxLockMsrLevel =  (maxScaMsrPathLevelsS2D[levelIndex][freq1GHzIndex]);
            const FloatM1D maxLockMsrLevelM1D(numMsrPorts, maxLockMsrLevel);
            const FloatM1D nomLOOffsetM1D(numMsrPorts, 1.101e6);
            const FloatM1D filterFreqM1D(numMsrPorts, 1.0e6);
            const FloatM1D diplexFreqM1D(numMsrPorts, 7.0e6);

            const double maxSourceLevel = MaxSourceLevel; // ??
            constexpr double nomdBThru = -40.0;
            int overrangeCount = 0;
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and make the measurements (process the measurements later)
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            for( unsigned int f = 0; f < numFreqs; f++ )
            {
                HMM_TRACE_STR("---------------------------Measure Frequency Loop----------------------- " )
                HMM_TRACE("f",f)

                // Determine the freqM1D
                const FloatS freqS = msrFreqsM1D[SITE_1][f];
                HMM_TRACE("freqS",freqS)

                const FloatM1D freqM1D(numMsrPorts, (double)freqS);  // each port is at the same frequency
                freqArrayM1D[f] = freqM1D;
                HMM_TRACE("freqArrayM1D[f]",freqArrayM1D[f])

                // Skip Frequency if not selected
                const bool isSelectedFreq = (SelectedFreq == freqS);
                if( SelectedFreq != 0.0 && !isSelectedFreq )
                {
                    HMM_TRACE("Skipping Frequency ",freqS)
                    continue;
                }
                // Skip Frequency if < 8.5 GHz
                if ( freqS < 8.5e9 ) continue;
                HMM_TRACE("freqM1D",freqM1D)

                // Determine Max Measure Input Levels 
                double maxMsrLevelS = 0.0;
                IF_TESTER maxMsrLevelS = RFDIAG.GetMeasureMaxLevel(rcvPath, freqS); //-40.0; //
                const FloatM1D maxMsrLevelM1D(numMsrPorts, maxMsrLevelS);
                HMM_TRACE("maxMsrLevelM1D",maxMsrLevelM1D)

                // Determine Expected Input Level 
                const double msrExpectLevel = maxMsrLevelS - msrLevelBelowMaxS;
                const FloatM1D msrExpectLevelsM1D(numMsrPorts, msrExpectLevel);
                HMM_TRACE("msrExpectLevelsM1D",msrExpectLevelsM1D)

                // Determine levels to set source 
                double srcSetLevel = msrExpectLevel - nomdBThru;
                if( srcSetLevel > maxSourceLevel ) srcSetLevel = maxSourceLevel;
                if( srcSetLevel < minSourceLevel ) srcSetLevel = minSourceLevel;
                const FloatM1D srcSetLevelM1D(numMsrPorts, srcSetLevel);
                HMM_TRACE("srcSetLevelM1D",srcSetLevelM1D)

                // Get autocal loadboard thru magnitude factors
                FloatM1D lb_s12MagM1D(numMsrPorts);
                lb_s12MagM1D = GetCalLbS12Mag( msrPorts, freqM1D); // TODO: HMM
                HMM_TRACE("lb_s12MagM1D",lb_s12MagM1D)

                // Determine Point measure levels
                FloatM1D msrActualLevelsM1D(numMsrPorts);                
                msrActualLevelsM1D = srcSetLevelM1D + lb_s12MagM1D;
                HMM_TRACE("msrActualLevelsM1D",msrActualLevelsM1D)

                // Put in Array
                srcSetLevelsArrayM1D[f] = srcSetLevelM1D;
                msrExpectLevelsArrayM1D[f] = msrExpectLevelsM1D;
                msrActualLevelsArrayM1D[f] = msrActualLevelsM1D;
                maxMsrLevelsArrayM1D[f] = maxMsrLevelM1D;

                // Set the LB Source
                HMM_TRACE_STR("RFDIAG.SetAutoCalLoadBoardExternalSource( srcSetLevelM1D, freqM1D );")
                IF_TESTER RFDIAG.SetAutoCalLoadBoardExternalSource( srcSetLevelM1D, freqM1D );

                if( EnableDig )
                {
                    //-------Measures with Digitizers -----------
                    HMM_TRACE_STR("RF.SelectSetup(\"SetupMsrDig\");") 
                    IF_TESTER RF.SelectSetup("SetupMsrDig");

                    // Use SetMeasureHarmonic

                    // Settings when using SetMeasureHarmonic
                    FloatM1D fundFreqM1D(numMsrPorts);
                    constexpr unsigned int measHarmNum = 3;
                    HMM_TRACE("measHarmNum",measHarmNum)

                    fundFreqM1D = double(freqS)/(double)measHarmNum;
                    HMM_TRACE("freqS",freqS)
                    HMM_TRACE("fundFreqM1D",fundFreqM1D)

                    const FloatM1D resBandM1D(numMsrPorts, 1.0e3); // 1ms
                    HMM_TRACE("resBandM1D",resBandM1D)
                    HMM_TRACE("nomLOOffsetM1D",nomLOOffsetM1D)
                    HMM_TRACE("msrActualLevelsM1D",msrActualLevelsM1D)

                    // averaging
                    unsigned int avgNum = 16; 
                    if (freqS*measHarmNum<=8.5e9)  //added by Wei
                    {
                        avgNum=512;     //added by Wei
                    }
                    else 
                    {
                        avgNum=16;
                    }
                    HMM_TRACE("avgNum",avgNum)

                    //msrActualLevelsM1D += FloatM1D(numMsrPorts, 0.5); // debug

                    // harmonic setup
                    HMM_TRACE_STR("RF.SetMeasureHarmonic(msrPorts, msrActualLevelsM1D, fundFreqM1D, measHarmNum, resBandM1D, avgNum);") 
                    IF_TESTER RF.SetMeasureHarmonic(msrPorts, msrActualLevelsM1D, fundFreqM1D, measHarmNum, resBandM1D, avgNum);

                    // performance setup
                    const RFPerformanceS performance = (Run_In_High_SNR_Mode == false) ? RF_PERFORMANCE_HIGH_LINEARITY : RF_PERFORMANCE_HIGH_SNR;
                    HMM_TRACE("performance",performance)

                    HMM_TRACE_STR("SetMeasureUser( msrPorts, RF_REFLECTED, msrActualLevelsM1D, fundFreqM1D, nomLOOffsetM1D, UTL_VOID, performance, RF_SYNC_MODE_SYNCHRONOUS, measHarmNum);") 
                    IF_TESTER RF.SetMeasureUser( msrPorts, RF_REFLECTED, msrActualLevelsM1D, fundFreqM1D, nomLOOffsetM1D, resBandM1D/*dummy arg*/, performance, RF_SYNC_MODE_SYNCHRONOUS, measHarmNum);

                    HMM_TRACE_STR("RF.Prepare();")
                    IF_TESTER RF.Prepare();

                    IF_TESTER TIME.Wait(0.2);

                    if( DRVTrace ) 
                        for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick ) 
                            RFDIAG.Dump(brick);

                     // check overrangeM1D
                     BoolM1D overrangeM1D;

                    HMM_TRACE_STR("RF.StartMeasure(msrPorts);")
                    IF_TESTER RF.StartMeasure(msrPorts);

                    FloatM1D digRdgsM1D(numMsrPorts);
                    FloatM1D simsM1D = msrActualLevelsM1D;

                    HMM_TRACE_STR("RF.ReadPower(msrPorts, digRdgsM1D, simsM1D);")
                    IF_TESTER RF.ReadPower(msrPorts, digRdgsM1D, simsM1D);
                    HMM_TRACE("digRdgsM1D",digRdgsM1D)

                    IF_TESTER digRdgsArrayM1D[f] = digRdgsM1D;
                    IF_SIM    digRdgsArrayM1D[f] = simsM1D;

                    HMM_TRACE_STR("End EnableDig")

                     // check overrangeM1D
                     //BoolM1D overrangeM1D;
                     IF_TESTER RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
                     if(overrangeM1D.AnyEqual(true))
                     {
                         int overRangeCount = 0;
                         for( int i = 0; i < overrangeM1D.GetSize(); ++i )
                         {
                             if(overrangeM1D[i] == true) ++overRangeCount;
                         }
                         cout << "WARNING : AFTER READ POWER: ReadDigitizerOverrangeFlag returned TRUE," + StringS(" Ports=" + msrPorts.GetText()) + StringS(" Freq= ") + freqS.GetText() + StringS(" LevelNum=") + IntS(levelNum).GetText() << StringS(", OverRangeCount=") << overRangeCount << endl;
                         StringS overRangeStr = "OVER RANGE: Ports=" + msrPorts.GetText() + " Freq= " + freqS.GetText() + " LevelNum=" + IntS(levelNum).GetText();
                         ReadTimeAndFreqDomainAndPlot( (ExpandedDatalog && overrangeCount<1), msrPorts, overRangeStr );

                         overrangeCount++;
                     }

                     // Read Time domain
                     FloatM2D dataM2D; // (numMsrPorts,numSamples, 0.0);
                     IF_TESTER RF.ReadTimeDomain(msrPorts, RF_DATA_RAW, dataM2D, UTL_VOID);
                     HMM_TRACE("Time Domain: dataM2D",  dataM2D)

                     // measure frequency domain
                     FloatM2D frequency_domain;
                     IF_TESTER RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);
                     HMM_TRACE("frequency_domain", frequency_domain)

                     

                }

                if( EnableDet )
                {
                    //-------Measures with Detector -----------
                    HMM_TRACE_STR("RF.SelectSetup(\"SetupMsrDet\");") 
                    IF_TESTER RF.SelectSetup("SetupMsrDet");

                    constexpr unsigned int avgNum =  16;
                    HMM_TRACE("avgNum",avgNum)

                    constexpr int  numReads = 1;
                    HMM_TRACE("numReads",numReads)

                    // Use SetMeasureHarmonic

                    // Settings when using SetMeasureHarmonic
                    FloatM1D fundFreqM1D(numMsrPorts);
                    constexpr unsigned int measHarmNum = 3;
                    HMM_TRACE("measHarmNum",measHarmNum)

                    fundFreqM1D = double(freqS)/(double)measHarmNum;
                    HMM_TRACE("freqS",freqS)
                    HMM_TRACE("fundFreqM1D",fundFreqM1D)

                    const FloatM1D resBandM1D(numMsrPorts, 1.0e3); // 1ms
                    HMM_TRACE("resBandM1D",resBandM1D)

                    HMM_TRACE_STR("RF.SetMeasureHarmonic(msrPorts, msrActualLevelsM1D, fundFreqM1D, measHarmNum, resBandM1D, avgNum);") 
                    IF_TESTER RF.SetMeasureHarmonic(msrPorts, msrActualLevelsM1D, fundFreqM1D, measHarmNum, resBandM1D, avgNum);

                    HMM_TRACE_STR("RF.Prepare();") 
                    IF_TESTER RF.Prepare();

                    IF_TESTER TIME.Wait(0.2);

                    if( DRVTrace ) 
                        for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick ) 
                            IF_TESTER RFDIAG.Dump(brick);

                    FloatM1D detRdgM1D(numMsrPorts, 0.0);
                    const FloatM1D simsM1D(numMsrPorts, 0.0);

                    // average detector readings
                    FloatM1D detPower(numMsrPorts, 0.0);
                    const FloatM1D sims1M1D = msrActualLevelsM1D;
                    HMM_TRACE("RF.StartMeasure(msrPorts);  RF.ReadPower(msrPorts,detRdgM1D,sims1M1D); times",numReads)
                    for( int a = 0; a < numReads; a++ )
                    {
                        HMM_TRACE_STR("RF.StartMeasure(msrPorts);") 
                        IF_TESTER RF.StartMeasure(msrPorts);

                        HMM_TRACE_STR("RF.ReadPower(msrPorts, detRdgM1D, sims1M1D);") 
                        IF_TESTER RF.ReadPower(msrPorts, detRdgM1D, sims1M1D);
                        IF_SIM detRdgM1D = sims1M1D;
                        HMM_TRACE("detector",a)
                        HMM_TRACE("detRdgM1D",detRdgM1D)

                        detPower += detRdgM1D;
                    }
                    detPower /= (double)numReads;
                    HMM_TRACE("detPower",detPower)

                    detRdgsArrayM1D[f] = detPower;

                    HMM_TRACE_STR("End EnableDet")

                } // end  if( EnableDet

                HMM_TRACE_STR("RF.SelectSetup(\"SetupMsrDig\");")
                IF_TESTER RF.SelectSetup("SetupMsrDig");

                // FactoryMode Plot of Time Domain data using the digitizers for single level/freq setting
                StringS condStr = "";
                HMM_TRACE_STR("StringS condPrefix =   StringS(\" msrActualLevelsM1D \") + FloatS(msrActualLevelsM1D[SITE_1][0]);")
                StringS condPrefix =   StringS(" msrActualLevelsM1D ") + FloatS(msrActualLevelsM1D[SITE_1][0]);

                HMM_TRACE_STR("GetDlogComment(condStr, condPrefix,  freqS, levelIndex + 1,  msrActualLevelsM1D[SITE_1][0]);");
                GetDlogComment(condStr, condPrefix,  freqS, levelIndex + 1,  msrActualLevelsM1D[SITE_1][0]);
                HMM_TRACE_STR("ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDig  && isSelectedLevel && isSelectedFreq, msrPorts, condStr);")
                ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDig  && isSelectedLevel && isSelectedFreq, msrPorts, condStr);

                HMM_TRACE_STR("Next Frequency ")
				cout << ".";

            } // for( f
			cout << endl;

            if( useDebugFreq ) 
            { 
                HMM_TRACE("SelectedLevel", SelectedLevel) 
                HMM_TRACE("levelIndex+1", levelIndex+1)
                HMM_TRACE("SelectedFreq", SelectedFreq)
                HMM_TRACE("DebugFreq", DebugFreq)
                HMM_TRACE("numFreqs", numFreqs)
            }

            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and process digitizer measurements
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            HMM_TRACE("__LINE__",__LINE__)
            for( unsigned int f = 0; f < numFreqs && EnableDig; f++ )
            {
                HMM_TRACE_STR("---------------------------Process Dig Frequency Loop----------------------- " )
                HMM_TRACE("f",f)

                // Get readings from frequency loop arrays
                FloatM1D freqM1D(numMsrPorts);
                         freqM1D = freqArrayM1D[f]; // Hz
                const double freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports

                // Skip Frequency if not selected
                const bool isSelectedFreq = (SelectedFreq == freqS);
                if( SelectedFreq != 0 && !isSelectedFreq )
                {
                    HMM_TRACE("Skipping Frequency: Processing Digitizer ",freqS)                   
                    continue;
                }
                // Skip Frequency if < 8.5 GHz
                if ( freqS < 8.5e9 ) continue;

                // Get the measurement data from the arrays for each frequency
                FloatM1D srcSetLevelM1D(numMsrPorts);
                         srcSetLevelM1D = srcSetLevelsArrayM1D[f];//dBm
                FloatM1D maxMsrLevelM1D(numMsrPorts);
                         maxMsrLevelM1D = maxMsrLevelsArrayM1D[f]; //dBm
                FloatM1D msrActualLevelsM1D(numMsrPorts);
                         msrActualLevelsM1D = msrActualLevelsArrayM1D[f]; //dBm
                FloatM1D msrExpectLevelsM1D(numMsrPorts);
                         msrExpectLevelsM1D = msrExpectLevelsArrayM1D[f]; //dBm
                FloatM1D digRdgsM1D(numMsrPorts);
                         digRdgsM1D = digRdgsArrayM1D[f];
                HMM_TRACE("srcSetLevelM1D",srcSetLevelM1D)
                HMM_TRACE("maxMsrLevelM1D",maxMsrLevelM1D)
                HMM_TRACE("msrActualLevelsM1D",msrActualLevelsM1D)
                HMM_TRACE("digRdgsM1D",digRdgsM1D)

                // Calculate Digitizer Gain Error
                FloatM1D digGainErrorsM1D(numMsrPorts);
                         digGainErrorsM1D = digRdgsM1D - msrActualLevelsM1D; //dB
                HMM_TRACE("digGainErrorsM1D",digGainErrorsM1D)

                //Get the Digitzer Error limits
                const double freq = freqS;
                const double msrLvl = msrActualLevelsM1D[SITE_1][0];
                const FloatS ScaMsrTol = HMMMeasureVerifyGetTolerance(freq, msrLvl);
                HMM_TRACE("ScaMsrTol",ScaMsrTol)

                FloatS dlogTargetS = 0.0;
                FloatS dlogLoLimS  = -ScaMsrTol;
                FloatS dlogHiLimS  = +ScaMsrTol;
                HMM_TRACE("dlogLoLimS",dlogLoLimS)
                HMM_TRACE("dlogHiLimS",dlogHiLimS)

                HMM_TRACE("__LINE__",__LINE__)
                HMM_TRACE("numMsrPorts",numMsrPorts)
                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Loop through the Ports and Datalog the Digitizer Error
                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                StringS dlogComment = "";
                for( unsigned int pinIndex = 0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    HMM_TRACE_STR("---------------------------Process Dlog Ports Loop----------------------- " )
                    HMM_TRACE("pinIndex",pinIndex)

                    // datalog digitizer on each port
                    const PinM dlogPort = msrPorts[pinIndex];
                    HMM_TRACE("dlogPort",dlogPort)

                    int dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 1;
                    HMM_TRACE("dlogPortNum",dlogPortNum)

                    unsigned int mHzindex = (unsigned int)((freqS-8.0e9) / 1.0e6); if( mHzindex > 10000 ) mHzindex = 10000;
                    HMM_TRACE("mHzindex",mHzindex)
                    HMM_TRACE("freqS",freqS)

                    dlogTestID = GetDlogTestID(0, 0, 0, levelIndex, 0, 0, 0, 0, mHzindex);
                    HMM_TRACE("dlogTestID",dlogTestID)

                    double dlogValue = digGainErrorsM1D[SITE_1][pinIndex];
                    const FloatS dlogValueS = dlogValue;
                    HMM_TRACE("dlogValueS",dlogValueS)

                    const FloatS srcSetLevel = srcSetLevelM1D[SITE_1][pinIndex];
                    const FloatS actualMsrlevel = msrActualLevelsM1D[SITE_1][pinIndex];
                    const FloatS maxInLevel = maxMsrLevelM1D[SITE_1][pinIndex];
                    const FloatS digReading = digRdgsM1D[SITE_1][pinIndex];

                    GetDlogComment(dlogComment, "VrfHMM DigGainError",   freqS, levelIndex+1, msrExpectLevelsM1D[SITE_1][0] );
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
                    if( ExpandedDatalog == true )
                    {
                        StringS dlogMessage =       
                             StringS("                                      Actual Source Level     = ") + srcSetLevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Loadboard Attenuation   = ") + (srcSetLevel - actualMsrlevel).GetText() + StringS(" dB\n")
                           + StringS("                                      Actual Input Level      = ") + actualMsrlevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Digitizer Reading       = ") + digReading.GetText() + StringS(" dBm\n");

                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    // Collect the digitizer plot data
                    plotIndex = 0;
                    if( IS_SIM ) { dlogValue = (double)pinIndex * 0.10; }


                    HMM_TRACE("__LINE__",__LINE__)
                    if( useDebugFreq == false )
                    {
                        HMM_TRACE("plotIndex",plotIndex)
                        HMM_TRACE("dlogPortNum",dlogPortNum)
                        HMM_TRACE("mHzindex",mHzindex)
                        HMM_TRACE("plotArrayWidth",plotArrayWidth)

                        // The array has 10000 possible mHzindexes so there will be a place for each possible frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][0][mHzindex] = double(freqS);                         // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex] = dlogValue;                   // y-axis dig power error
                        ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                    }
                    else
                    {
                        // For debug, all of the measurements were made at the same frequency (DebugFreq)
                        ArrayOfDigGainPathPlotArrays[plotIndex][0][f] = double(f + 1);                         // x-axis frequency number
                        ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][f] = dlogValue;                   // y-axis dig power error
                        ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 2][f] = double(dlogLoLimS);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][plotArrayWidth - 1][f] = double(dlogHiLimS);  // x-axis frequency
                    }

                    HMM_TRACE_STR( "Next Frequency")

                } // for( unsigned int pinIndex=0

                // Check for reset until generic datalogger or system throws an exception
                if( tr_sp->reset_flag != EVs_RUN_MODE ) 
                    throw std::exception();

                 HMM_TRACE_STR( "Next pinIndex")

            } // for( f  process digitizer gain
 
            HMM_TRACE("__LINE__",__LINE__)
            HMM_TRACE("numFreqs",numFreqs)
            HMM_TRACE("EnableDet",EnableDet)
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and process detector measurements
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            for( unsigned int f = 0; (f < numFreqs && EnableDet) ; f++ )
            {
                HMM_TRACE_STR("---------------------------Process Det Frequency Loop----------------------- " )
                HMM_TRACE("f",f)

                // Get readings from frequency loop arrays
                FloatM1D freqM1D(numMsrPorts);
                         freqM1D = freqArrayM1D[f]; // Hz
                const FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports

                // Skip Frequency if not selected
                const bool isSelectedFreq = (SelectedFreq == freqS);
                if( SelectedFreq != 0 && !isSelectedFreq )
                {
                    HMM_TRACE("Skipping Frequency: Processing Detector ",freqS)
                    continue;
                }

                // Get the measurement data from the arrays for each frequency
                FloatM1D srcSetLevelM1D(numMsrPorts);
                         srcSetLevelM1D = srcSetLevelsArrayM1D[f]; //dBm
                FloatM1D maxMsrLevelM1D(numMsrPorts);
                         maxMsrLevelM1D = maxMsrLevelsArrayM1D[f]; //dBm
                FloatM1D msrActualLevelsM1D(numMsrPorts);
                         msrActualLevelsM1D = msrActualLevelsArrayM1D[f]; //dBm
                FloatM1D msrExpectLevelsM1D(numMsrPorts);
                         msrExpectLevelsM1D = msrExpectLevelsArrayM1D[f]; //dBm
                FloatM1D detRdgsM1D(numMsrPorts);
                         detRdgsM1D = detRdgsArrayM1D[f];
                HMM_TRACE("srcSetLevelM1D",srcSetLevelM1D)
                HMM_TRACE("maxMsrLevelM1D",maxMsrLevelM1D)
                HMM_TRACE("msrActualLevelsM1D",msrActualLevelsM1D)
                HMM_TRACE("detRdgsM1D",detRdgsM1D)

                // Calculate Digitizer Gain Error
                FloatM1D detGainErrorsM1D(numMsrPorts);
                         detGainErrorsM1D = detRdgsM1D - msrActualLevelsM1D; //dB
                HMM_TRACE("detGainErrorsM1D",detGainErrorsM1D)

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
                    // datalog detector on each port
                    const PinM dlogPort = msrPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                    dlogPortNum = dlogPortNum - 8; //hmm port num
                    unsigned int mHzindex = (unsigned int)((freqS-8.0e9) / 1.0e6); if( mHzindex > 10000 ) mHzindex = 10000;
                    dlogTestID = GetDlogTestID(0, 0, 1, levelIndex, 0, 0, 0, 0, mHzindex);
                    double dlogValue = detGainErrorsM1D[SITE_1][pinIndex];
                    FloatS dlogValueS = dlogValue;
                    const FloatS srcSetLevel = srcSetLevelM1D[SITE_1][pinIndex];
                    const FloatS actualMsrlevel = msrActualLevelsM1D[SITE_1][pinIndex];
                    const FloatS maxInLevel = maxMsrLevelM1D[SITE_1][pinIndex];
                    const FloatS detReading = detRdgsM1D[SITE_1][pinIndex];
                    const UnsignedS pathN = 0;

                    GetDlogComment(dlogComment, "VrfHMM RF DetGainError", freqS, levelIndex+1, srcSetLevel );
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
                    if( ExpandedDatalog == true )
                    {
                        StringS dlogMessage =         
                             StringS("                                      Actual Source Level     = ") + srcSetLevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Loadboard Attenuation   = ") + (srcSetLevel - actualMsrlevel).GetText() + StringS(" dB\n")
                           + StringS("                                      Actual Input  Level     = ") + actualMsrlevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                           + StringS("                                      Detector Reading        = ") + detReading.GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    // Collect the detector plot data
                    plotIndex = 0;
                    if( IS_SIM ) { dlogValue = (double)pinIndex * 1.0; }

                    if( useDebugFreq == false )
                    {
                        // The array has 10000 possible mHzindexes so there will be a place for each possible frequency
                        ArrayOfDetGainPathPlotArrays[plotIndex][0][mHzindex] = double(freqS);  // x-axis frequency
                        ArrayOfDetGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex] = dlogValue;          // y-axis det power error
                        ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                        ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                    }
                    else
                    {
                        // For debug, all of the measurements were made at the same frequency (DebugFreq)
                        ArrayOfDetGainPathPlotArrays[plotIndex][0][f] = double(f + 1);       // x-axis frequency number
                        ArrayOfDetGainPathPlotArrays[plotIndex][dlogPortNum][f] = dlogValue;         // y-axis det power error
                        ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 2][f] = double(dlogLoLimS);  // x-axis frequency
                        ArrayOfDetGainPathPlotArrays[plotIndex][plotArrayWidth - 1][f] = double(dlogHiLimS);  // x-axis frequency
                    }

                    if( DCVTrace ) cout << "Next Frequency " << endl;

                } // for( unsigned int pinIndex=0

                // Check for reset until generic datalogger or system throws an exception
                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

            } // for( f  process detector gain

            pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer after each series of freqM1D

        } // for( levelIndex

        HMM_TRACE_STR( "Next Ports" )

        IF_TESTER RFDIAG.SetAutoCalLoadBoardExternalSource( IS_SIM ? 0.0 : -20.0, 50.0e6 );

    } // for( RFCalPortFreqList


    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Plot
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    HMM_TRACE_STR( "----------------------------------PlotLevelIndex Loop -------------------------------")
    constexpr int levelNum = 1;
    HMM_TRACE("levelNum",levelNum)

    if( SelectedLevel == levelNum )
    {
        constexpr int levelIndex =  0;
        constexpr int freq1GHzIndex = 1;
        const FloatS actualDBLevel(scalarMsrLevelsS2D[levelIndex][freq1GHzIndex]);
    
        // Plot Digitizer Gain Errors
        StringS plotFileName = "";
        plotFileName = StringS("VrfHMMDigRFError") +  StringS("_lvl") + levelNum + StringS("_") + actualDBLevel.GetText() + StringS("dB");
    
        PlotFloatS2DArray(ArrayOfDigGainPathPlotArrays[0], plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                      plotFileName,                                                                     // plotFileName,
                      GetExternalName() + plotFileName,                                                 // plotTitle,
                      StringS("RF Frequency(Hz)"),                                                      // XLabel,
                      StringS("Errors(dB)"),                                                            // YLabel,
                      StringS(SysIdStr),                                                                // Series Description
                      StringS("HMM_"),                                                                  // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotDig);                                                // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                        
        if( useDebugFreq == true && EnablePlotDig == true ) StatisticsOfFloatS2DArray(ArrayOfDigGainPathPlotArrays[0], plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    
        // Plot Digitizer Gain Errors
        plotFileName = "";
        plotFileName = StringS("VrfScaDetRFError_") +  StringS("_lvl") + levelNum + StringS("_") + actualDBLevel.GetText() + StringS("dB");
     
        PlotFloatS2DArray(ArrayOfDetGainPathPlotArrays[0], plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                      plotFileName,                                                                     // plotFileName,
                      GetExternalName() + plotFileName,                                                 // plotTitle,
                      StringS("RF Frequency(Hz)"),                                                      // XLabel,
                      StringS("Errors(dB)"),                                                            // YLabel,
                      StringS(SysIdStr),                                                                // Series Description
                      StringS("HMM_"),                                                                  // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotDet);                                                // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                        
        if( useDebugFreq == true && EnablePlotDet == true ) StatisticsOfFloatS2DArray(ArrayOfDetGainPathPlotArrays[0], plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
    }

    //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
    const IntS testID (dlogTestID+10);
    dlogHmmSlot( TaskPass, testID);

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfHarmRF::TaskCleanup(bool is_reset)
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset", is_reset)

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMVrfHarmRF::UpdateCharParams()
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}

void HMMVrfHarmRF::GetDlogComment( UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
                                   const UTL::StringS &description,    // Describe the test
                                   const UTL::FloatS &freq,            // frequency Hz
                                   const UTL::IntS &levelNum,          // level number
                                   const UTL::FloatS &msrlevel         // msrlevel in dBm
                                 )
{
    HMM_TRACE_BEGIN("GetDlogComment")

    const FloatS freqMhz = freq/1.0e6;
    dlogComment  =  description 
                    + StringS(" lvl") + levelNum.GetText() 
                    + StringS(" ") + msrlevel.GetText() + StringS("dBm")
                    + StringS(" ") + freqMhz.GetText() + StringS("MHz");

    HMM_TRACE_END("GetDlogComment")
} // GetDlogComment()





UDSTASK_CLASS(HMMVrfHarmRF)
