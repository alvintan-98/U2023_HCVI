// Copyright (C) Cohu Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 9, 2019
// File: RAVENCheckPortModuleIF.h
// Description: RAVEN DCV source file
// 

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include "dsp/diag/DSPDiag.h"
#include "RAVENCheckPortModuleIF.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace UTL;

// This method is where parameters are initialized.
void RAVENCheckPortModuleIF::InitParams()               
{
    RAVEN_TRACE("RAVENCheckPortModuleIF::InitParams", "ENTER")

    // Add characterization parameters here.

    AddCharParameter("SelectedPort", "0=All RF Ports, Selectable Ports 1 thru 16.", IntS(0));
    AddCharParameter("EnableFilterPlots",    "TRUE=Enable Filter Plotting.", BoolS(false));


    RAVEN_TRACE("RAVENCheckPortModuleIF::InitParams", "EXIT")
}

// This method is where Hardware setup is done.
void RAVENCheckPortModuleIF::TaskSetup()               
{
    DCV_TRACE_BEGIN("TaskSetup")

    // Get TaskParameters, CharParameters and Opvars here

    // SelectedPort
    SelectedPort = 0;
    if( !GetCharParameter ("SelectedPort", SelectedPort)) cout<<"Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    if( SelectedPort<1 || SelectedPort>16 ) SelectedPort = 0;
    if( DCVTrace || SelectedPort != 0 )    cout << "SelectedPort = " << SelectedPort <<  endl;

    // EnableFilterPlots
    if( !GetCharParameter("EnableFilterPlots", EnableFilterPlots) ) cout << "Internal Error: Characaterization Parameter EnableFilterPlots not found, defaulting to " << EnableFilterPlots << endl;
    if( DCVTrace || EnableFilterPlots != false ) cout << "EnableFilterPlots = " << EnableFilterPlots <<  endl;

    DCV_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void RAVENCheckPortModuleIF::DCVTaskExecute()       
{
    RAVEN_TRACE("RAVENCheckPortModuleIF::DCVTaskExecute", "ENTER")

    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RAVENCheckPortModuleIF" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here

    FloatS  expected = 0.0;        
    FloatS  loTol;         
    FloatS  hiTol;         
    FloatS  loLimit;         
    FloatS  hiLimit;         
    StringS commentString = "";
    int     numDigits = 4;
    int     testID;
    FloatS    srcLevel;
    FloatS    freq;
    FloatS    LOOffset = 1.101e6;
    FloatS    monitorValue;


    // Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
    RAVEN_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);", "")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); 
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets(one per portmodule) = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("RAVENCheckPortModuleIF Cal Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("RAVENCheckPortModuleIF Auto Cal Loadboard Not Open");

    // Loop through list of ports (there is one per port portModuleNum and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        RAVEN_TRACE("msrPorts=",  msrPorts)
        RAVEN_TRACE("srcPorts=",  srcPorts)

        PinM msrPin = msrPorts[0];
        PinM srcPin = srcPorts[0];
        RAVEN_TRACE("msrPin=",  msrPin)
        RAVEN_TRACE("srcPin=",  srcPin)

        // allow for skipping non-selected rf ports
        if(SelectedPort != 0  && msrPin.GetSlotChannel() != SelectedPort) continue;

        IntS brickNum = RFDIAG.GetBrick(msrPin);
        IntS portModuleNum = RFDIAG.GetPortModule(msrPin);
        IntS portNum = RFDIAG.GetPortModuleOutPort(msrPin);
        if( RavenTrace ) std::cout << "brickNum " << brickNum << ", portModuleNum " << portModuleNum << ", portNum " << portNum << std::endl;

        // Settings when using SetMeasureUser
        FloatS dsaRef (0.0);
        FloatS maxLevel (0.0); 
        FloatM filter (45e6);

        // Define Setups
        RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
        RF.DefineSetup("Setup",msrPin, RF_MEASURE);
        RF.ResolveSetup("Setup");
        if( RFDIAG.GetSetupResolved()==false )
            throw TaskIncompleteException( "RAVENCheckPortModuleIF Setup is invalid" );

        // Connect source to measure through the loadboard
        if(RavenTrace) cout << "RF.ConnectAutoCalLoadBoard( " << msrPin << ", RF_AUTOCAL_THRU);" << endl;
        if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
        TIME.Wait(ALBConnectDelay);

         //Set the source
        srcLevel = 7.0;//-5.0;
        freq = 12e9;
        RF.SetSource (srcPin, srcLevel, freq); 
        //TIME.Wait(SourceDelay); // delay is in MeasurePower()

        SetupDigitizer(msrPin, LOOffset);

        RF.SetMeasureUser(msrPin, 
                          RF_REFLECTED,
                          maxLevel,
                          freq,
                          LOOffset,
                          RF_FILTER_LOW_PASS,
                          filter,
                          UTL_VOID,
                          RF_PERFORMANCE_HIGH_LINEARITY,
                          RF_SYNC_MODE_SYNCHRONOUS
                          );

        if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "UTL_VOID, dsaRef=" << dsaRef << ", RF_PORT_FILTER_LP_45MHZ)" << endl;

        //--------------------------------------------------------------------------------------------------------
        // IF Detector Test.
        //--------------------------------------------------------------------------------------------------------

        // set IF dsa to 31.0 
        RFDIAG.SetPortRcvIF(brickNum, portModuleNum, UTL_VOID, 31.0, RF_PORT_FILTER_LP_45MHZ);
        TIME.Wait(DSADelay);
        monitorValue = RFDIAG.ReadPortMonitor(brickNum, portModuleNum, RF_PORT_DETECTOR_5);

        //Dlog
        testID = brickNum*100 + portModuleNum*10;
        GetTaskLimits("RAVENCheckPortModuleIF_DET_31DB", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString,  "RF_PORT_DETECTOR_5, IFdsa=31, Brick %d Module %d ", brickNum, portModuleNum);
        if (using_sim) monitorValue = expected;
        loLimit = expected + loTol;         
        hiLimit = expected + hiTol;         
        TaskPass &= pDatalogger->DLog(testID++, msrPin, monitorValue, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits);

        // set IF dsa to 0.0 dsaRef
        RFDIAG.SetPortRcvIF(brickNum, portModuleNum, UTL_VOID, dsaRef, RF_PORT_FILTER_LP_45MHZ);
        TIME.Wait(DSADelay);
        monitorValue = RFDIAG.ReadPortMonitor(brickNum, portModuleNum, RF_PORT_DETECTOR_5);

        //Dlog
        testID = brickNum*100 + portModuleNum*10 + 1;
        GetTaskLimits("RAVENCheckPortModuleIF_DET_0DB", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString,  "RF_PORT_DETECTOR_5, IFdsa=0, Brick %d Module %d ", brickNum, portModuleNum);
        if (using_sim) monitorValue = expected;
        loLimit = expected + loTol;         
        hiLimit = expected + hiTol;         
        TaskPass &= pDatalogger->DLog(testID++, msrPin, monitorValue, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_VOLT, commentString, numDigits);


        //--------------------------------------------------------------------------------------------------------
        // IF DSA Test.
        //--------------------------------------------------------------------------------------------------------
        FloatS1D timeData;
        FloatM refPower = MeasurePower(msrPin, LOOffset, timeData);

        // Dlog
        testID = brickNum*10000 + portModuleNum*1000;
        GetTaskLimits("RAVENCheckPortModuleIF_DSA_ReferencePower", expected, loTol, hiTol, expected, loTol, hiTol);
        if (using_sim) refPower[SITE_1] = expected;
        loLimit = expected + loTol;         
        hiLimit = expected + hiTol;         
        IO.Print(commentString, "DSA %.2f dB Reference Power, portModuleNum%i ", dsaRef, portModuleNum );
        TaskPass &= pDatalogger->DLog( testID, msrPin, refPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

        // Sweep the DSA using 4 dB steps taking measurements on every step
        for (FloatS dsa = dsaRef; dsa <= 31.0; dsa += 4.0) // TBD dsa = 31.75 needed for now because current SGU only goes down to -20dBm
        {
            if (dsa > 31.0) dsa = 31.0;
            if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "UTL_VOID, dsa=" << dsa << ", RF_PORT_FILTER_LP_45MHZ)" << endl;
            RFDIAG.SetPortRcvIF(brickNum, portModuleNum, UTL_VOID, dsa, RF_PORT_FILTER_LP_45MHZ);

            FloatM power = MeasurePower(msrPin, LOOffset, timeData);

            FloatS dsaAtten = refPower[SITE_1] - power[SITE_1]; 

            // Dlog
            testID = brickNum*10000 + portModuleNum*1000 + int(dsa)+1;
            GetTaskLimits("RAVENCheckPortModuleIF_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
            expected = dsa - dsaRef;
            if (using_sim) dsaAtten = expected;
            loLimit = expected + loTol;         
            hiLimit = expected + hiTol;         
            IO.Print(commentString, "DSA %.2f dB, PortModule%i %s ", dsa, portModuleNum );
            TaskPass &= pDatalogger->DLog( testID, msrPin, dsaAtten, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
        } // for (dsa

    } // for ( RFCalPortFreqList::iterator calListIter...

    //--------------------------------------------------------------------------------------------------------
    // IF Filters Test.
    //--------------------------------------------------------------------------------------------------------
    struct filterTest
    {
        StringS            nameStr;
        RFPortFilterS   filter;    
        double            LOOffsetArray[3];  // F1, F2, & F4 
        StringS            freqPosStr[3];  // F1, F2, & F4 
        FloatS            startStopStep[3];  // used for plotting frequency response 
    }
    filterTest [] =
    {
        { "RF_PORT_FILTER_LP_45MHZ",    RF_PORT_FILTER_LP_45MHZ,    {  45.0e6,     55.0e6,      90.0e6 },   { "InBand",    "Corner",    "OutOfBand" },   {   5.0e6,    100.0e6,       5.0e6 } },
        { "RF_PORT_FILTER_HP_180MHZ",   RF_PORT_FILTER_HP_180MHZ,   { 300.0e6,    180.0e6,     100.0e6 },   { "InBand",    "Corner",    "OutOfBand" },   {  10.0e6,    380.0e6,      20.0e6 } },
        { "RF_PORT_FILTER_BYPASS",      RF_PORT_FILTER_BYPASS,      { 180.0e6,   450.0e6,    1000.0e6 },    { "InBand",    "Corner",    "OutOfBand" },   { 100.0e6,   1000.0e6,      50.0e6 } },
    };

    for (int filterIdx = 0; filterIdx < sizeof(filterTest)/sizeof(filterTest[0]); ++filterIdx)
    {
        double startFreq = filterTest[filterIdx].startStopStep[0];
        double stopFreq  = filterTest[filterIdx].startStopStep[1];
        double stepFreq  = filterTest[filterIdx].startStopStep[2];
        int numFreqs = (
                        EnableFilterPlots
                        ? ((stopFreq - startFreq + stepFreq) / stepFreq)
                        : (sizeof(filterTest[filterIdx].LOOffsetArray) / sizeof(filterTest[filterIdx].LOOffsetArray[0]))
                        );
        FloatS1D LOOffsetS1D (numFreqs);
        if (EnableFilterPlots)
        {
            int stepIdx = 0;
            for (double freq = startFreq; freq <= stopFreq; freq += stepFreq)
            {
                LOOffsetS1D[stepIdx++] = freq;
            }
        }
        else
        {
            LOOffsetS1D = filterTest[filterIdx].LOOffsetArray;
        }
        RAVEN_TRACE("numFreqs=",  numFreqs)

        int plotArrayWidth = numPinSets + 3;    // 0=Xaxis, 1..4 or 1..8=PortModule, 5 or 9=LoLimit, 6 or 11=HiLimits
        int plotArrayLength = numFreqs;
        double plotArrayEmptyVal = 0.0;
        FloatS2D plotArray (plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
        plotArray[0] = LOOffsetS1D;
        StringS1D seriesSuffixArray (numPinSets + 1); // index = 0 is not used

        // Loop through list of ports (there is one per port portModuleNum and only one port in the list)
        int pinIdx = 0;
        for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
             calListIter != pCalList->end();
             calListIter++ )
        {
            TestFreqPortStructure calStruct = (*calListIter);
            PinML msrPorts = calStruct.Ports;
            PinML srcPorts = calStruct.PairedPort;
            RAVEN_TRACE("msrPorts=",  msrPorts)
            RAVEN_TRACE("srcPorts=",  srcPorts)

            PinM msrPin = msrPorts[0];
            PinM srcPin = srcPorts[0];
            RAVEN_TRACE("msrPin=",  msrPin)
            RAVEN_TRACE("srcPin=",  srcPin)

            // allow for skipping non-selected rf ports
            if(SelectedPort != 0  && msrPin.GetSlotChannel() != SelectedPort) continue;

            IntS brickNum = RFDIAG.GetBrick(msrPin);
            IntS portModuleNum = RFDIAG.GetPortModule(msrPin);
            IntS portNum = RFDIAG.GetPortModuleOutPort(msrPin);
            if( RavenTrace ) std::cout << "brickNum " << brickNum << ", portModuleNum " << portModuleNum << ", portNum " << portNum << std::endl;

            pinIdx++; // index = 0 is not used
            seriesSuffixArray[pinIdx] = msrPin.GetName(); 

            // allow for skipping non-selected rf ports
            if(SelectedPort != 0  && msrPin.GetSlotChannel() != SelectedPort) continue;

            // Settings when using SetMeasureUser 
            FloatS maxLevel (0.0); 
            FloatM filter (45.0e6);

            // Define Setups
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup",msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            if( RFDIAG.GetSetupResolved()==false )
                throw TaskIncompleteException( "RAVENCheckPortModuleIF Setup is invalid" );

            // Connect source to measure through the loadboard
            if(RavenTrace) cout << "RF.ConnectAutoCalLoadBoard( " << msrPin << ", RF_AUTOCAL_THRU);" << endl;
            if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
            TIME.Wait(ALBConnectDelay);

            //Set the source
            srcLevel = 7.0;//;-3.0;
            freq = 12e9;
            RF.SetSource (srcPin, srcLevel, freq); 
            //TIME.Wait(SourceDelay); // delay is in MeasurePower()

            FloatM refPower (0.0);
            for (int freqIdx = 0; freqIdx < numFreqs; ++freqIdx)
            {
                SetupDigitizer(msrPin, LOOffsetS1D[freqIdx]);

                RF.SetMeasureUser(msrPin,
                                  RF_REFLECTED,
                                  maxLevel,
                                  freq,
                                  LOOffsetS1D[freqIdx], //filterTest[filterIdx].LOOffsetArray[freqIdx],
                                  RF_FILTER_LOW_PASS,
                                  filter,
                                  UTL_VOID,
                                  RF_PERFORMANCE_HIGH_LINEARITY,
                                  RF_SYNC_MODE_SYNCHRONOUS
                                  );

                FloatS dsa = 0.0;
                if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "UTL_VOID, dsa=" << dsa << ", " << filterTest[filterIdx].nameStr << ")" << endl;
                RFDIAG.SetPortRcvIF(brickNum, portModuleNum, UTL_VOID, dsa, filterTest[filterIdx].filter);

                // Read power
                FloatS1D timeData;
                FloatM power = MeasurePower(msrPin, LOOffsetS1D[freqIdx], timeData);

                // check overrange
                BoolM1D overrange;
                RF.ReadDigitizerOverrangeFlag(msrPin, overrange, UTL_VOID);
                PinML digPins =  RFDIAG.GetDIGPins(msrPin);  
                if (overrange.AnyEqual(true))
                {
                    int overRangeCount = 0;
                    for(int i=0; i < overrange.GetSize(); ++i)
                    {              
                        if (overrange[i] == true )
                            ++overRangeCount;
                    }
                    cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << endl;
                    
                    // clear the ovr flag
                    for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                    {
                        DSPDIAG.Write(digPins[pdex], 0x500, 1);
                    }
                }
                
                // set reference power to power measured by in band frequency
                if(LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[0])
                    refPower = power; // set reference power to power measured by in band frequency

                // Dlog
                testID = brickNum*100000 + portModuleNum*10000 + (filterIdx+1)*1000 + (freqIdx+1)*100;
                if (EnableFilterPlots)
                {
                    GetPWLTaskLimits("RAVENCheckPortModuleIF_"+filterTest[filterIdx].nameStr, LOOffsetS1D[freqIdx], expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = expected + loTol;         
                    hiLimit = expected + hiTol;
                    plotArray[pinIdx][freqIdx] = power[SITE_1];
                    plotArray[plotArrayWidth-2][freqIdx] = loLimit;
                    plotArray[plotArrayWidth-1][freqIdx] = hiLimit;
                    IO.Print(commentString, "%s, F%i=%iMHz, Brick %i PortModule %i ", filterTest[filterIdx].nameStr, (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), brickNum, portModuleNum );
                    TaskPass &= pDatalogger->DLog( testID, msrPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );
                }
                else
                {
                    GetTaskLimits("RAVENCheckPortModuleIF_"+filterTest[filterIdx].nameStr+StringS("_")+filterTest[filterIdx].freqPosStr[freqIdx], expected, loTol, hiTol, expected, loTol, hiTol);
                    loLimit = expected + loTol;         
                    hiLimit = expected + hiTol;
                    DLOG_UNIT_ENUM dlogUnit = freqIdx==0 ? DLOG_UNIT_DBM : DLOG_UNIT_DB; // corner and out of band frequencies measured in dB        
                    if (freqIdx==0)
                    {
                        IO.Print(commentString, "Power %s F%i=%iMHz, %s, Brick %i PortModule %i ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), filterTest[filterIdx].nameStr, brickNum, portModuleNum );
                    }
                    else
                    {
                        power = refPower - power; // subtract power measured for corner and out of band frequencies from reference power measured in pass band
                        IO.Print(commentString, "Attenuation %s F%i=%iMHz, %s, Brick %i PortModule %i ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)freqIdx+1, (UnsignedS)(LOOffsetS1D[freqIdx]/1e6), filterTest[filterIdx].nameStr, brickNum, portModuleNum );
                    }
                    if (using_sim) power[SITE_1] = expected;
                    TaskPass &= pDatalogger->DLog( testID, msrPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, dlogUnit, commentString, numDigits );
                }

            } // for (int freqIdx

        } // for ( RFCalPortFreqList::iterator calListIter...

        if (EnableFilterPlots)
        {
            PlotFloatS2DArray( plotArray, plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                               StringS("RAVENCheckPortModuleIF_FilterPlot_") + filterTest[filterIdx].nameStr,    // plotFileName,
                               filterTest[filterIdx].nameStr,                                   // plotTitle,
                               StringS("IF LOOffset Frequency (Hz)"),                           // XLabel,
                               StringS("Level (dBm)"),                                          // YLabel,
                               SystemIdentificationString,                                      // Series Description
                               StringS(""),                                                     // SeriesPrefix,
                               true,                                                            // ShowGrid, 
                               0,                                                               // LinesPointsStyle 
                               seriesSuffixArray,                                               // SeriesSuffixArray,
                               true                                                             // enablePlot, 
                              ); 
        }

    } // for (int filterIdx

    RAVEN_TRACE("RAVENCheckPortModuleIF::DCVTaskExecute", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckPortModuleIF::TaskCleanup(bool /*is_reset*/) 
{
    RAVEN_TRACE("RAVENCheckPortModuleIF::TaskCleanup", "ENTER")

    RAVEN_TRACE("RAVENCheckPortModuleIF::TaskCleanup", "EXIT")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void RAVENCheckPortModuleIF::UpdateCharParams()         
{
    RAVEN_TRACE("RAVENCheckPortModuleIF::UpdateCharParams", "ENTER")

    RAVEN_TRACE("RAVENCheckPortModuleIF::UpdateCharParams", "EXIT")
}

FloatS RAVENCheckPortModuleIF::MeasurePower(PinM msrPin, FloatS LOOffset, FloatS1D& timeData)
{
    RAVEN_TRACE("RAVENCheckPortModuleIF::MeasurePower", "")
    RAVEN_TRACE("msrPin=", msrPin)
    RAVEN_TRACE("LOOffset=", LOOffset)

    FloatM1D     timeDataM1D;
    FloatM1D     freqDataM1D;
    FloatM1D     simTimeData;
    FloatM1D     simFreqData;
    double         sampleRate;
    double         numSamples;

    if (LOOffset > 1.11e6 )
    {
        sampleRate = 384e6;
        numSamples = 38400;
    }
    else
    {
        sampleRate =4.096e6;
        numSamples = 4096;
    }

    int sampleBin =  CalculateBin(numSamples, sampleRate, LOOffset);               
    RF.Prepare();
    TIME.Wait(DigitizerDelay);
    RF.StartMeasure(msrPin);
    simTimeData = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
    RF.ReadTimeDomain(msrPin, RF_DATA_RAW, timeDataM1D, simTimeData);
    simFreqData = MATH.PowerFFT(timeDataM1D);
    timeData = timeDataM1D[SITE_1];
    RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_RAW, freqDataM1D, simFreqData);

    return freqDataM1D[SITE_1][sampleBin]; 

}

void RAVENCheckPortModuleIF::SetupDigitizer(PinM pin, FloatS LOOffset)
{
    double         sampleRate;
    double         numSamples;

    if (LOOffset > 1.11e6 )
    {
        sampleRate = 384e6;
        numSamples = 38400;
    }
    else
    {
        sampleRate =4.096e6;
        numSamples = 4096;
    }

    RF.SetDigitizer(pin, sampleRate, numSamples, 200.0e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, true);
}


UDSTASK_CLASS(RAVENCheckPortModuleIF)
