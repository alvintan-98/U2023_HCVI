// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCalVector1Port.cpp
// Description: RAVEN DCV source file
//
#include "rf/diag/RFDiag.h"
#include <RunTimeData.hxx>

#include "RAVENCalVector1Port.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/arrayManipulationSV.h"
#include "dsp/diag/DSPDiag.h"

#define RATIO_AVG
//
//extern void DisableUTPSync(unsigned int slot, unsigned int chan);
//extern void CLKperUTPSync (unsigned int slot, unsigned int chan, unsigned long delayCount, bool delayTrig, bool delayCountEnable, bool slaveMode);
//extern void SynchronizeDDC_LO (unsigned int slot);

using namespace DCV;
using namespace RAVEN;


void RAVENCalVector1Port::InitParams()               // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalVector1Port::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter("SelectedMsrRange", "0=All Ranges,  Num=MsrRange 1-3.", IntS(0));
    AddCharParameter("MsrLevelBelowMax", "Measure Level Below Max Source Level.", FloatS(0.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(64));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(64));
    AddCharParameter("OverrideFreqList", "TRUE=Overide freq list.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableTrapOnIncidentDataBelow20mV", "TRUE=Enable.", BoolS(false));
    AddCharParameter("EnableDumpRawData", "TRUE=Enable.", BoolS(false));

    RAVEN_TRACE("RAVENCalVector1Port::InitParams", "EXIT")
}

void RAVENCalVector1Port::TaskSetup()                // Hardware setup
{
    RAVEN_TRACE("RAVENCalVector1Port::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!IsTesterSimulated) && (TaskSetupPassed == false)) return;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    RAVEN_TRACE("RAVENCalVector1Port::TaskSetup", "EXIT")
}

void RAVENCalVector1Port::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalVector1Port::DCVTaskExecute", "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!IsTesterSimulated) && (TaskSetupPassed == false)) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RAVENCalVector1Port");

    //---------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //---------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    //---------------------------------------------------------------------------------------------------------------------------------------------------
    // RAVEN One-Port Vector Cal
    //---------------------------------------------------------------------------------------------------------------------------------------------------
    bool isRavenDebugDump = getenv("RAVEN_DEBUG_DUMP");
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);//3e-3);

    // TODO UseNominalCalFactor RF_NOMINAL_CAL_FACTOR_ALL for now
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // Determine the CalList of ports and frequencies from the CalObject
    // Note: Since RF_AUTOCAL_OPEN, RF_AUTOCAL_SHORT, RF_AUTOCAL_50OHM, and RF_AUTOCAL_75OHM are of the same type autocal connection mode.
    //       GetPortList will return a pointer to the same CalList object for each of these enums. So we only need to call GetPortList once using one of these enums.
    RAVEN_TRACE("GetPortList", "")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_50OHM, RF_FREQUENCY_LIST_PER_PORT_GROUP);

    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("Cal Port List Has No Ports");

    //---------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //---------------------------------------------------------------------------------------------------------------------------------------------------
    FloatS sampleFreq = 704.64e3; //3.5232e6; 
    FloatS IFfreq = 1.101e6; // 34.131e6; // 
    UnsignedS CaptureSize = 16;
    UnsignedS complexData = 2;
    capturesPerFreqLoop = 2;
    numRatioAvgs = SelectedRatioAvgs; 
    UnsignedS capturesPerFreq = capturesPerFreqLoop * numRatioAvgs;
    UnsignedS numUtps = (int)SelectedNumUTPs;
    //FloatS captureTime = ((double)(CaptureSize * numUtps) / sampleFreq);
    //FloatS utpTime = ((double)(CaptureSize) / sampleFreq);
    //RAVEN_TRACE("captureTime = ",  captureTime)
    //RAVEN_TRACE("utpTime = ",  utpTime)
#if 0
    FloatS captureTime = (double)(CaptureSize)/sampleFreq*(numUtps+2);
    FloatS captureWait = captureTime/numUtps + captureTime*1.1;
    RAVEN_TRACE("captureTime = ",  captureTime)
    RAVEN_TRACE("captureWait = ",  captureWait)
#else
    FloatS captureTime = ((double)(CaptureSize*numUtps)/sampleFreq);
    FloatS utpTime = ((double)(CaptureSize)/sampleFreq);
    FloatS ddcStagesDelay = 60e-6; //8 stages //30e-6; // delay for 6 stages of decimation in HBIRD
    FloatS captureWait = utpTime * (numUtps+1) + ddcStagesDelay;
    RAVEN_TRACE("captureTime = ",  captureTime)
    RAVEN_TRACE("utpTime = ",  utpTime)
    RAVEN_TRACE("captureWait = ",  captureWait)
