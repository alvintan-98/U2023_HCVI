// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarSource.cpp
// Description: RAVEN DCV source file
//              RavenEA with Source path nominal gain changes in GetSrcPathNomGain()

#include <math.h>
#include "RAVENCalScalarSource.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]
#include <map>

//Debug syntax examples
//RFDIAG.SetDebug(RF_DEBUG_INFO);
//RFDIAG.SetDebug(RF_DEBUG_OFF);
//RFDIAG.Dump(1); // brick
//RFDIAG.DumpMux(1, 1);
//RFDIAG.DumpMux(1, 2);
//RFDIAG.DumpPort(1, 1);
//RFDIAG.DumpPort(1, 2);
//RFDIAG.DumpPort(1, 3);
//RFDIAG.DumpPort(1, 4);

using namespace DCV;

static int gPlotArrayWidth = 19;         // 0=Xaxis, 1..16=Ports, 17=LoLimit, 18=HiLimits
static int gPlotArrayLength = 4501;     // (15.0-10.5)GHz/1MHz = 4500, 0=0..<1MHz, 1=10.501GHz etc, 4500=15.0GHz
static double gPlotArrayEmptyVal = 0.1;
// static int gNumPlotArrays = 7;
static FloatS2D PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static StringS1D PlotStringArray(gPlotArrayWidth, "");


const bool PrintResolveErrorMessages = true;

RAVENCalScalarSource::RAVENCalScalarSource()
{

}

