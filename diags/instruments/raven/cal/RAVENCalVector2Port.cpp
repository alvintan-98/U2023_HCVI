// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCalVector2Port.cpp
// Description: RAVEN DCV source file
//
#include "rf/diag/RFDiag.h"
#include <RunTimeData.hxx>

#include "RAVENCalVector2Port.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"
#include "dsp/diag/DSPDiag.h"

using namespace DCV;
using namespace RAVEN;

#define RATIO_AVG


void RAVENCalVector2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter("SelectedPairedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange 1-3.", IntS(0));
    AddCharParameter("MsrLevelBelowMax", "Max Source Level.", FloatS(0.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(64));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(64));
    AddCharParameter("OverrideFreqList", "TRUE=Overide freq list.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableDumpRawData", "TRUE=Enable.", BoolS(false));
}

void RAVENCalVector2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!IsTesterSimulated) && (TaskSetupPassed == false)) return;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);
    //TIME.EnableSystemDelays();

}

void RAVENCalVector2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!IsTesterSimulated) && (TaskSetupPassed == false)) return;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RAVENCalVector2Port");

    // Get Characterization Parameters
    GetCharParameters(); 

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RAVEN Two-Port Vector Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    bool isRavenDebugDump = getenv("RAVEN_DEBUG_DUMP");

    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    PinM    msrPin;
    PinM    msrPairedPin;

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    RAVEN_TRACE("GetPortList", "")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP);

    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("Cal Port List Has No Ports");

    IntS numPorts = numPinSets;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    FloatS sampleFreq = 704.64e3; //3.5232e6; //512e3; //180.38784e6; //
    FloatS IFfreq = 1.101e6; // 34.131e6; //
    UnsignedS numSamples = 16;
    UnsignedS complexData = 2;
    capturesPerFreqLoop = 2;
    numRatioAvgs = SelectedRatioAvgs; 
    UnsignedS capturesPerFreq = capturesPerFreqLoop * numRatioAvgs;
    UnsignedS numUtps = (int)SelectedNumUTPs;
    //FloatS captureTime = ((double)(numSamples * numUtps) / sampleFreq);
    //FloatS utpTime = ((double)(numSamples) / sampleFreq);
    //RAVEN_TRACE("captureTime = ",  captureTime)
    //RAVEN_TRACE("utpTime = ",  utpTime)
#if 0
    FloatS captureTime = (double)(numSamples)/sampleFreq*(numUtps+2);
    FloatS captureWait = captureTime/numUtps + captureTime*1.1;
    RAVEN_TRACE("captureTime = ",  captureTime)
    RAVEN_TRACE("captureWait = ",  captureWait)
#else
    FloatS captureTime = ((double)(numSamples*numUtps)/sampleFreq);
    FloatS utpTime = ((double)(numSamples)/sampleFreq);
    FloatS ddcStagesDelay = 60e-6; //8 stages //30e-6; // delay for 6 stages of decimation in HBIRD
    FloatS captureWait = utpTime * (numUtps+1) + ddcStagesDelay;
    RAVEN_TRACE("captureTime = ",  captureTime)
    RAVEN_TRACE("utpTime = ",  utpTime)
    RAVEN_TRACE("captureWait = ",  captureWait)