#endif
    printf("Cal capture_wait : %4.8f\n", (double)captureWait);

    int digM = (int)(CaptureSize * IFfreq / sampleFreq);
    int digN    = CaptureSize * complexData;
    RAVEN_TRACE("digM(num cycles/UTP) = ",  digM)
    RAVEN_TRACE("digN(num samples/UTP) = ",  digN)

    //---------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //---------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS IsDigitizerSettled = false;
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        FloatM1D freqList = calStruct.FrequencyList;
        double myFreqs[] = {
            12e9,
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
        UnsignedS numPins = msrPins.GetNumPins();
        int numBricks = RFDIAG.GetNumBricks();

        // Declare arrays and initialize
        FloatS1D dataS1D(NumFreqs, 0.0);
        FloatS1D complexS1D(NumFreqs * 2, 0.0);
        ArrayOfFloatS1D dataArrayS1D(numPins, dataS1D);
        Array2DOfFloatS1D dataArray2DS1D(MAX_NUM_MSR_POINTS, dataArrayS1D);
        ArrayOfFloatS1D complexArrayS1D(numPins, complexS1D);
        Array2DOfFloatS1D complexArray2DS1D(MAX_NUM_MSR_POINTS, complexArrayS1D);
        Array3DOfFloatS1D complexArray3DS1D(MAX_NUM_MSR_RANGES, complexArray2DS1D);

        ArrayOfFloatS1D incidentArrayS1D(numPins, complexS1D);
        ArrayOfFloatS1D reflectedArrayS1D(numPins, complexS1D);
        ArrayOfFloatS1D GammaMeasArrayS1D(numPins, complexS1D);
        Array2DOfFloatS1D GammaStdArray2DS1D(MAX_NUM_CAL_STDS, complexArrayS1D);

        Array4DOfFloatS1D GammaDataArray4DS1D(MAX_NUM_CAL_STDS, complexArray3DS1D);
        Array3DOfFloatS1D E00Array3DS1D(MAX_NUM_MSR_RANGES, complexArray2DS1D);
        Array3DOfFloatS1D E11Array3DS1D(MAX_NUM_MSR_RANGES, complexArray2DS1D);
        Array3DOfFloatS1D E10E01Array3DS1D(MAX_NUM_MSR_RANGES, complexArray2DS1D);
        Array3DOfFloatS1D E00MagArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);
        Array3DOfFloatS1D E00PhaseArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);
        Array3DOfFloatS1D E11MagArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);
        Array3DOfFloatS1D E11PhaseArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);
        Array3DOfFloatS1D E10E01MagArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);
        Array3DOfFloatS1D E10E01PhaseArray3DS1D(MAX_NUM_MSR_RANGES, dataArray2DS1D);

        if(RavenTrace) cout << "--------------------------- CalVector1  msrPorts " << msrPins << ",  numberOfPorts " << numPins << ", MsrFreqs " << MsrFreqs << "----------------------- " << endl;

        // allow for selecting an individual path (skip non-selected paths)
        if(SelectedPort != 0  && msrPins[0].GetSlotChannel() != SelectedPort) continue;

        // Get port pin under cal
        if(RavenTrace) cout << "\n--------------------------- CalVector1  msrPins " << msrPins << ", MsrFreqs " << MsrFreqs << "----------------------- \n" << endl; 

        //if(getenv("RAVEN_DCV_VEC_DEBUG_FFFMAPS"))	continue;


        // Check validity of measure pin
        if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " not valid");

        // Define Setups for source pins
        if(RavenTrace) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;

        RF.DefineSetup("VectorSetup", msrPins, RF_SOURCE_CW);
        RF.DefineSetup("VectorSetup", msrPins, RF_MEASURE);
        RF.ResolveSetup("VectorSetup");

        if(RFDIAG.GetSetupResolved() == false) throw TaskIncompleteException(" Setup did not resolve");

        PinML digPins =  RFDIAG.GetDIGPins(msrPins);  
        if(RavenTrace)	cout << "Setup Resolved, msrPins=" << msrPins << ", digPins=" << digPins << endl;

        ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArray2DS1D);

        UnsignedS numLoops = capturesPerFreq * NumFreqs;
        RAVEN_TRACE("NumFreqs = ",  NumFreqs)
        RAVEN_TRACE("numLoops = ",  numLoops)


        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
        RAVEN_TRACE("GeneratorID = ",  GeneratorID)
        RAVEN_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))

        TerminateOutputsOfAllMuxes();

        // For each Standard  (OPEN, SHORT, or 50 OHM)
        for( RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
        {
            RF.ConnectAutoCalLoadBoard(msrPins, calStd);
            if(RavenTrace) cout << "Connected ports " << msrPins << " to " << calStd << " standard via autocalibration fixture" << endl << endl;
            if(!IsTesterSimulated) TIME.Wait(ALBConnectDelay);

            //---------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Measure Range
            // msrRange     RFRcvPathS       dsaVector   dsaIF    srcLevel     old
            //    1         RF_RCV_PATH_13       16.0    25.0     >  -20.0  // -10.0
            //    2         RF_RCV_PATH_12       16.0     0.0     >  -40.0  // -30.0
            //    3         RF_RCV_PATH_11       16.0     0.0     >  -55.0  // -45.0
            //    4         RF_RCV_PATH_10        0.0     0.0     <= -55.0  // -45.0
            //---------------------------------------------------------------------------------------------------------------------------------------------------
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
#if 1 // Joao's Update using Jim's table
                double dsaIF = (path == RF_RCV_PATH_13) ? 25.0 : 0.0; // RF_RCV_PATH_13
                double dsaVector = 0; // RF_RCV_PATH_10
                if ((path == RF_RCV_PATH_13) || (path == RF_RCV_PATH_12) || (path == RF_RCV_PATH_11))
                    dsaVector = 16.0; //31.0;

#elif 0 // Wei's original back up
                double dsaIF = 0.0; // RF_RCV_PATH_10
                double dsaVector = 0; // all paths
                if ((path == RF_RCV_PATH_13)) //|| (path == RF_RCV_PATH_12))
                    dsaIF = 18.0;
               // else if (path == RF_RCV_PATH_11)
                   // dsaIF = 16.0;
#elif 0 // Dave's backup - use IF DSA for vector until the vector DSA works in the hardware
                double dsaIF = 0.0; // all paths
                double dsaVector = (path == RF_RCV_PATH_10) ? 0.0 : 4.0; // RF_RCV_PATH_10
                if ((path == RF_RCV_PATH_13) || (path == RF_RCV_PATH_12))
                    dsaIF = 31.0;
                else if (path == RF_RCV_PATH_11)
                    dsaIF = 16.0;
#endif

                //---------------------------------------------------------------------------------------------------------------------------------------------------
                // For each MsrPoint in MsrRange loop frequencies -- note only range 2 has 2 cal points
                //---------------------------------------------------------------------------------------------------------------------------------------------------
                for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
                {
                    if(msrRange != 2 && msrPoint == 2)
                    {
                        continue; // if not range 2, skip 2nd msr point 
                    }
                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    // setup digitizer for down conversion and for UTP coherent triggering via the tester sequencer with the number of loops equal to the number of frequencies*2 (one incident path and one reflect path)
                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    DownConvert_Connect(msrPins);
                    DownConvert_SetupForLooping(rfMeasurePath, msrPins, NumFreqs, capturesPerFreq, IFfreq, sampleFreq, numUtps);
                    if(IsDigitizerSettled == false)
                    {
                        if(!IsTesterSimulated) TIME.Wait(DigitizerDelay);
                        IsDigitizerSettled = true;
                    }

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

                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    // For each frequency capture incident and reflected measurements into digitizer memory
                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    double loopTime, totalTime;
                    time_t StartTime, EndTime;
                    time(&StartTime);

                    for( int freqIndex = 0; freqIndex < NumFreqs; freqIndex++ )
                    {
                        FloatS testFreq = MsrFreqs[freqIndex];
                        
                        FloatS srcLevel = RFDIAG.GetMeasureMaxLevel(path, testFreq) -11.0*(msrPoint-1) - MsrLevelBelowMax; 
                        
                        //---------------------------------------------------------------------------------------------------------------------------------------------------
                        // setup source level using path 19 for the driver as a key to signal this is a vector measurement
                        //---------------------------------------------------------------------------------------------------------------------------------------------------
                        RFDIAG.SetSource(msrPins, RF_SRC_PATH_19, srcLevel, testFreq);

                        //---------------------------------------------------------------------------------------------------------------------------------------------------
                        // Setup measure
                        //---------------------------------------------------------------------------------------------------------------------------------------------------
                        if(isRavenDebugDump || RFDumpTrace && freqIndex == 0) cout << "---------------------------RFDIAG.SetMeasureUser( " << msrPins << ", " << rfMeasurePath << " RF_INCIDENT, 0.0, " << testFreq << ", " << -IFfreq << ", " << RF_FILTER_LOW_PASS << ", 45e6, UTL_VOID)----------------------- " << endl;
                        double maxMeasLevel = srcLevel;
                        RFDIAG.SetMeasureUser(msrPins, rfMeasurePath, RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);

                        // Check OVERRANGE flag
                        RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                        if (overrange.AnyEqual(true))
                        {
                            int overRangeCount = 0;
                            for(int i=0; i < overrange.GetSize(); ++i)
                            {              
                                if (overrange[i] == true )
                                    ++overRangeCount;
                            }
                            //cout << "OVERRANGE After SetMeasureUser in Frequency loop, freqIndex : " << freqIndex << " , msrPins : " << msrPins << " , msrRange : " << msrRange << endl;

                            // clear the ovr flag
                            for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                            {
                                DSPDIAG.Write(digPins[pdex], 0x500, 1);
                            }
                        }

                        for( int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
                        {
                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            // switch to incident receive path measure range
                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            if(isRavenDebugDump || RFDumpTrace && freqIndex == 0) cout << "---------------------------SwitchToIncidentReceivePath( " << msrPins << ")----------------------- " << endl;

                            // determine the Brick, Port Module, and Port Path for internal pin 
                            utl_IPinML pins =UTL_GetInternalPinML( msrPins );

                            for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
                            {
                                UnsignedS               brickNum; 
                                UnsignedS               portModuleNum; 
                                UnsignedS               portNum;

                                RF_PORT portInst = (RF_PORT)((*i_pin).GetBoardChannel());
                                brickNum = RAVEN_BRICK_PORT(portInst);
                                portModuleNum = RAVEN_PORT_MOD(portInst);
                                portNum = RAVEN_PORT_MOD_PORT(portInst);

                                if( RavenTrace ) cout << "RFDIAG.SetPortRcvIF(brickNum=" << brickNum << ", " << "portModuleNum=" << portModuleNum << ", " << "UTL_VOID, dsaIF=" << dsaIF << ", RF_PORT_FILTER_LP_45MHZ)" << endl;
                                RFDIAG.SetPortRcvIF(brickNum, portModuleNum, UTL_VOID, dsaIF, RF_PORT_FILTER_LP_45MHZ);
                                
                                if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(brickNum" << brickNum << ", " << "portModuleNum" << portModuleNum << ", " << "portNum" << portNum << ", RF_PORT_RCV_MODE_INCIDENT, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
                                RFDIAG.SetPortRcvInput(brickNum, portModuleNum, portNum, RF_PORT_RCV_MODE_INCIDENT, 4.0, false, dsaVector);
                            }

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
                            if(isRavenDebugDump || RFDumpTrace && freqIndex == 0)
                                for(UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick) RFDIAG.Dump(ravenBrick); 

                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            // Generate internal trigger
                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            RFDIAG.GenerateTrigger(msrPins);
                            ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            if(RFDumpTrace && freqIndex == 0) cout << "---------------------------Generate 1st trigger " << msrPins << "----------------------- " << endl;

                            //if(!IsTesterSimulated) TIME.Wait(captureTime + 2 * utpTime);  // trigger resolution is 1utp
                            if(!IsTesterSimulated) TIME.Wait(captureWait);  // trigger resolution is 1utp

                            // Check OVERRANGE flag
                            RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                            if (overrange.AnyEqual(true))
                            {
                                int overRangeCount = 0;
                                for(int i=0; i < overrange.GetSize(); ++i)
                                {              
                                    if (overrange[i] == true )
                                        ++overRangeCount;
                                }
                                cout << "OVERRANGE After INCIDENT trigger in Frequency freqIndex : " << freqIndex << ", ratioLoop : " << loopIndex << " , msrPins : " << msrPins << " , msrRange : " << msrRange << endl;

                                // clear the ovr flag
                                for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                {
                                    DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                }
                            }

                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            // switch to reflected receive path measure range
                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            if(isRavenDebugDump || RFDumpTrace && freqIndex == 0) cout << "---------------------------SwitchToReflectedReceivePath( " << msrPins << ")----------------------- " << endl;
                            SwitchToReflectedReceivePath(msrPins, dsaIF, dsaVector);
                            if(!IsTesterSimulated) TIME.Wait(ReflectDelay);
                            if(isRavenDebugDump || RFDumpTrace && freqIndex == 0) for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);

                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            // Generate internal trigger
                            //---------------------------------------------------------------------------------------------------------------------------------------------------
                            if(RFDumpTrace && freqIndex == 0) cout << "---------------------------Generate 2nd trigger " << msrPins << "----------------------- " << endl;

                            RFDIAG.GenerateTrigger(msrPins);
                            ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            //if(!IsTesterSimulated) TIME.Wait(captureTime + 2 * utpTime);
                            if(!IsTesterSimulated) TIME.Wait(captureWait);  // trigger resolution is 1utp

                            // Check OVERRANGE flag
                            RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
                            if (overrange.AnyEqual(true))
                            {
                                int overRangeCount = 0;
                                for(int i=0; i < overrange.GetSize(); ++i)
                                {              
                                    if (overrange[i] == true )
                                        ++overRangeCount;
                                }
                                cout << "OVERRANGE After REFLECTED trigger in Frequency freqIndex : " << freqIndex << ", ratioLoop : " << loopIndex << " , msrPins : " << msrPins << " , msrRange : " << msrRange << endl;

                                // clear the ovr flag
                                for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                {
                                    DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                }
                            }

                            // Check for reset until generic datalogger or system throws an exception
                            if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();

                        } //for( int loopIndex
                    } // For each frequency

                    time(&EndTime);
                    totalTime = difftime(EndTime, StartTime);
                    loopTime = totalTime / NumFreqs;
                    if(TimeTrace) 
                    {
                        printf ("End of freq loop. Number of Generator Settings : %d\n", (unsigned int)NumFreqs);
                        printf ("Total Time : %f sec\n", totalTime);
                        printf ("Average Time between generator settings : %f sec\n", loopTime);
                    }

                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    // Read back data from digitizer memory
                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    ReadDataFromDigitizer(msrPins, calStd, msrRange, capturesPerFreq, digN, GammaMeasArrayS1D, incidentArrayS1D, reflectedArrayS1D);

                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    // Calculate reflection coefficient gamma for standard
                    //---------------------------------------------------------------------------------------------------------------------------------------------------
                    #ifdef RATIO_AVG
                    #else
                    CalculateReflectionCoefficient(calStd, msrPins, msrRange, incidentArrayS1D, reflectedArrayS1D, GammaMeasArrayS1D);
                    #endif
                    GammaDataArray4DS1D[calStd - 1][msrRange - 1][msrPoint - 1] = GammaMeasArrayS1D;

                } // for( int msrPoint = 1

            } // for( int msrRange

        } // For each Standard

        // Set source to a low level

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // Calculate the error term matrix
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        CalculateErrorTerms(msrPins, GammaDataArray4DS1D, GammaStdArray2DS1D, E00Array3DS1D, E11Array3DS1D, E10E01Array3DS1D);

        //--------------------------------------------------------------------------------------------------
        // Set Vector Calibration factors
        //-------------------------------------------------------------------------------------------------
        SetCalFactors(msrPins, E00Array3DS1D, E11Array3DS1D, E10E01Array3DS1D);

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // Convert error terms from cartesian to polar form for datalogging and ploting
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        ConvertErrorTermsToPolarForm(msrPins, E00Array3DS1D, E11Array3DS1D, E10E01Array3DS1D, E00MagArray3DS1D, E00PhaseArray3DS1D, E11MagArray3DS1D, E11PhaseArray3DS1D, E10E01MagArray3DS1D, E10E01PhaseArray3DS1D);

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // Datalog Error Terms
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        DatalogErrorTerms(msrPins, E00MagArray3DS1D, E00PhaseArray3DS1D, E11MagArray3DS1D, E11PhaseArray3DS1D, E10E01MagArray3DS1D, E10E01PhaseArray3DS1D);

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        PlotErrorTermsFrequencyResponse(msrPins, E00MagArray3DS1D, E00PhaseArray3DS1D, E11MagArray3DS1D, E11PhaseArray3DS1D, E10E01MagArray3DS1D, E10E01PhaseArray3DS1D);

        RAVEN_TRACE("Next Ports ", "")

        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "One Port Vector Calibration time = " << t << endl << endl;

    // Save Cal Factors
    pRAVENCalObj->Save();

    RAVEN_TRACE("RAVENCalVector1Port::DCVTaskExecute", "EXIT")
} // RAVENCalVector1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalVector1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalVector1Port::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time


    RF.Initialize(RF_INITIALIZE_PARTIAL);
    DSP.DeleteAllWaveforms();
    
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);

    RAVEN_TRACE("RAVENCalVector1Port::TaskCleanup", "EXIT")
}