void RAVENCalScalarSource::InitParams() {              // Used to initialize Task data
                                                       // characterization parameters added here.
    RAVEN_TRACE("RAVENCalScalarSource::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    //AddCharParameter("SelectedLevel", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("SelectedLevel", "Num = Cal LevelNum 1=-5dBm 2=0dBm 3=3dBm 4=6dBm 5=8dBm", IntS(4));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0.0));
    AddCharParameter("NumDebugFreqs", "Splits Range 10.5GHz to 15.0GHz by Selected Num, -1=5 diag freqs, -2=21 freqs.", IntS(0));
    AddCharParameter("OverrideCalMode", "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0));
    AddCharParameter("AdjacentPortsActive", "true = Adjacent Ports Active", BoolS(false));

    RAVEN_TRACE("RAVENCalScalarSource::InitParams", "EXIT")
}

void RAVENCalScalarSource::TaskSetup() 
{                                                                     
    RAVEN_TRACE("RAVENCalScalarSource::TaskSetup", "ENTER")

    // Populate Characterization Parameters from the UI

    GetCharParameter ("SelectedPort", SelectedPort);
    GetTaskParameter("SelectedPort", SelectedPort, SelectedPort);  // override if in xml file
    if( SelectedPort<0 || SelectedPort>16 ) SelectedPort = 0;
    if( RavenTrace || SelectedPort!=0) cout << "SelectedPort = " << SelectedPort <<  endl;
    RAVEN_TRACE("SelectedPort",  SelectedPort)

    GetCharParameter ("SelectedLevel", SelectedLevel);
    GetTaskParameter("SelectedLevel", SelectedLevel, SelectedLevel);  // override if in xml file
    if( SelectedLevel<0 || SelectedLevel>6 ) SelectedLevel = 0;
    if( RavenTrace || SelectedLevel!=0) cout << "SelectedLevel = " << SelectedLevel <<  endl;
    RAVEN_TRACE("SelectedLevel",  SelectedLevel)

    GetCharParameter ("LevelBelowNomCal", LevelBelowNomCal);
    GetTaskParameter("LevelBelowNomCal", LevelBelowNomCal, LevelBelowNomCal);  // override if in xml file
    if( LevelBelowNomCal!=0.0  && LevelBelowNomCal!=1.0 ) cout << "LevelBelowNomCal = " << LevelBelowNomCal <<  endl;
    RAVEN_TRACE("LevelBelowNomCal",  LevelBelowNomCal)

    GetCharParameter("EnablePlot", EnablePlot);
    GetTaskParameter("EnablePlot", EnablePlot, EnablePlot);  // override if in xml file
    if(EnablePlot==true)
    {
        cout << "EnablePlot = " << EnablePlot << endl;
    }
    RAVEN_TRACE("EnablePlot",  EnablePlot)

    GetCharParameter ("DebugFreq", DebugFreq);
    GetTaskParameter("DebugFreq", DebugFreq, DebugFreq);  // override if in xml file
    if( RavenTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

    GetCharParameter("NumDebugFreqs", NumDebugFreqs);
    GetTaskParameter("NumDebugFreqs", NumDebugFreqs, NumDebugFreqs);  // override if in xml file
    if( RavenTrace || NumDebugFreqs!=0) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;
    RAVEN_TRACE("NumDebugFreqs",  NumDebugFreqs)

    GetCharParameter("OverrideCalMode", OverrideCalMode);
    GetTaskParameter("OverrideCalMode", OverrideCalMode, OverrideCalMode);  // override if in xml file
    if(OverrideCalMode < 0 || OverrideCalMode > 2) OverrideCalMode = 0;
    RAVEN_TRACE("OverrideCalMode",  OverrideCalMode)

    GetCharParameter("AdjacentPortsActive", AdjacentPortsActive);
    GetTaskParameter("AdjacentPortsActive", AdjacentPortsActive, AdjacentPortsActive);  // override if in xml file
    if(AdjacentPortsActive == false) cout << "AdjacentPortsActive = " << AdjacentPortsActive << endl;
    RAVEN_TRACE("AdjacentPortsActive",  AdjacentPortsActive)



    
    // Override TaskIsInCalMode
    TaskIsInCalMode = true;
    if(OverrideCalMode == 1) // Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode
    {
        TaskIsInCalMode = true;
    }
    else if(OverrideCalMode == 2)
    {
        TaskIsInCalMode = false;
    }

    // Clear the plot array
    for( int iw=0; iw<gPlotArrayWidth; iw++)
    {
        for( int il=0; il<gPlotArrayLength; il++)
        {
            PlotArray[iw][il] = gPlotArrayEmptyVal;
        }
    }

    RAVEN_TRACE("TaskIsInCalMode",  TaskIsInCalMode)
    RAVEN_TRACE("TaskPass",  TaskPass)

    RAVEN_TRACE("RAVENCalScalarSource::TaskSetup", "EXIT")
}

void RAVENCalScalarSource::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalScalarSource::DCVTaskExecute",  "ENTER") 

    // fail if the AutoLoadBoard fails it's Open API in Setup
    //if(TaskSetupPassed == false) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Use TaskIncomplete to assure that an error doesn't cause the task to bail
    TaskIncomplete = true;  // reset to false at the end of the task, if the task runs all the way through

    // Turn off the 6-8 GHz source in the RAVENAutoLoadBoard 
    //if(!using_sim) RF.SetAutoCalLoadBoardExternalSourceOff();

    // Use no cal factors during Stage 0 characterization
    //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    // Set the RAVEN drivers to use Nominal Calfactors for all Measurements 
    RAVEN_TRACE("TaskIsInCalMode",  TaskIsInCalMode)
    if(TaskIsInCalMode) 
    {
        RAVEN_TRACE("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);",  "CALL")
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    }
    else
    {
        RAVEN_TRACE("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);",  "CALL")
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    }


    if(TaskIsInCalMode)
    {
        pDatalogger->DLogTestTitle("RAVENCalScalarSource");
    }
    else
    {
        pDatalogger->DLogTestTitle("RAVENVrfScalarSource");
    }
    pDatalogger->DLogTestMessage(1, "Non-DDC"); 

    ScalarSourceCal();

    TaskIncomplete = false;  // reset to false at the end of the task, when the task runs all the way through
    RAVEN_TRACE("TaskIncomplete",  TaskIncomplete)
    RAVEN_TRACE("TaskPass",  TaskPass)
    RAVEN_TRACE("CalPass",  CalPass)

    RAVEN_TRACE("RAVENCalScalarSource::DCVTaskExecute",  "EXIT")

    return;
}


void RAVENCalScalarSource::ScalarSourceCal()
{
    RAVEN_TRACE("RAVENCalScalarSource::ScalarSourceCal",  "ENTER")

    RFSetupModeS RFSetup;
    StringS commentString;
    int pinIndex;
    PinML srcPorts;
    IntS numPorts;
    int freqIndex;
    double freq;
    int testID = 1000;
    double pathNomGain;
    RFCalPortFreqList* pCalList;
    StringS PlotFileName;
    StringS PlotTitle;
    StringS YLabel;
    double SaveStartTime = 0.0, SaveStopTime = 0.0, SaveDeltaTime = 0.0;
    const int numLevels = 5;
    double levelsOut[numLevels] = { -35.0, -20.0, -10.0, 5.0, 7.0}; // { 0.0, 4.0, 7.0, 10.0, 13.0};

    // Adjust levelsOut based on LevelBelowNomCal
    for( int i=0; i<numLevels; i++)
    {
        levelsOut[i] -= LevelBelowNomCal; // For Verify task LevelBelowNomCal defaults to 1dB
        RAVEN_TRACE("levelsOut[i]",  levelsOut[i])
    }

    RFSetup = RF_SOURCE_CW;
    StringS SetupModeString = "CW   ";
    RAVEN_TRACE("SetupModeString",  SetupModeString)

    //-----------------
    // GET PORT LIST
    //-----------------

    RAVEN_TRACE("pCalList = *pRAVENCalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY);",  "CALL")
    pCalList = pRAVENCalObj->GetPortList(RFSetup, RF_AUTOCAL_POWER_SENSOR, FREQUENCIES_ONLY);
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("CalScalarSource Cal Port List Has No Ports");

    //-----------------
    // LOOP PORTLIST
    //-----------------

    bool useDebugFreq = ( DebugFreq>=RAVENBase::minFrequency && DebugFreq<= RAVENBase::maxFrequency);
    RAVEN_TRACE("useDebugFreq",  useDebugFreq)

    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
         calListIter != pCalList->end(); 
         ++calListIter )
    {
        TestFreqPortStructure calStruct = ( *calListIter );

        RAVEN_TRACE("NumDebugFreqs",  NumDebugFreqs)
        if(NumDebugFreqs > 2) // 10.5 to 15.0GHz in NumDebugFreqs per step
        {
            calStruct.FrequencyList.Resize(NumDebugFreqs + 1);
            double freqStep = (RAVENBase::maxFrequency - RAVENBase::minFrequency) / (NumDebugFreqs-1);
            RAVEN_TRACE("freqStep",  freqStep)

            for( int fIndex = 0; fIndex < NumDebugFreqs; fIndex++ ) // create NumDebugFreqs frequencies between 10.5 and 15.0GHz
            {
                RAVEN_TRACE("fIndex   ",  fIndex)
                double debugFreq = RAVENBase::minFrequency + freqStep * (double)fIndex;
                if(useDebugFreq) 
                {
                    debugFreq = DebugFreq; // over-ride using the DebugFreq CharParam
                }
                RAVEN_TRACE("debugFreq",  debugFreq)

                calStruct.FrequencyList[SITE_1][fIndex] = MATH.Round((debugFreq) / 1000000.0) * 1000000.0;
                RAVEN_TRACE("calStruct.FrequencyList[SITE_1][fIndex]",  calStruct.FrequencyList[SITE_1][fIndex])

            }
        }
        else if(NumDebugFreqs == -1)
        {
            calStruct.FrequencyList.Resize(6);
            calStruct.FrequencyList[SITE_1][0] = 10.50e9;
            calStruct.FrequencyList[SITE_1][1] = 11.50e9;
            calStruct.FrequencyList[SITE_1][2] = 12.50e9;
            calStruct.FrequencyList[SITE_1][3] = 13.50e9;
            calStruct.FrequencyList[SITE_1][4] = 14.50e9;
            calStruct.FrequencyList[SITE_1][5] = 15.00e9;
        }
        else if(NumDebugFreqs == -2)
        {
            calStruct.FrequencyList.Resize(22);
            calStruct.FrequencyList[SITE_1][0] = 10.5e9;
            calStruct.FrequencyList[SITE_1][1] = 10.8e9;
            calStruct.FrequencyList[SITE_1][2] = 11.0e9;
            calStruct.FrequencyList[SITE_1][3] = 11.2e9;
            calStruct.FrequencyList[SITE_1][4] = 11.4e9;
            calStruct.FrequencyList[SITE_1][5] = 11.60e9;
            calStruct.FrequencyList[SITE_1][6] = 11.8e9;
            calStruct.FrequencyList[SITE_1][7] = 12.0e9;
            calStruct.FrequencyList[SITE_1][8] = 12.2e9;
            calStruct.FrequencyList[SITE_1][9] = 12.4e9;
            calStruct.FrequencyList[SITE_1][10] = 12.6e9;
            calStruct.FrequencyList[SITE_1][11] = 12.8e9;
            calStruct.FrequencyList[SITE_1][12] = 13.0e9;
            calStruct.FrequencyList[SITE_1][13] = 13.2e9;
            calStruct.FrequencyList[SITE_1][14] = 13.4e9;
            calStruct.FrequencyList[SITE_1][15] = 13.6e9;
            calStruct.FrequencyList[SITE_1][16] = 13.8e9;
            calStruct.FrequencyList[SITE_1][17] = 14.0e9;
            calStruct.FrequencyList[SITE_1][18] = 14.2e9;
            calStruct.FrequencyList[SITE_1][19] = 14.6e9;
            calStruct.FrequencyList[SITE_1][20] = 14.8e9;
            calStruct.FrequencyList[SITE_1][21] = 15.0e9;
        }

        srcPorts = calStruct.Ports;
        RAVEN_TRACE("srcPorts",  srcPorts)

        numPorts = srcPorts.GetNumPins();
        RAVEN_TRACE("numPorts",  numPorts)

        PinM srcPort1 = srcPorts[0];
        PinM srcPort2 = srcPorts[0];
        if(numPorts>1) srcPort2 = srcPorts[1];
        IntS Port1NumI=IntS(GetChanFromPinM(srcPort1));
        IntS Port2NumI=IntS(GetChanFromPinM(srcPort2));
        bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(srcPort1)) || SelectedPort==IntS(GetChanFromPinM(srcPort2)) );
        RAVEN_TRACE("isSelectedPort",  isSelectedPort)
		if( SelectedPort!=0  && !isSelectedPort  )
        {
             cout << "Skipping Ports " << srcPorts << endl;
             continue;
        }

        // Adjacent Ports
        PinML AdjPorts = calStruct.AdjacentPorts;
        RAVEN_TRACE("AdjPorts",  AdjPorts)

        FloatM1D measLevelM1D(numPorts);

        m_GeneratorOption = (UnsignedS)1; // Only for RF_SOURCE_CW, the generator-under-cal is selected by GeneratorOption
        RAVEN_TRACE("m_GeneratorOption",  m_GeneratorOption)

        if(AdjacentPortsActive)
        {
            RAVEN_TRACE("RFDIAG.DefineSetup(\"Setup\", srcPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption);",  "CALL")
            RFDIAG.DefineSetup("Setup", srcPorts+AdjPorts, RFSetup, RF_GEN_SPLIT, m_GeneratorOption);  // The driver ignores m_GeneratorOption in the split case
        }
        else
        {
            RAVEN_TRACE("RFDIAG.DefineSetup(\"Setup\", srcPorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);",  "CALL")
            RFDIAG.DefineSetup("Setup", srcPorts, RFSetup, RF_GEN_PER_PORT, m_GeneratorOption);  // The driver ignores m_GeneratorOption in the split case
        }

        RFDIAG.ResolveSetup("Setup");
		if( RFDIAG.GetSetupResolved()==false && !using_sim )
			throw TaskIncompleteException( "Cal Scalar Source Setup is invalid" );

        RAVEN_TRACE("RFDIAG.ConnectAutoCalLoadBoard(srcPorts, RF_AUTOCAL_POWER_SENSOR);",  "CALL")
        if(!using_sim) RFDIAG.ConnectAutoCalLoadBoard(srcPorts, RF_AUTOCAL_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);


        //-----------------
        // LOOP Level
        //-----------------
        bool isAfterTheFirstTime =  false;         
       
        int numFreqs = calStruct.FrequencyList.GetSize();
                    
        for( int levelIndex=0; levelIndex<numLevels; levelIndex++)
        {
            // announce the begining of cal on the first time through
           // if( levelIndex==0) cout << "Determining Nominal Gain for Level 1 " << flush;

            int levelNum = levelIndex+1;
            bool isSelectedLevel = (SelectedLevel==levelIndex+1);
            RAVEN_TRACE("levelIndex",  levelIndex)
            RAVEN_TRACE("levelNum",  levelNum)
            RAVEN_TRACE("isSelectedLevel",  isSelectedLevel)

            // for Cal do only the selected level
            if(TaskIsInCalMode)
            { // Cal
                if(!isSelectedLevel)
                {
                    continue;
                }
            }
            else
            { // Verify
                if( SelectedLevel!=0  && !isSelectedLevel ) 
                 {
                      cout << "Skipping Level " << levelIndex+1 << endl;
                      continue;
                 }
            }
          
            //-----------------
            // LOOP FREQUENCIES
            //-----------------

            for( freqIndex = 0; freqIndex < numFreqs; freqIndex++ )
            {
                FloatM freqM = calStruct.FrequencyList[freqIndex];
                RAVEN_TRACE("freqM",  freqM)

                FloatM1D freqM1D(numPorts, freqM);
                RAVEN_TRACE("freqM1D",  freqM1D)

                FloatS freqS = freqM[SITE_1];
                RAVEN_TRACE("freqS",  freqS)

                freq = freqS;
                RAVEN_TRACE("freq",  freq)

                if(freq < RAVENBase::minFrequency || freq > RAVENBase::maxFrequency)
                {
                    cout << "Skipping freq " << freq << "Hz Out of range!" << endl;
                    continue;
                }

                int freqMHzNum = static_cast<unsigned int>(static_cast<int>(freq / 1.0e6));
                RAVEN_TRACE("freqMHzNum",  freqMHzNum)

                double levelOut = levelsOut[levelIndex];
                RAVEN_TRACE("levelOut",  levelOut)

                double nomSrcPathGain = GetSrcPathNomGain( freq);
                RAVEN_TRACE("nomSrcPathGain",  nomSrcPathGain)
                FloatS nomSrcPathGainS = nomSrcPathGain;
                RAVEN_TRACE("nomSrcPathGainS",  nomSrcPathGainS)


                // determine the generator levels
                nomSrcPathGainS = nomSrcPathGain = 0.0;
                RAVEN_TRACE("nomSrcPathGain",  nomSrcPathGain)
                RAVEN_TRACE("nomSrcPathGainS",  nomSrcPathGainS)

                double levelIn = levelOut - nomSrcPathGain;
                RAVEN_TRACE("levelIn",  levelIn)

                double genLevel = TaskIsInCalMode ? levelIn : levelOut; // In Vrf Mode level the generator level is the same as the output level
                FloatS genLevelS = genLevel;
                FloatM genLevelM = genLevel;
                FloatM1D genLevelM1D(numPorts, genLevelM);
                RAVEN_TRACE("genLevelM1D",  genLevelM1D)


                double nomSrcOutPwr = levelOut;
                RAVEN_TRACE("nomSrcOutPwr",  nomSrcOutPwr)

                FloatS nomSrcOutPwrS = nomSrcOutPwr;
                RAVEN_TRACE("nomSrcOutPwrS",  nomSrcOutPwrS)

                FloatM1D nomSrcOutPwrM1D(numPorts, nomSrcOutPwr);
                RAVEN_TRACE("nomSrcOutPwrM1D",  nomSrcOutPwrM1D)

    //RFDIAG.SetDebug(RF_DEBUG_INFO);

                RFSrcPathS rfPathS = RF_SRC_PATH_1;
                RAVEN_TRACE("rfPathS",  rfPathS)

                //-----------------
                // SET SOURCE
                //-----------------

                if( TaskIsInCalMode && genLevelM[SITE_1]>+20.0)
                {   
                    //cout << "ERROR: Generator Level " << genLevelM[SITE_1] << " Attempt to Exceed Max +20.0dBM" << endl;
                    throw TaskIncompleteException( "Cal Scalar Source Generator Level Attempt to Exceed Max +20.0dBM" );
                    genLevelM = +20.0;
                }

                PinML srcPlusAdjPorts = srcPorts;
                if(AdjacentPortsActive)
                {
                    srcPlusAdjPorts += AdjPorts;
                }

                if(ExpandedDatalog)
                    cout << "genLevelM = " << genLevelM << endl;

                RAVEN_TRACE("genLevelM",  genLevelM)
                RAVEN_TRACE("srcPlusAdjPorts",  srcPlusAdjPorts)
                RAVEN_TRACE("RFDIAG.SetSource( srcPlusAdjPorts, rfPathS, genLevelM, freqM);",  "CALL")
                if(!using_sim) RFDIAG.SetSource( srcPlusAdjPorts, rfPathS, genLevelM, freqM);
                TIME.Wait(DigitizerDelay);

    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    //RFDIAG.Dump(1);

                // Add Read Delay specified in Setup task, zero otherwise
                DoDebugReadDelay();

                //-----------------
                // READ POWER
                //-----------------

                RAVEN_TRACE("RFDIAG.MeasureAutoCalLoadBoardPower(...);",  "CALL")
                if(!using_sim) 
                {
                    RFDIAG.MeasureAutoCalLoadBoardPower(srcPorts, nomSrcOutPwrM1D, freqM1D, measLevelM1D, nomSrcOutPwrM1D);
                }
                else
                {
                    measLevelM1D = nomSrcOutPwrM1D;
                }
                RAVEN_TRACE("measLevelM1D",  measLevelM1D)

                // Calculate the PathGain
                FloatM1D pathGainM1D = measLevelM1D - genLevelM1D; 
                RAVEN_TRACE("pathGainM1D",  pathGainM1D)  

                //-----------------
                // GET LIMITS
                //-----------------

                FloatS dlogTargetS =  0.0;
                FloatS dlogLoLimS  = -50.0;
                FloatS dlogHiLimS  = -10.0; 
                
                bool limitBool = false;
                if( TaskIsInCalMode ) // Cal
                {
                    limitBool = GetPWLTaskLimits("CFPathGain_dB", freq, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
                    if(limitBool==false) cout << "Warning: Limit CFPathGain_dB is not in xml file." << endl;
                }
                else // Vrf
                {
                    limitBool = GetPWLTaskLimits("ErrPathGain_dB", freq, dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS);
                    if(limitBool==false) cout << "Warning: Limit ErrPathGain_dB is not in xml file." << endl;
                }
                RAVEN_TRACE("dlogTargetS",  dlogTargetS)           
                RAVEN_TRACE("dlogLoLimS",  dlogLoLimS)           
                RAVEN_TRACE("dlogHiLimS",  dlogHiLimS) 

                //-----------------
                // DATALOG
                //-----------------

                // comment string
                if( TaskIsInCalMode ) // Cal
                {
                    commentString = "Cal SrcRF Calfactor Gain Scalar LvlOut[" + IntS(levelIndex+1).GetText() + "]=" + nomSrcOutPwrS.GetText() + StringS("dBm Freq")+ IntS(freqIndex+1) + StringS("=") + (freqS/1.0e6).GetText() + StringS("MHz");
                }
                else // Vrf
                {
                    commentString = "Vrf SrcRF Error Gain Scalar LvlOut[" + IntS(levelIndex+1).GetText() + "]=" + nomSrcOutPwrS.GetText() + StringS("dBm Freq")+ IntS(freqIndex+1) + StringS("=") + (freqS/1.0e6).GetText() + StringS("MHz");
                }
                if(AdjacentPortsActive)
                {
                    commentString += " AdjPortActive";
                }

                // datalog and save calfactors
                testID = freqMHzNum + levelIndex*100000;
                if( AdjacentPortsActive)
                {
                    testID += 1000000;
                }
                for( pinIndex = 0; pinIndex < numPorts; pinIndex++ )
                {
                    // pin values
                    PinM dlogPort = srcPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM( dlogPort ); 
        if( dlogPortNum<1 || dlogPortNum>16 ) dlogPortNum = 1;
                    FloatS dlogValueS = pathGainM1D[SITE_1][pinIndex];
                    double dlogValue = dlogValueS;

                    // datalog
                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(   testID, 
                                                     srcPorts[pinIndex], 
                                                     dlogValueS, 
                                                     dlogTargetS, 
                                                     dlogLoLimS,
                                                     dlogHiLimS, 
                                                     DLOG_SCALE_NONE, 
                                                     DLOG_UNIT_DB, 
                                                     commentString, 
                                                     3, 
                                                     STDF_RATIO_LINEAR);

                    // show additional info in Factory Mode
                    RAVEN_TRACE("ExpandedDatalog",  ExpandedDatalog)
                    if( ExpandedDatalog==true || thisPass==false)
                    { 
                        StringS dlogMessage =       StringS("                                      Nom Src Out Level  = ") + nomSrcOutPwrS.GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Nom Path Gain      = ") + nomSrcPathGainS.GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Prog Src Level     = ") + ((FloatS)(genLevelM1D[SITE_1][pinIndex])).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Meas Src Out Level = ") + ((FloatS)(measLevelM1D[SITE_1][pinIndex])).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Meas Path Gain     = ") + ((FloatS)(pathGainM1D[SITE_1][pinIndex])).GetText() + StringS(" dB\n");                    
                        pDatalogger->DLogTestMessage( 0, dlogMessage ); 
                    }
/*
                    // Test that LevelOut - PathGain is not greater than maxGeneratorLevel
                    if( TaskIsInCalMode)
                    {
                        TaskPass &= thisPass = pDatalogger->DLog( freqMHzNum+600000, 
                                                     srcPorts[pinIndex], 
                                                     nomSrcOutPwrS-dlogValueS, 
                                                     +4.0, 
                                                     -120.0,
                                                     maxGeneratorLevel, // +20dBm
                                                     DLOG_SCALE_NONE, 
                                                     DLOG_UNIT_DBM, 
                                                     StringS("Cal SrcRF Generator Level       LvlOut[") + IntS(levelIndex+1).GetText() + StringS("]=") + nomSrcOutPwrS.GetText() + StringS("dBm Freq")+ IntS(freqIndex+1) + StringS("=") + (freqS/1.0e6).GetText() + StringS("MHz"), 
                                                     3, 
                                                     STDF_RATIO_LINEAR);                    
                    }

*/                        // save calfactor
                    if(TaskIsInCalMode) 
                    {
                        RFFactorTypeS factorTypeS = RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN;
                        //pRAVENCalObj->Set( factorTypeS, dlogPortNum, levelIndex+1,0,0,0,0,0,0,freq, &dlogValue);
                        int active = (AdjacentPortsActive==true) ? 1 : 0;
                        RAVEN_TRACE("factorTypeS",  factorTypeS)
                        RAVEN_TRACE("active",  active)
                        RAVEN_TRACE("pRAVENCalObj->Set( factorTypeS, dlogPortNum, active,0,0,0,0,0,0,freq, &dlogValue);",  "CALL")
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, 1,active,0,0,0,0,0,freq, &dlogValue);
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, 2,active,0,0,0,0,0,freq, &dlogValue);
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, 3,active,0,0,0,0,0,freq, &dlogValue);
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, 4,active,0,0,0,0,0,freq, &dlogValue);
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, 5,active,0,0,0,0,0,freq, &dlogValue);
                    }
                    // collect the plot data for level1 or the selected level
                    if( (SelectedLevel!=0 && levelIndex+1==SelectedLevel) || (SelectedLevel==0 && levelIndex==0)  )
                    {

                        int plotMHzNum = freqMHzNum - 10700; if(plotMHzNum<0)plotMHzNum=0;
                        RAVEN_TRACE("plotMHzNum",  plotMHzNum)
                        if( useDebugFreq==false ) 
                        {
                            RAVEN_TRACE("Filling Path Gain Plot Array",  "DOING")
                            // The array has 4500 possible plotMHzNum's so there will be a place for each possible frequency
                            PlotArray[0][plotMHzNum]                 = double(freqS);      // x-axis frequency
                            PlotArray[dlogPortNum][plotMHzNum]       = dlogValue;		   // y-axis Path Gain factor
                            PlotArray[gPlotArrayWidth-2][plotMHzNum] = double(dlogLoLimS);  // y-axis Lo Limit
                            PlotArray[gPlotArrayWidth-1][plotMHzNum] = double(dlogHiLimS);  // y-axis hi limit
                       }
                       else
                       {
                            RAVEN_TRACE("Filling Debug Freq Plot Array",  "DOING")
                            // For debug, all of the measurements were made at the same frequency (DebugFreq)
                            PlotArray[0][freqIndex]                 = double(freqIndex+1);// x-axis frequency number
                            PlotArray[dlogPortNum][freqIndex]       = dlogValue;		  // y-axis Path Gain factor
                            PlotArray[gPlotArrayWidth-2][freqIndex] = double(dlogLoLimS);  // y-axis Lo Limit
                            PlotArray[gPlotArrayWidth-1][freqIndex] = double(dlogHiLimS);  // y-axis hi Limit
                       }
                    }

                } // for( pinIndex 

                if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();
                RAVEN_TRACE("------------------------------------------------------","")

            } // end for (freqIndex

            pDatalogger->DLogTestMessage( 0, "" ); 

        } // levelIndex

        if(!using_sim) RF.Terminate(srcPorts);

    } // end for (calListIter

    //-----------------
    // PLOT
    //-----------------

    // Write the plot
    RAVEN_TRACE("EnablePlot",  EnablePlot)
    IntS plotLevel = 1;
    if(SelectedLevel>0)
    {
        plotLevel = SelectedLevel;
    }
    if(TaskIsInCalMode)
    {
        PlotFileName = "RavenCalScaSrcLvl" + plotLevel.GetText();
        PlotTitle = "Raven Cal Sca Src Lvl"+ plotLevel.GetText() + " " + FloatS(levelsOut[plotLevel-1]).GetText() + "dBm";
        YLabel = "Gain Cal Factors (dB)";
    }
    else
    {
        PlotFileName = "RavenVrfScaSrcLvl" + plotLevel.GetText();
        PlotTitle = "Raven Vrf Sca Src Lvl" + plotLevel.GetText() + " " + FloatS(levelsOut[plotLevel-1]).GetText() + "dBm";
        YLabel = "Gain Errors (dB)";
    }
    PlotFloatS2DArray(PlotArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                          PlotFileName,                            // plotFileName,
                          GetExternalName() + PlotTitle,           // plotTitle,
                          StringS("Frequency(Hz)(0=10.5GHz)"),     // XLabel,
                          YLabel,                                  // YLabel,
                          StringS(SystemIdentificationString),     // Series Description
                          StringS("RAVEN_"),                       // SeriesPrefix,
                          true, 0, PlotStringArray, EnablePlot);   // ShowGrid, LinesPointsStyle , SuffixArray, EnablePlot
    if(useDebugFreq == true && EnablePlot == true)
    {
        StatisticsOfFloatS2DArray( PlotArray, gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
    }


    SaveStartTime = TIME.GetTimer();
    RAVEN_TRACE("pRAVENCalObj->Save();",  "CALL")
    pRAVENCalObj->Save();
    SaveStopTime = TIME.GetTimer();
    SaveDeltaTime = SaveStopTime - SaveStartTime;
    RAVEN_TRACE("SaveDeltaTime",  SaveDeltaTime)

    RAVEN_TRACE("RAVENCalScalarSource::ScalarSourceCal",  "EXIT")

    return;
}


