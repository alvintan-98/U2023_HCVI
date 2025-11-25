// Copyright (C) LTX-Credence Corporation 2019
//               All Rights Reserved
// Author: Henry Benson
// Date: Sep 19, 2019
// File: REDDRAGONVerifyScalarMeasureRF.cpp
// Description: REDDRAGON DCV source file
//

#include <assert.h>
#include <math.h>                               // M_PI
#include <sys/time.h>                           // gettimeofday()
#include "REDDRAGONVerifyScalarMeasureRF.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]


#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

// NOTE: "text" in this macro MUST be a C string literal, not a variable
#define BREAKPOINT(msrPin, text) pDatalogger->DLog(911, msrPin, 0.0, 0.0, 0.0, 0.0, DLOG_SCALE_NONE, DLOG_UNIT_NONE, (const char*)("Break Point " __FILE__ " " STRINGIFY(__LINE__) ": " text), 1, STDF_RATIO_LINEAR)

// Format to handle "-120.00" nicely
#define fmtdB fixed << setw(7) << setprecision(2)
// Format to handle "10000.000" nicely
#define fmtMHz fixed << setw(9) << setprecision(3)

using namespace DCV;
using namespace std;

static int gPlotArrayWidth = 35;        // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = REDDRAGONVerifyScalarMeasureRF::MaxNumPowers;
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 2;          //  2 modes: scalar and reflected
static ArrayOfFloatS2D ArrayOfVrfMeasErrPlotArrays(gNumPlotArrays);


// Connect signal from a failing test to external equipment.
void REDDRAGONVerifyScalarMeasureRF::ConnectALBExternal(PinM srcPort, PinM msrPort, FloatM srcLevelM, FloatM freqM)
{
    bool needRestore = false;
    if ((BreakpointCheckMeter || ReddragonTrace) && srcLevelM > -60.0)
    {
        FloatM measPow;
        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPort, RF_AUTOCAL_POWER_SENSOR);
        IF_TESTER TIME.Wait( ALBConnectDelay );
        cout << __FILE__ " " STRINGIFY(__LINE__) ": BreakpointCheckMeter: srcPort " << srcPort << ", msrPort " << msrPort << ", srcLevel " << fmtdB << srcLevelM << ", freq " << fmtMHz << freqM * 1e-6 << " MHz" << endl;
        RF.MeasureAutoCalLoadBoardPower(srcPort, srcLevelM, freqM, measPow, -200.0);
        cout << __FILE__ " " STRINGIFY(__LINE__) ": BreakpointCheckMeter: ALB Power Meter read " << fmtdB << measPow << " dBm  Expected " << srcLevelM << "dBm" << endl;
        BREAKPOINT(srcPort, "CHECK ALB Power Meter");
        needRestore = true;
    }
    if (BreakpointCheckRF)
    {
        // The ALB has 3 SMA connectors on one side.  The top is the 10MHz reference.
        // The bottom two are normally connected by a jumber.  Remove the jumper
        // (will not invalidate ALB cal) and attach spectrum analyzer(?) to bottom SMA.
        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPort, UTL_VOID, RF_AUTOCAL_EXTERNAL_SOURCE);
        cout << __FILE__ " " STRINGIFY(__LINE__) ": BREAKPOINT - Check RF at ALB" << endl;
        BREAKPOINT(srcPort, "CHECK RF at ALB");
        needRestore = true;
    }
    if (needRestore)
    {
        IF_TESTER RF.ConnectAutoCalLoadBoard( srcPort, msrPort, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);
    }
    if (BreakpointCheckIF)
    {
        // SMA connector on side of the test head - may not actually be cabled up - have to look
        RF.ConnectIFOutput(msrPort, RF_IF_EXTERNAL);
        cout << __FILE__ " " STRINGIFY(__LINE__) ": BREAKPOINT - Check IF at Test Head" << endl;
        BREAKPOINT(msrPort, "Check IF at Test Head");
        RF.ConnectIFOutput(msrPort, RF_IF_TO_DIGITIZER);
        TIME.Wait(FilterDelay);
    }
}


void REDDRAGONVerifyScalarMeasureRF::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    BoolS modTest = REDDRAGONBase::FactoryMode;

    // characterization parameters added here.
    AddCharParameter("SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
    AddCharParameter( "SelectedMode",     "0 = All Modes, 1 = Scalar (normal), 2 = Reflected", IntS(0));
    // If modTest is selected we calibrate 10-600MHz
    AddCharParameter( "MinFreqMHz",       "Minimum Frequency in MHz", FloatS(10));
    AddCharParameter( "MaxFreqMHz",       "Maximum Frequency in MHz", FloatS(MaxFreqLimit/1e6));
    AddCharParameter( "MinPower",         "Minimum Power in dBm", FloatS(-60.0));
    AddCharParameter( "MaxPower",         "Maximum Power in dBm", FloatS(+23.0));
    AddCharParameter( "StepPower",        "Power Step in dB (positive, 0.25dB resolution)", FloatS(3.0));
    AddCharParameter( "PowerMeterReference", "Measure power meter to establish a reference. Take extra point if needed.", BoolS(true));
    AddCharParameter( "SelectedFreqMHz",  "Single frequency to run (0.0 = All Freqs) - for Plot", FloatS(0.0));
    AddCharParameter( "SelectedRBWkHz",   "Resolution Bandwidth in kHz (0, 0.1, 0.3, 1, 3, 10, 30, 100; -1.0 = auto)", FloatS(-1.0));
    AddCharParameter( "SelectedAvgs",     "UTP Averages (0 = autoselect, 1024 max)", IntS(0));
    AddCharParameter( "SelectedFreqRange", "0 = All Freq Ranges, 1 = <=MaxSourceFreq, 2 = 6GHz to 8GHz", IntS(0));
    AddCharParameter( "UseExtSourceAbove6GHz", "True=Cal using 6GHz Genenerator with External Source", BoolS(false));
    AddCharParameter( "EnablePlotDig",    "TRUE=Enable Digitizer Plotting (only SelectedFreqMHz)", BoolS(false));
    AddCharParameter( "DoSerialScaMsrRF", "False=Parallel", BoolS(false));
    AddCharParameter( "BreakpointCheckMeter","TRUE=Route RF to ALB power meter on bad capture + BREAKPOINT", BoolS(false));
    AddCharParameter( "BreakpointCheckRF","TRUE=Route RF to ALB debug port on bad capture + BREAKPOINT", BoolS(false));
    AddCharParameter( "BreakpointCheckIF","TRUE=Route IF to ALB debug port on bad capture + BREAKPOINT", BoolS(false));
}

void REDDRAGONVerifyScalarMeasureRF::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureRF::TaskSetup", "EXIT");
        return;
    }

    GET_CHAR_PARAM_INT( SelectedFilterCombo, 0, 0, REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS);
    GET_CHAR_PARAM_INT(SelectedMode, 0, 0, 2);
    GET_CHAR_PARAM_FLOAT(MinPower, MinPowerLimit, MinPowerLimit, MaxPowerLimit);
    GET_CHAR_PARAM_FLOAT(MaxPower, MaxPowerLimit, MinPowerLimit, MaxPowerLimit);
    GET_CHAR_PARAM_FLOAT(StepPower, 3.0, StepPowerResolution, StepPowerHighLimit);
    GET_CHAR_PARAM_BOOL(PowerMeterReference, true);
    GET_CHAR_PARAM_FLOAT(MinFreqMHz,  10, MinFreqLimit*1e-6, MaxFreqLimit*1e-6);
    GET_CHAR_PARAM_FLOAT(MaxFreqMHz, 10600, MinFreqLimit*1e-6, MaxFreqLimit*1e-6);
    GET_CHAR_PARAM_FLOAT(SelectedFreqMHz, 0.0, 0.0, MaxFreqLimit*1e-6);
    GET_CHAR_PARAM_FLOAT(SelectedRBWkHz, -1.0, -1.0, 100.0);
    GET_CHAR_PARAM_INT(SelectedAvgs, 0, 0, 1024);
    GET_CHAR_PARAM_INT(SelectedFreqRange, 0, 0, 2);
    GET_CHAR_PARAM_BOOL(UseExtSourceAbove6GHz, false);
    GET_CHAR_PARAM_BOOL(EnablePlotDig, false);
    GET_CHAR_PARAM_BOOL(DoSerialScaMsrRF, false);
    GET_CHAR_PARAM_BOOL(BreakpointCheckMeter, false);
    GET_CHAR_PARAM_BOOL(BreakpointCheckRF, false);
    GET_CHAR_PARAM_BOOL(BreakpointCheckIF, false);
}