void RAVENCalVector1Port::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalVector1Port::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters
    GetCharParameters();

    RAVEN_TRACE("RAVENCalVector1Port::UpdateCharParams", "EXIT")
}

void RAVENCalVector1Port::GetCharParameters()
{
    RAVEN_TRACE("RAVENCalVector1Port::GetCharParameters", "ENTER")

    //DoSerialMeasure = true;
    calFileDir = "/tmp";

    // SelectedPort
    SelectedPort = 0;
    if(!GetCharParameter("SelectedPort", SelectedPort))
    {
        cout << "Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    }
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    if(SelectedPort < 0 || SelectedPort > 32) SelectedPort = 0;
    if(numBricks == 1)
    {
        if((SelectedPort > 0) && (SelectedPort % 2 == 0)) SelectedPort -= 0; // if selected port is even then set to odd
    }
    RAVEN_TRACE("SelectedPort = ",  SelectedPort)

    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > MAX_NUM_MSR_RANGES) SelectedMsrRange = 0;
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

    // EnableTrapOnIncidentDataBelow20mV
    EnableTrapOnIncidentDataBelow20mV = false;
    if(!GetCharParameter("EnableTrapOnIncidentDataBelow20mV", EnableTrapOnIncidentDataBelow20mV))
    {
        cout << "Internal Error: Characaterization Parameter EnableTrapOnIncidentDataBelow20mV not found" << endl;
    }
    RAVEN_TRACE("EnableTrapOnIncidentDataBelow20mV = ",  EnableTrapOnIncidentDataBelow20mV)

    // EnableDumpRawData
    EnableDumpRawData = false;
    if(!GetCharParameter("EnableDumpRawData", EnableDumpRawData))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawData not found" << endl;
    }
    RAVEN_TRACE("EnableDumpRawData = ",  EnableDumpRawData)

    RAVEN_TRACE("RAVENCalVector1Port::GetCharParameters", "EXIT")
} // GetCharParameters()

//---------------------------------------------------------------------------------------------------------------------------------------------------
// switch to reflected receive path measure range
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::SwitchToReflectedReceivePath(PinML msrPins, FloatS dsaIF, FloatS dsaVector)
{
    RAVEN_TRACE("RAVENCalVector1Port::SwitchToReflectedReceivePath", "ENTER")

    RAVEN_TRACE("---------------------------SwitchToReflectedReceivePath to ", msrPins )

    UnsignedS               brickNum; 
    UnsignedS               portModuleNum; 
    UnsignedS               portNum;

    // determine the Brick, Port Module, and Port Path for internal pin 
    utl_IPinML pins =UTL_GetInternalPinML( msrPins );

    utl_IPinMLIter i_pin = pins.Begin();
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        RF_PORT portInst = (RF_PORT)((*i_pin).GetBoardChannel());
        brickNum = RAVEN_BRICK_PORT(portInst);
        portModuleNum = RAVEN_PORT_MOD(portInst);
        portNum = RAVEN_PORT_MOD_PORT(portInst);

        if( RavenTrace ) cout << "RFDIAG.SetPortRcvInput(brickNum" << brickNum << ", " << "portModuleNum" << portModuleNum << ", " << "portNum" << portNum << ", RF_PORT_RCV_MODE_REFLECTED_SRC, dsaDUT=" << 4.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(brickNum, portModuleNum, portNum, RF_PORT_RCV_MODE_REFLECTED_SRC, 4.0, false, dsaVector);
    }

    RAVEN_TRACE("RAVENCalVector1Port::SwitchToReflectedReceivePath", "EXIT")
} // SwitchToReflectedReceivePath()