#endif
    printf("Cal capture_wait : %4.8f\n", (double)captureWait);

    int digM = (int)(numSamples * IFfreq / sampleFreq);
    int digN    = numSamples * complexData;
    RAVEN_TRACE("digM(num cycles/UTP) = ",  digM)
    RAVEN_TRACE("digN(num samples/UTP) = ",  digN)

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS StructureVariablesAreInitialized = false;     // Set to true if class member structured variables are initialized
    BoolS1D LBCalFactorsAreReadForPin(numPorts, false); // Set to true if AutoCalLoadBoard Cal Factors of the 3 standards have been read for pin

    TestedPortPairSet.clear();
    UnsignedS columns = 0;  // sets indexing for output data files
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;
        double myFreqs[] = {
            12e9
        }; 

        if(OverrideFreqList)
        {
            if (SelectedOverrideFreq == 0.0)
                MsrFreqs = myFreqs;
            else
                MsrFreqs.Resize(1, SelectedOverrideFreq, SV_CONTENT_LOSE);
        }
        else
        {
            MsrFreqs = freqList[SITE_1];
        }
        NumFreqs = MsrFreqs.GetSize();
        msrPin = msrPorts[0]; // TODO: currently calStruct.Ports only returns a single port, may need to loop on ports later.
        msrPairedPin = msrPairedPorts[0]; // TODO: currently calStruct.PairedPort only returns a single port, may need to loop on ports later.
        columns += 1;  // sets indexing for output data files

        // allow for selecting an individual path (skip non-selected paths)
        if(SelectedPort != 0  && msrPin.GetSlotChannel() != SelectedPort) continue;
        if(SelectedPairedPort != 0  && msrPairedPin.GetSlotChannel() != SelectedPairedPort) continue;

        UnsignedS numberOfPorts = msrPorts.GetNumPins();
        if(RavenTrace) cout << "--------------------------- CalVector2  msrPorts " << msrPorts << ", msrPairedPorts " << msrPairedPorts << ", numberOfPorts " << numberOfPorts << ", freqList " << freqList << " ----------------------- " << endl;

        if(PortPairInSet(msrPin, msrPairedPin)) continue;

        PinML msrPins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer

        // Define Setups for msrPin
        if(RavenTrace) cout << "\n--------------------------- CalVector2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;

        if(getenv("RAVEN_DCV_VEC_DEBUG_FFFMAPS"))	continue;

        // Check validity of measure pin
        if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " are not valid");

        Set_Brick_PortModule_PortPath_Variables(msrPins);

        ResizeAndInitializeStructuredVarables(numPorts, complexData);
        ReadAutoCalLoadBoardCalFactors(msrPins);

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // For each Digitizer Option
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; digitizerOption++ )
        IsDigOptionSelected.Resize(MAX_NUM_DIG_OPTIONS, false, SV_CONTENT_LOSE);  // Set to true if it is an option and it is selected
                                                                                  //for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; digitizerOption++ )
        for( int digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; ++digitizerOption )
        {
            BoolS IsDigitizerSettled = false;

            RAVEN_TRACE("NumberofDigitizers = ",  RFDIAG.GetNumDIGs())
            RAVEN_TRACE("digitizerOption = ",  digitizerOption)

            // Define Setups for source pins
            if(RavenTrace) cout << "---------------------------Define Setup " << msrPins << "----------------------- " << endl; 

            RF.DefineSetup("VectorSetup", msrPin, RF_SOURCE_CW, RF_GEN_SHARED);
            RFDIAG.DefineSetup("VectorSetup", msrPin, RF_MEASURE, RF_DIG_SAME_BOARD, digitizerOption);
            RF.DefineSetup("VectorSetup", msrPairedPin, RF_SOURCE_CW, RF_GEN_SHARED);
            RF.DefineSetup("VectorSetup", msrPairedPin, RF_MEASURE, RF_DIG_SAME_BOARD);
            RF.ResolveSetup("VectorSetup");
            if(RFDIAG.GetSetupResolved() == false) continue;

            IsDigOptionSelected[digitizerOption - 1] = true;

            UnsignedS numLoops = capturesPerFreq * NumFreqs;
            RAVEN_TRACE("NumFreqs = ",  NumFreqs)
            RAVEN_TRACE("numLoops = ",  numLoops)


            RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin); // TODO:
            RAVEN_TRACE("GeneratorID = ",  GeneratorID)
            RAVEN_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Measure Range
            // msrRange     RFRcvPathS      dsaVector   dsaIF   srcLevel
            //    1         RF_RCV_PATH_13       16.0    25.0     >  -20.0  // -10.0
            //    2         RF_RCV_PATH_12       16.0     0.0     >  -40.0  // -30.0
            //    3         RF_RCV_PATH_11       16.0     0.0     >  -55.0  // -45.0
            //    4         RF_RCV_PATH_10        0.0     0.0     <= -55.0  // -45.0
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
            for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
            {
                // allow for selecting an individual msrRange (skip non-selected msrRange)
                if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;

                IsMsrRangeSelected[msrRange - 1] = true;

                // Receive path variable
                RFRcvPathS rfMeasurePath = RFRcvPathS(RF_RCV_PATH_13 - (msrRange - 1));

                // Set Vector DSA based on path
                RF_RCV_PATH path = rfMeasurePath;
                
#if 1  // Joao's Update using Jim's table
                double dsaIF = (path == RF_RCV_PATH_13) ? 25.0 : 0.0; // RF_RCV_PATH_13
                double dsaVector = 0; // RF_RCV_PATH_10
                if ((path == RF_RCV_PATH_13) || (path == RF_RCV_PATH_12) || (path == RF_RCV_PATH_11))
                    dsaVector = 16.0; //31.0;

#elif 0 // Dave's backup - use IF DSA for vector until the vector DSA works in the hardware
                double dsaIF = 0.0; // RF_RCV_PATH_10
                double dsaVector = 0; // all paths
                if ((path == RF_RCV_PATH_13) || (path == RF_RCV_PATH_12))
                    dsaIF = 31.0;
                else if (path == RF_RCV_PATH_11)
                    dsaIF = 16.0;
#elif 0 // Dave's backup - use IF DSA + vector 
                double dsaIF = 0.0; // all paths
                double dsaVector = (path == RF_RCV_PATH_10) ? 0.0 : 4.0; // RF_RCV_PATH_10
                if ((path == RF_RCV_PATH_13) || (path == RF_RCV_PATH_12))
                    dsaIF = 31.0;
                else if (path == RF_RCV_PATH_11)
                    dsaIF = 16.0;
#endif

                for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
                {
                    if(msrRange != 2 && msrPoint == 2)
                    {
                        continue; // if not range 2, skip 2nd msr point 
                    }

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Define trigger pin and digitizer pin variables
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    RAVEN_TRACE("---------------------------Define trigger pin and digitizer pin variables ----------------------- ", "")

                    //START DownConvert Setup for Triggering**************************** DDC
                    PinML digPins =  RFDIAG.GetDIGPins(msrPin);    // "DIGHSB1AP+DIGHSB1BP+DIGHSB2AP+DIGHSB2BP+DIGHSB3AP+DIGHSB3BP+DIGHSB4AP+DIGHSB4BP"
                                                                         //if( RavenTrace )	cout << "Setup Resolved, msrPorts=" << msrPorts << ", digPins="<< digPins << endl;
                                                                         //END DownConvert Setup for Triggering**************************** DDC

                    // For isolation and thru measurements
                    for( IntS k = 0; k < 2; ++k )
                    {
                        if(k == 0) // Do Isolation Measurement
                        {
                            RF.ConnectAutoCalLoadBoard(msrPin, msrPairedPin, RF_AUTOCAL_50OHM);
                            RAVEN_TRACE("Connected port " + msrPin.GetText() + " and port " + msrPairedPin.GetText() + " to autocalibration fixture 50ohm standard",  endl)
                        }
                        else
                        {
                            RF.ConnectAutoCalLoadBoard(msrPin, msrPairedPin, RF_AUTOCAL_THRU);
                            RAVEN_TRACE("Connected port " + msrPin.GetText() + " and port " + msrPairedPin.GetText() + " to autocalibration fixture through standard",  endl)
                        }
                        if(!IsTesterSimulated) TIME.Wait(ALBConnectDelay);

                        // for forward and reverse directions
                        for( int msrDirectionInt = RF_MEAS_DIRECTION_FORWARD; msrDirectionInt <= RF_MEAS_DIRECTION_REVERSE; ++msrDirectionInt )
                        {
                            RFMeasDirModeS msrDirection = static_cast<RF_MEAS_DIRECTION_MODE>(msrDirectionInt);
                            if(RavenTrace) cout << "---------------------------Direction  " << msrDirection << "----------------------- " << endl;

                            TerminateOutputsOfAllMuxes();

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // setup digitizer for down conversion and for UTP coherent triggering via the tester sequencer with the number of loops equal to the number of frequencies*2 (one incident path and one reflect path)
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                            //FloatS ifFreq = 1.101e6;
                            //FloatS sampleFreq = 3.5232e6;
                            //UnsignedS numUtps = 512;
                            //UnsignedS capturesPerLoop = 2;
                            PinML pin = msrPin;
                            PinML paired_pin = msrPairedPin;
                            DownConvert_Connect(msrPins);
                            DownConvert_SetupForLooping(rfMeasurePath, msrPins/*paired_pin*/, NumFreqs, capturesPerFreq, IFfreq, sampleFreq, numUtps);
                            if(IsDigitizerSettled == false)
                            {
                                if(!IsTesterSimulated) TIME.Wait(DigitizerDelay);
                                IsDigitizerSettled = true;
                            }
                            //END DownConvert Setup Digitizer for frequency loop ******************************** DDC

                            // check overrange
                            BoolM1D overrange;
                            RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                            if (overrange.AnyEqual(true))
                            {
                                int overRangeCount = 0;
                                for(int i=0; i < overrange.GetSize(); ++i)
                                {              
                                    if (overrange[i] == true )
                                        ++overRangeCount;
                                }

                                cout << "OVERRANGE Before Frequency loop : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << endl;

                                // clear the ovr flag
                                for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                {
                                    DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                }
                            }

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // For each frequency capture incident and reflected measurements into digitizer memory
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            for( int freqIndex = 0; freqIndex < NumFreqs; freqIndex++ )
                            {
                                FloatS testFreq = MsrFreqs[freqIndex];

                                FloatS srcLevel = RFDIAG.GetMeasureMaxLevel(path, testFreq) -11.0*(msrPoint-1) - MsrLevelBelowMax; 

                                // setup measure
                                double maxMeasLevel = srcLevel;
                                RFDIAG.SetMeasureUser(msrPins[msrDirection == RF_MEAS_DIRECTION_FORWARD ? 0 : 1], rfMeasurePath, RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);
                                RFDIAG.SetMeasureUser(msrPins[msrDirection == RF_MEAS_DIRECTION_FORWARD ? 1 : 0], rfMeasurePath, RF_REFLECTED, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);

                                if((isRavenDebugDump || RFDumpTrace) && freqIndex == 0)
                                {
                                    cout << "---------------------------After SetMeasureUser " << msrPins << "----------------------- " << endl;
                                    printf( "-------------------------------------------------------  %s, frequency = %f \n", (msrDirection == RF_MEAS_DIRECTION_FORWARD ? "FORWARD" : "REVERSE"), (double)testFreq);
                                        for(UnsignedS brickNum = 1, ravenBrick = 3 - RFDIAG.GetNumBricks(); brickNum <= RFDIAG.GetNumBricks(); ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick);
                                    cout << "------------------------------------------------------- " << endl;
                                }

                                // setup source level using path 1

                                if(msrDirection == RF_MEAS_DIRECTION_FORWARD) 
                                    RFDIAG.SetSource(msrPin, RF_SRC_PATH_19, srcLevel, testFreq);
                                else 
                                    RFDIAG.SetSource(msrPairedPin, RF_SRC_PATH_19, srcLevel, testFreq);


                                // Set receive port to RF_PORT_RCV_MODE_REFLECTED_TERM which also sets the receive port source to isolation
                                if(msrDirection == RF_MEAS_DIRECTION_FORWARD)
                                {
                                    if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(PairedBrickNum=" << PairedBrickNum << ", " << "PairedPortModuleNum=" << PairedPortModuleNum << ", " << "Diplexer=UTL_VOID, dsaIF=" << dsaIF << ", RF_PORT_FILTER_LP_45MHZ)" << endl;
                                    RFDIAG.SetPortRcvIF(PairedBrickNum, PairedPortModuleNum, UTL_VOID, dsaIF, RF_PORT_FILTER_LP_45MHZ);

                                    if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(PairedBrickNum" << PairedBrickNum << ", " << "PairedPortModuleNum" << PairedPortModuleNum << ", " << "PairedPortModulePortNum" << PairedPortModulePortNum << ", RF_PORT_RCV_MODE_REFLECTED_TERM, dsaDUT=" << 31.5 << ", LNA1=false, dsaVector=" << dsaVector << ")" << endl;
                                    RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, false, dsaVector);
                                }
                                else
                                {
                                    if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(BrickNum=" << BrickNum << ", " << "PortModuleNum=" << PortModuleNum << ", " << "Diplexer=UTL_VOID, dsaIF=" << dsaIF << ", RF_PORT_FILTER_LP_45MHZ)" << endl;
                                    RFDIAG.SetPortRcvIF(BrickNum, PortModuleNum, UTL_VOID, dsaIF, RF_PORT_FILTER_LP_45MHZ);

                                    if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(BrickNum" << BrickNum << ", " << "PortModuleNum" << PortModuleNum << ", " << "PortModulePortNum" << PortModulePortNum << ", RF_PORT_RCV_MODE_REFLECTED_TERM, dsaDUT=" << 31.5 << ", LNA1=false, dsaVector=" << dsaVector << ")" << endl;
                                    RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED_TERM, 31.5, false, dsaVector);
                                }

                                for( int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
                                {

                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    // switch to Incident receive path
                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    SwitchToIncidentReceivePath(msrDirection, dsaIF, dsaVector);
                                    if(!IsTesterSimulated)
                                    {
                                        if(loopIndex == 0)
                                        {
                                            TIME.Wait(2e-3); //SourceDelay);
                                        }
                                        else
                                        {
                                            TIME.Wait(ReflectDelay);
                                        }
                                    }

                                    if((isRavenDebugDump || RFDumpTrace) && freqIndex == 0 && loopIndex == 0)
                                    {
                                        cout << "---------------------------SwitchToIncidentReceivePath " << msrPins << "----------------------- " << endl;
                                        printf( "-------------------------------------------------------  %s, frequency = %f \n", (msrDirection == RF_MEAS_DIRECTION_FORWARD ? "FORWARD" : "REVERSE"), (double)testFreq);
                                        for(UnsignedS brickNum = 1, ravenBrick = 3 - RFDIAG.GetNumBricks(); brickNum <= RFDIAG.GetNumBricks(); ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick);
                                        cout << "------------------------------------------------------- " << endl;
                                    }

                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    // Generate 1st trigger
                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    RFDIAG.GenerateTrigger(msrPins);
                                    ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb

                                    //if(!IsTesterSimulated) TIME.Wait(captureTime + 2 * utpTime);  // trigger resolution is 1utp
                                    TIME.Wait(captureWait);  // trigger resolution is 1utp

                                    // Check OVERRANGE flag
                                    //RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                                    if (overrange.AnyEqual(true))
                                    {
                                        int overRangeCount = 0;
                                        for(int i=0; i < overrange.GetSize(); ++i)
                                        {              
                                            if (overrange[i] == true )
                                                ++overRangeCount;
                                        }

                                        cout << "OVERRANGE After INCIDENT trigger in Frequency loop freqIndex : " << freqIndex << " , msrPins : " << msrPins << " , msrRange : " << msrRange << endl;

                                        // clear the ovr flag
                                        for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                        {
                                            DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                        }
                                    }

                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    // switch to Reflected receive path
                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    SwitchToReflectedReceivePath(msrDirection, dsaIF, dsaVector);
                                    if(!IsTesterSimulated) TIME.Wait(ReflectDelay);

                                    if((isRavenDebugDump || RFDumpTrace) && freqIndex == 0 && loopIndex == 0)
                                    {
                                        cout << "---------------------------SwitchToReflectedReceivePath " << msrPins << "----------------------- " << endl;
                                        printf( "-------------------------------------------------------  %s, frequency = %f \n", (msrDirection == RF_MEAS_DIRECTION_FORWARD ? "FORWARD" : "REVERSE"), (double)testFreq);
                                        for(UnsignedS brickNum = 1, ravenBrick = 3 - RFDIAG.GetNumBricks(); brickNum <= RFDIAG.GetNumBricks(); ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick);
                                        cout << "------------------------------------------------------- " << endl;
                                    }

                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                    // Generate 2nd trigger
                                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                                    RFDIAG.GenerateTrigger(msrPins);
                                    ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                                    //if(!IsTesterSimulated) TIME.Wait(captureTime + 2 * utpTime);
                                    if(!IsTesterSimulated) TIME.Wait(captureWait);  // trigger resolution is 1utp

                                    // Check OVERRANGE flag
                                    //RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                                    if (overrange.AnyEqual(true))
                                    {
                                        int overRangeCount = 0;
                                        for(int i=0; i < overrange.GetSize(); ++i)
                                        {              
                                            if (overrange[i] == true )
                                                ++overRangeCount;
                                        }

                                        cout << "OVERRANGE After REFLECTED trigger in Frequency loop freqIndex : " << freqIndex << " , msrPins : " << msrPins << " , msrRange : " << msrRange << endl;

                                        // clear the ovr flag
                                        for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                        {
                                            DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                        }
                                    }

                                } // for( int loopIndex

                            } // For each frequency

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Read back data from digitizer memory
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            ReadDataFromDigitizer(msrPins, msrRange, capturesPerFreq, complexData, digN, k, msrDirection);

                        } // for each msrDirection

                    } // For each Standard

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Calculate the error term matrix
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    CalculateErrorTerms(msrPins, digitizerOption, rfMeasurePath, msrPoint);

                    //--------------------------------------------------------------------------------------------------
                    // Set Vector Calibration factors
                    //-------------------------------------------------------------------------------------------------
                    // Set functions for Vector cal:
                    // RAVEN_VECTOR_TWO_PORT_ERROR_TERM,
                    //  1) CalValues[0]  = Port-1 Leakage, Real e30
                    //  2) CalValues[1]  = Port-1 Leakage, Img  e30
                    //  3) CalValues[2]  = Port-2 Leakage, Real e03
                    //  4) CalValues[3]  = Port-2 Leakage, Img  e03
                    //  5) CalValues[4]  = Port-2 Match w.r.t. Port-1, Real e22
                    //  6) CalValues[5]  = Port-2 Match w.r.t. Port-1, Img  e22
                    //  7) CalValues[6]  = Transmission Tracking w.r.t. Port-1, Real e10e32
                    //  8) CalValues[7]  = Transmission Tracking w.r.t. Port-1, Img  e10e32
                    //  9) CalValues[8]  = Port-1 Match w.r.t. Port-2, Real e11r
                    // 10) CalValues[9]  = Port-1 Match w.r.t. Port-2, Img  e11r
                    // 11) CalValues[10] = Transmission Tracking w.r.t. Port-2, Real e23e01
                    // 12) CalValues[11] = Transmission Tracking w.r.t. Port-2, Img  e23e01
                    // Keys: Port, RF Measure Range (1/2/3), Digitizer, Frequency

                    double CalValues[12];
                    double calFreq;
                    PinML digPin = RFDIAG.GetDIGPins(msrPin);
                    IntM digChanM = digPin[0].GetSlotChannel();
                    int digChan = digChanM[SITE_1];
                    IntM ch1M = msrPin.GetSlotChannel();
                    int port = ch1M[SITE_1];

                    PinML digPin2 = RFDIAG.GetDIGPins(msrPairedPin);
                    IntM digChan2M = digPin2[0].GetSlotChannel();
                    int digChan2 = digChan2M[SITE_1];

                    IntM ch2M = msrPairedPin.GetSlotChannel();
                    int pairedPort = ch2M[SITE_1];
                    for( int m = 0; m < MsrFreqs.GetSize(); m++ )
                    {
                        calFreq = MsrFreqs[m];
                        CalValues[0] = e30[m * 2];      //real
                        CalValues[1] = e30[m * 2 + 1];    //imaginary
                        CalValues[2] = e03[m * 2];      //real
                        CalValues[3] = e03[m * 2 + 1];    //imaginary
                        CalValues[4] = e22[m * 2];      //real
                        CalValues[5] = e22[m * 2 + 1];    //imaginary
                        CalValues[6] = e10e32[m * 2];   //real
                        CalValues[7] = e10e32[m * 2 + 1]; //imaginary
                        CalValues[8] = e11r[m * 2];     //real
                        CalValues[9] = e11r[m * 2 + 1];   //imaginary
                        CalValues[10] = e23e01[m * 2];  //real
                        CalValues[11] = e23e01[m * 2 + 1]; //imaginary


                        if (RavenTrace)
                        {
                            printf( "(%d,%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, pairedPort, (int)path, digChan-1, msrPoint-1,
                                                    calFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                                    CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
                        }
                        pRAVENCalObj->Set( RFFactorTypeS(RAVEN_VECTOR_TWO_PORT_ERROR_TERM), port, pairedPort, (int)path, digChan - 1, msrPoint-1, 0, 0, 0, calFreq, CalValues); 

                        // save error terms that are opposite to calibration orientation
                        // calibration os performed in one orientation (ex. ports 1 to 3) but the opposite error terms (ex. e30 and e03) are swapped for the opposite orientation (ex. ports 3 to 1)
                        CalValues[0] = e03[m * 2];      //real
                        CalValues[1] = e03[m * 2 + 1];    //imaginary
                        CalValues[2] = e30[m * 2];      //real
                        CalValues[3] = e30[m * 2 + 1];    //imaginary
                        CalValues[4] = e11r[m * 2];     //real
                        CalValues[5] = e11r[m * 2 + 1];   //imaginary
                        CalValues[6] = e23e01[m * 2];   //real
                        CalValues[7] = e23e01[m * 2 + 1]; //imaginary
                        CalValues[8] = e22[m * 2];      //real
                        CalValues[9] = e22[m * 2 + 1];    //imaginary
                        CalValues[10] = e10e32[m * 2];  //real
                        CalValues[11] = e10e32[m * 2 + 1]; //imaginary

                        if (RavenTrace)
                        {
                            printf( "(%d,%d,%d,%d,%d,%f) e03=[%f][%f] e30=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f] e22=[%f][%f] e10e32=[%f][%f]\n", pairedPort, port, (int)path, digChan-1, msrPoint-1,
                                                    calFreq, CalValues[0], CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5], CalValues[6],
                                                    CalValues[7], CalValues[8], CalValues[9], CalValues[10], CalValues[11]);
                        }
                        pRAVENCalObj->Set( RFFactorTypeS(RAVEN_VECTOR_TWO_PORT_ERROR_TERM), pairedPort, port, (int)path, digChan2 - 1, msrPoint-1, 0, 0, 0, calFreq, CalValues); 

                    }

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Convert error terms from cartesian to polar form for datalogging and ploting
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    ConvertErrorTermsToPolarForm(digitizerOption, msrRange, msrPoint);

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Datalog Error Terms
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    DatalogErrorTerms(msrPin, msrPairedPin, digitizerOption, msrRange, msrPoint);

                }// for( int msrPoint

            } // for( int msrRange

            //START DownConvert_Disconnect *********************************************** DDC
            DownConvert_Disconnect();
            //END DownConvert_Disconnect *********************************************** DDC

        } // for( UnsignedS digitizerOption

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotErrorTermsFrequencyResponse(msrPin, msrPairedPin);

        RAVEN_TRACE("Next Ports ", "")
        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "Two Port Vector Calibration time for " + columns.GetText() + " ports = " << t << endl << endl;

    // Save Cal Factors
    pRAVENCalObj->Save();

    // mark task end time
    EndTaskTimeTrace();

} // RAVENCalVector2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalVector2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    RAVEN_TRACE("RAVENCalVector2Port::TaskCleanup", "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // restore calmode
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    DSP.DeleteAllWaveforms();
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);
    //TIME.DisableSystemDelays();

}

