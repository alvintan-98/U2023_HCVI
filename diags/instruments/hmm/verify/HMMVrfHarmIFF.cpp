// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfHarmIFF.cpp
// Description: HMM DCV source file
//


#include "HMMVrfHarmIFF.h"
#include "HMMVrfHarmTestIDRegistry.h"    // for localRegistry[]

using namespace DCV;

namespace
{
    constexpr double plotArrayEmptyVal = 0.0;
    constexpr int freqPortsPlotWidth = 11;     // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
    constexpr int freqPlotLength = 1050;       // frequencies per filter 
    constexpr int numFltrPlotArrays = 3;       // 3
    constexpr int numModPlotArrays = 8;        // HMM = 8
    constexpr int freqDigPlotWidth = 15;       // 0=Xaxis, 1..3=Dig(ConvLS), 11..13=Dig(ConvHS) 14=LoLimit, 15=HiLimits
    
    FloatS2D digFreqDiplexerFilter1PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D digFreqDiplexerFilter2PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D digFreqDiplexerFilter3PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    ArrayOfFloatS2D arrayOfDigFreqDiplexerFilterPlotArrays(numFltrPlotArrays);
    
    FloatS2D detFreqDiplexerFilter1PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D detFreqDiplexerFilter2PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D detFreqDiplexerFilter3PlotArray(freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal);
    ArrayOfFloatS2D arrayOfDetFreqDiplexerFilterPlotArrays(numFltrPlotArrays);
    
    FloatS2D freqDig1PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig2PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig3PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig4PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig5PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig6PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig7PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    FloatS2D freqDig8PlotArray(freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal);
    ArrayOfFloatS2D arrayOfFreqDigPlotArrays(numModPlotArrays);
}