//---------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::TerminateOutputsOfAllMuxes()
{
    RAVEN_TRACE("RAVENCalVector1Port::TerminateOutputsOfAllMuxes", "ENTER")

    BoolS1D termMux(4, true);
    int numBricks = RFDIAG.GetNumBricks();

    for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        RFDIAG.SetMuxOutputTerminated(ravenBrick, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.ResetPort(ravenBrick, 1);
        RFDIAG.ResetPort(ravenBrick, 2);
        RFDIAG.ResetPort(ravenBrick, 3);
        RFDIAG.ResetPort(ravenBrick, 4);
    }
    if(!IsTesterSimulated) TIME.Wait(2e-3);

    RAVEN_TRACE("RAVENCalVector1Port::TerminateOutputsOfAllMuxes", "EXIT")
} // TerminateOutputsOfAllMuxes()

//---------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D)
{
    RAVEN_TRACE("RAVENCalVector1Port::ReadAutoCalLoadBoardCalFactors", "ENTER")
    RAVEN_TRACE("msrPins", msrPins)

    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        for(  RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
        {
            for( int i = 0; i < MsrFreqs.GetSize(); i++ )
            {
                FloatM testFreq = MsrFreqs[i];
                FloatM1D gammaCalFactor;
                RF.ReadAutoCalLoadBoardFactors(msrPins[pinIndex], calStd, testFreq, gammaCalFactor, UTL_VOID);
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i] = gammaCalFactor[SITE_1][0];
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i + 1] = gammaCalFactor[SITE_1][1];
            } // for each freq
        } // for( IntS stdIndex
    } // for( IntS pinIndex

    RAVEN_TRACE("RAVENCalVector1Port::ReadAutoCalLoadBoardCalFactors", "EXIT")
} // ReadAutoCalLoadBoardCalFactors()