void RAVENCalVector2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RAVENCalVector2Port::GetCharParameters()
{
    //DoSerialMeasure = true;
    calFileDir = "/tmp";

    // SelectedPort
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    SelectedPort = 0;
    if(!GetCharParameter("SelectedPort", SelectedPort))
    {
        cout << "Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    }

    if(SelectedPort < 0 || SelectedPort > 16) SelectedPort = 0;
    if(numBricks == 1)
    {
        if((SelectedPort > 0) && (SelectedPort % 2 == 0)) SelectedPort -= 0; // if selected port is even then set to odd
    }
    RAVEN_TRACE("SelectedPort = ",  SelectedPort)
    
    // SelectedPairedPort
    SelectedPairedPort = 0;
    if(!GetCharParameter("SelectedPairedPort", SelectedPairedPort))
    {
        cout << "Internal Error: Characaterization Parameter SelectedPairedPort not found" << endl;
    }

    if(SelectedPairedPort < 0 || SelectedPairedPort > 16) SelectedPairedPort = 0;
    if(numBricks == 1)
    {
        if((SelectedPairedPort > 0) && (SelectedPairedPort % 2 == 0)) SelectedPairedPort -= 0; // if selected port is even then set to odd
    }
    RAVEN_TRACE("SelectedPairedPort = ",  SelectedPairedPort)

    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > 4) SelectedMsrRange = 0;

    RAVEN_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // MsrLevelBelowMax
    MsrLevelBelowMax = 0;
    if(!GetCharParameter("MsrLevelBelowMax", MsrLevelBelowMax))
    {
        cout << "Internal Error: Characaterization Parameter MsrLevelBelowMax not found" << endl;
    }
    if(MsrLevelBelowMax < -10.0 || MsrLevelBelowMax > 10.0) MsrLevelBelowMax = 0.0;
    RAVEN_TRACE("MsrLevelBelowMax = ",  MsrLevelBelowMax)

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if(!GetCharParameter("SelectedNumUTPs", SelectedNumUTPs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 100;

    RAVEN_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // SelectedRatioAvgs
    SelectedRatioAvgs = 64;
    if(!GetCharParameter("SelectedRatioAvgs", SelectedRatioAvgs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedRatioAvgs not found" << endl;
    }
    if(SelectedRatioAvgs < 1 || SelectedRatioAvgs > 512) SelectedRatioAvgs = 64;

    RAVEN_TRACE("SelectedRatioAvgs = ",  SelectedRatioAvgs)

    // OverrideFreqList
    OverrideFreqList = false;
    if(!GetCharParameter("OverrideFreqList", OverrideFreqList))
    {
        cout << "Internal Error: Characaterization Parameter OverrideFreqList not found" << endl;
    }
    RAVEN_TRACE("OverrideFreqList = ",  OverrideFreqList)

    // SelectedOverrideFreq
    SelectedOverrideFreq = 0;
    if(!GetCharParameter("SelectedOverrideFreq", SelectedOverrideFreq))
    {
        cout << "Internal Error: Characaterization Parameter SelectedOverrideFreq not found" << endl;
    }
    if(SelectedOverrideFreq < RAVENBase::minFrequency || SelectedOverrideFreq > RAVENBase::maxFrequency) SelectedOverrideFreq = 0.0;
    RAVEN_TRACE("SelectedOverrideFreq = ",  SelectedOverrideFreq)

    // EnablePlotIncident
    EnablePlotIncident = false;
    if(!GetCharParameter("EnablePlotIncident", EnablePlotIncident))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotIncident not found" << endl;
    }
    RAVEN_TRACE("EnablePlotIncident = ",  EnablePlotIncident)

    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    RAVEN_TRACE("EnablePlot = ",  EnablePlot)

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    RAVEN_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // EnablePlotSave
    EnablePlotSave = false;
    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    RAVEN_TRACE("EnablePlotSave = ",  EnablePlotSave)

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if(!GetCharParameter("EnablePlotFileCounter", EnablePlotFileCounter))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    RAVEN_TRACE("EnablePlotFileCounter = ",  EnablePlotFileCounter)

    // EnableDumpRawData
    EnableDumpRawData = false;
    if(!GetCharParameter("EnableDumpRawData", EnableDumpRawData))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawData not found" << endl;
    }
    RAVEN_TRACE("EnableDumpRawData = ",  EnableDumpRawData)

} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resize and initialize static structured varables
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS complexData)
{
    if(RavenTrace) cout << "---------------------------ResizeAndInitializeStructuredVarables( " << numPorts << ", " << NumFreqs << ", " << complexData << ")----------------------- " << endl;
    e00.Resize(NumFreqs * 2);
    e11.Resize(NumFreqs * 2);
    e10e01.Resize(NumFreqs * 2);
    e10e32.Resize(NumFreqs * 2);
    e30.Resize(NumFreqs * 2);
    e22.Resize(NumFreqs * 2);

    e33.Resize(NumFreqs * 2);
    e11r.Resize(NumFreqs * 2);
    e22r.Resize(NumFreqs * 2);
    e23e32.Resize(NumFreqs * 2);
    e23e01.Resize(NumFreqs * 2);
    e03.Resize(NumFreqs * 2);
    deltaSstd.Resize(NumFreqs * 2);
    S11std.Resize(NumFreqs * 2);
    S21std.Resize(NumFreqs * 2);
    S12std.Resize(NumFreqs * 2);
    S22std.Resize(NumFreqs * 2);

    S11meas.Resize(NumFreqs * 2);
    S21meas.Resize(NumFreqs * 2);
    S12meas.Resize(NumFreqs * 2);
    S22meas.Resize(NumFreqs * 2);

    magS11meas.Resize(NumFreqs, 0.0);
    phaseS11meas.Resize(NumFreqs, 0.0);
    magS21meas.Resize(NumFreqs, 0.0);
    phaseS21meas.Resize(NumFreqs, 0.0);
    magS12meas.Resize(NumFreqs, 0.0);
    phaseS12meas.Resize(NumFreqs, 0.0);
    magS22meas.Resize(NumFreqs, 0.0);
    phaseS22meas.Resize(NumFreqs, 0.0);

    magS11std.Resize(NumFreqs, 0.0);
    phaseS11std.Resize(NumFreqs, 0.0);
    magS21std.Resize(NumFreqs, 0.0);
    phaseS21std.Resize(NumFreqs, 0.0);
    magS12std.Resize(NumFreqs, 0.0);
    phaseS12std.Resize(NumFreqs, 0.0);
    magS22std.Resize(NumFreqs, 0.0);
    phaseS22std.Resize(NumFreqs, 0.0);

    magE22.Resize(NumFreqs, 0.0);
    phaseE22.Resize(NumFreqs, 0.0);
    magE10E32.Resize(NumFreqs, 0.0);
    phaseE10E32.Resize(NumFreqs, 0.0);
    magE11r.Resize(NumFreqs, 0.0);
    phaseE11r.Resize(NumFreqs, 0.0);
    magE23E01.Resize(NumFreqs, 0.0);
    phaseE23E01.Resize(NumFreqs, 0.0);

    // plot variables
    xData.Resize(NumFreqs, SV_CONTENT_LOSE);
    yData.Resize(NumFreqs, SV_CONTENT_LOSE);

    currentXYdata.Resize(2, NumFreqs, SV_CONTENT_LOSE);  // XY plot series
    XYheader.Resize(2, "");

    // x-axis indices
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;

    compareXYdata.Resize(3, NumFreqs, SV_CONTENT_LOSE);  // XY plot series per port
    compareXYheader.Resize(3, "");


    // Set up sizes for 3D Arrays of S1D and S2D. (MAX_NUM_DIG_OPTIONS x MAX_NUM_MSR_RANGES)
    FloatS1D dataS1D(NumFreqs, 0.0);
    ArrayOfFloatS1D dataArrayS1D(MAX_NUM_MSR_POINTS, dataS1D);
    Array2DOfFloatS1D dataArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);

    MagS11DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseS11DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagS21DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseS21DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagS12DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseS12DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagS22DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseS22DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);

    MagE22DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseE22DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagE10E32DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseE10E32DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagE11rDataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseE11rDataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    MagE23E01DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);
    PhaseE23E01DataArray3DS1D.resize(MAX_NUM_DIG_OPTIONS, dataArray2DS1D);

