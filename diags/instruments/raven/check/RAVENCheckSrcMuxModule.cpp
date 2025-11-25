// Copyright (C) Cohu Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 9, 2019
// File: RAVENCheckSrcMuxModule.h
// Description: RAVEN DCV source file
// 


#include "RAVENCheckSrcMuxModule.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace UTL;

// This method is where parameters are initialized.
void RAVENCheckSrcMuxModule::InitParams()               
{
    RAVEN_TRACE("RAVENCheckSrcMuxModule::InitParams", "ENTER")

    // Add characterization parameters here.

    AddCharParameter("SelectedPort", "0=All RF Ports, Selectable Ports 1 thru 16.", IntS(0));


    RAVEN_TRACE("RAVENCheckSrcMuxModule::InitParams", "EXIT")
}

// This method is where Hardware setup is done.
void RAVENCheckSrcMuxModule::TaskSetup()               
{
    DCV_TRACE_BEGIN("TaskSetup")

    // Get TaskParameters, CharParameters and Opvars here

    // SelectedPort
    SelectedPort = 0;
    if( !GetCharParameter ("SelectedPort", SelectedPort)) cout<<"Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    if( SelectedPort<1 || SelectedPort>16 ) SelectedPort = 0;
    if( DCVTrace || SelectedPort != 0 )    cout << "SelectedPort = " << SelectedPort <<  endl;

    DCV_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void RAVENCheckSrcMuxModule::DCVTaskExecute()       
{
    RAVEN_TRACE("RAVENCheckSrcMuxModule::DCVTaskExecute", "ENTER")

    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RAVENCheckSrcMuxModule" );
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
    if(numPinSets < 1) throw TaskIncompleteException("RAVENCheckSrcMuxModule Cal Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("RAVENCheckSrcMuxModule Auto Cal Loadboard Not Open");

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
        IntS muxModuleNum = 1;
        IntS portModuleNum = RFDIAG.GetPortModule(msrPin);
        IntS portNum = RFDIAG.GetPortModuleOutPort(msrPin);
        if( RavenTrace ) std::cout << "brickNum " << brickNum << ", portModuleNum " << portModuleNum << ", portNum " << portNum << std::endl;

        // Settings when using SetMeasureUser
        FloatS maxLevel (0.0); 
        FloatM filter (45e6);

        // Define Setups
        RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
        RF.DefineSetup("Setup",msrPin, RF_MEASURE);
        RF.ResolveSetup("Setup");
        if( RFDIAG.GetSetupResolved()==false )
            throw TaskIncompleteException( "RAVENCheckSrcMuxModule Setup is invalid" );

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


        //--------------------------------------------------------------------------------------------------------
        // Src Mux Input DSA Test.
        //--------------------------------------------------------------------------------------------------------

        FloatS dsaRef (0.0);
        
        // Measure the Reference Power
        RFDIAG.SetMuxInputDSA(brickNum, muxModuleNum, RF_MUX_INPUT_A, dsaRef);

        FloatS1D timeData;
        FloatM refPower = MeasurePower(msrPin, LOOffset, timeData);

        // Dlog Reference Power
        testID = brickNum*10000 + portModuleNum*1000;
        GetTaskLimits("RAVENCheckSrcMuxModule_ReferencePower", expected, loTol, hiTol, expected, loTol, hiTol);
        if (using_sim) refPower[SITE_1] = expected;
        loLimit = expected + loTol;         
        hiLimit = expected + hiTol;         
        IO.Print(commentString, "Reference Power, Src %.2f dBm %.1f GHz, SrcMuxModule%i, Measured with PortModule%i, Brick%i ", srcLevel, freq / 1e9, muxModuleNum, portModuleNum, brickNum );
        TaskPass &= pDatalogger->DLog( testID, msrPin, refPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

        // Sweep the DSA using 4 dB steps taking measurements on every step
        for (FloatS dsa = dsaRef; dsa <= 32.0; dsa += 4.0) // TBD dsa = 31.75 needed for now because current SGU only goes down to -20dBm
        {
            if (dsa > 31.5) dsa = 31.5;
            if( RavenTrace ) cout << "RFDIAG.SetMuxInputputDSA(brickNum=" << brickNum << ", " << "muxModuleNum=" << muxModuleNum << ", " << "RF_MUX_INPUT_A, dsa=" << dsa << " )" << endl;
            RFDIAG.SetMuxInputDSA(brickNum, muxModuleNum, RF_MUX_INPUT_A, dsa);

            FloatM power = MeasurePower(msrPin, LOOffset, timeData);

            FloatS dsaAtten = refPower[SITE_1] - power[SITE_1]; 

            // Dlog DSA measured attenuation
            testID = brickNum*10000 + portModuleNum*1000 + int(dsa)+1;
            GetTaskLimits("RAVENCheckSrcMuxModule_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
            expected = dsa - dsaRef;
            if (using_sim) dsaAtten = expected;
            loLimit = expected + loTol;         
            hiLimit = expected + hiTol;         
            IO.Print(commentString, "DSA %.2f dB, Measured with PortModule%i", dsa, portModuleNum );
            TaskPass &= pDatalogger->DLog( testID, msrPin, dsaAtten, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
        } // for (dsa

        // Measure the Output Terminated Power
        BoolS1D PortsEnable(4, true);
        RFDIAG.SetMuxOutputTerminated(brickNum, muxModuleNum, PortsEnable);
        RFDIAG.SetMuxInputDSA(brickNum, muxModuleNum, RF_MUX_INPUT_A, dsaRef);

        //timeData;
        FloatM termPower = MeasurePower(msrPin, LOOffset, timeData);

        // Dlog Output Terminated Power
        testID = brickNum*10000 + portModuleNum*1000 + 100;
        GetTaskLimits("RAVENCheckSrcMuxModule_OutputTerminatedPower", expected, loTol, hiTol, expected, loTol, hiTol);
        if (using_sim) termPower[SITE_1] = expected;
        loLimit = loTol;         
        hiLimit = hiTol;         
        IO.Print(commentString, "OutputTerminated Power, Src %.2f dBm %.1f GHz, MuxModule%i, Measured with PortModule%i, Brick%i ", srcLevel, freq / 1e9, muxModuleNum, portModuleNum, brickNum );
        TaskPass &= pDatalogger->DLog( testID, msrPin, termPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

    } // for ( RFCalPortFreqList::iterator calListIter...

    RAVEN_TRACE("RAVENCheckSrcMuxModule::DCVTaskExecute", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckSrcMuxModule::TaskCleanup(bool /*is_reset*/) 
{
    RAVEN_TRACE("RAVENCheckSrcMuxModule::TaskCleanup", "ENTER")

    RAVEN_TRACE("RAVENCheckSrcMuxModule::TaskCleanup", "EXIT")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void RAVENCheckSrcMuxModule::UpdateCharParams()         
{
    RAVEN_TRACE("RAVENCheckSrcMuxModule::UpdateCharParams", "ENTER")

    RAVEN_TRACE("RAVENCheckSrcMuxModule::UpdateCharParams", "EXIT")
}

FloatS RAVENCheckSrcMuxModule::MeasurePower(PinM msrPin, FloatS LOOffset, FloatS1D& timeData)
{
    RAVEN_TRACE("RAVENCheckSrcMuxModule::MeasurePower", "")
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

void RAVENCheckSrcMuxModule::SetupDigitizer(PinM pin, FloatS LOOffset)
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


UDSTASK_CLASS(RAVENCheckSrcMuxModule)