//---------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::ReadDataFromDigitizer(
   PinML msrPins, 
   RFAutoCalConnectModeS calStd, 
   IntS msrRange, 
   UnsignedS capturesPerFreq, 
   int digN, 
   ArrayOfFloatS1D& GammaMeasArrayS1D,
   ArrayOfFloatS1D& incidentArrayS1D, ArrayOfFloatS1D& reflectedArrayS1D)
{
    RAVEN_TRACE("RAVENCalVector1Port::ReadDataFromDigitizer", "ENTER")
    RAVEN_TRACE("msrPins", msrPins)
    RAVEN_TRACE("capturesPerFreq", capturesPerFreq)
    RAVEN_TRACE("digN", digN)

    int numPins = msrPins.GetNumPins();
    UnsignedS numSamples = digN / 2;
    FloatS2D fArrayS2D(numPins, digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM2D dArrayM2D(numPins, digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM2D simDataM2D(numPins, digN * capturesPerFreq * NumFreqs, 0.1);
    BoolM1D notTimedOut(numPins, false);
    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM1D waitStatus;
    waitStatus = RF.Wait(msrPins);
    StringS calStdString = calStd.GetText();
    calStdString.Erase(0, 36); // Remove the text "RF_AUTOCAL_CONNECT_MODE::RF_AUTOCAL_"
    FloatS pi_local = MATH.Rad(FloatS(180.0));

    if(waitStatus == notTimedOut)
    {
        // check overrange
        BoolM1D overrange;
        PinML digPins =  RFDIAG.GetDIGPins(msrPins);  
        RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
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

        RF.ReadTimeDomain(msrPins, RF_DATA_RAW, dArrayM2D, simDataM2D);
        if(RavenTrace) cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", RF_DATA_RAW " << RF_DATA_RAW << ", dArrayM2D " << dArrayM2D << ");" << endl;
    }
    //fArrayS2D = dArrayM2D[SITE_1];

    #ifdef RATIO_AVG
    for( int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        FloatS1D incidentData(NumFreqs * 2, 0.0);
        FloatS1D reflectedData(NumFreqs * 2, 0.0);
        FloatS1D GammaPolar(NumFreqs * 2, 0.0);
        FloatS1D GammaMeas(NumFreqs * 2, 0.0);;
        FloatS1D GammaRatio(digN);

        FloatS1D fArrayS1D = dArrayM2D[SITE_1][pinIndex];

        if(EnableDumpRawData) 
        {
            cout << "Raw capture fArrayS1D : msrPin " << msrPins[0] << " : " << calStdString << " : Range" << msrRange.GetText() << endl;
            cout << "NumFreqs " << NumFreqs << " : " << "numRatioAvgs " << numRatioAvgs << " : " << "digN " << digN << " : " << "capturesPerFreqLoop " << capturesPerFreqLoop << endl;
            cout << "Re \tIm  " << endl;
            for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
            {
                cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << endl;
            }
        }

#if 1 // complex ratio avg
        IntS startDex, stopDex, stepDex;
        for( int j = 0; j < NumFreqs; j++ )
        {
            #if 1 // Sum i and q
            // Sum i and q for incident and reflected over the number of loops
            FloatS1D IncidentLoopSum(2);
            FloatS1D ReflectedLoopSum(2);
            FloatS1D GammaRatioLoopAvg(2);
            for(int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
            {
                startDex = digN * capturesPerFreqLoop * (loopIndex + j * numRatioAvgs);
                stopDex =  startDex + digN - 2;

                incidentData = fArrayS1D.Slice(startDex, stopDex + 1);
                reflectedData = fArrayS1D.Slice(startDex + digN, stopDex + digN + 1);

                FloatS rssIncident = MATH.Sqrt( MATH.SumOfSquares(incidentData)/numSamples);
                if(rssIncident < 0.02)
                {
                    IO.Print(IO.Stdout, "\n");
                    IO.Print(IO.Stdout, "***********************************\n");
                    std::cout << "RSS of Raw Incident Data below 0.02 V " << rssIncident << " : msrPin " << msrPins[0] << " : " << calStdString << " : Range" << msrRange.GetText() << " freq= " << MsrFreqs[j] << std::endl;
                    IO.Print(IO.Stdout, "***********************************\n");
                    if (EnableTrapOnIncidentDataBelow20mV)
                    {
                        StringS stringval;
                        while(!(stringval == "c" || stringval == "C"))
                        {
                            IO.Print(IO.Stdout, "Type \"c\"  and hit ENTER to continue to next loop, else hit ENTER to abort \n");
                            IO.Print(IO.Stdout, "");
                            IO.Scan(IO.Stdin, "%s", stringval);
                            if(stringval == "c" || stringval == "C")
                            {
                                break;
                            }
                            else
                            {
                                throw TaskIncompleteException("Raw Incident Data below 0.02 V -- Task Aborted by user");
                            }   
                        } // while
                    }
                    else
                    {
                        IntM slotNum = msrPins[pinIndex].GetSlotNumber();
                        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum[SITE_1], 0, msrRange*10000+(static_cast<unsigned int>(static_cast<int>(MsrFreqs[j] / FloatS(1e6)))), "RSS of Raw Incident Data below 0.02 V", "");
                        throw TaskIncompleteException("Task Aborted RSS of Raw Incident Data below 0.02 V");
                    }
                }
                FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
                complexPowerFFTIncident = UTL_MATH::Log(complexPowerFFTIncident * 10.0 + 1e-21) * 10.0;
                FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                complexPowerFFTReflected = UTL_MATH::Log(complexPowerFFTReflected * 10.0 + 1e-21) * 10.0;

                // Sum over the number of samples
                for(IntS n = 0; n < numSamples; ++n)
                {
                    IncidentLoopSum[0] += incidentData[n*2];
                    IncidentLoopSum[1] += incidentData[n*2+1];
                    ReflectedLoopSum[0] += reflectedData[n*2];
                    ReflectedLoopSum[1] += reflectedData[n*2+1];
                } // for(IntS n = 0; numSamples; ++n)
            } // for (int loopIdx

            // Calculate the complex ratios
            GammaRatioLoopAvg = MATH.ComplexDivide(ReflectedLoopSum, IncidentLoopSum);

            // Compute the complex ratios over the number of ratio loops
            GammaMeas[j*2] = GammaRatioLoopAvg[0];
            GammaMeas[j*2+1] = GammaRatioLoopAvg[1];
            #else
            // Sum the complex ratios over the number of loops
            FloatS1D GammaRatioLoopAvg(2);
            for(int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
            {
                startDex = digN * capturesPerFreqLoop * (loopIndex + j * numRatioAvgs);
                stopDex =  startDex + digN - 2;

                incidentData = fArrayS1D.Slice(startDex, stopDex + 1);
                reflectedData = fArrayS1D.Slice(startDex + digN, stopDex + digN + 1);

                FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
                complexPowerFFTIncident = UTL_MATH::Log(complexPowerFFTIncident * 10.0 + 1e-21) * 10.0;
                FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                complexPowerFFTReflected = UTL_MATH::Log(complexPowerFFTReflected * 10.0 + 1e-21) * 10.0;

                // Calculate the complex ratios
                GammaRatio = MATH.ComplexDivide(reflectedData, incidentData);

                // Sum the complex ratios over the number of samples
                FloatS1D GammaRatioSamplesAvg(2);
                for(IntS n = 0; n < digN; n+=2)
                {
                    GammaRatioSamplesAvg += GammaRatio.Slice(n, n+1);
                } // for(IntS n = 0; n < digN; n+=2)
                GammaRatioSamplesAvg /= (double)(numSamples);
                GammaRatioLoopAvg += GammaRatioSamplesAvg;
            } // for (int loopIdx

            // Average the complex ratios over the number of ratio loops
            GammaRatioLoopAvg = GammaRatioLoopAvg / (double)numRatioAvgs;
            GammaMeas[j*2] = GammaRatioLoopAvg[0];
            GammaMeas[j*2+1] = GammaRatioLoopAvg[1];
            #endif
        } // for( int j = 0; j < NumFreqs; j++ )

#else
        IntS startDex, stopDex, stepDex;
        for( int j = 0; j < NumFreqs; j++ )
        {
            // Sum the mag and phase ratios over the number of samples
            FloatS magGammaRatioLoop = 0.0;
            //FloatS phaseGammaRatioLoop = 0.0;
            FloatS1D phaseGammaRatioLoopS1D(numRatioAvgs);
            for(int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
            {
                startDex = digN * capturesPerFreqLoop * (loopIndex + j * numRatioAvgs);
                stopDex =  startDex + digN - 2;

                incidentData = fArrayS1D.Slice(startDex, stopDex + 1);
                reflectedData = fArrayS1D.Slice(startDex + digN, stopDex + digN + 1);

                FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
                complexPowerFFTIncident = UTL_MATH::Log(complexPowerFFTIncident * 10.0 + 1e-21) * 10.0;
                FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                complexPowerFFTReflected = UTL_MATH::Log(complexPowerFFTReflected * 10.0 + 1e-21) * 10.0;


                // Calculate the mag and phase ratios
                GammaRatio = MATH.ComplexDivide(reflectedData, incidentData);

                // Sum the mag and phase ratios over the number of samples
                FloatS magGammaRatio = 0.0;
                //FloatS phaseGammaRatio = 0.0;
                FloatS1D phaseGammaRatioS1D(numSamples);
                for(IntS n = 0; n < numSamples; ++n)
                {
                    magGammaRatio += (GammaRatio[2 * n] * GammaRatio[2 * n] + GammaRatio[2 * n + 1] * GammaRatio[2 * n + 1]);
                    //phaseGammaRatio += atan2(GammaRatio[2 * n + 1], GammaRatio[2 * n]);
                    phaseGammaRatioS1D[n] = atan2(GammaRatio[2 * n + 1], GammaRatio[2 * n]);
                } // for(IntS n = 0; n < numSamples; ++n)

                // unwrap the phase before averaging
                VP.PhaseUnwrapRad(pi_local, phaseGammaRatioS1D, 1, phaseGammaRatioS1D, 1,  numSamples);

                // Average the mag and phase ratios over the number of samples
                FloatS phaseGammaRatio = MATH.Average(phaseGammaRatioS1D);
                //phaseGammaRatio = (phaseGammaRatio / (double)numSamples);
                magGammaRatio = sqrt((magGammaRatio) / (double)numSamples); 
                magGammaRatioLoop += magGammaRatio; 
                //phaseGammaRatioLoop += phaseGammaRatio;
                phaseGammaRatioLoopS1D[loopIndex] = phaseGammaRatio;

            } // for (int loopIdx

            // unwrap the phase before averaging
            VP.PhaseUnwrapRad(pi_local, phaseGammaRatioLoopS1D, 1, phaseGammaRatioLoopS1D, 1, numRatioAvgs);

            // Average the mag and phase ratios over the number of ratio loops
            FloatS phaseGammaRatioLoop = MATH.Average(phaseGammaRatioLoopS1D);
            //phaseGammaRatioLoop = phaseGammaRatioLoop / (double)numRatioAvgs;
            magGammaRatioLoop = magGammaRatioLoop / (double)numRatioAvgs;
            GammaPolar[j*2] = magGammaRatioLoop;
            GammaPolar[j*2+1] = phaseGammaRatioLoop;
        } // for( int j = 0; j < NumFreqs; j++ )

        // Convert from polar to cartesian
        //PolarToCartesian(2 * NumFreqs, GammaPolar, GammaMeas);
        GammaMeas = CONV.PolarToCartesian (GammaPolar, UNITS_RADIANS);
#endif
        GammaMeasArrayS1D[pinIndex] = GammaMeas;


        if( EnablePlotIncident ) //&& calStd==RF_AUTOCAL_50OHM)
        {
            if(0)
            {
                std::cout << "Raw capture fArrayS1D 50Ohm" << std::endl;
                std::cout << "Re \tIm  " << std::endl;
                for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
                {
                    std::cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << std::endl;
                }
            }

            FloatS1D magGamma(NumFreqs, 0.0);
            FloatS1D phaseGamma(NumFreqs, 0.0);
            for(int i=0; i < NumFreqs; ++i)
            {
                magGamma[i] = (GammaMeas[2*i]*GammaMeas[2*i]+GammaMeas[2*i+1]*GammaMeas[2*i+1])+1e-21; 
                phaseGamma[i] = atan2(GammaMeas[2*i+1],GammaMeas[2*i]);
            }
            ArrayLog10(NumFreqs, magGamma, magGamma);
            ArrayScalarMultiply(NumFreqs, magGamma, 10.0, magGamma); 

            PlotXYCompareArrayOfFloatS1D(
               magGamma,                    // FloatS1D Mag data
               magGamma,                    // FloatS1D compareArray
               "GammaMagResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Mag Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "dB vs Freq MHz",                  // XLabel,
               "dB",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Gamma Raw Mag Rng" + msrRange.GetText(),    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Gamma Raw Mag Rng" + msrRange.GetText(),    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true                        // Show Grid
               );

            PlotXYCompareArrayOfFloatS1D(
               phaseGamma,                    // FloatS1D Phase data
               phaseGamma,                    // FloatS1D compareArray
               "GammaPhaseResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Phase Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "Radians vs Freq MHz",                  // XLabel,
               "dB",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Gamma Raw Phase Rng" + msrRange.GetText(),    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Gamma Raw Phase Rng" + msrRange.GetText(),    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true                        // Show Grid
               );
        }
    } // for( int pinIndex
    #else
    for( int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        FloatS1D incident(NumFreqs * 2, 0.0);
        FloatS1D reflected(NumFreqs * 2, 0.0);
        FloatS1D magIncident(NumFreqs, 0.0);
        FloatS1D phaseIncident(NumFreqs, 0.0);
        FloatS1D magReflected(NumFreqs, 0.0);
        FloatS1D phaseReflected(NumFreqs, 0.0);
        FloatS1D fArrayS1D = dArrayM2D[SITE_1][pinIndex];

        IntS startDex, stopDex, stepDex;
        for( int j = 0; j < NumFreqs; j++ )
        {
            startDex = digN * 2 * j;
            stopDex =  startDex + digN - 2;
            incident[j * 2] = Mean(startDex, stopDex, 2, fArrayS1D);
            incident[j * 2 + 1] = Mean(startDex + 1, stopDex + 1, 2, fArrayS1D);

            reflected[j * 2] = Mean(startDex + digN, stopDex + digN, 2, fArrayS1D);
            reflected[j * 2 + 1] = Mean(startDex + digN + 1, stopDex + digN + 1, 2, fArrayS1D);

            //if( RavenTrace ) cout << "  incident( " << incident[j*2] << ", " << incident[j*2+1] << " )\t" << "reflected( " << reflected[j*2] << ", " << reflected[j*2+1] << " )" << endl;

            magIncident[j] = (incident[2 * j] * incident[2 * j] + incident[2 * j + 1] * incident[2 * j + 1]) + 1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseIncident[j] = atan2(incident[2 * j + 1], incident[2 * j]);
            magReflected[j] = (reflected[2 * j] * reflected[2 * j] + reflected[2 * j + 1] * reflected[2 * j + 1]) + 1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseReflected[j] = atan2(reflected[2 * j + 1], reflected[2 * j]);
        }
        incidentArrayS1D[pinIndex] = incident;
        reflectedArrayS1D[pinIndex] = reflected;

        ArrayScalarMultiply(NumFreqs, magIncident, 10.0, magIncident); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
        ArrayLog10(NumFreqs, magIncident, magIncident);
        ArrayScalarMultiply(NumFreqs, magIncident, 10.0, magIncident);
        ArrayScalarMultiply(NumFreqs, magReflected, 10.0, magReflected); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
        ArrayLog10(NumFreqs, magReflected, magReflected);
        ArrayScalarMultiply(NumFreqs, magReflected, 10.0, magReflected);

        if(EnablePlotIncident && calStd==RF_AUTOCAL_50OHM)
        {
             PlotXYFloatS1D(
               magIncident,                 // the FloatS1D inArray
               "CalVector1Port_IncidentMagResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Mag Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "dBm vs Freq MHz",                  // XLabel,
               "dBm",                       // YLabel,
               TesterNameString,            // Series 0 description
               "Incident Mag Rng" + msrRange.GetText(),              // SeriesPrefix,
               EnablePlotSave               // save png file
               );
             PlotXYFloatS1D(
               magReflected,                 // the FloatS1D inArray
               "CalVector1Port_ReflectedMagResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Mag Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "dBm vs Freq MHz",                  // XLabel,
               "dBm",                       // YLabel,
               TesterNameString,            // Series 0 description
               "Reflected Mag Rng" + msrRange.GetText(),             // SeriesPrefix,
               EnablePlotSave               // save png file
               );
        }
    } // for( int pinIndex
    #endif

    RAVEN_TRACE("RAVENCalVector1Port::ReadDataFromDigitizer", "EXIT")
} // ReadDataFromDigitizer()
//---------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::CalculateErrorTerms(
   PinML msrPins,
   Array4DOfFloatS1D GammaDataArray4DS1D,
   Array2DOfFloatS1D GammaStdArray2DS1D,
   Array3DOfFloatS1D& E00Array3DS1D,
   Array3DOfFloatS1D& E11Array3DS1D,
   Array3DOfFloatS1D& E10E01Array3DS1D
   )
{
    RAVEN_TRACE("RAVENCalVector1Port::CalculateErrorTerms", "ENTER")

    if(IsTesterSimulated) return;

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange - 1] == false) continue;

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
        {
            if(msrRange != 2 && msrPoint == 2)
            {
                continue; // if not range 2, skip 2nd msr point 
            }
            for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
            {
                FloatS1D deltaM;
                FloatS1D complexArray1;
                FloatS1D complexArray2;
                FloatS1D complexArray3;
                FloatS1D complexArray4;
                FloatS1D complexArray5;
                FloatS1D complexArray6;
                FloatS1D complexArray7;
                FloatS1D e00;
                FloatS1D e11;
                FloatS1D deltaE;
                FloatS1D e10e01;
                FloatS1D gammaMeasOpen = GammaDataArray4DS1D[RF_AUTOCAL_OPEN - 1][msrRange - 1][msrPoint - 1][pinIndex];
                FloatS1D gammaMeasShort = GammaDataArray4DS1D[RF_AUTOCAL_SHORT - 1][msrRange - 1][msrPoint - 1][pinIndex];
                FloatS1D gammaMeasTerm = GammaDataArray4DS1D[RF_AUTOCAL_50OHM - 1][msrRange - 1][msrPoint - 1][pinIndex];
                FloatS1D gammaStdOpen = GammaStdArray2DS1D[RF_AUTOCAL_OPEN - 1][pinIndex];
                FloatS1D gammaStdShort = GammaStdArray2DS1D[RF_AUTOCAL_SHORT - 1][pinIndex];
                FloatS1D gammaStdTerm = GammaStdArray2DS1D[RF_AUTOCAL_50OHM - 1][pinIndex]; 
                FloatS1D NgammaStdOpen  = gammaStdOpen * (-1.0);
                FloatS1D NgammaStdShort = gammaStdShort * (-1.0);
                FloatS1D NgammaStdTerm  = gammaStdTerm * (-1.0);


                complexArray1 = MATH.ComplexMultiply(gammaStdOpen, gammaMeasOpen);
                complexArray2 = MATH.ComplexMultiply(gammaStdShort, gammaMeasShort);
                complexArray3 = MATH.ComplexMultiply(gammaStdTerm, gammaMeasTerm);

                complexArray5 = MATH.ComplexMultiply(complexArray2, NgammaStdTerm);
                complexArray4 = MATH.ComplexMultiply(NgammaStdShort, complexArray3);
                complexArray7 = complexArray5 - complexArray4;                      // 1st partial term

                complexArray4 = NgammaStdTerm - NgammaStdShort;
                complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray4);
                deltaM = complexArray7 - complexArray5;                             //2nd partial term

                complexArray4 = complexArray3 - complexArray2;
                complexArray5 = MATH.ComplexMultiply(NgammaStdOpen, complexArray4);  // determinant calculated
                deltaM = complexArray5 + deltaM;

                // e00
                complexArray4 = MATH.ComplexMultiply(gammaMeasOpen, complexArray7);  // 1st partial term
                complexArray5 = MATH.ComplexMultiply(gammaMeasShort, NgammaStdTerm);
                complexArray6 = MATH.ComplexMultiply(NgammaStdShort, gammaMeasTerm);
                complexArray7 = complexArray5 - complexArray6;
                complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray7);  // 2nd partial term
                e00 = complexArray4 - complexArray5;
                complexArray4 = MATH.ComplexMultiply(gammaMeasShort, complexArray3);
                complexArray5 = MATH.ComplexMultiply(complexArray2, gammaMeasTerm);
                complexArray7 = complexArray4 - complexArray5;
                complexArray6 = MATH.ComplexMultiply(NgammaStdOpen, complexArray7);
                e00 = e00 + complexArray6;                                          // determinant calculated
                e00 = MATH.ComplexDivide(e00, deltaM);                               // solve for e00 using Cramer's Rule

                // e11
                complexArray4 = MATH.ComplexMultiply(gammaMeasShort, NgammaStdTerm);
                complexArray5 = MATH.ComplexMultiply(NgammaStdShort, gammaMeasTerm);
                complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

                complexArray4 = NgammaStdTerm - NgammaStdShort;
                complexArray5 = MATH.ComplexMultiply(gammaMeasOpen, complexArray4); // 2nd partial term
                complexArray7 = complexArray6 - complexArray5;
                complexArray4 = gammaMeasTerm - gammaMeasShort;
                complexArray5 = MATH.ComplexMultiply(NgammaStdOpen, complexArray4); // 3rd partial term
                e11 = complexArray7 + complexArray5;                                // determinant calculated
                e11 = MATH.ComplexDivide(e11, deltaM);                               // solve for e11 using Cramer's Rule

                // deltaE
                complexArray4 = MATH.ComplexMultiply(complexArray2, gammaMeasTerm);
                complexArray5 = MATH.ComplexMultiply(gammaMeasShort, complexArray3);
                complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

                complexArray4 = gammaMeasTerm - gammaMeasShort;
                complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray4);  // 2nd partial term
                complexArray7 = complexArray6 - complexArray5;

                complexArray4 = complexArray3 - complexArray2;
                complexArray5 = MATH.ComplexMultiply(gammaMeasOpen, complexArray4);  // 3rd partial term
                deltaE = complexArray7 + complexArray5;                             // determinant calculated
                deltaE = MATH.ComplexDivide(deltaE, deltaM);                         // solve for deltaE using Cramer's Rule

                // e10e01 = e00*e11 - deltaE
                complexArray6 = MATH.ComplexMultiply(e00, e11);
                e10e01 = complexArray6 - deltaE;

                E00Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = e00;
                E11Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = e11;
                E10E01Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = e10e01;
            } // for(int pinIndex

        } // for( int msrPoint

    } // for( int msrRange

    RAVEN_TRACE("RAVENCalVector1Port::CalculateErrorTerms", "EXIT")
} // CalculateErrorTerms()