//    for( UnsignedS digIdx = 0; digIdx < MAX_NUM_DIG_OPTIONS; ++digIdx )
//    {
//        MagS11DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseS11DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagS21DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseS21DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagS12DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseS12DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagS22DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseS22DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//
//        MagE22DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseE22DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagE10E32DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseE10E32DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagE11rDataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseE11rDataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        MagE23E01DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//        PhaseE23E01DataArray3DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11meas, SV_CONTENT_LOSE);
//    } // for( digIdx

} // ResizeAndInitializeStructuredVarables()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::Set_Brick_PortModule_PortPath_Variables(PinML msrPins)
{
    if(RavenTrace) cout << "---------------------------Set_Brick_PortModule_PortPath_Variables( " << msrPins << ")----------------------- " << endl;

    utl_IPinML ipins;
    utl_IPinMLIter ipinsIter;

    // determine the Brick, Port Module, and Port Path for internal pin
    ipins = UTL_GetInternalPinML(msrPins);
    for( ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
    {
        RF_PORT portInst = (RF_PORT)((*ipinsIter).GetBoardChannel());

        // determine the Brick, Port Module, and Port Path for internal pin
        if(ipinsIter == ipins.Begin())
        {
            PinIndex = (*ipinsIter).GetPinIndex(); // keys off of first pin
            BrickNum = RAVEN_BRICK_PORT(portInst);
            PortModuleNum = RAVEN_PORT_MOD(portInst);
            PortModulePortNum = RAVEN_PORT_MOD_PORT(portInst);
            PortNum = portInst;

            if(RavenTrace) cout << "BrickNum " << BrickNum << ", PortModuleNum " << PortModuleNum << ", PortModulePortNum " << PortModulePortNum << ", PortNum " << PortNum << endl;
        }
        else // determine the PairedBrick, PairedPort Module, and PairedPort Path for internal pin
        {
            PairedBrickNum = RAVEN_BRICK_PORT(portInst);
            PairedPortModuleNum = RAVEN_PORT_MOD(portInst);
            PairedPortModulePortNum = RAVEN_PORT_MOD_PORT(portInst);
            PairedPortNum = portInst;

            if(RavenTrace) cout << "PairedBrickNum " << PairedBrickNum << ", PairedPortModuleNum " << PairedPortModuleNum << ", PairedPortModulePortNum " << PairedPortModulePortNum << ", PairedPortNum " << PairedPortNum << endl;
        }
    } // for (ipinsIter
} // Set_Brick_PortModule_PortPath_Variables()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::TerminateOutputsOfAllMuxes()
{
    if(RavenTrace) cout << "---------------------------TerminateOutputsOfAllMuxes Brick" << BrickNum << " ----------------------- " << endl;

    BoolS1D termMux(4, true);
    RFDIAG.SetMuxOutputTerminated(BrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 3, termMux);  // terminateRF.ReadPower(msrPins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

    // sets up all port modules to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
    RFDIAG.ResetPort(BrickNum, 1);
    RFDIAG.ResetPort(BrickNum, 2);
    RFDIAG.ResetPort(BrickNum, 3);
    RFDIAG.ResetPort(BrickNum, 4);

    if(PairedBrickNum != BrickNum)
    {
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 3, termMux);  // terminateRF.ReadPower(msrPins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

        RFDIAG.ResetPort(PairedBrickNum, 1);
        RFDIAG.ResetPort(PairedBrickNum, 2);
        RFDIAG.ResetPort(PairedBrickNum, 3);
        RFDIAG.ResetPort(PairedBrickNum, 4);
    }
} // TerminateOutputsOfAllMuxes

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins)
{
    if(RavenTrace) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( " << msrPins << ")----------------------- " << endl;

    for( int i = 0; i < NumFreqs; i++ )
    {
        FloatM testFreq = MsrFreqs[i];
        FloatM1D twoPortCalFactor;
        RF.ReadAutoCalLoadBoardFactors(msrPins[0], msrPins[1], RF_AUTOCAL_THRU, testFreq, twoPortCalFactor, UTL_VOID);
        S11std[2 * i] = twoPortCalFactor[SITE_1][0];
        S11std[2 * i + 1] = twoPortCalFactor[SITE_1][1];
        S21std[2 * i] = twoPortCalFactor[SITE_1][2];
        S21std[2 * i + 1] = twoPortCalFactor[SITE_1][3];
        S12std[2 * i] = twoPortCalFactor[SITE_1][4];      // Check where S21 and S12 are
        S12std[2 * i + 1] = twoPortCalFactor[SITE_1][5];
        S22std[2 * i] = twoPortCalFactor[SITE_1][6];
        S22std[2 * i + 1] = twoPortCalFactor[SITE_1][7];

    }
} // ReadAutoCalLoadBoardCalFactors


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::SwitchToIncidentReceivePath(RFMeasDirModeS msrDirection, FloatS dsaIF, FloatS dsaVector)
{
    if(RavenTrace) cout << "---------------------------SwitchToIncidentReceivePath( msrDirection=" << msrDirection << ",dsaIF=" << dsaIF << ", dsaVector=" << dsaVector << ")----------------------- " << endl;

    if(msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(BrickNum" << BrickNum << ", " << "PortModuleNum" << PortModuleNum << ", " << "PortModulePortNum" << PortModulePortNum << ", RF_PORT_RCV_MODE_INCIDENT, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_INCIDENT, 4.0, false, dsaVector);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(PairedBrickNum" << PairedBrickNum << ", " << "PairedPortModuleNum" << PairedPortModuleNum << ", " << "PairedPortModulePortNum" << PairedPortModulePortNum << ", RF_PORT_RCV_MODE_INCIDENT, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_INCIDENT, 4.0, false, dsaVector);
    }
} // SwitchToIncidentReceivePath()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup port and paired-port measure range, mearure direction (forward/reverse), reflected output DSA set to 4 dB
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::SwitchToReflectedReceivePath(RFMeasDirModeS msrDirection, FloatS dsaIF, FloatS dsaVector)
{

    if(RavenTrace) cout << "---------------------------SwitchToReflectedReceivePath( msrDirection=" << msrDirection << ",dsaIF=" << dsaIF << ", dsaVector=" << dsaVector <<")----------------------- " << endl;

    if(msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(BrickNum" << BrickNum << ", " << "PortModuleNum" << PortModuleNum << ", " << "PortModulePortNum" << PortModulePortNum << ", RF_PORT_RCV_MODE_REFLECTED_SRC, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED_SRC, 4.0, false, dsaVector);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(PairedBrickNum" << PairedBrickNum << ", " << "PairedPortModuleNum" << PairedPortModuleNum << ", " << "PortModulePortNum" << PortModulePortNum << ", RF_PORT_RCV_MODE_REFLECTED_SRC, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED_SRC, 4.0, false, dsaVector);
    }
} // SwitchToReflectedReceivePath()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::ReadDataFromDigitizer(PinML msrPins, IntS msrRange, UnsignedS capturesPerFreq, UnsignedS complexData, int digN, IntS stdIndex, RFMeasDirModeS msrDirection)
{
    if(RavenTrace) cout << "---------------------------ReadDataFromDigitizer( " << msrPins << ", capturesPerFreq " << capturesPerFreq << ", NumFreqs " << NumFreqs << ", digN=" << digN << ")----------------------- " << endl;

    PinM pin = msrPins[0];
    PinM pin_paired = msrPins[1];
    UnsignedS numSamples = digN / complexData;
    FloatS1D incident(complexData * NumFreqs, 0.0);
    FloatS1D reflected(complexData * NumFreqs, 0.0);
    FloatS1D transmission(complexData * NumFreqs, 0.0);
    FloatS1D magIncident(NumFreqs, 0.0);
    FloatS1D phaseIncident(NumFreqs, 0.0);
    FloatS1D magTransmission(NumFreqs, 0.0);
    FloatS1D phaseTransmission(NumFreqs, 0.0);
    FloatS1D magReflected(NumFreqs, 0.0);
    FloatS1D phaseReflected(NumFreqs, 0.0);
    FloatS1D fArraySV(digN * capturesPerFreq * NumFreqs, 0.0);
    FloatS1D fArray2SV(digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM1D d1ArraySV(digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM1D d2ArraySV(digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM1D simDataM1D(digN * capturesPerFreq * NumFreqs, 0.1);
    FloatS1D S11Ratio(digN);
    FloatS1D S21Ratio(digN);
    FloatS1D S12Ratio(digN);
    FloatS1D S22Ratio(digN);
    FloatS1D incidentData(digN);
    FloatS1D transmissionData(digN);
    FloatS1D reflectedData(digN);
    FloatS1D S11polar(complexData * NumFreqs, 0.0);
    FloatS1D S21polar(complexData * NumFreqs, 0.0);
    FloatS1D S12polar(complexData * NumFreqs, 0.0);
    FloatS1D S22polar(complexData * NumFreqs, 0.0);
    StringS calStdString = (stdIndex == 0 ? "Isolation" : "Thru");
    StringS directionString = (msrDirection == RF_MEAS_DIRECTION_FORWARD ? "Forward" : "Reverse");


    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM waitStatus1 = RF.Wait(pin);
    BoolM waitStatus2 = RF.Wait(pin_paired);
    if(waitStatus1 == false && waitStatus2 == false)
    {
        RF.ReadTimeDomain(pin, RF_DATA_RAW, d1ArraySV, simDataM1D);
        if(RavenTrace) cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", d1ArraySV " << d1ArraySV << ");" << endl;
        RF.ReadTimeDomain(pin_paired, RF_DATA_RAW, d2ArraySV, simDataM1D);
        if(RavenTrace) cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", d2ArraySV " << d2ArraySV << ");" << endl;
    }

    // Check to see if we have valid data from digitizer
    if(d1ArraySV == 0.0 || d2ArraySV == 0.0) DigitizerDataIsValid = false; 
    else DigitizerDataIsValid = true;


    fArraySV = (msrDirection == RF_MEAS_DIRECTION_FORWARD ? d1ArraySV[SITE_1] : d2ArraySV[SITE_1]);
    fArray2SV = (msrDirection == RF_MEAS_DIRECTION_FORWARD ? d2ArraySV[SITE_1] : d1ArraySV[SITE_1]);

    if(EnableDumpRawData)
    {
        cout << "\nRaw capture fArraySV : msrPins " << msrPins[0] << "-" << msrPins[1] << " : " << msrDirection  << " : " << calStdString << " : Range" << msrRange.GetText() << endl;
        cout << "NumFreqs " << NumFreqs << " : " << "numRatioAvgs " << numRatioAvgs << " : " << "digN " << digN << " : " << "capturesPerFreqLoop " << capturesPerFreqLoop << endl;
        cout << "Re \tIm  " << endl;
        for(int i=0; i < fArraySV.GetSize()/2; ++i)
        {
            cout << fArraySV[i*2] << "\t " << fArraySV[i*2+1] << endl;
        }
        cout << "\nRaw capture fArray2SV : msrPins " << msrPins[0] << "-" << msrPins[1] << " : " << msrDirection   << " : " << calStdString << " : Range" << msrRange.GetText() << endl;
        cout << "NumFreqs " << NumFreqs << " : " << "numRatioAvgs " << numRatioAvgs << " : " << "digN " << digN << " : " << "capturesPerFreqLoop " << capturesPerFreqLoop << endl;
        cout << "Re \tIm  " << endl;
        for(int i=0; i < fArray2SV.GetSize()/2; ++i)
        {
            cout << fArray2SV[i*2] << "\t " << fArray2SV[i*2+1] << endl;
        }
    }

    unsigned short numSamplesPerDirection = digN * 2 * NumFreqs * numRatioAvgs;
    //printf( "\nSamplesPerDirection = %d, \tdigN*2*freqs = %d, \tRatioLoops = %d\n", numSamplesPerDirection, digN * 2 * (int)NumFreqs, (unsigned short)numRatioAvgs ); 
    //printf( "\nDir, \tFreq, \tLoop, \tStart, \tStop\n");
    IntS startDex, stopDex, stepDex;
    for( int j = 0; j < NumFreqs; j++ )
    {
        // Sum i and q for incident, transmission, and reflected over the number of loops
        FloatS1D IncidentLoopSum(2);
        FloatS1D TransmissionLoopSum(2);
        FloatS1D ReflectedLoopSum(2);
        FloatS1D S11RatioLoopAvg(2);
        FloatS1D S21RatioLoopAvg(2);
        FloatS1D S12RatioLoopAvg(2);
        FloatS1D S22RatioLoopAvg(2);
        for( int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
        {
            startDex = digN * capturesPerFreqLoop * (loopIndex + j * numRatioAvgs);
            stopDex =  startDex + digN - 2;

            //printf( "%d, \t%d, \t%d, \t%d, \t%d\n", (int)msrDirection, j, loopIndex, (int)startDex, (int)stopDex);

            incidentData = fArraySV.Slice(startDex, stopDex + 1);
            transmissionData = fArray2SV.Slice(startDex, stopDex + 1);

            FloatS rssIncident = MATH.Sqrt( MATH.SumOfSquares(incidentData)/numSamples);
            if(rssIncident < 0.02)
            {
                IO.Print(IO.Stdout, "\n");
                IO.Print(IO.Stdout, "***********************************\n");
                std::cout << "RSS of Raw Incident Data below 0.02 V " << rssIncident << " : msrPin " << msrPins[0] << " : " << calStdString << " : Range" << msrRange.GetText() << " freq= " << MsrFreqs[j] << std::endl;
                IO.Print(IO.Stdout, "***********************************\n");
                IntM slotNum = msrPins[0].GetSlotNumber();
                TaskPass &= pDatalogger->DLogFailMessage((int)slotNum[SITE_1], 0, msrRange*10000+(static_cast<unsigned int>(static_cast<int>(MsrFreqs[j] / FloatS(1e6)))), "RSS of Raw Incident Data below 0.02 V", "");
                throw TaskIncompleteException("Task Aborted RSS of Raw Incident Data below 0.02 V");
            }

            FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
            FloatS1D complexPowerFFTTransmission = MATH.ComplexPowerFFT(transmissionData);
            complexPowerFFTIncident = UTL_MATH::Log(complexPowerFFTIncident * 10.0 + 1e-21) * 10.0;
            complexPowerFFTTransmission = UTL_MATH::Log(complexPowerFFTTransmission * 10.0 + 1e-21) * 10.0;

            if(stdIndex > 0)
            {
                reflectedData = fArraySV.Slice(startDex + digN, stopDex + digN + 1);
                FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                complexPowerFFTReflected = UTL_MATH::Log(complexPowerFFTReflected * 10.0 + 1e-21) * 10.0;
            }

            // Sum the complex ratios over the number of samples
            FloatS1D S11RatioSamplesAvg(2);
            FloatS1D S21RatioSamplesAvg(2);
            FloatS1D S12RatioSamplesAvg(2);
            FloatS1D S22RatioSamplesAvg(2);
            for(IntS n = 0; n < numSamples; ++n)
            {
                IncidentLoopSum[0] += incidentData[n*2];
                IncidentLoopSum[1] += incidentData[n*2+1];
                TransmissionLoopSum[0] += transmissionData[n*2];
                TransmissionLoopSum[1] += transmissionData[n*2+1];
                if(stdIndex > 0)
                {
                    ReflectedLoopSum[0] += reflectedData[n*2];
                    ReflectedLoopSum[1] += reflectedData[n*2+1];
                }
            } // for(IntS n = 0; n < numSamples; ++n)

        } // for( int loopIndex

        // Compute the complex ratios over the number of ratio loops
        if(msrDirection == RF_MEAS_DIRECTION_FORWARD)
        {
            if(stdIndex > 0)
            {
                S11RatioLoopAvg = MATH.ComplexDivide(ReflectedLoopSum, IncidentLoopSum);
                S11meas[j*2] = S11RatioLoopAvg[0];
                S11meas[j*2+1] = S11RatioLoopAvg[1];
            }
            S21RatioLoopAvg = MATH.ComplexDivide(TransmissionLoopSum, IncidentLoopSum);
            S21meas[j*2] = S21RatioLoopAvg[0];    
            S21meas[j*2+1] = S21RatioLoopAvg[1];  
        }
        else
        {
            if(stdIndex > 0)
            {
                S22RatioLoopAvg = MATH.ComplexDivide(ReflectedLoopSum, IncidentLoopSum);
                S22meas[j*2] = S22RatioLoopAvg[0];
                S22meas[j*2+1] = S22RatioLoopAvg[1];
            }
            S12RatioLoopAvg = MATH.ComplexDivide(TransmissionLoopSum, IncidentLoopSum);
            S12meas[j*2] = S12RatioLoopAvg[0];    
            S12meas[j*2+1] = S12RatioLoopAvg[1];  
        }

    } // for( int j = 0; j < NumFreqs; j++ )

    if(msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        // forward model measurements
        if(stdIndex == 0) // Do Isolation Measurement
            e30 = S21meas; // direct Measure
    }
    else
    {
        // reverse model measurements
        if(stdIndex == 0) // Do Isolation Measurement
            e03 = S12meas; // direct Measure
    }

} // ReadDataFromDigitizer()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::CalculateErrorTerms(PinML msrPins, UnsignedS digOption, RFRcvPathS rfMeasurePath, int msrPoint)
{
    if(RavenTrace) cout << "---------------------------CalculateErrorTerms( " << msrPins << ", digOpt" << digOption << ", "<< rfMeasurePath << ", msrPoint" << msrPoint << ")----------------------- " << endl;

    FloatS1D complexArray1(NumFreqs * 2, 0.0);
    FloatS1D complexArray2(NumFreqs * 2, 0.0);
    FloatS1D complexArray3(NumFreqs * 2, 0.0);
    FloatS1D complexArray4(NumFreqs * 2, 0.0);
    FloatS1D complexArray5(NumFreqs * 2, 0.0);  // initializes to zeros
    ArraySet(0, NumFreqs * 2 - 2, 2, complexArray5, 1.0);  // creates complex array of (1,0)

    // Receive path variable
    RF_RCV_PATH path = rfMeasurePath;

    // get msr pins
    utl_IPinML pins = UTL_GetInternalPinML(msrPins);

    // loop pins
    utl_IPinMLIter i_pin;
    for( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
    {
        // get port #
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int pin_index = (*i_pin).GetPinIndex();

        // Read 1-port error terms
        for( int i = 0; i < NumFreqs; i++ )
        {
            // read cal factors
            double *terms;
            double sim_term[6] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 };

            if(IsTesterSimulated)
            {
                terms = sim_term;
            }
            else
            {
                terms = pRAVENCalObj->Get( RFFactorTypeS(RAVEN_VECTOR_ONE_PORT_ERROR_TERM), port, (int)path, msrPoint-1, 0, 0, 0, 0, 0, MsrFreqs[i]);
                if (RavenTrace)
                {
                    printf( "(%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, (int)path, msrPoint-1, MsrFreqs[i], terms[0],
                                            terms[1], terms[2], terms[3], terms[4], terms[5]);
                }
            }

            if(i_pin == pins.Begin())
            {
                // check if valid
                if(terms[0] != TR_NO_FLOAT)
                {
                    // save error terms
                    e00[2 * i] =        terms[0];
                    e00[2 * i + 1] =      terms[1];
                    e11[2 * i] =        terms[2];
                    e11[2 * i + 1] =      terms[3];
                    e10e01[2 * i] =     terms[4];
                    e10e01[2 * i + 1] =   terms[5];
                }
            }
            else // paired port
            {
                // check if valid
                if(terms[0] != TR_NO_FLOAT)
                {
                    // save error terms
                    e33[2 * i] =        terms[0];
                    e33[2 * i + 1] =      terms[1];
                    e22r[2 * i] =       terms[2];
                    e22r[2 * i + 1] =     terms[3];
                    e23e32[2 * i] =     terms[4];
                    e23e32[2 * i + 1] =   terms[5];
                }
            }
        } // for( int i

    } // for (i_pin = pins.Begin()

    // Calculate deltaS
    ComplexMultiply(NumFreqs * 2, S11std, S22std, complexArray1);
    ComplexMultiply(NumFreqs * 2, S12std, S21std, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray1, complexArray2, deltaSstd);  // Through Standard S matrix Determinant

    // Calculate e22
    ComplexSubtract(NumFreqs * 2, S11meas, e00, complexArray1);  //(S11m-e00)
    ComplexMultiply(NumFreqs * 2, e11, S11std, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray5, complexArray2, complexArray2);  //(1-e11*S11)
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray2, complexArray4);  //(S11m-e00)*(1-e11*S11)
    ComplexMultiply(NumFreqs * 2, S11std, e10e01, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray4, complexArray2, complexArray3);  //(S11m-e00)*(1-e11*S11)-S11*e10e01
    ComplexMultiply(NumFreqs * 2, e11, deltaSstd, complexArray2);
    ComplexSubtract(NumFreqs * 2, S22std, complexArray2, complexArray4); //(S22-e11*deltaS) the negative of this term will be used in e10e32 calc
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray4, complexArray2); //(S11m-e00)*(S22-e11*deltaS)
    ComplexMultiply(NumFreqs * 2, deltaSstd, e10e01, complexArray1);
    ComplexSubtract(NumFreqs * 2, complexArray2, complexArray1, complexArray2); //(S11m-e00)*(S22-e11*deltaS)-deltaS*e10e01
    ComplexDivide(NumFreqs * 2, complexArray3, complexArray2, e22);

    // Calculate e10e32
    ComplexSubtract(NumFreqs * 2, S21meas, e30, complexArray1);  //(S21m-e00)
    ComplexMultiply(NumFreqs * 2, e11, S11std, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray5, complexArray2, complexArray2); //(1-e11*S11)
    ComplexMultiply(NumFreqs * 2, e22, complexArray4, complexArray3); //e22*(S22-e11*deltaS)
    ComplexSubtract(NumFreqs * 2, complexArray2, complexArray3, complexArray4); //(1-e11*S11)-e22*(S22-e11*deltaS)
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray4, e10e32);
    ComplexDivide(NumFreqs * 2, e10e32, S21std, e10e32);

    // Calculate e11r
    ComplexSubtract(NumFreqs * 2, S22meas, e33, complexArray1);  //(S22m-e33)
    ComplexMultiply(NumFreqs * 2, e22r, S22std, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray5, complexArray2, complexArray2);  //(1-e22r*S22)
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray2, complexArray4);  //(S22m-e33)*(1-e22r*S22)
    ComplexMultiply(NumFreqs * 2, S22std, e23e32, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray4, complexArray2, complexArray3);  //(S22m-e33)*(1-e22r*S22)-S22*e23e32
    ComplexMultiply(NumFreqs * 2, e22r, deltaSstd, complexArray2);
    ComplexSubtract(NumFreqs * 2, S11std, complexArray2, complexArray4); //(S11-e22r*deltaS) the negative of this term will be used in e23e01 calc
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray4, complexArray2); //(S22m-e33)*(S11-e22r*deltaS)
    ComplexMultiply(NumFreqs * 2, deltaSstd, e23e32, complexArray1);
    ComplexSubtract(NumFreqs * 2, complexArray2, complexArray1, complexArray2); //(S22m-e33)*(S11-e22r*deltaS)-deltaS*e23e32
    ComplexDivide(NumFreqs * 2, complexArray3, complexArray2, e11r);

    // Calculate e23e01
    ComplexSubtract(NumFreqs * 2, S12meas, e03, complexArray1);  //(S12m-e03)
    ComplexMultiply(NumFreqs * 2, e22r, S22std, complexArray2);
    ComplexSubtract(NumFreqs * 2, complexArray5, complexArray2, complexArray2); //(1-e22r*S22)
    ComplexMultiply(NumFreqs * 2, e11r, complexArray4, complexArray3); //e11r*(S11-e22r*deltaS)
    ComplexSubtract(NumFreqs * 2, complexArray2, complexArray3, complexArray4); //(1-e22r*S22)-e11r*(S11-e22r*deltaS)
    ComplexMultiply(NumFreqs * 2, complexArray1, complexArray4, e23e01);
    ComplexDivide(NumFreqs * 2, e23e01, S12std, e23e01);

} // CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::ConvertErrorTermsToPolarForm(UnsignedS digOption, int msrRange, int msrPoint)
{
    if(RavenTrace) cout << "---------------------------ConvertErrorTermsToPolarForm( " << NumFreqs << ")----------------------- " << endl;

    // Check to see if we have valid data from digitizer
    if(DigitizerDataIsValid)
    {
        for( int m = 0; m < NumFreqs; m++ )
        {
            magS11meas[m] = (S11meas[2 * m] * S11meas[2 * m] + S11meas[2 * m + 1] * S11meas[2 * m + 1]) + 1e-21;
            phaseS11meas[m] = atan2(S11meas[2 * m + 1], S11meas[2 * m]);
            magS21meas[m] = (S21meas[2 * m] * S21meas[2 * m] + S21meas[2 * m + 1] * S21meas[2 * m + 1]) + 1e-21;
            phaseS21meas[m] = atan2(S21meas[2 * m + 1], S21meas[2 * m]);
            magS12meas[m] = (S12meas[2 * m] * S12meas[2 * m] + S12meas[2 * m + 1] * S12meas[2 * m + 1]) + 1e-21;
            phaseS12meas[m] = atan2(S12meas[2 * m + 1], S12meas[2 * m]);
            magS22meas[m] = (S22meas[2 * m] * S22meas[2 * m] + S22meas[2 * m + 1] * S22meas[2 * m + 1]) + 1e-21;
            phaseS22meas[m] = atan2(S22meas[2 * m + 1], S22meas[2 * m]);

            magS11std[m] = (S11std[2 * m] * S11std[2 * m] + S11std[2 * m + 1] * S11std[2 * m + 1]) + 1e-21;
            phaseS11std[m] = atan2(S11std[2 * m + 1], S11std[2 * m]);
            magS21std[m] = (S21std[2 * m] * S21std[2 * m] + S21std[2 * m + 1] * S21std[2 * m + 1]) + 1e-21;
            phaseS21std[m] = atan2(S21std[2 * m + 1], S21std[2 * m]);
            magS12std[m] = (S12std[2 * m] * S12std[2 * m] + S12std[2 * m + 1] * S12std[2 * m + 1]) + 1e-21;
            phaseS12std[m] = atan2(S12std[2 * m + 1], S12std[2 * m]);
            magS22std[m] = (S22std[2 * m] * S22std[2 * m] + S22std[2 * m + 1] * S22std[2 * m + 1]) + 1e-21;
            phaseS22std[m] = atan2(S22std[2 * m + 1], S22std[2 * m]);

            magE22[m] = (e22[2 * m] * e22[2 * m] + e22[2 * m + 1] * e22[2 * m + 1]) + 1e-21;
            phaseE22[m] = atan2(e22[2 * m + 1], e22[2 * m]);
            magE10E32[m] = (e10e32[2 * m] * e10e32[2 * m] + e10e32[2 * m + 1] * e10e32[2 * m + 1]) + 1e-21;
            phaseE10E32[m] = atan2(e10e32[2 * m + 1], e10e32[2 * m]);
            magE11r[m] = (e11r[2 * m] * e11r[2 * m] + e11r[2 * m + 1] * e11r[2 * m + 1]) + 1e-21;
            phaseE11r[m] = atan2(e11r[2 * m + 1], e11r[2 * m]);
            magE23E01[m] = (e23e01[2 * m] * e23e01[2 * m] + e23e01[2 * m + 1] * e23e01[2 * m + 1]) + 1e-21;
            phaseE23E01[m] = atan2(e23e01[2 * m + 1], e23e01[2 * m]);
        }

        ArrayLog10(NumFreqs, magS11meas, magS11meas);
        ArrayLog10(NumFreqs, magS21meas, magS21meas);
        ArrayLog10(NumFreqs, magS12meas, magS12meas);
        ArrayLog10(NumFreqs, magS22meas, magS22meas);

        ArrayScalarMultiply(NumFreqs, magS11meas, 10.0, magS11meas);
        ArrayScalarMultiply(NumFreqs, magS21meas, 10.0, magS21meas);
        ArrayScalarMultiply(NumFreqs, magS12meas, 10.0, magS12meas);
        ArrayScalarMultiply(NumFreqs, magS22meas, 10.0, magS22meas);

        ArrayLog10(NumFreqs, magS11std, magS11std);
        ArrayLog10(NumFreqs, magS21std, magS21std);
        ArrayLog10(NumFreqs, magS12std, magS12std);
        ArrayLog10(NumFreqs, magS22std, magS22std);

        ArrayScalarMultiply(NumFreqs, magS11std, 10.0, magS11std);
        ArrayScalarMultiply(NumFreqs, magS21std, 10.0, magS21std);
        ArrayScalarMultiply(NumFreqs, magS12std, 10.0, magS12std);
        ArrayScalarMultiply(NumFreqs, magS22std, 10.0, magS22std);

        ArrayLog10(NumFreqs, magE22, magE22);
        ArrayLog10(NumFreqs, magE10E32, magE10E32);
        ArrayLog10(NumFreqs, magE11r, magE11r);
        ArrayLog10(NumFreqs, magE23E01, magE23E01);

        ArrayScalarMultiply(NumFreqs, magE22, 10.0, magE22);
        ArrayScalarMultiply(NumFreqs, magE10E32, 10.0, magE10E32);
        ArrayScalarMultiply(NumFreqs, magE11r, 10.0, magE11r);
        ArrayScalarMultiply(NumFreqs, magE23E01, 10.0, magE23E01);

        MagS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magS11meas;
        PhaseS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseS11meas;
        MagS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magS21meas;
        PhaseS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseS21meas;
        MagS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magS12meas;
        PhaseS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseS12meas;
        MagS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magS22meas;
        PhaseS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseS22meas;

        MagE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magE22;
        PhaseE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseE22;
        MagE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magE10E32;
        PhaseE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseE10E32;
        MagE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magE11r;
        PhaseE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseE11r;
        MagE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = magE23E01;
        PhaseE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = phaseE23E01;
    }
    else // Invalid data
    {
        // should cause a failure if ReadTimeDomain returns 0.0
        MagS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;

        MagE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        MagE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
        PhaseE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] = -1000.0;
    }



} // ConvertErrorTermsToPolarForm()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::PlotErrorTermsFrequencyResponse(PinM msrPin, PinM msrPairedPin)
{

    if(RavenTrace) cout << "---------------------------PlotErrorTermsFrequencyResponse( " << msrPin << ", " << msrPairedPin << ", " << NumFreqs << ")----------------------- " << endl;

    if(EnableUnWrapPhase)
    {
        PhaseUnwrap(NumFreqs, phaseS11std, phaseS11std);
        PhaseUnwrap(NumFreqs, phaseS21std, phaseS21std);
        PhaseUnwrap(NumFreqs, phaseS12std, phaseS12std);
        PhaseUnwrap(NumFreqs, phaseS22std, phaseS22std);

        for( UnsignedS digOption = 1; digOption <= MAX_NUM_DIG_OPTIONS; ++digOption )
        {
            if(IsDigOptionSelected[digOption - 1] == false) continue;

            for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
            {
                if(IsMsrRangeSelected[msrRange - 1] == false) continue;

                for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
                {
                    if(msrRange != 2 && msrPoint == 2)
                    {
                        continue; // if not range 2, skip 2nd msr point 
                    }
                    PhaseUnwrap(NumFreqs, PhaseS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseS11DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseS21DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseS12DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseS22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);

                    PhaseUnwrap(NumFreqs, PhaseE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1], PhaseE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1]);

                } // for( int msrPoint
            } // for( msrRange
        } // for( UnsignedS digOption
    }

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E22 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY3DArrayOfFloatS1D(
       MagE22DataArray3DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E22MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Mag",                     // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY3DArrayOfFloatS1D(
       PhaseE22DataArray3DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E22PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Phase",                   // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E10E32 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY3DArrayOfFloatS1D(
       MagE10E32DataArray3DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E10E32MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Mag",                  // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY3DArrayOfFloatS1D(
       PhaseE10E32DataArray3DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E10E32PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Phase",                // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E11r Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY3DArrayOfFloatS1D(
       MagE11rDataArray3DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E11rMagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Mag",                    // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY3DArrayOfFloatS1D(
       PhaseE11rDataArray3DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E11rPhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Phase",                  // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E23E01 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY3DArrayOfFloatS1D(
       MagE23E01DataArray3DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E23E01MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Mag",                  // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY3DArrayOfFloatS1D(
       PhaseE23E01DataArray3DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
       "E23E01PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Phase",                // SeriesPrefix,
       "DigOption",                   // SeriesPrefix1,
       "MsrRng",                      // SeriesPrefix2,
       "pt",                          // SeriesPrefix3,
       IsDigOptionSelected,           // Dimension Selection BoolS1D,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );


} // PlotErrorTermsFrequencyResponse()