void REDDRAGONVerifyScalarMeasureRF::DCVTaskExecute()        // Used to execute a Task
{
    // trace Internal Task Name
    if( DCVTrace ) REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureRF::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // task start time
    StartTaskTimeTrace();

    // Note: Global Options are set by REDDRAGONVerifySetup task
    // Note: TaskTrace and DoSerialMeasure are set by REDDRAGONVerifySetup task
    // Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_DCV
    // Note: UserCalMode based on ExpandedDatalog, ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in REDDRAGONVerifySetup task.
    // Note: CalObject is configured by REDDRAGONVerifySetup task
    // Note: REDDRAGON AutoCalLoadBoard is opened by the REDDRAGONVerifySetup task

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "REDDRAGONVerifyScalarMeasure_RF_Scalar" );

    // Additional measurements for ModTest
    BoolS modTest = REDDRAGONBase::FactoryMode; 
    REDDRAGON_TRACE( "modTest", modTest );

    //------------------------------------------------
    // Get Characterization parameters
    //------------------------------------------------
    bool useSelectedFreq = ( SelectedFreqMHz>=10.0 && SelectedFreqMHz<=10000.0);
    REDDRAGON_TRACE_COUT << "useSelectedFreq = " << useSelectedFreq << "\t SelectedFreqMHz = " << fmtMHz << SelectedFreqMHz << endl;

    // ---------------------
    // Clear the plot arrays
    // ---------------------
    if (useSelectedFreq && EnablePlotDig)
    {
        ArrayOfVrfMeasErrPlotArrays[0]=FloatS2D(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
        ArrayOfVrfMeasErrPlotArrays[1]=FloatS2D(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
    }

    //object containing rules to select a filter combo
    const REDDRAGON::FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    REDDRAGON::IFFilterCombo filterCombo;
   
    //Initialization
    RF.Initialize();
    TIME.Wait( InitializeDelay );

    //------------------------------------------------
    // Set Serial/Parallel measurement mode
    //------------------------------------------------

    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup

    REDDRAGON_TRACE_COUT << "DoSerialScaMsrRF = " << DoSerialScaMsrRF << endl;

    if( DoSerialScaMsrRF==true )
        pREDDRAGONCalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
    else
        pREDDRAGONCalObj->LoadEngineeringCalMode( RF_ENG_CAL_PARALLEL );

    if (!PowerMeterReference)
    {
        static const char *sss = "Reference Power Measurement Disabled - Normalizing to first source power measurement.";
        REDDRAGON_TRACE_COUT << sss << endl;
        pDatalogger->DLogTestMessage( 0, sss );
    }

    // Don't want nominal cal factors anywhere
    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );

    //---------------
    // Get Port List
    //---------------
    for(int freqRangeIdx(0); freqRangeIdx < 2; ++freqRangeIdx){
      if((SelectedFreqRange != 0) && (SelectedFreqRange != freqRangeIdx+1))
        continue;

    bool useVaunix((freqRangeIdx == 1) ? true : false);
    if (useVaunix){
      // Check for MaxMeasureFreq
      FloatS maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
      REDDRAGON_TRACE_VAL(maxMsrFreq);
      if ((maxMsrFreq != 8.0e9) && !UseExtSourceAbove6GHz)
        continue;
    }

    if(!useVaunix) {
      REDDRAGON_TRACE ("GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);", "CALL");
      pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAboveMaxSourceFreq);
    }
    else {
      REDDRAGONBase::Get_6GhzTo8GhzSourceFactors(ForceExternalSourceCal);
      REDDRAGON_TRACE ("GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);", "CALL");
      pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveEqualBelow6GHzAbove8GHz);
      //Once and only once, park the Vaunix low, turn it on.  Turn it off when done with all testing.
      IF_TESTER RF.SetAutoCalLoadBoardExternalSource (parkVaunixLevel,6e9);
      IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();
    }

    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE ("numPinSets", numPinSets);
     if(numPinSets < 1) {
        cout << "Cal Port List Has No Ports\n";
        return;
    }
    //------------------
    // Set Measure Modes
    //------------------
    std::vector<RF_MEASURE_MODE> rfModes = {RF_SCALAR, RF_REFLECTED};

    //------------------
    // Build Level Array
    //------------------

    // TODO mbegg As of 12/10/19 the SVM is incomplete and being revised.
    // SVM lists the following for Measure Level Accuracy
    //      +23, +19, +3, -12, -27, -42, -57
    // Do we need to hit them?  Don't have source capability at +23 or +19.
    //
    // Dynamic Range:  (Measure noise floor and IP3?  Probably not..)
    //      +20dBm --> -106dBm/Hz, +56dBm IP3 10-100MHz
    //      +10dBm --> -112dBm/Hz, +48dBm IP3, +15dBm P1dB 10-100MHz
    //  etc.

    const double levelHigh = MaxPower;
    double levelLow = MinPower;
    const double levelStep = StepPower;

    // Power sensor accuracy is best above 0dBm.
    // For a 0dBm measure level the source power is ~10dBm.
    // Also, digitizer usage is near maximum, with SNR about as good as it gets.
    double refPow = 0.0;
    // Power sensor good down to ~-40.  Allow for loss in ALB, and still
    // want good, fast measurements.
    double minSensorPow = -40.0;

    int numLevels = floor((levelHigh - levelLow)/levelStep) + 1;
    REDDRAGON_TRACE( "levelHigh", levelHigh)
    REDDRAGON_TRACE( "levelLow", levelLow)
    REDDRAGON_TRACE( "levelStep", levelStep)
    REDDRAGON_TRACE( "numLevels", numLevels)
    if (PowerMeterReference && levelHigh < minSensorPow)
    {
        // Force an extra point to be taken as a reference measurement
        ++numLevels;
        // Walk down to start point if necessary
        double pow = refPow;
        for (; pow > levelHigh; ++numLevels, pow -= StepPowerHighLimit) {};
    }
    REDDRAGON_TRACE( "numLevels", numLevels)
    FloatS1D levelsS1D(numLevels);
    int i = 0;
    if (PowerMeterReference && levelHigh < minSensorPow)
    {
        double pow = refPow;
        levelsS1D[i++] = pow;
        for (pow -= StepPowerHighLimit; pow > levelHigh; pow -= StepPowerHighLimit)
            levelsS1D[i++] = pow;
    }
    double pow = levelHigh;
    for (; i < numLevels; ++i, pow -= levelStep)
    {
        levelsS1D[i] = pow;
        REDDRAGON_TRACE_COUT <<  "levelsS1D[" << i << "]" << levelsS1D[i] <<  endl;
    }

    // ----------------
    // Max Source Level
    // ----------------
    double maxSrcLevel = 10.0;


    REDDRAGON_TRACE_COUT << "maxSrcLevel = " << fmtdB << maxSrcLevel << endl;

    const double minFreq = MinFreqMHz*1e6-0.5e-3;
    const double maxFreq = MaxFreqMHz*1e6+0.5e-3;

    //---------------------------
    // open the AutoCalLoadBoard
    //---------------------------
    REDDRAGON_TRACE_COUT << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    {
        REDDRAGON_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
        IF_TESTER AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        REDDRAGON_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    IF_TESTER if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "VrfScaMeasRF Auto Cal Loadboard Not Open" );

    //---------------------------
    // loop through list of ports
    //---------------------------
    FloatM1D msrFreqsM1D;
    int selectedFreqIdx = -1;

    REDDRAGON_TRACE_COUT << "-------------------------------Loop Through the CalList----------------------- " << endl;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
    {
        TestFreqPortStructure calStruct = (*calListIter);

        PinML msrPorts = calStruct.Ports;
        // The paired port is the port that drives the corresponding measure port
        // Note that incident ports have source on the same port as measure, but we're not testing that here
        PinML srcPorts = calStruct.PairedPort;
        unsigned int numMsrPorts = msrPorts.GetNumPins();
        unsigned int numSrcPorts = srcPorts.GetNumPins();

        // Allow for selecting an individual port (skip non-selected port)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if( numMsrPorts>1 ) msrPort2 = msrPorts[1];
        int msrPinNum1 = GetChanFromPinM(msrPort1);
        if (!isPortSelected(msrPinNum1)) {
            cout << "Measure Port " << msrPinNum1 << " not selected, skipping." << endl;
            continue;
        }
        int msrPinNum2 = GetChanFromPinM(msrPort2);
        if (!isPortSelected(msrPinNum2)) {
            cout << "Measure Port " << msrPinNum2 << " not selected, skipping." << endl;
            continue;
        }

        msrFreqsM1D = calStruct.FrequencyList;
        int numFreqs = msrFreqsM1D.GetSize();
        REDDRAGON_TRACE_COUT << "numFreqs = " << numFreqs << "msrFreqsM1D = " << msrFreqsM1D << endl;

        // Monitoring temperature drift is handy, but slow --> every channel rather than every frequency
        REDDRAGON_TRACE_COUT << "\nCheck Temperature" << endl;
        char buff[26];
        time_t now = time(NULL);    // current time (in seconds)
        strftime(buff, 26, "Time: %Y-%m-%d %H:%M:%S", localtime(&now));
        pDatalogger->DLogTestMessage( 0, buff );
        IF_TESTER TaskPass &= CheckTempMonitors();
        REDDRAGON_TRACE_COUT << "\n" << endl;

        //-------------
        // Define Setup
        //-------------
        if (!useVaunix)
          RF.DefineSetup("ScaMeasRFVerify", srcPorts, RF_SOURCE_CW);
        RF.DefineSetup("ScaMeasRFVerify", msrPorts, RF_MEASURE);
        RF.ResolveSetup("ScaMeasRFVerify");
        if( RFDIAG.GetSetupResolved()==false )
            throw TaskIncompleteException( "ScaMeasRFVerify is invalid" );
        RF.SelectSetup("ScaMeasRFVerify");

        // TODO mbegg DDC bug corrupting first few samples of capture.
        // Delay start of capture as a workaround until this is resolved.
        // May have been missing delays.
        RF.SetTriggerDelay(msrPorts, FloatS(16/*samps*/ / 3e6/*samps/sec*/));

        double    resBand = 0.0;
        FloatM1D  resBandM1D(numMsrPorts, 0.0);
        FloatM1D  msrLevelM1D(numMsrPorts, levelsS1D[0]);
        FloatM1D  srcLevelM1D(numMsrPorts, 0);
        unsigned  numSamples(0);
        UnsignedS UTPAverages(1u);
        int       pointCount = 0;

        //---------------------------
        // loop through measure modes
        //---------------------------
        for (int rfModeIndex = 0; rfModeIndex < rfModes.size(); rfModeIndex++)
        {
            // Skip non-selected modes
            if( SelectedMode!=0 && SelectedMode!=rfModeIndex+1)
            {
                REDDRAGON_TRACE_COUT << "Skipping Mode " << (rfModeIndex+1) << endl;
                continue;
            }

            RF_MEASURE_MODE rfMode = rfModes[rfModeIndex];
            FloatM minDSAPower(MaxPower);

            REDDRAGON_TRACE_COUT << "numFreqs = " << numFreqs << endl;
            REDDRAGON_TRACE_COUT << "msrFreqsM1D = " << msrFreqsM1D << endl;
            REDDRAGON_TRACE_COUT << endl;
            REDDRAGON_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
            REDDRAGON_TRACE_COUT << "---------------------------msrPorts " << msrPorts << "----------------------- " << endl;
            REDDRAGON_TRACE_COUT << "---------------------------------------------------------------------------------- " << endl;
            REDDRAGON_TRACE_COUT << "msrPorts = " << msrPorts << endl << "srcPorts = " << srcPorts << endl;

            // Force measure pins to wrong termination to prove driver is setting it correctly.
            FloatM1D DSA(numMsrPorts, 0.0);
            RFDIAG.SetPortOutputDSA(msrPorts, DSA);


            //------------------
            // FILTER COMBO LOOP
            //------------------            
            // Get the appropriate filter combo indexs for WDSP or DIGHB
            FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
            bool isWdsp = REDDRAGONBase::GetDigSlots(WdspHwType).any();
    
            for(auto fcIndex : calibratedFilterCombos)
            {

                int fcNum = fcIndex + 1;
                IntS fcNumS = fcNum;
                REDDRAGON_TRACE_VAL(fcNum);
                REDDRAGON::FCDigSettings fcDigSettings = GetFilterComboSetups(fcIndex);
                RF_FILTER_TYPE ifFilterType;                      
                FloatM1D loOffsetFreq, ifFilterFreq, diplexerFreq;
                FloatS sampleRate, hbFilterFreq;
                UnsignedS numSamples;
                DSP_FILTER_TYPE hbFilterType;
                UnsignedS decimationRatioS;
                UnsignedS numDeciSamplesS;
                
                if(!modTest && fcNum == 1){
                    REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fcNum) << endl;
                    continue;
                }

                // Skip Non-selected Filter combos
                bool isSelectedFilterCombo = SelectedFilterCombo==fcNum;
                if( (SelectedFilterCombo!=0 && !isSelectedFilterCombo) )
                {
                    REDDRAGON_TRACE_COUT << "Skipping FilterCombo Number " << IntS(fcNum) << endl;
                    continue;
                }

                //---------------
                // Frequency Loop
                //---------------
                for( unsigned int f=0 ; f < numFreqs ; f++)
                {
                    FloatS freqS = msrFreqsM1D[SITE_1][f];
                    if ((rfModeIndex == 1) && (freqS<= 200e6))  continue;  //Reflected
                    // Skip frequencies out of range
                    if (freqS < minFreq || freqS > maxFreq)
                        continue;
    
                    // Skip non-selected frequencies
                    if (useSelectedFreq) {
                        bool notSelectedFreq = fabs(SelectedFreqMHz*1e6-freqS) > 0.5;
                        if (notSelectedFreq)
                        {
                            REDDRAGON_TRACE_COUT << "Skipping Freq " << f << " " << fmtMHz << freqS*1e-6 << "MHz" << endl;
                            continue;
                        }
                        selectedFreqIdx = f;
                    }
                                                       
                    //skip freq if not supported by filter combo
                    if(!REDDRAGON::REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, freqS, filterComboDecision))
                        continue;
                    
                    // Set max srclevel based on filter combo and frequency
                    maxSrcLevel = 10.0;
                    if (fcNum ==1)
                    {  
                       if (freqS < 25e6) 
                           maxSrcLevel = 4;
                       else if  (freqS <= 100e6) 
                           maxSrcLevel = -2;
                    }
                    else
                    {      
                        maxSrcLevel = 10;   
                    }
                    if (freqS < 50e6) 
                       maxSrcLevel = 0;
                       
                    // can't source much higher than -10dBm above 8.6GHz   
                    if (freqS > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                         maxSrcLevel = -10;  
    
                    REDDRAGON_TRACE_COUT << "----------------------f" << f << " " << fmtMHz << freqS*1e-6 << "MHz" << "------Measures with Digitizer ----------- " << endl;
                    
                    //do user measure if fc 1 or if the freq overlaps with fc 9 or 8 which the setmeasure driver would override to by default
                    bool userMeasure = (fcNum == 1) || (fcNum == 7) || (fcNum == 10) || (fcNum == 13) || 
                        (fcNum != 9 && REDDRAGON::REDDRAGON_SUPPORT::DoesFCSupportThisFreq(9, freqS, filterComboDecision)) ||
                        (fcNum != 8 && REDDRAGON::REDDRAGON_SUPPORT::DoesFCSupportThisFreq(8, freqS, filterComboDecision));
                    //Get Filter Combo parameters regardless measure API
                    sampleRate = fcDigSettings.ConverterRate;
                    numSamples = fcDigSettings.Samples;
                    decimationRatioS = fcDigSettings.DecimationRatio;
                    numDeciSamplesS = fcDigSettings.DeciSamples;
                    loOffsetFreq.Resize(numMsrPorts, fcDigSettings.LOOffset);
                    filterCombo = REDDRAGON::filterCombos[fcIndex];
                    RF_FILTER_TYPE msbFilterType;
                    FloatS msbFilterFreq;
                    GetMSBFilterValues(filterCombo.msbFilter, msbFilterType, msbFilterFreq);
                    hbFilterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombo.dspFilterType;
                    hbFilterFreq = isWdsp ? msbFilterFreq : (FloatS)filterCombo.dspFilterFrequency;
                    
                    double ifffreq, diplexer;
                    REDDRAGON::REDDRAGON_SUPPORT::GetIFParamsFromFC(fcNum, ifffreq, ifFilterType, diplexer);
                    ifFilterFreq.Resize(numMsrPorts, ifffreq);
                    diplexerFreq.Resize(numMsrPorts, diplexer);
                    FloatM1D freqM1D(numMsrPorts, (double)freqS);
                    REDDRAGON_TRACE("freqS", freqS);
    
                    // Ensure Measure brought up to top msrLevel before source to prevent it from being slammed. (multiple SECONDS to recover)
                    UTPAverages = 1;
                    resBandM1D = 100e3;
                    msrLevelM1D = levelsS1D[0];
                    
                    if(!userMeasure)
                        RF.SetMeasure(msrPorts, rfMode, msrLevelM1D, freqM1D, resBandM1D, UTPAverages, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false, false);
                    else
                    {
                        FloatM CarrierM = loOffsetFreq[0];
                        FloatM FrequencyM = loOffsetFreq[0];
                        RF.SetDigitizer
                        (
                          msrPorts,
                          sampleRate,
                          decimationRatioS,
                          numDeciSamplesS,
                          hbFilterType,
                          hbFilterFreq, 
                          RF_HIGH_PRECISION,
                          UTPAverages,
                          RF_AVERAGE_UTP,
                          1,
                          CarrierM,
                          RF_LO_FREQUENCY,
                          FrequencyM,
                          false,
                          false
                        );
                        RF.SetMeasureUser( msrPorts, rfMode, msrLevelM1D, freqM1D, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq );
                    }
                        
                    IF_TESTER TIME.Wait( SourceDelay );
    
                    // Get autocal loadboard thru magnitude factors
                    // TODO mbegg Include mismatch effects in gain equation
                    // TODO mbegg Change between s12 and s21 depending on direction of signal flow (or does the fn handle that for us?)
                    FloatM1D lb_s12MagsM1D(numMsrPorts);
                    IF_TESTER {
                      if (useVaunix){
                        FloatM2D lb_factorsM2D;
                        double lb_s12Mag;
                        RF.ReadAutoCalLoadBoardFactors(msrPorts, RF_AUTOCAL_EXTERNAL_SOURCE, freqM1D, lb_factorsM2D, UTL_VOID ); 
                        lb_s12Mag = 10.0*MATH.Log((FloatS)(lb_factorsM2D[SITE_1][0][2] * lb_factorsM2D[SITE_1][0][2] + lb_factorsM2D[SITE_1][0][3] * lb_factorsM2D[SITE_1][0][3]));
                        lb_s12MagsM1D = lb_s12Mag;
                      }
                      else
                        lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                    }
                    else
                        lb_s12MagsM1D = -10.0;
    
                    // Hold some results for use in next loop iteration
                    FloatM1D previouslastSrcLevelM1D(numMsrPorts, -999.99);
                    FloatM1D lastSrcLevelM1D(numMsrPorts, -999.99);
                    FloatM1D lastMsrLevelM1D(numMsrPorts, -999.99);
                    FloatM1D previouslastDigRdgsM1D(numMsrPorts, -999.99);
                    FloatM1D lastDigRdgsM1D(numMsrPorts, -999.99);

                    // -------------------
                    // Loop through levels
                    // -------------------
                    FloatM1D thisSrcErrorM1D(numMsrPorts, 0.0); // DSL SPR180090
                    FloatM1D digBaselineM1D(numMsrPorts, 0.0); // DSL SPR180090
                    FloatM1D digBaselinedB(numMsrPorts, 0.0); // DSL SPR180090
                    FloatM1D digPointErrorsM1D(numMsrPorts, 0.0);
                    FloatM1D msrErrorM1D(numMsrPorts, 0.0);
    
                    // -------------------
                    // Determine min level for this freq + mode (i.e. forced to REFLECT)
                    // -------------------
                    double minLevelForMode = GetMinLevel(freqS, rfMode);
                    double msrLevel;
                    FloatM1D digRdgs1M1D(numMsrPorts); 
                    // Power averaging required for the Vaunix source
                    int pwrAvgs (useVaunix ? 8 : 1);
                    FloatM1D freqArray;
                    FloatM1D simData;
                    freqArray.Resize(numSamples);
                    simData.Resize(numSamples);
                    RF_RCV_PATH lastpath = RF_RCV_PATH_UNKNOWN;
                    RF_RCV_PATH fixedpath = RF_RCV_PATH_4;
                    double lastdesiredLevel;
                    for (int levelIndex = 0; levelIndex < numLevels; ++levelIndex)
                    {
                        msrLevel = levelsS1D[levelIndex];
                        if (msrLevel < minLevelForMode)
                            break;
    
                        msrLevelM1D = msrLevel;
    
                        REDDRAGON_TRACE_COUT << "levelIndex = " << levelIndex << "  msrLevel = " << fmtdB << msrLevel << endl;
    
                        FloatS nextStep(0.0);
                        if (levelIndex+1 < numLevels)
                            nextStep = msrLevel - levelsS1D[levelIndex+1];
    
                        // Don't want to lose a whole digit to the single frequency of 10GHz.
                        // Could subtract 1 MHz from freq --> problem eliminated, but frequences harder to decipher.
                        unsigned int TestIDMHz = (unsigned int)(freqS/1.0e6+0.5); //if(TestIDMHz>9999) TestIDMHz=9999; // for datalogging
                        // How unique should the testID be?  Unique per measurement.
                        // Channel numbers handled separately - do not include here
                        // CheckTempMonitors() uses testID = 10000*brickNum + 1000*ModuleNum + 100;
                        // Since we don't support frequencies down to 1MHz there is no conflict
                        // Base #: 400000000 (Assigned in REDDRAGONVerifyTestIDRegistry.h - applied elsewhere.)
                        // Format: SffffMlll  << M = Mode, f = freq, l = level, S = Source (4=Loopback, 5=ExternalSource(Vaunix))
                        unsigned testIDMeastMode;

                        if ((fcNum == 1) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 0;
                        else if ((fcNum == 1) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 1000;
                        else if ((fcNum == 9) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 2000;
                        else if ((fcNum == 9) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 3000;
                        else if ((fcNum == 10) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 4000;
                        else if ((fcNum == 10) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 5000;
                        else if ((fcNum == 13) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 6000;
                        else if ((fcNum == 13) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 7000;
                        else if ((fcNum == 17) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 8000;
                        else if ((fcNum == 17) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 9000;
                        else if ((fcNum == 7) && (rfMode == RF_SCALAR))
                           testIDMeastMode = 10000;
                        else if ((fcNum == 7) && (rfMode == RF_REFLECTED)) 
                           testIDMeastMode = 11000;

                        int dlogTestID = TestIDMHz * 10000 + testIDMeastMode + Power2Index(msrLevel);

                        FloatM1D expDigRdgsM1D(numMsrPorts);
                        FloatM1D levelDeltaM1D(numMsrPorts);
                        FloatM1D expDeltaRdgsM1D(numMsrPorts);
    
                        // ---------------------------------------
                        // Set the source level, capped to its max
                        // ---------------------------------------
                        srcLevelM1D = msrLevelM1D - lb_s12MagsM1D;
                        // FC13 at 9Ghz-9.5Ghz passband is a couple dB above others, so backoff the src not to overrange the msr port
                        if (freqS > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC && fcNum == 13)
                        {
                            srcLevelM1D-=13; // can't src hi level above 8.5GHz
                            if (msrLevel < -50_dBm)
                                continue;   //not optimized for low level src/msr above 8.5GHz
                        }
                        for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                            if (srcLevelM1D[SITE_1][pinIndex] > maxSrcLevel)
                                srcLevelM1D[SITE_1][pinIndex] = maxSrcLevel;

                        double desiredLevel(srcLevelM1D[SITE_1][0]);
                        double calibratedVaunixLevel(0);
                        double vaunixCalFactor(0);

                        // If not levelIndex 0 then RF.Prepare not called on source until next SetMeasure.
                        // Since the source is not using any waveforms that is OK.    
                        REDDRAGON_TRACE_COUT << "srcLevelM1D = " << fmtdB << srcLevelM1D << endl;
    
                        // Need Averages and RBW for SetMeasure below
                        GetUTPAverages(freqS, msrLevel, nextStep, rfMode, resBand, UTPAverages);
                        resBandM1D = resBand;
                        REDDRAGON_TRACE_COUT << "UTPAverages = " << UTPAverages
                                             << "\tResBW = " << fixed << setw(7) << setprecision(3) << resBand << endl;
                        
                        //Decide the path to measure msrerror based on nominal level table
                        fixedpath = RF_RCV_PATH_4;
                        FloatS nomMsrLevelS = GetMsrPathNomLevelIn( RF_RCV_PATH_4, freqS, RF_HIGH_PRECISION, fcNum);
                        if((fcNum != 1) && (fcNum != 17))
                        {
                            if(msrLevel > nomMsrLevelS) 
                                fixedpath = RF_RCV_PATH_5;
                        }
                        if((fixedpath == RF_RCV_PATH_4) && (msrLevel < (nomMsrLevelS - 40))) //If 40dB below nominal, boost UTP averages to suppress noise floor.
                            UTPAverages = 256;

                        //At msrpath switching point, hold source at last loop's source level, use previous srcerror to get the msrerror on the new path. 
                        if((lastpath != fixedpath) && (levelIndex != 0))
                        {  
                            RFDIAG.SetMeasureUser( msrPorts, fixedpath, rfMode, lastMsrLevelM1D, freqM1D, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq );
                            RF.Prepare();       // Propagate any change to digitizer
                        
                            IF_TESTER TIME.Wait( SourceDelay );
                            if(useVaunix){
                                REDDRAGONBase::GetVaunixCalFactor(lastdesiredLevel, freqS, calibratedVaunixLevel, vaunixCalFactor);
                                RF.SetAutoCalLoadBoardExternalSource(calibratedVaunixLevel,freqS); 
                                TIME.Wait(ExtSourceDelay);
                                srcLevelM1D = srcLevelM1D - vaunixCalFactor;
                            }
                            else {
                                RF.SetSource( srcPorts, lastSrcLevelM1D, freqM1D);
                                IF_TESTER TIME.Wait( SourceDelay );
                            }
                            RF.StartMeasure(msrPorts[0]);
                            RF.ReadFrequencyDomain(msrPorts[0], RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, UTL_VOID);
                            for (int iii = 0; iii < numMsrPorts; ++iii)
                                digRdgs1M1D[SITE_1][iii] = freqArray[SITE_1][0];
                            msrErrorM1D = digRdgs1M1D - (lastSrcLevelM1D + thisSrcErrorM1D + lb_s12MagsM1D);// only when path moves  
                        }

                        if(useVaunix){
                            REDDRAGONBase::GetVaunixCalFactor(desiredLevel, freqS, calibratedVaunixLevel, vaunixCalFactor);
                            REDDRAGON_TRACE_COUT << "DesiredLevel: " << desiredLevel 
                                      << " Freq: " << freqS 
                                      << " calibratedVaunixLevel:" << calibratedVaunixLevel 
                                      << " vaunixCalFactor: " << vaunixCalFactor 
                                      << " ActualSourceLevel: " << desiredLevel - vaunixCalFactor
                                      << endl;
                            RF.SetAutoCalLoadBoardExternalSource(calibratedVaunixLevel,freqS); 
                            TIME.Wait(ExtSourceDelay);
                            // Source level is adjusted after programming the
                            // source so the error caculations can use the actual
                            // source level
                            srcLevelM1D = srcLevelM1D - vaunixCalFactor;
                        }
                        else {
                            RF.SetSource( srcPorts, srcLevelM1D, freqM1D);
                            IF_TESTER TIME.Wait( SourceDelay );
                        }
                        // ------------------------------------------------------------------
                        // For first level, take a reference measurement with the power sensor
                        // ------------------------------------------------------------------
    
                        if ((levelIndex == 0) && PowerMeterReference && (!useVaunix))
                        {
                            // Connect source to power sensor
                            IF_TESTER RF.ConnectAutoCalLoadBoard( srcPorts, RF_AUTOCAL_POWER_SENSOR);
                            IF_TESTER TIME.Wait( ALBConnectDelay );
    
                            // Getting occasional bad reference measurement which causes ALL measurements at this freq to fail
                            FloatM1D loadBoardPowerM1D(numSrcPorts);
                            const int num_tries = 3;
                            FloatM2D loadBoardPowerM2D(num_tries, numSrcPorts);
                            for (int tri = 0; tri < num_tries; ++tri)
                            {
                                // Measure the source with the power sensor
                                RF.MeasureAutoCalLoadBoardPower(srcPorts, srcLevelM1D, freqM1D, loadBoardPowerM1D, srcLevelM1D);  // last arg is sim value
                                REDDRAGON_TRACE_COUT << "REFERENCE power sensor measurement " << tri << " = " << fmtdB << loadBoardPowerM1D << " dBm" << endl;
                                loadBoardPowerM2D.SetValue(tri, loadBoardPowerM1D);
                            }
                            for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                            {
                                FloatM1D measts(num_tries);
                                double min = loadBoardPowerM2D[SITE_1][0][pinIndex];
                                double max = min;
                                double mean = min;
                                measts[SITE_1][0] = min;
                                for (int tri = 1; tri < num_tries; ++tri)
                                {
                                    measts[SITE_1][tri] = loadBoardPowerM2D[SITE_1][tri][pinIndex];
                                    double tmp =  measts[SITE_1][tri];
                                    if (tmp > max) max = tmp;
                                    if (tmp < min) min = tmp;
                                    mean += tmp;
                                }
                                mean /= num_tries;
                                if (max - mean > 0.1 || mean - min > 0.1)
                                {
                                    // Deviation of points is too large - set BREAKPOINT here
                                    REDDRAGON_TRACE_COUT << "BAD REF MEAS - deviation too high: " << freqS*1e-6 << " MHz  Min "
                                              << min << "  Mean " << mean << "  Max " << max << std::endl;
                                    // Drop min and max from mean
                                    if (num_tries > 2)
                                        mean = (mean * num_tries - min - max)/(num_tries-2);
                                }
                                loadBoardPowerM1D[SITE_1][pinIndex] = mean;
                                // Calculate the error between the expected level and the measured level.  The power sensor is assumed to be
                                // perfect, so we assume that any error measured here will be present throughout the level sweep.
                                // We will call this error the source error.
                                thisSrcErrorM1D[SITE_1][pinIndex] = loadBoardPowerM1D[SITE_1][pinIndex] - srcLevelM1D[SITE_1][pinIndex];
                                REDDRAGON_TRACE_COUT << "Autocal Loadboard Power for source port " << srcPorts[pinIndex] << " = " << fmtdB << loadBoardPowerM1D[pinIndex] << " dBm "<< endl;
   
                                unsigned tstid = 100000000 + TestIDMHz * 10000 + testIDMeastMode + Power2Index(msrLevel);
                       

                                const PinM dlogPort = msrPorts[pinIndex];
                                double dlogTarget = 0.0;
                                double dlogValue = (!using_sim) ? (double)thisSrcErrorM1D[SITE_1][pinIndex] : dlogTarget;
                                double ScaMsrTol = REDDRAGONSourceVerifyGetTolerance( true, (float)freqS, (float)srcLevelM1D[SITE_1][0], RF_ADJACENT_PORT_MODULE_DISABLED );
                                FloatS ExtGenMeasureVrf = 1.0;

                                if (useVaunix)
                                    GetTaskParameter( "ExtGenMeasureVrf", ExtGenMeasureVrf, ExtGenMeasureVrf);
                                    
                                double dlogLoLim = dlogTarget - (ScaMsrTol * ExtGenMeasureVrf);
                                double dlogHiLim = dlogTarget + (ScaMsrTol * ExtGenMeasureVrf);
                                char comment[256];
                                sprintf(comment, "Vrf Msr ScalarRF REFERENCE %8.3fMHz Src %7.2fdBm",
                                        (double)freqS * 1e-6, (double)srcLevelM1D[SITE_1][pinIndex]);
                                // wide open limits above 8.5GHz
                                if (freqS > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                                {
                                    dlogTarget = TR_NO_FLOAT;                                            
                                    dlogLoLim  = TR_NO_FLOAT;                                            
                                    dlogHiLim  = TR_NO_FLOAT;                                            
                                }                                
                                TaskPass &= pDatalogger->DLog(  tstid,
                                                                dlogPort,
                                                                dlogValue,
                                                                dlogTarget,
                                                                dlogLoLim,
                                                                dlogHiLim,
                                                                DLOG_SCALE_NONE,
                                                                DLOG_UNIT_DB,
                                                                comment,
                                                                3,
                                                                STDF_RATIO_LINEAR);
                            }
                        
                        } // if (levelIndex == 0)
                        //Connect loadboard to external/10dB path for digitizer measurement
                        if (levelIndex == 0)
                        {
                            if(useVaunix)
                                RF.ConnectAutoCalLoadBoard(msrPorts, RF_AUTOCAL_EXTERNAL_SOURCE);
                            else
                                RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
                            TIME.Wait( ALBConnectDelay );
                        }
    
                        // ---------------------
                        // Measure source offset
                        // ---------------------
    
                        // If the programmed source level is changing, we want to measure any error in the source.
                        // To do this we decrease the source level but do not decrease the measure level, and take a measurement of the new source level
                        // using the same measure level as the last time through the loop.  The expected value is the value of the previous measurement
                        // minus the difference between the new and old source levels.
                        if (levelIndex != 0 && srcLevelM1D != lastSrcLevelM1D)
                        {
                            // Take the measurement of the new source setting to update source error
                            IF_TESTER RF.StartMeasure(msrPorts);
                            FloatM1D digRdgsM1D(numMsrPorts);
                            IF_TESTER RF.ReadPower( msrPorts, digRdgsM1D, srcLevelM1D + lb_s12MagsM1D);
                            thisSrcErrorM1D = (digRdgsM1D - msrErrorM1D) - (srcLevelM1D + lb_s12MagsM1D);           
                        } 
                        //When measure path moves, update measure error
                        if(lastpath != fixedpath)
                        {                       
                            FloatM CarrierM = loOffsetFreq[0];
                            FloatM FrequencyM = loOffsetFreq[0];
                            RF.SetDigitizer
                            (
                                msrPorts,
                                sampleRate,
                                decimationRatioS,
                                numDeciSamplesS,
                                hbFilterType,
                                hbFilterFreq, 
                                RF_HIGH_PRECISION,
                                UTPAverages,
                                RF_AVERAGE_UTP,
                                1,
                                CarrierM,
                                RF_LO_FREQUENCY,
                                FrequencyM,
                                false,
                                false
                            );
                            //Use RFDIAG API to select measure path regardless of filter combo selection
                            RFDIAG.SetMeasureUser( msrPorts, fixedpath, rfMode, msrLevelM1D, freqM1D, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq );
                            RF.Prepare();       // Propagate any change to digitizer
                            
                            IF_TESTER TIME.Wait( SourceDelay );
                            RF.StartMeasure(msrPorts[0]);
                            RF.ReadFrequencyDomain(msrPorts[0], RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, UTL_VOID);
                            for (int iii = 0; iii < numMsrPorts; ++iii)
                                digRdgs1M1D[SITE_1][iii] = freqArray[SITE_1][0];
                            msrErrorM1D = digRdgs1M1D - (srcLevelM1D + thisSrcErrorM1D + lb_s12MagsM1D);// only when path moves  
                        } 
                        //Get UTP averages again after getting srcerr
                        GetUTPAverages(freqS, msrLevel, nextStep, rfMode, resBand, UTPAverages);    
    
                        // Calculate new expected value.  The theoretical expected value is the source level minus the attenuation from the 10dB pad,
                        // but we add in the measured source error from just above, and the reference error measured at the beginning.
                        expDigRdgsM1D = srcLevelM1D + lb_s12MagsM1D + thisSrcErrorM1D;
                        REDDRAGON_TRACE_COUT << "expDigRdgsM1D = " << fmtdB << expDigRdgsM1D << endl;
                        // Set up measure for digitizer reading on path from ranging table  
                        if(!userMeasure) 
                        {
                            RF.SetMeasure(msrPorts, rfMode, msrLevelM1D, freqM1D, resBandM1D, UTPAverages, RF_AVERAGE_UTP, RF_SYNC_MODE_SYNCHRONOUS, false, false);
                        }
                        else
                        {                            
                            FloatM CarrierM = loOffsetFreq[0];
                            FloatM FrequencyM = loOffsetFreq[0];
                            RF.SetDigitizer
                            (
                                msrPorts,
                                sampleRate,
                                decimationRatioS,
                                numDeciSamplesS,
                                hbFilterType,
                                hbFilterFreq, 
                                RF_HIGH_PRECISION,
                                UTPAverages,
                                RF_AVERAGE_UTP,
                                1,
                                CarrierM,
                                RF_LO_FREQUENCY,
                                FrequencyM,
                                false,
                                false
                            );
                            RF.SetMeasureUser( msrPorts, rfMode, msrLevelM1D, freqM1D, loOffsetFreq, ifFilterType, ifFilterFreq, diplexerFreq );
                      
                        }
                        RF.Prepare();       // Propagate any change to digitizer
                        
                        IF_TESTER TIME.Wait( SourceDelay );
                        FloatM1D sampleFreqM1D = RF.GetMeasureSampleRate(msrPorts);
                        double sampleFreq = MATH.Max(sampleFreqM1D)[SITE_1];
                        const UnsignedM1D NumSamps = RF.GetMeasureSamples(msrPorts);
                        const UnsignedS1D samps    = NumSamps[SITE_1];
                        numSamples = samps[0];
    
                        // Getting timeouts on captures with lots of averages
                        // Added * 1.2 multiplier after large capture timed out in valgrind build
                        RF.SetTimeout(FloatS((numSamples/sampleFreq * 1.2 + 0.025) * UTPAverages));
                        IF_TESTER TIME.Wait( DigitizerDelay );
                        // --------------------
                        // Make the measurement
                        // --------------------
                        FloatS pAvgVal = 0.0;
                        for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)//pwrAvgs = 8 when using vaunix, otherwise pwrAvgs = 1
                        {
                            RF.StartMeasure(msrPorts[0]);
                            REDDRAGON_TRACE_COUT << "ReadFrequencyDomain. Pin: " <<  msrPorts[0] << endl;
                            RF.ReadFrequencyDomain(msrPorts[0], RF_LOG_DBM, RF_DATA_CALIBRATED, freqArray, UTL_VOID);
                            REDDRAGON_TRACE_COUT << "Check OverRange. Pin: " <<  msrPorts[0] << endl;
                            BoolS overRange = CheckOverRange(msrPorts[0]);
    
                            //dbm to mW to average
                            FloatS dbmVal = freqArray[SITE_1][0];
                            pAvgVal += MATH.Pow(10.0, (dbmVal/10.0));
                        }
    
                        FloatM refValue = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm
                        FloatM1D digPointRdgsM1D(numMsrPorts, refValue);

                        // Don't know which port the overrange happened on. Use:
                        BoolM1D overrangeM1D;
                        RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
                        if (overrangeM1D.AnyEqual(true))
                        {
                            // Aside: Jim Morse said that the digitizer will overrange before the RF/IF path hits P1dB.
                            utl_IPinML internal_pin = UTL_GetInternalPinML(msrPorts);
                            utl_IPinMLIter i_pin = internal_pin.Begin();
                            PinMLIter m_pin = srcPorts.Begin();
                            PinMLIter s_pin = srcPorts.Begin();
                            for (int iii=0; !m_pin.End(); ++s_pin, ++m_pin, ++i_pin, ++iii)
                            {
                                // /vobs/diags/DCVDatalog/genericDlog.h:
                                // bool DLogFailMessage(int slot, int channel, int testId, const char *msg1, const char *msg2);
                                TaskPass &= pDatalogger->DLogFailMessage((*i_pin).GetBoardSlot(), (*i_pin).GetBoardChannel(), dlogTestID, "FAILED: Digitizer Over Range.", "");
                                ConnectALBExternal(*s_pin, *m_pin, srcLevelM1D[iii], freqS);
                            }
                            if (1 == numMsrPorts)
                                // No sense continuing with an obviously bad capture
                                continue;
                            // TODO If multiple ports, can we exclude port with bad capture?
                        }
    
                        // -----------------
                        // Compute the error
                        // -----------------
                        digPointErrorsM1D = digPointRdgsM1D - (srcLevelM1D + thisSrcErrorM1D + lb_s12MagsM1D);
                        // Save levels, paths for next loop's comparison. Save digitizer reading for extended dlog.
                        lastSrcLevelM1D = srcLevelM1D;
                        lastMsrLevelM1D = msrLevelM1D;
                        lastdesiredLevel = desiredLevel;
                        lastpath = fixedpath;
                        previouslastDigRdgsM1D = lastDigRdgsM1D;
                        lastDigRdgsM1D = digPointRdgsM1D;
                        

                        // --------------------------------------------------------------
                        // Also read back time domain, compute stats for expanded datalog
                        // --------------------------------------------------------------
                        FloatM2D time_domain(numMsrPorts, numSamples*2);
                        FloatM2D time_domain_sim_M2D(numMsrPorts, numSamples*2, 0.0);
                        RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, time_domain_sim_M2D);
    
                        REDDRAGON_TRACE_COUT << " time_domain = " << time_domain << endl;
    
                        // --------------------------------------------------
                        // Loop through the Ports and Datalog the Cal Factors
                        // --------------------------------------------------
                        for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                        {
                            // datalog each port
                            PinM dlogPort = msrPorts[pinIndex];
                            int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                            
                            FloatM1D ttt = time_domain[pinIndex];
                            FloatM msr_RxDSA(RFDIAG.GetMeasureRxDSA(dlogPort));
                            FloatM msr_IfDSA(RFDIAG.GetMeasureIfDSA(dlogPort));  
                            
                            int sz1 = ttt.GetSize(1);
                            bool new_haveDSA(msr_RxDSA > 0 || msr_IfDSA > 0);
                            static bool old_haveDSA(1);
                            static FloatS ranOutOfDSALevel(-1);

                            FloatM1D intermedFreqM1D;                         
    
                            RFRcvPathM1D msr_Path(RFDIAG.GetMeasurePath(dlogPort));
                            RFSrcPathM1D src_Path(RFDIAG.GetSourcePath(srcPorts[pinIndex]));
                            FloatS msrLevelS = msrLevel;
                            FloatS srcLevelS = srcLevelM1D[SITE_1][pinIndex];
    
                            // Remember this time domain is a complex DDC to 0Hz output, not a sinusoid!
                            // Confirm 0Hz IF for CplxStatsMag()
                            intermedFreqM1D = RF.GetDigitizerIFFrequency(msrPorts);
    
                            // Collect figures of merit on capture quality
                            FloatM magMean, magMin, magMax, magRMS, magStdDev;
                            RFS::MATH::CplxStatsMag(ttt, UTL_VOID, magMean, magMin, magMax, magRMS, magStdDev);
    
                            // When do we run out of DSAs?
                            // TODO Does not handle multiple parallel channels/sites
                            if (new_haveDSA != old_haveDSA)
                            {
                                if (new_haveDSA)
                                    ranOutOfDSALevel = -1;      // Top of loop or new Path
                                else
                                {
                                    // Ran out of DSAs - record this point
                                    ranOutOfDSALevel = msrLevel;
                                    REDDRAGON_TRACE_COUT << " *** Out of Measure DSAs at " << fmtdB << msrLevel << " dBm" << endl;
                                    if (minDSAPower[SITE_1] > msrLevel)
                                        minDSAPower[SITE_1] = msrLevel;
                                }
                                old_haveDSA = new_haveDSA;
                            }    
                            REDDRAGON_TRACE_COUT
                                << std::fixed
                                << " " << dlogPort
                                << "\t# cplx samps "  << setw(5) << setprecision(0) << sz1/2
                                << " Mag Min "        << setw(9) << setprecision(7) << magMin
                                << " Mean "           << setw(9) << setprecision(7) << magMean
                                << " RMS "            << setw(9) << setprecision(7) << magRMS
                                << " Max "            << setw(9) << setprecision(7) << magMax
                                << " Std "            << setw(9) << setprecision(7) << magStdDev
                                << " MSR Path "                            << msr_Path[SITE_1][0]
                                << " RF DSA " << setw(5) << setprecision(2) << msr_RxDSA
                                << " IF DSA " << setw(5) << setprecision(2) << msr_IfDSA
                                << " SRC Pin "    << srcPorts[pinIndex]
                                << " Path "        << src_Path[SITE_1][0]
                                << endl; 
    
                            // Deviation about mean (stddev) is noise.
                            FloatM SN_linear(magMean/(magStdDev+1e-100));
                            FloatM RAW_SNR(20*MATH.Log(SN_linear+1e-100));
    
                            // Averaged noise goes down with 10*log10(N), but stddev and mean become stable as N gets large.
                            // If don't account for increasing number of samples then ResBW has no effect (and it should.)
                            // The adjusted SNR feels optimistic and makes the SNR check useless except for really bad captures.
                            double log10N = 10*log10(sz1/2);
                            FloatM SNR = RAW_SNR + log10N;
                            REDDRAGON_TRACE_COUT << std::fixed << setprecision(2) << "   Raw SNR = " << RAW_SNR << "dB   Log10(N) = " << log10N << "dB  --> SNR " << SNR << endl;
    
                            FloatM digUsage(20*MATH.Log(MAX(magMax,-magMin)+1e-100));   // How efficiently are we using the digitizer?
                            StringS dlogComment;
                            GetDlogComment(dlogComment, "Vrf Msr ScalarRF", rfMode, freqS, msrLevelS, srcLevelS, FloatS(resBand), UTPAverages, UnsignedS(fcNum));
    
                            double dlogTarget = 0.0;
                            double dlogValue = (!using_sim) ? (double)digPointErrorsM1D[SITE_1][pinIndex] : dlogTarget;
                            double ScaMsrTol = REDDRAGONMeasureVerifyGetTolerance( freqS, msrLevel );
                            FloatS ExtGenMeasureVrf = 1.0;
                               
                            if (useVaunix)
                                GetTaskParameter( "ExtGenMeasureVrf", ExtGenMeasureVrf, ExtGenMeasureVrf);
                                
                            double dlogLoLim = dlogTarget - (ScaMsrTol * ExtGenMeasureVrf);
                            double dlogHiLim = dlogTarget + (ScaMsrTol * ExtGenMeasureVrf);

                            //TODO MC This needs to be removed when cal and ver work.
                            if ((fcNumS ==1))
                            {
                               dlogLoLim = -3;
                               dlogHiLim = 3;
                            }    
                            
                            // wide open limits above 8.5GHz
                            if (freqS > REDDRAGON::REDDRAGON_MAX_FREQUENCY_SPEC)
                            {
                                dlogTarget = TR_NO_FLOAT;                                            
                                dlogLoLim  = TR_NO_FLOAT;                                            
                                dlogHiLim  = TR_NO_FLOAT;                                            
                            }
                            unsigned tstid2 = 200000000 + TestIDMHz * 10000 + testIDMeastMode + Power2Index(msrLevel);

                            TaskPass &= pDatalogger->DLog(  tstid2,
                                                            dlogPort,
                                                            dlogValue,
                                                            dlogTarget,
                                                            dlogLoLim,
                                                            dlogHiLim,
                                                            DLOG_SCALE_NONE,
                                                            DLOG_UNIT_DB,
                                                            dlogComment,
                                                            3,
                                                            STDF_RATIO_LINEAR);
    
                            // show additional info in Factory Mode
                            if( ExpandedDatalog==true )
                            {
                                //-----------------
                                // Expanded Datalog
                                //-----------------
                                // stuff for expanded datalog + plotting   DSL SPR180090
                                FloatS digPointError = digPointErrorsM1D[SITE_1][pinIndex];
    
                                FloatS digRdgS = digPointRdgsM1D[SITE_1][pinIndex];
                                FloatS expDigRdgS = expDigRdgsM1D[SITE_1][pinIndex];

                                FloatS lb_s12MagS = lb_s12MagsM1D[SITE_1][pinIndex];
                                FloatS srcErrorS = thisSrcErrorM1D[SITE_1][pinIndex];
    
                                FloatS digRdgs1S = digRdgs1M1D[SITE_1][pinIndex];
                                FloatS expDeltaRdgS = expDeltaRdgsM1D[SITE_1][pinIndex]; 
    
                                FloatS lastDigRdgS = previouslastDigRdgsM1D[SITE_1][pinIndex]; 
                                FloatS levelDeltaS = levelDeltaM1D[SITE_1][pinIndex];
    
                                FloatS lastSrcLevelS = previouslastSrcLevelM1D[SITE_1][pinIndex];
                                PrintExpandedDlogMessage(msrLevelS, srcLevelS, srcErrorS, lb_s12MagS, expDigRdgS, digRdgS, desiredLevel, freqS, calibratedVaunixLevel, 
                                                         vaunixCalFactor, digPointError, digRdgs1S, expDeltaRdgS, lastDigRdgS, levelDeltaS, lastSrcLevelS, useVaunix);
                            }
    
                            // Detect failing points so we can set breakpoint and look at capture
                            bool BadCap = false;
                            REDDRAGON_TRACE_COUT << "ScaMsrTol = " << fmtdB << ScaMsrTol << endl;
                            if (dlogValue < dlogLoLim || dlogValue > dlogHiLim)
                            {
                                REDDRAGON_TRACE_COUT
                                    << fixed
                                    << "FAILING POINT: "
                                    << dlogPort
                                    << "\tFreq "        << setw(7) << setprecision(2) << freqS/1e6
                                    << " MHz\tMeasPow " << setw(4) << setprecision(0) << right << msrLevel
                                    << " dBm\tError "   << setw(5) << setprecision(2) << right << digPointErrorsM1D[SITE_1][pinIndex]
                                    << "dB" << endl<<endl;
                                BadCap = true;
                            }
    
                            // Heuristic to detect bad captures.
                            // Assume if noise floor is 20dB down it affects the 0.01dB digit,
                            // which is noticeable and can accumulate to significant error.
                            if (SNR < 20)
                            {
                                REDDRAGON_TRACE_COUT << "BAD SNR " << fmtdB << SNR << " < 20dB" << endl;
                                BadCap = true;
                            }
                            // Could also look at noise on phase.
                            // Note phase is indeterminate as magnitude goes to 0.
                            // Also, phase wraparound at pi requires thought for setting good limits.
                            // --> phase not checked at this time.
    
                            // If not using "full" digitizer range (-6dB typ) then something may be wrong.
                            // Expect to use full digitizer range from ~0 dBm (source max 10dBm
                            // less ALB 10dB pad) down to point where run out of DSA range on measure,
                            // which varies by frequency, unit, and cal.
                            if (digUsage < -10)
                            {
                                // At top of range source is less than measure --> expect low readings
                                FloatS discrep = msrLevelS - expDigRdgsM1D[SITE_1][pinIndex];
                                // At lower range have run out of gain --> dig usage drops
                                if ( new_haveDSA && digUsage + discrep < -10 ||
                                    !new_haveDSA && digUsage - (msrLevel - ranOutOfDSALevel) < -10)
                                {
                                    REDDRAGON_TRACE_COUT
                                        << "BAD Digitizer Usage: " << fmtdB << digUsage
                                        << " dBfs  msrLevel " << msrLevelS
                                        << "  expDigRdgs " << expDigRdgsM1D[SITE_1][pinIndex]
                                        << "  haveDSA " << new_haveDSA
                                        << "  ranOutOfDSALevel " << ranOutOfDSALevel
                                        << endl;
                                    BadCap = true;
                                }
                            }
    
                            if (BadCap)
                                ConnectALBExternal(srcPorts[pinIndex], msrPorts[pinIndex], srcLevelS, freqS);
    
                            // -------------------------------
                            // Collect the digitizer plot data
                            // -------------------------------   
                            if (useSelectedFreq && EnablePlotDig)
                            {
                                // For debug, all of the measurements were made at the same frequency (SelectedFreqMHz)
                                ArrayOfVrfMeasErrPlotArrays[rfModeIndex][0][levelIndex]                 = msrLevelS;  // x-axis
                                ArrayOfVrfMeasErrPlotArrays[rfModeIndex][dlogPortNum][levelIndex]       = dlogValue;  // y-axis
                                ArrayOfVrfMeasErrPlotArrays[rfModeIndex][gPlotArrayWidth-2][levelIndex] = dlogLoLim;  // x-axis limit
                                ArrayOfVrfMeasErrPlotArrays[rfModeIndex][gPlotArrayWidth-1][levelIndex] = dlogHiLim;  // x-axis limit
                            }
                        } // pinIndex
    
                        // The external source (Vaunix) can only program levels
                        // down to ~-40dBm. Need to make sure source level does
                        // not exceed the measure level(with some headroom) and 
                        // potentially cause digitizer overranges
                        if(useVaunix && ((srcLevelM1D + lb_s12MagsM1D) >= msrLevelM1D)) {
                          REDDRAGON_TRACE_COUT << "Source Level > Measure Level." << endl;
                          break;
                        }   
                    } // levelIndex
    
                    ++pointCount;
                    if (pointCount % 80)
                        cout << "." << flush; // Busy Indicator when in Fails Only mode
                    else
                        cout << "." << endl;   // When dots go beyond edge of window don't see progress any more
                    pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer
                    REDDRAGON_TRACE_COUT << "Next Frequency " << endl;
    
                    if(useVaunix) {
                      // Park the Vaunix
                      RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,freqS); 
                    }
                } //frequency            
            }//FC loop 

            REDDRAGON_TRACE_COUT << "Next Mode " << endl;

            // Not useful for measure testing purposes to go below where the DSAs stop.
            // May still want to go lower for source testing.
            REDDRAGON_TRACE_COUT << " Maximum power for the "
                                 << (rfModes[rfModeIndex] == RF_SCALAR ? "RF_SCALAR" : "RF_REFLECTED")
                                 << " path with NO DSA is " << fmtdB << minDSAPower
                                 << " dBm" << endl;
        } // rfMode

        if (useSelectedFreq && selectedFreqIdx >= 0)
            cout << "\n\n *** Frequency SelectedFreqMHz = " << SelectedFreqMHz << " not found in the list of frequencies.\n\n";

        // Shouldn't need this, but have seen it in other DCV code
        // Makes sure that these ports will be terminated when we move on to the next test
        RF.Terminate(msrPorts);
        RF.Terminate(srcPorts);

        RF.DeleteSetup("ScaMeasRFVerify");

        REDDRAGON_TRACE_COUT << "Next Ports " << endl;

    } // port list

    // Turn off the external source once (will already be parked)
    if(useVaunix)
      RF.SetAutoCalLoadBoardExternalSourceOff();

    REDDRAGON_TRACE_COUT << "\nCheck Temperature - Final" << endl;
    IF_TESTER TaskPass &= CheckTempMonitors();
    REDDRAGON_TRACE_COUT << endl;


    // ----
    // Plot
    // ----

    if (useSelectedFreq && selectedFreqIdx >= 0 && EnablePlotDig)
    {
        PlotVerifyErrors(ArrayOfVrfMeasErrPlotArrays, rfModes, msrFreqsM1D, selectedFreqIdx);
    }

    } // freqRangeIdx Loop

    REDDRAGON_TRACE_COUT << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;

    // Leave the AutoCalLoadBoard open for the next task.  It will be closed in REDDRAGONVerifyCleanup

    // mark task end time
    EndTaskTimeTrace();

} // DCVTaskExecute()


void REDDRAGONVerifyScalarMeasureRF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    cout << endl;   // Newline after progress '.'s

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    REDDRAGON_TRACE_COUT <<  "pREDDRAGONCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void REDDRAGONVerifyScalarMeasureRF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
    if (MinFreqMHz > MaxFreqMHz)    MaxFreqMHz = MinFreqMHz;
    if (MinPower > MaxPower)        MaxPower = MinPower;
}


void REDDRAGONVerifyScalarMeasureRF::GetDlogComment(StringS &dlogComment,           // returned with specified args in the string
                                                    const StringS &description,     // Describe the test
                                                    const RF_MEASURE_MODE rfMode,   // discriminator enum
                                                    const FloatS &freq,             // frequency Hz
                                                    const FloatS &level,            // level
                                                    const FloatS &src,              // src level
                                                    const FloatS &RBW,
                                                    const UnsignedS &Avgs,
                                                    const UnsignedS &fcNum)
{
    double freqMHz = freq/1.0e6;
    char sss[128];
    sprintf(sss,
            " %s %8.3fMHz %7.2fdBm Src %7.2fdBm RBW %5.1fkHz Avgs %4u FC%d",
            rfMode == RF_SCALAR ? "scalar   " : "reflected",
            freqMHz,
            (double)level,
            (double)src,
            (double)RBW*1e-3,
            (unsigned)Avgs,
            (unsigned)fcNum);
            
    dlogComment = description + sss;
} // GetDlogComment()


void REDDRAGONVerifyScalarMeasureRF::PrintExpandedDlogMessage(
    double msrLevelS, double srcLevelS,
    double srcErrorS, double lb_s12MagS,
    double expDigRdgS, double digRdgS,
    FloatS desiredLevel, FloatS freqS, double calibratedVaunixLevel, double vaunixCalFactor,
    FloatS digPointError, FloatS digRdgs1S, FloatS expDeltaRdgS,
    FloatS lastDigRdgS, FloatS levelDeltaS, FloatS lastSrcLevelS, bool useVaunix)
{
    bool dlogon = false;
    StringS dlogMessage;
    char sss[80*10]; // 80 columns * 10 lines
    // stuff for expanded datalog   DSL SPR180090
    cout <<  "\t\t msrLevelS     = " << msrLevelS << endl << endl;
    if (useVaunix) {
      cout << "\t\t desiredLevel: " << desiredLevel 
           << " Freq: " << freqS 
           << " calibratedVaunixLevel: " << calibratedVaunixLevel 
           << " vaunixCalFactor: " << vaunixCalFactor 
           << " ActualSourceLevel: " << desiredLevel - vaunixCalFactor
           << std::endl;
    }
    
    cout << "\t\t dlogValue = digPointError = " << digPointError << endl << endl;
    
    cout << "\t\t digPointError = digRdgS - expDigRdgS = " << digPointError << endl;
    cout << "\t\t digRdgS       = " << digRdgS << endl;
    cout << "\t\t dexpDigRdgS   = " << expDigRdgS << endl << endl;
    
    cout << "\t\t expDigRdgS = srcLevelS +  lb_s12MagS + srcErrorS = " << expDigRdgS << endl;
    cout << "\t\t srcLevelS  = " << srcLevelS << endl;
    cout << "\t\t lb_s12MagS = " << lb_s12MagS << endl;
    cout << "\t\t srcErrorS  = " << srcErrorS << endl;
    
    cout << "\t\t srcErrorS   += digRdgs1S - expDeltaRdgS = " << srcErrorS << endl;
    cout << "\t\t digRdgs1S    = " << digRdgs1S << endl;
    cout << "\t\t expDeltaRdgS = " << expDeltaRdgS << endl << endl;
    
    cout << "\t\t expDeltaRdgS = lastDigRdgS - levelDeltaS = " << expDeltaRdgS << endl;
    cout << "\t\t lastDigRdgS  = " << lastDigRdgS << endl;
    cout << "\t\t levelDeltaS  = " << levelDeltaS << endl << endl;
    
    cout << "\t\t levelDeltaS   = lastSrcLevelS - srcLevelS =" << levelDeltaS << endl;
    cout << "\t\t lastSrcLevelS = " << lastSrcLevelS << endl;
    cout << "\t\t srcLevelS     = " << srcLevelS << endl << endl;
    
    if(dlogon)
    {
        sprintf(sss,
            "                                      Measure Level        = %7.2f dBm\n"
            "                                      Source Level         = %7.2f dBm\n"
            "                                      Source Error         = %7.2f dB\n"
            "                                      ALB 10dB Thru        = %7.2f dB\n"
            "                                      Expected Dig Reading = %7.2f dBm\n"
            "                                      Digitizer Reading    = %7.2f dBm\n",
            msrLevelS,
            srcLevelS,
            srcErrorS,
            lb_s12MagS,
            expDigRdgS, digRdgS
        );
        dlogMessage = sss;
        pDatalogger->DLogTestMessage( 0, (const char*)dlogMessage );
    }
}


void REDDRAGONVerifyScalarMeasureRF::GetUTPAverages(
    const FloatS& freq, const FloatS& level, const FloatS& nextStep, RF_MEASURE_MODE rfMode,
    double& resBW, UnsignedS& avgs)
{
    // Independent of frequency for now, but frequency is passed in just in case we need it.
    double lll = level;

    // Reflect coupler currently not used down low enough to need more averaging
    // if (rfMode == RF_REFLECTED) lll -= 40;
    // This code was tuned to give > 20dB SNR with 1dB steps.
    // Larger steps --> potentially negative SNR in source delta measurement -->
    // fudge "lll" to give a good next measurement also.
    lll -= nextStep;
#if 0
    // Goal is to maintain >= 20dB SNR so noise is in 0.01dB digit
    // First adjust resolution bandwidth (reject noise in DSP), then adjust # averages ("brute force")
    // Tam specified 1kHz RBW and 512 avgs down to -120dBm.
    // NOTE:  Using all RBW settings to prove they are good.
    if      (lll >=  -66)  resBW =   0.0;       //   5.33us (max RBW)
    else if (lll >=  -70)  resBW = 100e3;       //  10us
    else if (lll >=  -76)  resBW =  30e3;       //  33us
    else if (lll >=  -80)  resBW =  10e3;       // 100us
    else if (lll >=  -86)  resBW =   3e3;       // 333us
    else if (lll >=  -90)  resBW =   1e3;       //   1ms
    else if (lll >=  -96)  resBW = 300;         //   3ms
    else if (lll >= -100)  resBW = 100;         //  10ms (min RBW)
    else                   resBW =   1e3;       //   1ms

    if (SelectedRBWkHz >= 0.0) resBW = SelectedRBWkHz*1e3;
    else if (lll >= -100)  avgs = 1;
    else                   avgs = 512; // max for DIGHB is 1024; approx 20sec/point w. 100Hz RBW
#else
    if (SelectedRBWkHz >= 0.0) resBW = SelectedRBWkHz*1e3;
    else if (lll >=  -90)  resBW =   0.0;       //   5.33us (max RBW)
    else if (lll >= -100)  resBW = 100e3;       //  10us
    else if (lll >= -110)  resBW =  10e3;       //  10us
    else                   resBW =   1e3;       //   1ms

    if (SelectedAvgs > 0)  avgs = SelectedAvgs;
    else if (lll >=  -60)  avgs =    1;
    else if (lll >=  -70)  avgs =   10;
    else if (lll >=  -80)  avgs =  100;
    else                   avgs =  512;
#endif
}


double REDDRAGONVerifyScalarMeasureRF::GetMinLevel(const FloatS freq, RF_MEASURE_MODE rfMode)
{
    double gml;
    if (rfMode == RF_REFLECTED)
        // Reflect coupler is lossy and cannot use both LNAs.
        // May be forced by customer - 2nd arg to RF.SetMeasure()
        // DSAs stop changing -14dBm on one system --> add a guardband.
        gml = MAX(-20, MinPowerLimit);
    else
        gml = MinPowerLimit;
    return gml;
}

void REDDRAGONVerifyScalarMeasureRF::PlotVerifyErrors(ArrayOfFloatS2D ArrayOfVrfMeasErrPlotArrays, std::vector<RF_MEASURE_MODE> rfModes, FloatM1D msrFreqsM1D, int selectedFreqIdx)
{
    REDDRAGON_TRACE_COUT << "Wait: Plotting" << endl;
    
    for( int rfModeIndex=0; rfModeIndex<gNumPlotArrays; rfModeIndex++)
    {
        bool isSelectedMode = (SelectedMode==rfModeIndex+1);
        if( SelectedMode!=0 && !isSelectedMode) continue;
    
        RF_MEASURE_MODE rfMode = rfModes[rfModeIndex];
        StringS rfModeStr = (rfMode == RF_SCALAR ? "RF_SCALAR" : "RF_REFLECTED");
    
        // Plot the selected frequency if there is one, or the first in the list if not
        FloatS freqS = msrFreqsM1D[SITE_1][selectedFreqIdx];
    
    
        // Plot Verify Errors
        PlotFloatS2DArray( ArrayOfVrfMeasErrPlotArrays[rfModeIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                           StringS("VrfScalarMeasRF_") + rfModeStr + StringS("_Freq") + freqS.GetText(), // plotFileName,
                           GetExternalName() + StringS(": ") + rfModeStr + StringS(" Freq ") + freqS.GetText(),  // plotTitle,
                           StringS("Level(dB)"),                    // XLabel,
                           StringS("Error(dB)"),                    // YLabel,
                           SystemIdentificationString,              // Series Description
                           StringS("RD"),                   // SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDig );      // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
    
        // Statistic
        REDDRAGON_TRACE_COUT << endl << "Path = " << rfModeIndex << endl;
        StatisticsOfFloatS2DArray( ArrayOfVrfMeasErrPlotArrays[rfModeIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
    
    }  // for( int rfModeIndex ... )
    
    REDDRAGON_TRACE_COUT << "Done: Plotting " << endl;
}

UDSTASK_CLASS(REDDRAGONVerifyScalarMeasureRF)