//---------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::ConvertErrorTermsToPolarForm(
   PinML msrPins,
   Array3DOfFloatS1D E00Array3DS1D,
   Array3DOfFloatS1D E11Array3DS1D,
   Array3DOfFloatS1D E10E01Array3DS1D,
   Array3DOfFloatS1D& E00MagArray3DS1D,
   Array3DOfFloatS1D& E00PhaseArray3DS1D,
   Array3DOfFloatS1D& E11MagArray3DS1D,
   Array3DOfFloatS1D& E11PhaseArray3DS1D,
   Array3DOfFloatS1D& E10E01MagArray3DS1D,
   Array3DOfFloatS1D& E10E01PhaseArray3DS1D
   )
{
    RAVEN_TRACE("RAVENCalVector1Port::ConvertErrorTermsToPolarForm", "ENTER")

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange - 1] == false) continue;

        //---------------------------------------------------------------------------------------------------------------------------------------------------
        // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
        //---------------------------------------------------------------------------------------------------------------------------------------------------
        for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
        {
            if(msrRange != 2 && msrPoint == 2)
            {
                continue; // if not range 2, skip 2nd msr point 
            }
            for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
             {
                 FloatS1D magDataOpen(NumFreqs, 0.0);
                 FloatS1D phaseDataOpen(NumFreqs, 0.0);
                 FloatS1D magDataShort(NumFreqs, 0.0);
                 FloatS1D phaseDataShort(NumFreqs, 0.0);
                 FloatS1D magDataTerm(NumFreqs, 0.0);
                 FloatS1D phaseDataTerm(NumFreqs, 0.0);

                 FloatS1D magDataE00(NumFreqs, 0.0);
                 FloatS1D phaseDataE00(NumFreqs, 0.0);
                 FloatS1D magDataE11(NumFreqs, 0.0);
                 FloatS1D phaseDataE11(NumFreqs, 0.0);
                 FloatS1D magDataE10E01(NumFreqs, 0.0);
                 FloatS1D phaseDataE10E01(NumFreqs, 0.0);

                 FloatS1D e00 = E00Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                 FloatS1D e11 = E11Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                 FloatS1D e10e01 = E10E01Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex]; 

                 for( int m = 0; m < NumFreqs; m++ )
                 {
                     magDataE00[m] = (e00[2 * m] * e00[2 * m] + e00[2 * m + 1] * e00[2 * m + 1]) + 1e-21;
                     phaseDataE00[m] = atan2(e00[2 * m + 1], e00[2 * m]);
                     magDataE11[m] = (e11[2 * m] * e11[2 * m] + e11[2 * m + 1] * e11[2 * m + 1]) + 1e-21;
                     phaseDataE11[m] = atan2(e11[2 * m + 1], e11[2 * m]);
                     magDataE10E01[m] = (e10e01[2 * m] * e10e01[2 * m] + e10e01[2 * m + 1] * e10e01[2 * m + 1]) + 1e-21;
                     phaseDataE10E01[m] = atan2(e10e01[2 * m + 1], e10e01[2 * m]);

                 }
                 ArrayLog10(NumFreqs, magDataE00, magDataE00);
                 ArrayScalarMultiply(NumFreqs, magDataE00, 10.0, magDataE00);

                 ArrayLog10(NumFreqs, magDataE11, magDataE11);
                 ArrayScalarMultiply(NumFreqs, magDataE11, 10.0, magDataE11);

                 ArrayLog10(NumFreqs, magDataE10E01, magDataE10E01);
                 ArrayScalarMultiply(NumFreqs, magDataE10E01, 10.0, magDataE10E01);

                 E00MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] =  magDataE00;
                 E00PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = phaseDataE00;
                 E11MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] =  magDataE11;
                 E11PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = phaseDataE11;
                 E10E01MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = magDataE10E01;
                 E10E01PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex] = phaseDataE10E01;
             } // for(int pinIndex

        }  // for( int msrPoint

    } // for( int msrRange

    RAVEN_TRACE("RAVENCalVector1Port::ConvertErrorTermsToPolarForm", "EXIT")
} // ConvertErrorTermsToPolarForm()

