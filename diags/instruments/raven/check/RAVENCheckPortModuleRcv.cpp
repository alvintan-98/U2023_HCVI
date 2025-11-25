// Copyright (C) Cohu Corporation 2010
//               All Rights Reserved
// Author: David Goddard
// Date: Jan 9, 2019
// File: RAVENCheckPortModuleRcv.h
// Description: RAVEN DCV source file
// 

#include "rf/diag/RFDiag.h"
#include "RAVENCheckPortModuleRcv.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace UTL;

// This method is where parameters are initialized.
void RAVENCheckPortModuleRcv::InitParams()               
{
    RAVEN_TRACE("RAVENCheckPortModuleRcv::InitParams", "ENTER")

    // Add characterization parameters here.

    AddCharParameter("SelectedPort", "0=All RF Ports, Selectable Ports 1 thru 16.", IntS(0));


    RAVEN_TRACE("RAVENCheckPortModuleRcv::InitParams", "EXIT")
}

// This method is where Hardware setup is done.
void RAVENCheckPortModuleRcv::TaskSetup()               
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
void RAVENCheckPortModuleRcv::DCVTaskExecute()       
{
    RAVEN_TRACE("RAVENCheckPortModuleRcv::DCVTaskExecute", "ENTER")

    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RAVENCheckPortModuleRcv" );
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

	struct TEST_PATH
	{
        StringS testName;
        StringS msrModeName;
        RF_MEASURE_MODE msrMode;
 		RF_PORT_RCV_MODE rcvMode;
		bool isDsaVector;
		bool portGainBool;
		bool rcvGainBool;
		FloatS srcLvl;
	}
    testPath[] = 
    { 
      // testName.      msrModeName,    RF_MEASURE_MODE, RF_PORT_RCV_MODE,                 isDsaVector,   portGainBool, rcvGainBool,  srcLvl  
        { "LNA1_ON",    "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          true,        false,  -53.0 }, // RF_RCV_PATH_1 - SCALAR LOWEST LEVEL
        { "LNA1_OFF",   "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          false,       false,  -53.0 }, // RF_RCV_PATH_1 - SCALAR LOWEST LEVEL
        { "LNA2_ON",    "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          false,       true,   -53.0 }, // RF_RCV_PATH_2 - SCALAR LOW LEVEL
        { "LNA2_OFF",   "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          false,       false,  -53.0 }, // RF_RCV_PATH_3 - SCALAR MID LEVEL
        { "REFLECTED",  "RF_REFLECTED",   RF_REFLECTED,   RF_PORT_RCV_MODE_REFLECTED_TERM,       false,          false,       false,  -53.0 }, // RF_RCV_PATH_6 - REFLECTED HI LEVEL
        { "INPUT_DSA",  "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          false,       false,  -53.0 }, // RF_RCV_PATH_3 - SCALAR MID LEVEL
        { "DUT_DSA",    "RF_SCALAR",      RF_SCALAR,      RF_PORT_RCV_MODE_SCALAR,               false,          false,       false,  -53.0 }, // RF_RCV_PATH_3 - SCALAR MID LEVEL
        { "VECTOR_DSA", "RF_INCIDENT",    RF_INCIDENT,    RF_PORT_RCV_MODE_INCIDENT,             true,           false,       false,  -53.0 }, // RF_RCV_PATH_9 - INCIDENT HI LEVEL

    };

    // Determine the CalList of ports and frequencies from the CalObject
    RAVEN_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST);", "")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); 
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets(one per portmodule) = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("RAVENCheckPortModuleRcv Cal Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("RAVENCheckPortModuleRcv Auto Cal Loadboard Not Open");

    unsigned short numTestPaths = sizeof(testPath) / sizeof(TEST_PATH);
    for (unsigned short testIndex = 0 ; testIndex < numTestPaths; testIndex++)
    {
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

            PinM msrPin = (testPath[testIndex].msrMode != RF_INCIDENT) ? msrPorts[0] : srcPorts[0];
            PinM srcPin = srcPorts[0];
            RAVEN_TRACE("msrPin=",  msrPin)
            RAVEN_TRACE("srcPin=",  srcPin)

            // allow for skipping non-selected rf ports
            if(SelectedPort != 0  && msrPin.GetSlotChannel() != SelectedPort) continue;

            IntS brickNum = RFDIAG.GetBrick(msrPin);
            IntS portModuleNum = RFDIAG.GetPortModule(msrPin);
            IntS portNum = RFDIAG.GetPortModuleOutPort(msrPin);
            if( RavenTrace ) std::cout << "brickNum " << brickNum << ", portModuleNum " << portModuleNum << ", portNum " << portNum << std::endl;

            IntS srcBrickNum = RFDIAG.GetBrick(srcPin);
            IntS srcPortModuleNum = RFDIAG.GetPortModule(srcPin);
            IntS srcPortNum = RFDIAG.GetPortModuleOutPort(srcPin);
            if( RavenTrace ) std::cout << "srcBrickNum " << srcBrickNum << ", srcPortModuleNum " << srcPortModuleNum << ", srcPortNum " << srcPortNum << std::endl;

            // Settings when using SetMeasureUser
            FloatS dsaRef (0.0);
            FloatS maxLevel (0.0); 
            FloatM filter (45e6);

            // Define Setups
            RF.DefineSetup("Setup", srcPin, RF_SOURCE_CW);
            RF.DefineSetup("Setup", msrPin, RF_MEASURE);
            RF.ResolveSetup("Setup");
            if( RFDIAG.GetSetupResolved()==false )
                throw TaskIncompleteException( "RAVENCheckPortModuleRcv Setup is invalid" );

            // Connect source to measure through the loadboard
            if(testPath[testIndex].msrMode != RF_INCIDENT)
            {
                if(RavenTrace) cout << "RF.ConnectAutoCalLoadBoard( " << srcPin << ", " << msrPin << ", RF_AUTOCAL_THRU);" << endl;
                if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
            }
            else
            {
                if(RavenTrace) cout << "RF.ConnectAutoCalLoadBoard( " << msrPin << ", RF_AUTOCAL_50OHM);" << endl;
                if( !using_sim) RF.ConnectAutoCalLoadBoard(msrPin, RF_AUTOCAL_50OHM);
            }
            TIME.Wait(ALBConnectDelay);

             //Set the source
            freq = 12e9;
            RF.SetSource (srcPin, testPath[testIndex].srcLvl, freq); 
            //TIME.Wait(SourceDelay); // delay is in MeasurePower()

            SetupDigitizer(msrPin, LOOffset);

            if( RFDumpTrace || RavenTrace) cout << "--------------------RF.SetMeasureUser(msrPin=" << msrPin << ", " << "msrMode=" << testPath[testIndex].msrMode << ", " << "maxLevel=" << maxLevel << "...)" << endl;
            RF.SetMeasureUser(
               msrPin,
               testPath[testIndex].msrMode,
               maxLevel,
               freq,
               LOOffset,
               RF_FILTER_LOW_PASS,
               filter,
               UTL_VOID,
               RF_PERFORMANCE_HIGH_LINEARITY,
               RF_SYNC_MODE_SYNCHRONOUS
               );

            // sets up the measure path for initial conditions
            RFDIAG.SetPortRcv(brickNum, portModuleNum, portNum, 
               testPath[testIndex].rcvMode, 
               0.0,                             // dsaDut, 
               testPath[testIndex].portGainBool,        // const BoolS& Gain1, 
               testPath[testIndex].rcvGainBool,          // const BoolS& Gain2,
               UTL_VOID,                        // Discriminator, not used 
               false,                           // BoolS& Gain3, not used
               false,                           // BoolS& LOTerminated, not used 
               false,                           // BoolS& LOLowFrequency,  not used
               UTL_VOID,                        // Diplexer, not used 
               0.0,                             // dsaIF,
               RF_PORT_FILTER_LP_45MHZ, 
               (testPath[testIndex].msrMode != RF_INCIDENT ? 31.5 : 0) // dsaVector
               );

            int numBricks = RFDIAG.GetNumBricks();
            if( RFDumpTrace || RavenTrace) cout << "--------------------After RFDIAG.SetPortRcv(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "portNum=" << portNum << "...)" << endl;
            if(RFDumpTrace)
                for(UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick); 
            if( RFDumpTrace || RavenTrace) cout << "------------------------------------------------------------------------------" << endl;

            //--------------------------------------------------------------------------------------------------------
            // Test.
            //--------------------------------------------------------------------------------------------------------
            FloatS1D timeData;
            FloatM refPower = MeasurePower(msrPin, LOOffset, timeData);

            if( RFDumpTrace || RavenTrace) cout << "--------------------After MeasurePower( " << msrPin << ", " << "LOOffset=" << LOOffset << ", " << "timeData=" << timeData << "...)" << endl;
            if(RFDumpTrace)
                for(UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick); 
            if( RFDumpTrace || RavenTrace) cout << "------------------------------------------------------------------------------" << endl;

            // Dlog
            testID = brickNum*10000 + portModuleNum*1000 + testIndex*1000;
            StringS limitsStr = "RAVENCheckPortModuleRcv_" + testPath[testIndex].testName;
            GetTaskLimits(limitsStr, expected, loTol, hiTol, expected, loTol, hiTol);
            if (using_sim) refPower[SITE_1] = expected;
            loLimit = expected + loTol;         
            hiLimit = expected + hiTol;         
            IO.Print(commentString, "%s Power, MsrMode %s, SrcLvl %.1f dBm, SrcPin %s, MsrPin %s ", testPath[testIndex].testName, testPath[testIndex].msrModeName, testPath[testIndex].srcLvl, srcPin.GetName(), msrPin.GetName() );
            TaskPass &= pDatalogger->DLog( testID, msrPin, refPower[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits );

            // Sweep the DSA using 4 dB steps taking measurements on every step
            if(testPath[testIndex].testName=="INPUT_DSA" || testPath[testIndex].testName=="DUT_DSA" || testPath[testIndex].testName=="VECTOR_DSA")
            {
                for (FloatS dsa = dsaRef; dsa <= 31.0; dsa += 4.0) // TBD dsa = 31.75 needed for now because current SGU only goes down to -20dBm
                {
                    if (dsa > 31.0) dsa = 31.0;

                    if(testPath[testIndex].testName=="INPUT_DSA")
                    {
                        if( RavenTrace ) cout << "RFDIAG.SetPortSrcInputDSA(srcBrickNum=" << srcBrickNum << ", " << "srcPortModuleNum=" << srcPortModuleNum << ", RF_PORT_SRC_MODE_A, dsa=" << dsa << ")" << endl;
                        RFDIAG.SetPortSrcInputDSA(srcBrickNum, srcPortModuleNum, RF_PORT_SRC_MODE_A, dsa);
                    }

                    if(testPath[testIndex].testName=="DUT_DSA")
                    {
                        if( RavenTrace ) cout << "RFDIAG.SetPortOutputDSA(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "portNum=" << portNum << ", dsa=" << dsa << ")" << endl;
                        RFDIAG.SetPortOutputDSA(brickNum, portModuleNum, portNum, dsa);
                    }

                    if(testPath[testIndex].testName=="VECTOR_DSA")
                    {
                        if( RavenTrace ) cout << "RFDIAG.SetPortVectorDSA(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "portNum=" << portNum << ", dsa=" << dsa << ")" << endl;
                        RFDIAG.SetPortVectorDSA(brickNum, portModuleNum, portNum, dsa);
                    }

                    FloatM power = MeasurePower(msrPin, LOOffset, timeData);

                    FloatS dsaAtten = refPower[SITE_1] - power[SITE_1]; 

                    // Dlog
                    testID = brickNum*10000 + portModuleNum*1000 + int(dsa)+1;
                    GetTaskLimits("RAVENCheckPortModuleRcv_DSA", expected, loTol, hiTol, expected, loTol, hiTol);
                    expected = dsa - dsaRef;
                    if (using_sim) dsaAtten = expected;
                    loLimit = expected + loTol;         
                    hiLimit = expected + hiTol;         
                    IO.Print(commentString, "%s %.2f dB ", testPath[testIndex].testName, dsa );
                    TaskPass &= pDatalogger->DLog( testID, msrPin, dsaAtten, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DB, commentString, numDigits );
                } // for (dsa

            }
        } // for ( RFCalPortFreqList::iterator calListIter...

    } //for (unsigned short testIndex = 0 ; testIndex < numTestPaths; testIndex++)

    RAVEN_TRACE("RAVENCheckPortModuleRcv::DCVTaskExecute", "EXIT")
}

// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckPortModuleRcv::TaskCleanup(bool /*is_reset*/) 
{
    RAVEN_TRACE("RAVENCheckPortModuleRcv::TaskCleanup", "ENTER")

    RAVEN_TRACE("RAVENCheckPortModuleRcv::TaskCleanup", "EXIT")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void RAVENCheckPortModuleRcv::UpdateCharParams()         
{
    RAVEN_TRACE("RAVENCheckPortModuleRcv::UpdateCharParams", "ENTER")

    RAVEN_TRACE("RAVENCheckPortModuleRcv::UpdateCharParams", "EXIT")
}

FloatS RAVENCheckPortModuleRcv::MeasurePower(PinM msrPin, FloatS LOOffset, FloatS1D& timeData)
{
    RAVEN_TRACE("RAVENCheckPortModuleRcv::MeasurePower", "")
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

void RAVENCheckPortModuleRcv::SetupDigitizer(PinM pin, FloatS LOOffset)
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


UDSTASK_CLASS(RAVENCheckPortModuleRcv)