void RAVENCalVector2Port::PlotXY3DArrayOfFloatS1D(
   Array3DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > ArrayDOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // SeriesPrefix1,
   const StringS& seriesDim2Prefix,    // SeriesPrefix2,
   const StringS& seriesDim3Prefix,    // SeriesPrefix3,
   const BoolS1D& IsDim1Selected,      // Dimension1 Selection BoolS1D,
   const BoolS1D& IsDim2Selected,      // Dimension2 Selection BoolS1D,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim4Size = inArray[0][0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[0].size(); ++dim2Option )
        {
            if(IsDim2Selected[dim2Option - 1] == false) continue;

            ++ySize;    // keeps track of the number of series to plot

            for( UnsignedS dim3Option = 1; dim3Option <= inArray[0][0].GetSize(); ++dim3Option )
            {
                if(dim3Option == 2 && dim2Option != 2) continue;

                ++ySize;    // keeps track of the number of series to plot
            } // for( dim3Option

        } // for( dim2Option
    } // for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize, dim4Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = seriesDescription;
    svRow2Column(xData, currentXYdata, xyDataIdx);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[0].size(); ++dim2Option )
        {
            if(IsDim2Selected[dim2Option - 1] == false) continue;

            for( UnsignedS dim3Option = 1; dim3Option <= inArray[0][0].GetSize(); ++dim3Option )
            {
                if(dim3Option == 2 && dim2Option != 2) continue;

                XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText() + " " + seriesDim2Prefix + dim2Option.GetText() + " " + seriesDim3Prefix + dim3Option.GetText();
                svRow2Column(inArray[dim1Option - 1][dim2Option - 1][dim3Option - 1], currentXYdata, xyDataIdx);
            }
        } // for( dim2Option
    } // for( UnsignedS dim1Option

    if(EnablePlot)
    {
        GNUPlotSV   plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/CalVector2Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalVector2Port_") + plotFileName + PlotFileCountString + ".txt");

} // PlotXY3DArrayOfFloatS1D()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector2Port::DatalogErrorTerms(PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, int msrPoint)
{
    if(RavenTrace) cout << "---------------------------DatalogErrorTerms( " << msrPin << ", " << msrPairedPin << ", digOption=" << digOption << ", msrRange=" << msrRange << ", " << MsrFreqs << ")----------------------- " << endl;

    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    mHzindex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;

    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    if(MagE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1] == -1000.0)
    {
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 0, 0, 0, 1, 0);
        GetTaskLimits("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "Invalid Digitizer Data: %s, %s, rng%i", digInfoString, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][0], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        return;
    }

    GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);

    // Datalog
    for( int m = 0; m < MsrFreqs.GetSize(); m++ )
    {
        mHzindex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e6)); if(mHzindex > 7999) mHzindex = 7999;
        // E22 magnitude
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex);
        GetTaskLimits("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Magnitude,        %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E22 phase
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex);
        GetTaskLimits("E22_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Phase radians,    %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE22DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E10E32 magnitude
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex);
        GetTaskLimits("E10E32_Magnitude ", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Magnitude,     %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E10E32 phase
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex);
        GetTaskLimits("E10E32_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Phase radians, %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE10E32DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E11r magnitude
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 5, 0, 0, 0, mHzindex);
        GetTaskLimits("E11r_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Magnitude,       %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E11r phase
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 6, 0, 0, 0, mHzindex);
        GetTaskLimits("E11r_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Phase radians,   %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE11rDataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
        // E23E01 magnitude
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 7, 0, 0, 0, mHzindex);
        GetTaskLimits("E23E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Magnitude,     %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, MagE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
        // E23E01 phase
        dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 8, 0, 0, 0, mHzindex);
        GetTaskLimits("E23E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Phase radians, %s, rng%i pt%i, %s, %iMHz, ", msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
        TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, PhaseE23E01DataArray3DS1D[digOption - 1][msrRange - 1][msrPoint - 1][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
    }
} // DatalogErrorTerms()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RAVENCalVector2Port::PortPairInSet(PinM msrPin, PinM msrPairedPin)
{
    PortPair p1((const char *)msrPin.GetName(), (const char *)msrPairedPin.GetName());

    if(TestedPortPairSet.count(p1) > 0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortPairSet.insert(p1);   // insert pair to be tested
        TestedPortPairSet.insert(make_pair(p1.second, p1.first));    // insert reverse orientatio of pair to be tested
        return false;    // return false so that pair is tested
                         //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }

} // PortPairInSet

bool RAVENCalVector2Port::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
{
    bool rtnBool = true;
    UnsignedS       slot;
    UnsignedS       channel;
    BoolM1D         IsSysCoaxM1D;
    StringS         coaxS;
    StringS         digInfoString1;
    StringS         digInfoString2;

    if(RFDIAG.GetSetupResolved())
    {
        PinML msrPins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
        PinML digPins = RFDIAG.GetDIGPins(msrPins);
        utl_IPinML      ipins = UTL_GetInternalPinML(digPins);
        for( utl_IPinMLIter  ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
        {
            // pin
            if(ipinsIter == ipins.Begin())
            {
                slot = (*ipinsIter).GetBoardSlot();
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                IO.Print(digInfoString1, "DigSlot%iCh%i%s", slot, channel, coaxS);
            }
            else // paired pin
            {
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPairedPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                if(slot == (*ipinsIter).GetBoardSlot()) IO.Print(digInfoString2, "Ch%i%s", channel, coaxS);
                else // digitizer channel not on same board
                    IO.Print(digInfoString2, "Slot%iCh%i%s", slot, channel, coaxS);
            }
        } // for (ipinsIter

        digInfoString = digInfoString1 + "-" + digInfoString2;
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(RAVENCalVector2Port)