//--------------------------------------------------------------------------------------------------
// Set Vector Calibration factors
//-------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::SetCalFactors(PinML msrPins, Array3DOfFloatS1D E00Array3DS1D, Array3DOfFloatS1D E11Array3DS1D, Array3DOfFloatS1D E10E01Array3DS1D)
{
    RAVEN_TRACE("RAVENCalVector1Port::SetCalFactors", "ENTER")

    // Set functions for Vector cal:
    // one port error terms
    // 1) CalValues[0] = Directivity, Real (e00)
    // 2) CalValues[1] = Directivity, Img (e00)
    // 3) CalValues[2] = Port Match, Real (e11)
    // 4) CalValues[3] = Port Match, Img (e11)
    // 5) CalValues[4] = Reflection Tracking, Real (e10e01)
    // 6) CalValues[5] = Reflection Tracking, Img (e10e01)
    // Keys: Port, RF Measure Range (1/2/3), Frequency
    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            //---------------------------------------------------------------------------------------------------------------------------------------------------
            // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
            //---------------------------------------------------------------------------------------------------------------------------------------------------
            for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
            {
                if(msrRange != 2 && msrPoint == 2)
                {
                    continue; // if not range 2, skip 2nd msr point 
                }
                // Receive path variable
                RFRcvPathS rfMeasurePath = RFRcvPathS(RF_RCV_PATH_13 - (msrRange - 1));
                RF_RCV_PATH path = rfMeasurePath;

                IntM channelM = msrPins[pinIndex].GetSlotChannel();
                int port = channelM[SITE_1];
                FloatS1D e00 = E00Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                FloatS1D e11 = E11Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                FloatS1D e10e01 = E10E01Array3DS1D[msrRange - 1][msrPoint - 1][pinIndex]; 

                RAVEN_TRACE("msrPins[pinIndex] = ", msrPins[pinIndex])
                RAVEN_TRACE("channelM = ", channelM)

                double CalValues[6];
                double calFreq;
                for( int m = 0; m < MsrFreqs.GetSize(); m++ )
                {
                    calFreq = MsrFreqs[m];
                    CalValues[0] = e00[m * 2];      //real
                    CalValues[1] = e00[m * 2 + 1];    //imaginary
                    CalValues[2] = e11[m * 2];      //real
                    CalValues[3] = e11[m * 2 + 1];    //imaginary
                    CalValues[4] = e10e01[m * 2];   //real
                    CalValues[5] = e10e01[m * 2 + 1]; //imaginary

                    if (RavenTrace)
                    {
                        printf( "(%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, (int)path, msrPoint-1, calFreq, CalValues[0],
                                                CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5]);
                    }
                    pRAVENCalObj->Set(RFFactorTypeS(RAVEN_VECTOR_ONE_PORT_ERROR_TERM), port, (int)path, msrPoint-1, 0, 0, 0, 0, 0, calFreq, CalValues); 
                } // for each freq

            } // for( int msrPoint

        } // for( int msrRange

    } // for(int pinIndex
    RAVEN_TRACE("RAVENCalVector1Port::SetCalFactors", "EXIT")
}

//---------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//---------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::PlotErrorTermsFrequencyResponse(
   PinML msrPins,
   Array3DOfFloatS1D E00MagArray3DS1D,
   Array3DOfFloatS1D E00PhaseArray3DS1D,
   Array3DOfFloatS1D E11MagArray3DS1D,
   Array3DOfFloatS1D E11PhaseArray3DS1D,
   Array3DOfFloatS1D E10E01MagArray3DS1D,
   Array3DOfFloatS1D E10E01PhaseArray3DS1D
   )
{
    RAVEN_TRACE("RAVENCalVector1Port::PlotErrorTermsFrequencyResponse", "ENTER")

    bool msrPoint2Enabled[] = {false, true, false, false};   // Only range 2 is set to true all other ranges use only 1 point
    BoolS1D IsMsrPoint2Enabled(msrPoint2Enabled);   // Only range 2 is set to true all other ranges use only 1 point
    
    // Arrays used for plotting
    FloatS1D dataS1D(NumFreqs, 0.0);
    ArrayOfFloatS1D dataArrayS1D(MAX_NUM_MSR_POINTS, dataS1D);
    Array2DOfFloatS1D MagDataE00Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D PhaseDataE00Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D MagDataE11Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D PhaseDataE11Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D MagDataDeltaEArrayOfS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D PhaseDataDeltaEArrayOfS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D MagDataE10E01Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    Array2DOfFloatS1D PhaseDataE10E01Array2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);

    RAVEN_TRACE("---------------------------PlotErrorTermsFrequencyResponse()----------------------- ", "")

    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
            for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
            {
                if(msrRange != 2 && msrPoint == 2)
                {
                    continue; // if not range 2, skip 2nd msr point 
                }
                MagDataE00Array2DS1D[msrRange - 1][msrPoint - 1] = E00MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                PhaseDataE00Array2DS1D[msrRange - 1][msrPoint - 1] = E00PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                MagDataE11Array2DS1D[msrRange - 1][msrPoint - 1] = E11MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                PhaseDataE11Array2DS1D[msrRange - 1][msrPoint - 1] = E11PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                MagDataE10E01Array2DS1D[msrRange - 1][msrPoint - 1] = E10E01MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
                PhaseDataE10E01Array2DS1D[msrRange - 1][msrPoint - 1] = E10E01PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex];
            } // for( int msrPoint
        } // for( IntS msrRange

        // Unwrap phase arrays
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
            for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
            {
                if(msrRange != 2 && msrPoint == 2)
                {
                    continue; // if not range 2, skip 2nd msr point 
                }
                if(EnableUnWrapPhase)
                {
                    PhaseUnwrap(NumFreqs, PhaseDataE00Array2DS1D[msrRange - 1][msrPoint - 1], PhaseDataE00Array2DS1D[msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseDataE11Array2DS1D[msrRange - 1][msrPoint - 1], PhaseDataE11Array2DS1D[msrRange - 1][msrPoint - 1]);
                    PhaseUnwrap(NumFreqs, PhaseDataE10E01Array2DS1D[msrRange - 1][msrPoint - 1], PhaseDataE10E01Array2DS1D[msrRange - 1][msrPoint - 1]);
                }
            } // for( int msrPoint
        } // for( msrRange

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Directivity Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
           MagDataE00Array2DS1D,          // the ArrayOfFloatS1D
           "E00MagPort" + msrPins[pinIndex].GetText(), // plotFileName,
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           TesterNameString,    // Series 0 description
           "Directivity Mag",             // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        PlotXY2DArrayOfFloatS1D(
           PhaseDataE00Array2DS1D,        // the ArrayOfFloatS1D
           "E00PhasePort" + msrPins[pinIndex].GetText(), // plotFileName,
           "Phase Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "Rad",                         // YLabel,
           TesterNameString,    // Series 0 description
           "Directivity Phase",           // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Port Match Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
           MagDataE11Array2DS1D,          // the ArrayOfFloatS1D
           "E11MagPort" + msrPins[pinIndex].GetText(), // plotFileName,
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           TesterNameString,    // Series 0 description
           "Port Match Mag",              // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        PlotXY2DArrayOfFloatS1D(
           PhaseDataE11Array2DS1D,        // the ArrayOfFloatS1D
           "E11PhasePort" + msrPins[pinIndex].GetText(),      // plotFileName,
           "Phase Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "Rad",                         // YLabel,
           TesterNameString,    // Series 0 description
           "Port Match Phase",            // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Reflection Tracking Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
           MagDataE10E01Array2DS1D,          // the ArrayOfFloatS1D
           "E10E01MagPort" + msrPins[pinIndex].GetText(), // plotFileName,
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           TesterNameString,    // Series 0 description
           "Reflection Tracking Mag",     // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        PlotXY2DArrayOfFloatS1D(
           PhaseDataE10E01Array2DS1D,        // the ArrayOfFloatS1D
           "E10E01PhasePort" + msrPins[pinIndex].GetText(), // plotFileName,
           "Phase Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "Rad",                         // YLabel,
           TesterNameString,    // Series 0 description
           "Reflection Tracking Phase",   // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           "pt",                          // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           IsMsrPoint2Enabled,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

    } // for(int pinIndex
    RAVEN_TRACE("RAVENCalVector1Port::PlotErrorTermsFrequencyResponse", "EXIT")
} // PlotErrorTermsFrequencyResponse()