double RAVENCalScalarSource::GetSrcPathNomGain( double freq)
{
    RAVEN_TRACE("RAVENCalScalarSource::GetSrcPathNomGain",  "ENTER")

    // Below constants are calculated from data taken from the chart_raw_data sheet of RAVEN_Source_Model

    // Modified empirically
    const double freqOffset = RAVENBase::minFrequency;
    const double freqSpan   = RAVENBase::maxFrequency - RAVENBase::minFrequency;

    double pathGainAt10_5GHz = +6.0; // TODO: Update with freq expansion? 0.0; rhvm design, // +22.25; raven //+13.0; //DSL  -20.0; // dB
    double pathGainAt15_0GHz = 0.0;  // TODO: Update with freq expansion? -6.0; rhvm design, // +15.5; raven  //+8.0;  //DSL  -30.0; // dB

    double gainOffset = pathGainAt10_5GHz;
    double gainSpan = pathGainAt15_0GHz - pathGainAt10_5GHz;

    // Linear interpolation
    double NomGain = gainOffset + ( (freq - freqOffset) * (gainSpan / freqSpan) );
    RAVEN_TRACE("NomGain", NomGain)

    RAVEN_TRACE("RAVENCalScalarSource::GetSrcPathNomGain",  "EXIT")

    return NomGain;
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalScalarSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarSource::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RAVEN_TRACE("RAVENCalScalarSource::TaskCleanup", "EXIT")
}

void RAVENCalScalarSource::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalScalarSource::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RAVEN_TRACE("RAVENCalScalarSource::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RAVENCalScalarSource)


void RAVENCalScalarSource_VrfMode::InitParams()              // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarSource_VrfMode::InitParams", "ENTER")

    AddCharParameter("SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter("SelectedLevel", "0 = All Levels, Num = LevelNum", IntS(0));
    AddCharParameter("EnablePlot", "TRUE = Enable Execution and Plotting.", BoolS(false));
    AddCharParameter("LevelBelowNomCal", "Level in dB below the nominal Cal level", FloatS(0.0));
    AddCharParameter("DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter("NumDebugFreqs", "Splits Range 10.5GHz to 15.0GHz by Selected Num, -1=5 diag freqs, -2=21 freqs.", IntS(0));
    AddCharParameter("AdjacentPortsActive", "true = Adjacent Ports Active", BoolS(false));

    RAVEN_TRACE("RAVENCalScalarSource_VrfMode::InitParams", "EXIT")
}

UDSTASK_CLASS(RAVENCalScalarSource_VrfMode)