// This method is where parameters are initialized.
void HMMVrfHarmIFF::InitParams()
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.
    AddCharParameter("SelectedPort",          "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter("SelectedFilter",          "0 = All combinations, Num = Filter 1=50MHz, 2=200MHz, 3=800MHz.", IntS(0));
    AddCharParameter("SelectedConverter",       "0 = All ConverterOptions, Num = 1=Converter1(250MHz), 2=Converter2(400MHz)", IntS(0));
    AddCharParameter("SelectedIFFreqNum",       "0 = All IF Freqs, Num = FreqNum 1..1000.", IntS(0));
    AddCharParameter("SelectedFreqIncrement",   "0 = 8, Num = Increment 1..8.", IntS(8));
    AddCharParameter("DebugIFFreq",             "When not 0.0, the single Frequency used to assess repeatability 100 times.", FloatS(0.0));
    AddCharParameter("EnableDigFreq",           "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter("EnableDetFreq",           "TRUE=Enable Delta IF Freq SubTask.", BoolS(false));
    AddCharParameter("EnablePlotDigFreq",       "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDetFreq",       "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter("MsrLevel1BelowMax",       "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter("MsrLevel2BelowMax",       "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(9.0));

    // Connect plot arrays
    arrayOfDigFreqDiplexerFilterPlotArrays[0] = digFreqDiplexerFilter1PlotArray;
    arrayOfDigFreqDiplexerFilterPlotArrays[1] = digFreqDiplexerFilter2PlotArray;
    arrayOfDigFreqDiplexerFilterPlotArrays[2] = digFreqDiplexerFilter3PlotArray;

    arrayOfDetFreqDiplexerFilterPlotArrays[0] = detFreqDiplexerFilter1PlotArray;
    arrayOfDetFreqDiplexerFilterPlotArrays[1] = detFreqDiplexerFilter2PlotArray;
    arrayOfDetFreqDiplexerFilterPlotArrays[2] = detFreqDiplexerFilter3PlotArray;

    arrayOfFreqDigPlotArrays[0] = freqDig1PlotArray;
    arrayOfFreqDigPlotArrays[1] = freqDig2PlotArray;
    arrayOfFreqDigPlotArrays[2] = freqDig3PlotArray;
    arrayOfFreqDigPlotArrays[3] = freqDig4PlotArray;
    arrayOfFreqDigPlotArrays[4] = freqDig5PlotArray;
    arrayOfFreqDigPlotArrays[5] = freqDig6PlotArray;
    arrayOfFreqDigPlotArrays[6] = freqDig7PlotArray;
    arrayOfFreqDigPlotArrays[7] = freqDig8PlotArray;

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMVrfHarmIFF::TaskSetup()
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters here
    // None

    // Get CharParameters and Opvars here
    if( !GetCharParameter("SelectedPort", SelectedPort) ) cout << "Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_PORT"; SelectedPort = GetInt_OpVar(OpVarName); }
    if( SelectedPort < 0 || SelectedPort > 16 || (SelectedPort>0 && SelectedPort<9) ) 
    {
        cout << endl 
            << "------------------------------------------------------------------------------" << endl
            << "Invalid Port Selection: Select port between 9 and 16, defaulting to 0 for All." << endl
            << "------------------------------------------------------------------------------" << endl << endl;
        SelectedPort = 0;
        cout << "SelectedPort = " << SelectedPort <<  endl;
    }
    if( HMMTrace || SelectedPort != 0 ) cout << "SelectedPort = " << SelectedPort <<  endl;
    

    if( !GetCharParameter("SelectedFilter", SelectedFilter) ) cout << "Internal Error: Characaterization Parameter SelectedFilter not found, defaulting to " << SelectedFilter << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FLTR"; SelectedFilter = GetInt_OpVar(OpVarName); }
    if( SelectedFilter < 0 || SelectedFilter > 3 ) SelectedFilter = 0;
    if( HMMTrace || SelectedFilter != 0 )	cout << "SelectedFilter = " << SelectedFilter <<  endl;

    if( !GetCharParameter("SelectedConverter", SelectedConverter) ) cout << "Internal Error: Characaterization Parameter SelectedConverter not found, defaulting to " << SelectedConverter << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_DIG"; SelectedConverter = GetInt_OpVar(OpVarName); }
    if( SelectedConverter < 0 || SelectedConverter > 6 ) SelectedConverter = 0;
    if( HMMTrace || SelectedConverter != 0 )	cout << "SelectedConverter = " << SelectedConverter <<  endl;

    if( !GetCharParameter("SelectedIFFreqNum", SelectedIFFreqNum) ) cout << "Internal Error: Characaterization Parameter SelectedIFFreqNum not found, defaulting to " << SelectedIFFreqNum << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FREQ_NUM"; SelectedIFFreqNum = GetInt_OpVar(OpVarName); }
    if( SelectedIFFreqNum < 0 || SelectedIFFreqNum > 100 ) SelectedIFFreqNum = 0;
    if( HMMTrace || SelectedIFFreqNum != 0 )	cout << "SelectedIFFreqNum = " << SelectedIFFreqNum <<  endl;



    if( !GetCharParameter("SelectedFreqIncrement", SelectedFreqIncrement) ) cout << "Internal Error: Characaterization Parameter SelectedFreqIncrement not found, defaulting to " << SelectedIFFreqNum << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_FREQ_INCREMENT"; SelectedFreqIncrement = GetInt_OpVar(OpVarName); }
    if( SelectedFreqIncrement < 1 || SelectedFreqIncrement > 8 ) SelectedFreqIncrement = 8;
    if( HMMTrace || SelectedFreqIncrement != 8 )	cout << "SelectedFreqIncrement = " << SelectedFreqIncrement <<  endl;

    if( !GetCharParameter("EnableDigFreq", EnableDigFreq) ) cout << "Internal Error: Characaterization Parameter EnableDigFreq not found, defaulting to " << EnableDigFreq << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE"; EnableDigFreq = GetBoolOpVar(OpVarName); }
    if( HMMTrace || EnableDigFreq != true )	cout << "EnableDigFreq = " << EnableDigFreq <<  endl;

    if( !GetCharParameter("EnableDetFreq", EnableDetFreq) ) cout << "Internal Error: Characaterization Parameter EnableDetFreq not found, defaulting to " << EnableDetFreq << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE"; EnableDetFreq = GetBoolOpVar(OpVarName); }
    if( HMMTrace || EnableDetFreq != false )	cout << "EnableDetFreq = " << EnableDetFreq <<  endl;

    if( !GetCharParameter("EnablePlotDigFreq", EnablePlotDigFreq) ) cout << "Internal Error: Characaterization Parameter EnablePlotDigFreq not found, defaulting to " << EnablePlotDigFreq << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE_PLOT"; EnablePlotDigFreq = GetBoolOpVar(OpVarName); }
    if( HMMTrace || EnablePlotDigFreq != false )	cout << "EnablePlotDigFreq = " << EnablePlotDigFreq <<  endl;

    if( !GetCharParameter("EnablePlotDetFreq", EnablePlotDetFreq) ) cout << "Internal Error: Characaterization Parameter EnablePlotDetFreq not found, defaulting to " << EnablePlotDetFreq << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE_PLOT"; EnablePlotDetFreq = GetBoolOpVar(OpVarName); }
    if( HMMTrace || EnablePlotDetFreq != false )	cout << "EnablePlotDetFreq = " << EnablePlotDetFreq <<  endl;

    if( !GetCharParameter("DebugIFFreq", DebugIFFreq) ) cout << "Internal Error: Characaterization Parameter DebugIFFreq not found, defaulting to " << DebugIFFreq << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_DEBUG_FREQ"; DebugIFFreq = GetFloatOpVar(OpVarName); }
    if( HMMTrace || DebugIFFreq != 0.0 )	cout << "DebugIFFreq = " << DebugIFFreq <<  endl;

    if( !GetCharParameter("MsrLevel1BelowMax", MsrLevel1BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar(OpVarName); }
    if( HMMTrace || MsrLevel1BelowMax != 3.0 ) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter("MsrLevel2BelowMax", MsrLevel2BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars )
    { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar(OpVarName); }
    if( HMMTrace || MsrLevel2BelowMax != 9.0 ) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

    // Clear plot arrays
    for( int dfi = 0; dfi < numFltrPlotArrays; dfi++ ) 
        for( int pi = 0; pi < freqPortsPlotWidth; pi++ ) 
            for( int fi = 0; fi < freqPlotLength; fi++ )
            {
                arrayOfDigFreqDiplexerFilterPlotArrays[dfi][pi][fi] = plotArrayEmptyVal;
                arrayOfDetFreqDiplexerFilterPlotArrays[dfi][pi][fi] = plotArrayEmptyVal;
            }
    for( int mi = 0; mi < numModPlotArrays; mi++ ) for( int dpi = 0; dpi < freqDigPlotWidth; dpi++ ) for( int fi = 0; fi < freqPlotLength; fi++ ) arrayOfFreqDigPlotArrays[mi][dpi][fi] = plotArrayEmptyVal;

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMVrfHarmIFF::DCVTaskExecute()
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass == false ) return;

    unsigned int dlogTestID(0);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    TaskPass = true; // AND with DLog return value to keep track of Pass/Fail status

    // Turn off the use of nominal cal factors
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

    // Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
                                                            // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
                                                            //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.



    //Read Temperature and dlog it. use brick 3(HMM) module 1 temp 1 for now
    HMM_TRACE_STR("Read HMM Module Temperature")
    double temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
    const PinM TemperaturePin = "Slot230_HMM_1";
    const IntS temperatureTestID = 2000000;
    HMM_TRACE_STR("Dlog HMM Module Temperature")
    if (IS_SIM) temp = 30.0;
    TaskPass &= pDatalogger->DLog(temperatureTestID, TemperaturePin, temp, 25.0, 0.0, 100.0, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Brick 3 Module 1 Temperature 1", 4);



    // Localvariables
    const FloatS msrLevel1BelowMaxS = MsrLevel1BelowMax;
    const FloatS msrLevel2BelowMaxS = MsrLevel2BelowMax;
    constexpr double nomLOOffsetFreq = 1.101e6;
    HMM_TRACE("msrLevel1BelowMaxS", msrLevel1BelowMaxS)
    HMM_TRACE("msrLevel2BelowMaxS", msrLevel2BelowMaxS)
    HMM_TRACE("nomLOOffsetFreq", nomLOOffsetFreq)

    ///////////////////////////////////////
    // Scalar Measure IF Error Verification
    ///////////////////////////////////////

    // Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
    HMM_TRACE_STR("GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz);")
    pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz);

    const UnsignedS numPinSets = pCalList->size();
    HMM_TRACE("numPinSets", numPinSets)
    if( numPinSets < 1 ) 
        throw TaskIncompleteException("HMMVrfHarmIFF Cal Port List Has No Ports", __FILE__, __LINE__);

    // Open the AutoCalLoadBoard for use if it is not open
    HMM_TRACE("CalLbStatus", CalLbStatus);
    if( CalLbStatus != RF_AUTOCAL_OK )
    {
        HMM_TRACE_STR("RF.OpenAutoCalLoadBoard")
        IF_TESTER CalLbStatus = RF.OpenAutoCalLoadBoard();
        HMM_TRACE("CalLbStatus", CalLbStatus);
    }
    if( IS_TESTER && CalLbStatus!=RF_AUTOCAL_OK ) 
        throw TaskIncompleteException("HMMVrfHarmIFF Auto Cal Loadboard Not Open", __FILE__, __LINE__);

    FloatS fRes, freqC0, freqC1, fNom, fStep;
    IntS numC0, numC1, plan = 0;
    bool hasConverter1(false);
    GetSamplingPlan(plan, fRes, freqC0, numC0, freqC1,  numC1,  hasConverter1, fNom,  fStep);

    // Loop through list of ports (there is one per port module and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        const PinML msrPorts = calStruct.Ports;
        HMM_TRACE("msrPorts", msrPorts);

        const UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        HMM_TRACE("numMsrPorts", numMsrPorts)

        // allow for selecting an individual Module (skip non-selected Modules)
        const PinM msrPort = msrPorts[0];
        HMM_TRACE("msrPort", msrPort)
        const IntS msrPortNumS = IntS(GetChanFromPinM(msrPort));
        HMM_TRACE("msrPortNumS", msrPortNumS)
        IntS hmmPortNumS = msrPortNumS-8;  
        if(hmmPortNumS<1) hmmPortNumS=1; // avoid plotting out of bounds
        HMM_TRACE("hmmPortNumS", hmmPortNumS)

        const bool isSelectedPort = (SelectedPort == msrPortNumS);
        HMM_TRACE("SelectedPort", SelectedPort)
        HMM_TRACE("isSelectedPort", isSelectedPort)
        if( SelectedPort != 0  && !isSelectedPort )
        {
            cout << "Skipping Non-Selected Port " << msrPort << endl;
            continue;
        }

        if (!hmmPortValid((int)msrPortNumS)) continue;

        // Setup source and measure
        IF_TESTER RF.DefineSetup("SetupDig", msrPorts, RF_MEASURE_EXTENDED, RF_DEFAULT_MODE);
        IF_TESTER RF.ResolveSetup("SetupDig");
        IF_TESTER RF.SelectSetup("SetupDig");
        if( IS_TESTER && !RFDIAG.GetSetupResolved() )		throw TaskIncompleteException("VrfScaMeasIFFreq SetupDig is Invalid", __FILE__, __LINE__);

        // Define looping index variables
        const RF_RCV_PATH      path = RF_RCV_PATH_HMM_HARM;
        RF_HMM_IF_FILTER filter = RF_HMM_IF_FILTER_50MHz;
        HMM_TRACE("path", path);
        HMM_TRACE("filter", filter);

        const FloatM1D refRdg1M1D(numMsrPorts, 0.0);

        // Set RF Hardware to a know default condition       
        IF_TESTER HMM_TRACE_STR("RF.Initialize();")
        IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);

        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        const FloatS freqS = RefRFFreq; // 12.0e9
        const FloatM1D freqM1D(numMsrPorts, (double)freqS);
        HMM_TRACE("freqM1D", freqM1D)


        //////////
        // Level 1
        // ///////

        // Determine max measure input level
        constexpr double maxMsrLevelS = -40.0; //RFDIAG.GetMeasureMaxLevel(path, freqS);
        FloatM1D maxMsrLevelM1D(numMsrPorts, maxMsrLevelS);
        HMM_TRACE("maxMsrLevelM1D", maxMsrLevelM1D)

        // Determine level to set source .
        const double msrExpectLevel1 = double(maxMsrLevelS - msrLevel1BelowMaxS);
        double nomdBThru = -40.0;
        double srcSetLevel1 = msrExpectLevel1 - nomdBThru;
        const double maxSourceLevel = MaxSourceLevel;
        const double minSourceLevel = MinSourceLevel;
        if( srcSetLevel1 > maxSourceLevel ) srcSetLevel1 = maxSourceLevel;
        if( srcSetLevel1 < minSourceLevel ) srcSetLevel1 = minSourceLevel;
        const FloatM1D srcSetLevel1M1D(numMsrPorts, srcSetLevel1);
        HMM_TRACE("srcSetLevel1M1D", srcSetLevel1M1D)

        // Determine autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
        lb_s12MagsM1D = GetCalLbS12Mag(msrPorts, freqM1D); // TODO: HMM
        HMM_TRACE("lb_s12MagsM1D", lb_s12MagsM1D)

        // Determine actual measure level
        FloatM1D msrActualLevel1M1D(numMsrPorts);
        msrActualLevel1M1D = srcSetLevel1M1D + lb_s12MagsM1D;
        HMM_TRACE("msrActualLevel1M1D", msrActualLevel1M1D)

        //////////
        // Level 2
        // ///////

        // Determine level to set source .
        const double msrExpectLevel2 = double(maxMsrLevelS - msrLevel2BelowMaxS);
        nomdBThru = 0.0;
        double srcSetLevel2 = msrExpectLevel2 - nomdBThru;
        if( srcSetLevel2 > maxSourceLevel ) srcSetLevel2 = maxSourceLevel;
        const FloatM1D srcSetLevel2M1D(numMsrPorts, srcSetLevel2);
        HMM_TRACE("srcSetLevel2M1D", srcSetLevel2M1D)

        // Determine actual measure level
        FloatM1D msrActualLevel2M1D(numMsrPorts);
        msrActualLevel2M1D = srcSetLevel2M1D + lb_s12MagsM1D;
        HMM_TRACE("msrActualLevel2M1D", msrActualLevel2M1D)

        FloatS IFFreqDigTolAdder = 0.0;  // This additional tolerance will be added to the RF freq/level SVM limit to create the IFFreq limit
        GetTaskParameter("IFFreqDigTolAdder", IFFreqDigTolAdder, IFFreqDigTolAdder);
        HMM_TRACE("IFFreqDigTolAdder", IFFreqDigTolAdder)

        //Get the Digitzer Error limits
           float freq = freqS;
        const float msrLvl =   msrActualLevel1M1D[SITE_1][0];
        const FloatS ScaMsrTol = HMMMeasureVerifyGetTolerance(freq, msrLvl);
        FloatS dlogTarget = 0.0;
        FloatS dlogLoLim  = -ScaMsrTol - IFFreqDigTolAdder;
        FloatS dlogHiLim  = +ScaMsrTol + IFFreqDigTolAdder;
        HMM_TRACE("freq", freq)
        HMM_TRACE("msrLvl", msrLvl)
        HMM_TRACE("ScaMsrTol", ScaMsrTol)
        HMM_TRACE("dlogTarget", dlogTarget)
        HMM_TRACE("dlogLoLim", dlogLoLim)
        HMM_TRACE("dlogHiLim", dlogHiLim)

        ////////////////////////////
        // CW IF FREQ ERROR
        ////////////////////////////

        // Loop through IF Filters:
        for( filter = RF_HMM_IF_FILTER_50MHz; filter <= RF_HMM_IF_FILTER_BYPASS; filter = RF_HMM_IF_FILTER(filter + 1) )
        {
            // Skip filter if not selected
            const bool isSelectedFilter = (SelectedFilter == IntS((int)filter) );
            if( SelectedFilter != 0 && !isSelectedFilter )
            {
                HMM_TRACE("Skipping Filter ", IntS((int)filter) )
                continue;
            }

            HMM_TRACE_STR("---------------------------------------------filter---------------------------")
            HMM_TRACE("filter", filter)

            const double offFreq = fRes*7;
            const double incFreq = fStep;
            constexpr int numIfFreqs = 1035;
            double ifFreqs[numIfFreqs + 1];
            ifFreqs[0] = fNom;
            for( int f = 1; f <= numIfFreqs; f++ )
            {
                ifFreqs[f] = offFreq + f * incFreq;
                HMM_TRACE("f", f)
                HMM_TRACE("ifFreqs[f]", ifFreqs[f])
            }

            if( EnableDigFreq )
            {
                ///////////////////////////
                // DIGITIZER FREQ ERROR
                ///////////////////////////

                pDatalogger->DLogTestTitle("HMMVrfHarmIFF_Dig");

                // Setup source and measure for this digOption
                IF_TESTER RF.DefineSetup("SetupDigFreq", msrPorts, RF_MEASURE_EXTENDED);
                IF_TESTER RF.ResolveSetup("SetupDigFreq");
                IF_TESTER RF.SelectSetup("SetupDigFreq");
                if( IS_TESTER && !RFDIAG.GetSetupResolved() ) 
                    throw TaskIncompleteException("HMMVrfHarmIFF SetupDigFreq is Invalid", __FILE__, __LINE__);

                // Set the External Source Level
                HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0], freqS);")
                IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0], freqS); // Reference RF Frequency

                IF_TESTER TIME.Wait( 0.1 );

                // loop through the Converters Options
                for( UnsignedS converterOption = 0; converterOption < (hasConverter1 ? 2 : 1); ++converterOption )
                {
                    HMM_TRACE_STR("---------------------------------------------converterOption Loop---------------------------")
                    HMM_TRACE("converterOption", converterOption)

                    // Loop through the IF frequencies
                    bool setDigitizerWasCalled = false; // has to be called the first time through the loop
                    const int fIncr = SelectedFreqIncrement;  // 1..8
                    HMM_TRACE("numIfFreqs", numIfFreqs);
                    for( int fIndex = 0; fIndex <= numIfFreqs; fIndex = fIndex + fIncr )
                    {
                        HMM_TRACE("fIndex", fIndex);
                        const bool isSelectedFreq = (SelectedIFFreqNum == IntS((int)fIndex));
                        if( SelectedIFFreqNum != 0 && !isSelectedFreq )
                        {
                            HMM_TRACE("Skipping FreqNum ", IntS((int)fIndex + 1))
                            continue;
                        }

                        // Verify only frequencies <= cut off frequency
                        constexpr double cutoffFreqs[3] =  { 50.0e6, 200.0e6, 800.0e6 };
                        if( ifFreqs[fIndex] > cutoffFreqs[filter - 1] )
                            continue;

                        HMM_TRACE_STR("---------------------------------------------Frequency Loop ---------------------------")
                        HMM_TRACE("fIndex", fIndex)

                        // Determine the LO Offset Frequency (fIndex==0 is the reference)
                        const FloatM loOffsetFreq = ifFreqs[fIndex];
                        HMM_TRACE("loOffsetFreq", loOffsetFreq)

                        const RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
                        constexpr double diplexFreq = 0.0;
                        double filterFreq = 0.0;
                        switch( filter )
                        {
                        case RF_HMM_IF_FILTER_50MHz:
                            filterFreq = 50.0e6;
                            break;
                        case RF_HMM_IF_FILTER_200MHz:
                            filterFreq = 200.0e6;
                            break;
                        case RF_HMM_IF_FILTER_BYPASS:
                            filterFreq = 800.0e6;
                            break;
                        default:
                            filterFreq = 800.0e6;
                            break;
                        }
                        HMM_TRACE("filterType", filterType)
                        HMM_TRACE("filterFreq", filterFreq)

                        unsigned int harm = ((freqS > 16.0) ? 3 : 2);
                        double fundFreq = double(freqS) / double(harm);
                        HMM_TRACE("harm", harm)
                        HMM_TRACE("fundFreq", fundFreq)

                        // Set the Digitizer Sampling plan
                        HMM_TRACE("fIndex", fIndex)
                        HMM_TRACE("incFreq", incFreq)
                        if( converterOption == 0 )
                        {
                            HMM_TRACE_STR("DIGHBLS Sampling plan")
                            // DIGHBLS
                            if( setDigitizerWasCalled==false )
                            {
                                HMM_TRACE_STR("RF.SetDigitizer(msrPorts, freqC0, numC0, 200.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);")
                                IF_TESTER RF.SetDigitizer(msrPorts, freqC0, numC0, 200.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
                                setDigitizerWasCalled = true;
                                TIME.Wait(10*FilterDelay);
                            }
                        }
                        else
                        {
                            HMM_TRACE_STR("DIGHBHS Sampling plan")
                            if( setDigitizerWasCalled==false )
                            {
                                // IDGHBHS
                                HMM_TRACE_STR("RF.SetDigitizer(msrPorts, freqC1, numC1, 200.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);")
                                IF_TESTER RF.SetDigitizer(msrPorts, freqC1, numC1, 200.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
                                setDigitizerWasCalled = true;
                                TIME.Wait(10*FilterDelay);
                            }
                        }

                        HMM_TRACE_STR("RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);");
                        IF_TESTER RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);

                        HMM_TRACE_STR("RF.Prepare();")
                        IF_TESTER RF.Prepare();
                        TIME.Wait(SourceDelay);

                        if( DRVTrace ) 
                            for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) 
                                IF_TESTER RFDIAG.Dump(brick);

                        // Read Point1 IF digitizers
                        FloatM1D digRdg1M1D(numMsrPorts, 0.0);
                        FloatM1D sims(numMsrPorts); //  = UTL_VOID;
                        sims = refRdg1M1D;

                        // Trigger Level1 digitizer for each path
                        HMM_TRACE_STR("RF.StartMeasure(msrPorts);")
                        IF_TESTER RF.StartMeasure(msrPorts);

                        HMM_TRACE_STR("RF.ReadPower(msrPorts, digRdg1M1D, sims);")
                        IF_TESTER RF.ReadPower(msrPorts, digRdg1M1D, sims);
                        IF_SIM digRdg1M1D = sims;
                        HMM_TRACE("digRdg1M1D", digRdg1M1D)

                        // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                        StringS condStr = "";
                        IntS digOption =  1;
                        GetDlogComment( condStr, "RealTimeAndFreq", filter, digOption,  converterOption, fIndex, ifFreqs[fIndex]  );
                        ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotDigFreq && isSelectedPort && isSelectedFilter
                                                     && isSelectedFreq,
                                                     msrPorts, condStr);
                        // Calculate cal factor
                        FloatM1D FreqGainErrorM1D = digRdg1M1D - msrActualLevel1M1D;
                        HMM_TRACE("FreqGainErrorM1D", FreqGainErrorM1D)

                        // Datalog the cal factor
                        PinM dlogPort = msrPorts[0];
                        int dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                        dlogTestID = GetDlogTestID(0, 0, digOption, converterOption+1, (unsigned int)filter, 0, 0, 0, (unsigned int)fIndex);

                        double dlogValue = dlogTarget;
                        IF_TESTER dlogValue = (double)FreqGainErrorM1D[SITE_1][0];
                        StringS dlogComment = "";
                        GetDlogComment( dlogComment, "HMMVrfHarmIFF DigError", filter, digOption, converterOption, fIndex, ifFreqs[fIndex]  );
                        TaskPass &= pDatalogger->DLog(dlogTestID,
                                                      dlogPort,
                                                      dlogValue,
                                                      dlogTarget,
                                                      dlogLoLim,
                                                      dlogHiLim,
                                                      DLOG_SCALE_NONE,
                                                      DLOG_UNIT_DBM,
                                                      dlogComment,
                                                      3, // numDigits
                                                      STDF_RATIO_LINEAR);
                        // Show additional info in Factory Mode
                        if( ExpandedDatalog == true )
                        {
                            StringS dlogMessage =    
                                 StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                               + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                               + StringS("                                      Actual Input  Level     = ") + FloatS(msrActualLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                               + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                               + StringS("                                      Digitizer Reading       = ") + FloatS(digRdg1M1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                            pDatalogger->DLogTestMessage(0, dlogMessage);
                        }

                        // Collect the plot data for each diplexerfilter combo for the selected digOption
                        if( fIndex > 0 ) // don't plot the reference frequency
                        {

                            if(  IS_SIM ) dlogValue = (double)hmmPortNumS * 0.1;

                            // Plot Error vs Freq for each Module for SelectedDigOption
                            int xIndex = fIndex - 1;
                            int hmmPortIndex = hmmPortNumS - 1;
                            HMM_TRACE("filter", filter)
                            HMM_TRACE("hmmPortNumS", hmmPortNumS)
                            HMM_TRACE("xIndex", xIndex)
                            HMM_TRACE("(converterOption==SelectedConverter)", ( converterOption == SelectedConverter ) )

                            if( converterOption == SelectedConverter )
                            {
                                HMM_TRACE("ifFreqs[fIndex]", ifFreqs[fIndex])
                                HMM_TRACE("dlogValue", dlogValue)
                                arrayOfDigFreqDiplexerFilterPlotArrays[filter-1][0][xIndex] = ifFreqs[fIndex];                          // x-axis IF Frequency
                                arrayOfDigFreqDiplexerFilterPlotArrays[filter-1][hmmPortNumS][xIndex] = dlogValue;                        // y-axis Cal factor
                                arrayOfDigFreqDiplexerFilterPlotArrays[filter-1][freqPortsPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                                arrayOfDigFreqDiplexerFilterPlotArrays[filter-1][freqPortsPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                            } // if(

                            // Plot Error vs Freq for each DigOption for selected Filter setting. One per Module
                            bool plotThisFilter = (SelectedFilter != 0) ? (isSelectedFilter) : (filter == 1);
                            HMM_TRACE("SelectedFilter", SelectedFilter)
                            HMM_TRACE("hmmPortIndex", hmmPortIndex)
                            HMM_TRACE("plotThisFilter", plotThisFilter)
                            if( plotThisFilter )
                            {
                                arrayOfFreqDigPlotArrays[hmmPortIndex][0][xIndex] = ifFreqs[fIndex];    // x-axis IF Frequency
                                arrayOfFreqDigPlotArrays[hmmPortIndex][converterOption][xIndex] = dlogValue;          // y-axis Cal factor
                                arrayOfFreqDigPlotArrays[hmmPortIndex][freqDigPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                                arrayOfFreqDigPlotArrays[hmmPortIndex][freqDigPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit
                            }
                        }
                    } // for fIndex

                    // Separate 100 frequencies in dataviewer
                    pDatalogger->DLogTestMessage(0, "");

                } // for converterOption

                //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
                IntS testID (dlogTestID+10);
                dlogHmmSlot( TaskPass, testID);

            } //if(EnableDigFreq)

            if( EnableDetFreq )
            {
                /////////////////////////////////////
                // DETECTOR ERROR
                /////////////////////////////////////

                pDatalogger->DLogTestTitle("HMMVrfHarmIFF_Det"); // TOO: move to method

                // Setup source and measure
                UnsignedS digOption = 0; // detector
                UnsignedS converterOption = 0;
                IF_TESTER RF.DefineSetup("SetupDetFreq", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
                IF_TESTER RF.ResolveSetup("SetupDetFreq");
                IF_TESTER RF.SelectSetup("SetupDetFreq");
                if( IS_TESTER && !RFDIAG.GetSetupResolved() )   
                    throw TaskIncompleteException("HMMVrfHarmIFF SetupDetFreq is Invalid", __FILE__, __LINE__);

                // Set the External Source Level
                HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0], freqS);")
                IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0], freqS); 

                IF_TESTER TIME.Wait( 0.1 );

                // Loop through the IF frequencies
                for( int fIndex = 0; fIndex <= numIfFreqs; fIndex = fIndex + 8 )
                {
                    bool isSelectedFreq = (SelectedIFFreqNum == IntS((int)fIndex));
                    if( SelectedIFFreqNum != 0 && !isSelectedFreq )
                    {
                        HMM_TRACE("Skipping FreqNum ", IntS((int)fIndex + 1))
                        continue;
                    }

                    // Verify only frequencies <= cut off frequency
                    double cutoffFreqs[3] =  { 50.0e6, 200.0e6, 800.0e6 };
                    if( ifFreqs[fIndex] > cutoffFreqs[filter - 1]) continue;

                    HMM_TRACE_STR("---------------------------------------------Frequency Loop ---------------------------")
                    HMM_TRACE("fIndex", fIndex)

                    // Determine the LO Offset Frequency (fIndex==0 is the reference)
                    FloatM loOffsetFreq = ifFreqs[fIndex];
                    HMM_TRACE("loOffsetFreq", loOffsetFreq)

                    RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
                    constexpr double diplexFreq = 0.0;
                    double filterFreq = 0.0;
                    switch( filter )
                    {
                    case RF_HMM_IF_FILTER_50MHz:
                        filterFreq = 50.0e6;
                        break;
                    case RF_HMM_IF_FILTER_200MHz:
                        filterFreq = 200.0e6;
                        break;
                    case RF_HMM_IF_FILTER_BYPASS:
                        filterFreq = 800.0e6;
                        break;
                    default:
                        filterFreq = 800.0e6;
                        break;
                    }
                    HMM_TRACE("filterType", filterType)
                    HMM_TRACE("filterFreq", filterFreq)

                    const unsigned int harm = ((freqS > 16.0) ? 3 : 2);
                    const double fundFreq = double(freqS) / double(harm);
                    HMM_TRACE("harm", harm)
                    HMM_TRACE("fundFreq", fundFreq)

                    HMM_TRACE_STR("RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);")
                    IF_TESTER RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);

                    HMM_TRACE_STR("RF.Prepare();")
                    IF_TESTER RF.Prepare();

                    //----------------------------------------------
                    // Measue Level1 with Detectors
                    //----------------------------------------------
                    if( DRVTrace ) 
                        for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                            IF_TESTER RFDIAG.Dump(brick);

                    HMM_TRACE_STR("RF.StartMeasure(msrPorts);")
                    IF_TESTER RF.StartMeasure(msrPorts);

                    FloatM1D detRdg1M1D(numMsrPorts, 0.0);
                    FloatM1D sims1M1D(numMsrPorts, (double)MsrLevel1BelowMax);

                    HMM_TRACE_STR("RF.ReadPower(msrPorts, detRdg1M1D, sims1M1D);")
                    IF_TESTER RF.ReadPower(msrPorts, detRdg1M1D, sims1M1D);
                    HMM_TRACE("detRdg1M1D", detRdg1M1D)

                    //----------------------------------------------
                    // Calculate cal factors
                    //----------------------------------------------
                    const FloatM1D detError1 = detRdg1M1D - msrActualLevel1M1D;
                    HMM_TRACE("detError1", detError1)

                    //----------------------------------------------
                    // Datalog cal factors
                    //----------------------------------------------
                    const PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                    dlogTestID = GetDlogTestID(0, 0, digOption, 0, (unsigned int)filter, 0, 0, 0, (unsigned int)fIndex);

                    GetTaskLimits("DetIFFreqErrorLimit_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);

                    double dlogValue = (double)detError1[SITE_1][0];
                    StringS dlogComment = "";
                    GetDlogComment(dlogComment, "HMMVrfHarmIFF DetError", filter,  digOption, converterOption, fIndex, ifFreqs[fIndex]  );
                    TaskPass &= pDatalogger->DLog(dlogTestID,
                                                  dlogPort,
                                                  dlogValue,
                                                  dlogTarget,
                                                  dlogLoLim,
                                                  dlogHiLim,
                                                  DLOG_SCALE_NONE,
                                                  DLOG_UNIT_DBM,
                                                  dlogComment,
                                                  3, // numDigits
                                                  STDF_RATIO_LINEAR);


                    //----------------------------------------------
                    // Show additional info in Factory Mode
                    //----------------------------------------------
                    if( ExpandedDatalog == true )
                    {
                        StringS dlogMessage =     
                             StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                           + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                           + StringS("                                      Actual Input  Level     = ") + FloatS(msrActualLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                           + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                           + StringS("                                      Detector Reading        = ") + FloatS(detRdg1M1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    if(  IS_SIM ) dlogValue = (double)hmmPortNumS * 0.1;
                        
                    // Collect the plot data
                    if( EnablePlotDetFreq == true )
                    {
                        if( fIndex > 0 ) // don't plot the reference frequency
                        {
                            const int xIndex = fIndex - 1;
                            HMM_TRACE("filter", filter)
                            HMM_TRACE("xIndex", xIndex)
                            HMM_TRACE("ifFreqs[fIndex]", ifFreqs[fIndex])
                            HMM_TRACE("hmmPortNumS", hmmPortNumS)
                            HMM_TRACE("dlogValue", dlogValue)

                            // plot CF vs Freq for each Module. One per Diplexer/Filter combo.
                            arrayOfDetFreqDiplexerFilterPlotArrays[filter][0][xIndex] = ifFreqs[fIndex];     // x-axis IF Frequency
                            arrayOfDetFreqDiplexerFilterPlotArrays[filter][hmmPortNumS][xIndex] = dlogValue;           // y-axis Det Error
                            arrayOfDetFreqDiplexerFilterPlotArrays[filter][freqPortsPlotWidth - 2][xIndex] = double(dlogLoLim);   // x-axis LowLimit
                            arrayOfDetFreqDiplexerFilterPlotArrays[filter][freqPortsPlotWidth - 1][xIndex] = double(dlogHiLim);   // x-axis HiLimit

                        }
                    }

                } // for fIndex

            } // if( EnableDetFreq )

        // Check for reset until generic datalogger or system throws an exception
        if( tr_sp->reset_flag != EVs_RUN_MODE )	
            throw std::exception();

        } // for ( filter

        IF_TESTER RF.Terminate(msrPorts);
        if( EnableDigFreq )
            RF.DeleteSetup("SetupDigFreq");
        if( EnableDetFreq )
            RF.DeleteSetup("SetupDetFreq");
        RF.DeleteSetup("SetupDig");

    } // for ( RFCalPortFreqList::iterator calListIter...

    // plot all filters
    HMM_TRACE_STR("Wait: Plotting")
    const double timeStart = TIME.GetTimer();

    for( IntS filterPlotIndex = 0; filterPlotIndex < numFltrPlotArrays; ++filterPlotIndex )
    {
        const bool isSelectedFilter = (SelectedFilter == IntS((int)filterPlotIndex) + 1);
        HMM_TRACE("IntS((int)filterPlotIndex) + 1", IntS((int)filterPlotIndex) + 1)
        HMM_TRACE("SelectedFilter", SelectedFilter)
        HMM_TRACE("isSelectedFilter", isSelectedFilter)
        HMM_TRACE("EnablePlotDigFreq", EnablePlotDigFreq)
        if( SelectedFilter != 0  && !isSelectedFilter )
        {
            HMM_TRACE("Skipping Plot filterPlotIndex ", filterPlotIndex)
            if( HMMTrace)  cout << endl;
            continue;
        }
        HMM_TRACE("filterPlotIndex", filterPlotIndex)
        HMM_TRACE("filter", filterPlotIndex+1)

        // Plot Digitizer Error
        PlotFloatS2DArray(arrayOfDigFreqDiplexerFilterPlotArrays[filterPlotIndex], freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal,
                          StringS("HMMVrfHarmIFFDeltaDigGain") + IntS((int)filterPlotIndex+1).GetText(),          // plotFileName,
                          GetExternalName() + StringS("HMMVrfHarm: IFFreqDeltaDigGain - Fltr") + (IntS(filterPlotIndex) + 1).GetText()
                          + StringS(" dig"),                                                                // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                             // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          SysIdStr,                                                                         // Series Description
                          StringS("Mod_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

        // Plot Detector Error
        PlotFloatS2DArray(arrayOfDetFreqDiplexerFilterPlotArrays[filterPlotIndex], freqPortsPlotWidth, freqPlotLength, plotArrayEmptyVal,
                          StringS("HMMVrfHarmIFFDeltaDetGain") + IntS((int)filterPlotIndex+1).GetText(),          // plotFileName,
                          GetExternalName() + StringS("HMMVrfHarm: IFFreqDeltaDetGain - Fltr") + (IntS(filterPlotIndex) + 1).GetText()
                          + StringS("det"),                                                                 // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                             // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          SysIdStr,                                                                         // Series Description
                          StringS("Mod_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDetFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot



    } // for( int filterPlotIndex...

    // Plot DigOption Error
    IntS filterPlotIndex = 0;
    if( SelectedFilter > 0 ) filterPlotIndex = SelectedFilter-1;

    for( int mod = 0; mod < numModPlotArrays; mod++ )
    {
        PlotFloatS2DArray(arrayOfFreqDigPlotArrays[mod], freqDigPlotWidth, freqPlotLength, plotArrayEmptyVal,
                          StringS("HMMVrfHarmIFFDeltaDigOptGain") + IntS(mod).GetText(),                       // plotFileName,
                          GetExternalName() + StringS("Vrf: IFFreqDeltaDigOptGain - Module") + IntS(mod + 1).GetText()
                          + StringS("filterPlotIndex") + IntS((int)filterPlotIndex+1).GetText(),                            // plotTitle,
                          StringS("Frequency(Hz) note: Series = Dig + 10xadc : zero based"),                // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          StringS("Tester,Time&Date"),                                                      // Series Description
                          StringS("Dig_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnabkePlot
    }

    const double timeFinish = TIME.GetTimer();
    HMM_TRACE( "Done: Plotting Secs", timeFinish-timeStart )

    //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
    IntS testID (dlogTestID+10);
    dlogHmmSlot( TaskPass, testID);

    HMM_TRACE_END("DCVTaskExecute")
} // DCVTaskExecute

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfHarmIFF::TaskCleanup(bool is_reset)
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset", is_reset)

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMVrfHarmIFF::UpdateCharParams()
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}

void HMMVrfHarmIFF::GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                                   const UTL::StringS& description,    // Describe the test
                                   const RFHmmIFFilterS& filter,
                                   const UnsignedS& digOption,
                                   const UnsignedS& converterOption,
                                   const int fIndex,
                                   const FloatS ifFreq
                                   )
{
    StringS digDetString = (digOption > 0) ? (StringS(" dig")) : (StringS(" det"));
    if( digOption > 0 ) digDetString +=  StringS(" adc") + (UnsignedS(converterOption) + 1).GetText();
    dlogComment  = 	description
       + StringS(" Fltr") + filter.GetText()
       + digDetString
       + StringS(" freq") + IntS(fIndex).GetText() + StringS("=") + ifFreq.GetText();
}

UDSTASK_CLASS(HMMVrfHarmIFF)