void RAVENCalVector1Port::PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // seriesDim1Prefix,
   const BoolS1D& IsDim1Selected,      // Dimension1 Selection Bool,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    RAVEN_TRACE("RAVENCalVector1Port::PlotXYArrayOfFloatS1D", "ENTER")

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim1Size = inArray[0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( dim1Option

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;

    FloatS2D    currentXYdata(ySize, dim1Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData, currentXYdata, 0);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText();
        svRow2Column(inArray[dim1Option - 1], currentXYdata, xyDataIdx);
    } // for( dim1Option

    if(EnablePlot)
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/CalVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalVector1Port_") + plotFileName + PlotFileCountString + ".txt");

    RAVEN_TRACE("RAVENCalVector1Port::PlotXYArrayOfFloatS1D", "EXIT")
} // PlotXYArrayOfFloatS1D()

void RAVENCalVector1Port::PlotXY2DArrayOfFloatS1D(
   Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // SeriesPrefix1,
   const StringS& seriesDim2Prefix,    // SeriesPrefix2,
   const BoolS1D& IsDim1Selected,      // Dimension1 Selection BoolS1D,
   const BoolS1D& IsDim2Selected,      // Dimension2 Selection BoolS1D,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim3Size = inArray[0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[0].GetSize(); ++dim2Option )
        {
            if(dim2Option == 2 && dim1Option != 2) continue;

            ++ySize;    // keeps track of the number of series to plot
        } // for( dim2Option
    } // for( UnsignedS dim1Option

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;

    FloatS2D    currentXYdata(ySize, dim3Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = seriesDescription;
    svRow2Column(xData, currentXYdata, xyDataIdx);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[0].GetSize(); ++dim2Option )
        {
            if(dim2Option == 2 && dim1Option != 2) continue;

            XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText() + " " + seriesDim2Prefix + dim2Option.GetText();
            svRow2Column(inArray[dim1Option - 1][dim2Option - 1], currentXYdata, xyDataIdx);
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
        if(savePngBool) plotSV.DoPlot("/tmp/CalVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalVector1Port_") + plotFileName + PlotFileCountString + ".txt");

} // PlotXY2DArrayOfFloatS1D()

void RAVENCalVector1Port::PlotXYCompareArrayOfFloatS1D(
   FloatS1D& inArray,                  // FloatS1D data
   FloatS1D& compareToArray,           // FloatS1D compareArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
   const StringS& seriesPrefix,        // SeriesPrefix,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx;
    IntS ySize = 3; // number of series to plot
    IntS dim2Size = inArray.GetSize();

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;

    FloatS2D    compareXYdata(ySize, dim2Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    svRow2Column(xData, compareXYdata, 0);
    svRow2Column(compareToArray, compareXYdata, 1);
    xyDataIdx = 1;
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(inArray, compareXYdata, xyDataIdx);

    if(EnablePlot)
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(compareXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/CalVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/CalVector1Port_") + plotFileName + PlotFileCountString + ".txt");

} // PlotXYCompareArrayOfFloatS1D()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVENCalVector1Port::DatalogErrorTerms(
   PinML msrPins,
   Array3DOfFloatS1D E00MagArray3DS1D,
   Array3DOfFloatS1D E00PhaseArray3DS1D,
   Array3DOfFloatS1D E11MagArray3DS1D,
   Array3DOfFloatS1D E11PhaseArray3DS1D,
   Array3DOfFloatS1D E10E01MagArray3DS1D,
   Array3DOfFloatS1D E10E01PhaseArray3DS1D
   )

{
    RAVEN_TRACE("RAVENCalVector1Port::DatalogErrorTerms", "ENTER")
    RAVEN_TRACE("msrPins", msrPins)

    PinM            msrPin;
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

    // Datalog

    for( UnsignedS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        msrPin = msrPins[pinIndex];
        GetDigitizerInfoString(msrPin, digInfoString);
        int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);

        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            //---------------------------------------------------------------------------------------------------------------------------------------------------
            // For each MsrPoint in MsrRange  -- note only range 2 has 2 cal points
            //---------------------------------------------------------------------------------------------------------------------------------------------------
            for( int msrPoint = 1; msrPoint <= MAX_NUM_MSR_POINTS; msrPoint++ )
            {
                if(msrRange != 2 && msrPoint == 2)
                {
                    continue; // if not range 2, skip 2nd msr point 
                }
                for( int m = 0; m < MsrFreqs.GetSize(); m++ )
                {
                    mHzindex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e6)); if(mHzindex > 7999) mHzindex = 7999;
                    // e00 magnitude
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex);
                    GetTaskLimits("E00_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E00_Magnitude,        rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E00MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                    // e00 phase
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex);
                    GetTaskLimits("E00_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E00_Phase radians,    rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E00PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
                    // e11 magnitude
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex);
                    GetTaskLimits("E11_Magnitude ", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E11_Magnitude,        rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E11MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                    // e11 phase
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex);
                    GetTaskLimits("E11_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E11_Phase radians,    rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E11PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
                    // e10e01 magnitude
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 5, 0, 0, 0, mHzindex);
                    GetTaskLimits("E10E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E10E01_Magnitude,     rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E10E01MagArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                    // e10e01 phase
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 6, 0, 0, 0, mHzindex);
                    GetTaskLimits("E10E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                    IO.Print(commentString, "E10E01_Phase radians, rng%i pt%i, %s, %iMHz", UnsignedS(msrRange), UnsignedS(msrPoint), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, (FloatS)E10E01PhaseArray3DS1D[msrRange - 1][msrPoint - 1][pinIndex][m], expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits);
                } // for each freq

            } // for( int msrPoint

        } // for( int msrRange

    } // for( UnsignedS pinIndex
    RAVEN_TRACE("RAVENCalVector1Port::DatalogErrorTerms", "EXIT")
} // DatalogErrorTerms()

bool RAVENCalVector1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    RAVEN_TRACE("RAVENCalVector1Port::GetDigitizerInfoString", "ENTER")

    bool rtnBool = true;

    if(RFDIAG.GetSetupResolved())
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if(!ipinsIter.End())
        {
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            StringS coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
            IO.Print(digInfoString, "DigSlot%iCh%i%s", slot, channel, coaxS);
            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } //if( !ipinsIter.End())
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    RAVEN_TRACE("RAVENCalVector1Port::GetDigitizerInfoString", "EXIT")
    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(RAVENCalVector1Port)


