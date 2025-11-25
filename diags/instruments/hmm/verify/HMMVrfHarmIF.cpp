// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfHarmIF.cpp
// Description: HMM DCV source file
//

#include "HMMVrfHarmIF.h"
#include "HMMVrfHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// Developement temporary code

namespace
{
    // Plot Arrays
    constexpr int pathErrorPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
    constexpr int pathErrorPlotLength = 63;    // 3 filters x 16 levels (0=x-axis,flt1=1-16, flt2=21-36, flt3=41-56, 61=LoLimit, 62=HiLimits)
    constexpr double plotArrayEmptyVal = 0.0;
    FloatS2D pathErrorPlotArray(pathErrorPlotWidth, pathErrorPlotLength, plotArrayEmptyVal);
    
    constexpr int digErrorPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
    constexpr int digErrorPlotLength = 15;      // 0 unused, 2*digOption + 2 + 10*converterOption +1.  Max=(1*2=2)+2+10*1+1=15
    FloatS2D digErrorPlotArray(digErrorPlotWidth, digErrorPlotLength, plotArrayEmptyVal);
}

// This method is where parameters are initialized.
void HMMVrfHarmIF::InitParams()
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    AddCharParameter("SelectedPort",      "0 = All Ports, Num = PortNum 9..16", IntS(0));
    AddCharParameter("SelectedFilter",      "0 = All Filters, Filter Num 1=50MHz,2=200MHz,3=Bypass.", IntS(0));
    AddCharParameter("SelectedLevelNum",    "0 = All Levels, Level Num 1..10 = Max-1dB Max-10dB.", IntS(0));
    AddCharParameter("EnablePathError",     "TRUE=Enable IF Path SubTask.", BoolS(true));
    AddCharParameter("EnableDigError",      "TRUE=Enable IF Digitizer SubTask.", BoolS(true));
    AddCharParameter("EnableDetError",      "TRUE=Enable IF Detector SubTask.", BoolS(false));
    AddCharParameter("EnablePlotPathError", "TRUE=Enable IF Path Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDigError",  "TRUE=Enable IF Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDetError",  "TRUE=Enable IF Detector Plotting.", BoolS(false));
    AddCharParameter("MsrLevel1BelowMax",   "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter("MsrLevel2BelowMax",   "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(9.0));

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMVrfHarmIF::TaskSetup()
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get CharParameters & Opvars

    if( !GetCharParameter("EnablePathError", EnablePathError) ) cout << "Internal Error: Characaterization Parameter EnablePathError not found, defaulting to " << EnablePathError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_PATH_ENABLE"; EnablePathError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnablePathError != true ) cout << "EnablePathError = " << EnablePathError <<  endl;

    if( !GetCharParameter("EnableDigError", EnableDigError) ) cout << "Internal Error: Characaterization Parameter EnableDigError not found, defaulting to " << EnableDigError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_DIG_ENABLE"; EnableDigError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnableDigError != true ) cout << "EnableDigError = " << EnableDigError <<  endl;

    if( !GetCharParameter("EnableDetError", EnableDetError) ) cout << "Internal Error: Characaterization Parameter EnableDetError not found, defaulting to " << EnableDetError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_DET_ENABLE"; EnableDetError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnableDetError != false ) cout << "EnableDetError = " << EnableDetError <<  endl;

    if( !GetCharParameter("SelectedPort", SelectedPort) ) cout << "Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_SELECTED_PORT"; SelectedPort = GetInt_OpVar(OpVarName); }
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

    if( !GetCharParameter("EnablePlotPathError", EnablePlotPathError) ) cout << "Internal Error: Characaterization Parameter EnablePlotPathError not found, defaulting to " << EnablePlotPathError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_PATH_ENABLE_PLOT"; EnablePlotPathError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnablePlotPathError != false ) cout << "EnablePlotPathError = " << EnablePlotPathError <<  endl;

    if( !GetCharParameter("EnablePlotDigError", EnablePlotDigError) ) cout << "Internal Error: Characaterization Parameter EnablePlotDigError not found, defaulting to " << EnablePlotDigError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_DIG_ENABLE_PLOT"; EnablePlotDigError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnablePlotDigError != false ) cout << "EnablePlotDigError = " << EnablePlotDigError <<  endl;

    if( !GetCharParameter("EnablePlotDetError", EnablePlotDetError) ) cout << "Internal Error: Characaterization Parameter EnablePlotDetError not found, defaulting to " << EnablePlotDetError << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_DET_ENABLE_PLOT"; EnablePlotDetError = GetBoolOpVar(OpVarName); }
    if( DCVTrace || EnablePlotDetError != false ) cout << "EnablePlotDetError = " << EnablePlotDetError <<  endl;

    if( !GetCharParameter("SelectedFilter", SelectedFilter) ) cout << "Internal Error: Characaterization Parameter SelectedFilter not found, defaulting to " << SelectedFilter << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_SELECTED_FILTER"; SelectedFilter = GetInt_OpVar(OpVarName); }
    if( SelectedFilter < 0 || SelectedFilter > 5 ) SelectedFilter = 0;
    if( DCVTrace || SelectedFilter != 0 ) cout << "SelectedFilter = " << SelectedFilter <<  endl;

    if( !GetCharParameter("SelectedLevelNum", SelectedLevelNum) ) cout << "Internal Error: Characaterization Parameter SelectedLevelNum not found, defaulting to " << SelectedLevelNum << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_SELECTED_LEVELNUM"; SelectedLevelNum = GetInt_OpVar(OpVarName); }
    if( SelectedLevelNum < 0 || SelectedLevelNum > 16 ) SelectedLevelNum = 0;
    if( DCVTrace || SelectedLevelNum != 0 ) cout << "SelectedLevelNum = " << SelectedLevelNum <<  endl;

    if( !GetCharParameter("MsrLevel1BelowMax", MsrLevel1BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar(OpVarName); }
    if( DCVTrace || MsrLevel1BelowMax != 3.0 ) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter("MsrLevel2BelowMax", MsrLevel2BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars ) 
    { OpVarName = "SCA_MEAS_IF_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar(OpVarName); }
    if( DCVTrace || MsrLevel2BelowMax != 9.0 ) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

    // Get Task Parameters
    // None

    // Clear the plot arrays
    for( int plotWidthIndex = 0; plotWidthIndex < pathErrorPlotWidth; plotWidthIndex++ ) 
        for( int plotLenIndex = 0; plotLenIndex < pathErrorPlotLength; plotLenIndex++ ) 
            pathErrorPlotArray[plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;

    for( int plotWidthIndex = 0; plotWidthIndex < digErrorPlotWidth; plotWidthIndex++ ) 
        for( int plotLenIndex = 0; plotLenIndex < digErrorPlotLength; plotLenIndex++ ) 
            digErrorPlotArray[plotWidthIndex][plotLenIndex] = plotArrayEmptyVal;

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMVrfHarmIF::DCVTaskExecute()
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass == false ) return;

    unsigned int dlogTestID (0);

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Turn off the use of nominal cal factors
    HMM_TRACE_STR("RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);")
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

    // Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    HMM_TRACE_STR("pHMMCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);")
    IF_TESTER getHMMCalObj()->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time
                                                            // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
                                                            //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

    // Localvariables
    const FloatS msrLevel1BelowMaxS = MsrLevel1BelowMax;
    const FloatS msrLevel2BelowMaxS = MsrLevel2BelowMax;
    constexpr double nomLOOffsetFreq = 1.101e6;




    //Read Temperature and dlog it. use brick 3(HMM)  module 1 temp 1 for now
    HMM_TRACE_STR("Read HMM Module Temperature")
    double temp = RFDIAG.ReadHmmMonitor(RF_BRICK_3, 1, RF_HMM_CH1_TEMP);
    PinM TemperaturePin = "Slot230_HMM_1";
    IntS temperatureTestID = 2000000;
    HMM_TRACE_STR("Dlog HMM Module Temperature")
    if (IS_SIM) temp = 30.0;
    TaskPass &= pDatalogger->DLog(temperatureTestID, TemperaturePin, temp, 25.0, 0.0, 100.0, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Brick 3 Module 1 Temperature 1", 4);




    ///////////////////////////////////////
    // Scalar Measure IF Error Verification
    ///////////////////////////////////////

    // Determine the CalList of hmm ports and freqM1D from the CalObject 
    HMM_TRACE_STR("GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz);")
    pCalList = getHMMCalObj()->GetPortList(RF_MEASURE_EXTENDED, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow8GHzAbove18Ghz);

    UnsignedS numPinSets = pCalList->size();
    HMM_TRACE("numPinSets", numPinSets)
    if( numPinSets < 1 ) 
        throw TaskIncompleteException("VrfScaMeasIF Cal Port List Has No Ports", __FILE__, __LINE__);

    // Open the CalLoadBoard for use if it is not open
    HMM_TRACE("CalLbStatus", CalLbStatus);
    if( HMMBase::CalLbStatus != RF_AUTOCAL_OK )
    {
        HMM_TRACE_STR("RF.OpenAutoCalLoadBoard")
        IF_TESTER HMMBase::CalLbStatus = RF.OpenAutoCalLoadBoard();
        HMM_TRACE("CalLbStatus", CalLbStatus);
    }
    if( IS_TESTER && CalLbStatus!=RF_AUTOCAL_OK ) 
        throw TaskIncompleteException("HMMVrfHarmIF Cal Loadboard Not Open", __FILE__, __LINE__);

    FloatS fRes, freqC0, freqC1, fNom, fStep;
    IntS numC0, numC1, plan=0;
    bool hasConverter1(false);
    GetSamplingPlan( plan, fRes, freqC0, numC0, freqC1,  numC1,  hasConverter1, fNom,  fStep );

    //////////////////////////////////////
    // Scalar Measure IF  Verification
    //////////////////////////////////////

    // Loop through list of the hmm ports
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        HMM_TRACE_STR("---------------------------msrPorts----------------------- ")

        TestFreqPortStructure calStruct = (*calListIter);
        const PinML msrPorts = calStruct.Ports;
        HMM_TRACE("msrPorts", msrPorts)

        const UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        HMM_TRACE("numMsrPorts", numMsrPorts)

        // allow for selecting an individual Port (skip non-selected Ports)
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
        const UnsignedS digOption = 1;
        IF_TESTER RF.DefineSetup("SetupPath", msrPorts, RF_MEASURE_EXTENDED);
        IF_TESTER RF.ResolveSetup("SetupPath");
        IF_TESTER RF.SelectSetup("SetupPath");
        if( IS_TESTER && !RFDIAG.GetSetupResolved() )        
            throw TaskIncompleteException("HMMVrfHarmIF SetupPath is Invalid", __FILE__, __LINE__);

        RF_HMM_IF_FILTER filter = RF_HMM_IF_FILTER_50MHz;
        HMM_TRACE("filter", filter)

        // Set RF Hardware to a know default condition
        HMM_TRACE_STR("RF.Initialize();")
        IF_TESTER RF.Initialize(RF_INITIALIZE_PARTIAL);


        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Determine Reference RF frequency
        const FloatS freqS = RefRFFreq; // 12.0e9
        const FloatM1D freqM1D(numMsrPorts, (double)freqS); // each port is at the same frequency
        HMM_TRACE("freqM1D", freqM1D)

        //////////
        // Level 1
        // ///////

        // Determine max measure input level
        const FloatS maxMsrLevelS = -40.0; //RFDIAG.GetMeasureMaxLevel(path, freqS);
        const FloatM1D maxMsrLevelM1D(numMsrPorts, (double)maxMsrLevelS);
        HMM_TRACE("maxMsrLevelM1D", maxMsrLevelM1D)

        // Determine level to set source .
        const double msrExpectLevel1 = (const double)(maxMsrLevelS - msrLevel1BelowMaxS);
        double nomdBThru = -40.0;
        double srcSetLevel1 = msrExpectLevel1 - nomdBThru;
        const double maxSourceLevel = MaxSourceLevel;
        const double minSourceLevel = MinSourceLevel;
		HMM_TRACE("maxSourceLevel", maxSourceLevel)
        if( srcSetLevel1 > maxSourceLevel ) srcSetLevel1 = maxSourceLevel;
        if( srcSetLevel1 < minSourceLevel ) srcSetLevel1 = minSourceLevel;
        const FloatM1D srcSetLevel1M1D(numMsrPorts, (double)srcSetLevel1);
        HMM_TRACE("srcSetLevel1M1D", srcSetLevel1M1D)

        // Determine autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
        lb_s12MagsM1D = GetCalLbS12Mag(msrPorts, freqM1D);
        HMM_TRACE("lb_s12MagsM1D", lb_s12MagsM1D)

        // Determine actual measure level
        FloatM1D msrActualLevel1M1D(numMsrPorts, srcSetLevel1);
        msrActualLevel1M1D += lb_s12MagsM1D;
        HMM_TRACE("msrActualLevel1M1D", msrActualLevel1M1D)

        //////////
        // Level 2
        // ///////

        // Determine level to set source .
        const double msrExpectLevel2 = double(maxMsrLevelS - msrLevel2BelowMaxS);
        nomdBThru = 0.0;
        double srcSetLevel2 = msrExpectLevel2 - nomdBThru;
        if( srcSetLevel2 > maxSourceLevel ) srcSetLevel2 = maxSourceLevel;
        FloatM1D srcSetLevel2M1D(numMsrPorts, (double)srcSetLevel2);
        HMM_TRACE("srcSetLevel2M1D", srcSetLevel2M1D)

        // Determine actual measure level
        FloatM1D msrActualLevel2M1D(numMsrPorts, srcSetLevel2);
        msrActualLevel2M1D += lb_s12MagsM1D;
        HMM_TRACE("msrActualLevel2M1D", msrActualLevel2M1D)

        //Get the Digitzer Error limits
        const float freq = freqS;
        const float msrLvl =   msrActualLevel1M1D[SITE_1][0];
        const FloatS ScaMsrTol = HMMMeasureVerifyGetTolerance(freq, msrLvl);
        const FloatS dlogTarget = 0.0;
        const FloatS dlogLoLim  = -ScaMsrTol;
        const FloatS dlogHiLim  = +ScaMsrTol;
        HMM_TRACE("freq", freq)
        HMM_TRACE("msrLvl", msrLvl)
        HMM_TRACE("ScaMsrTol", ScaMsrTol)
        HMM_TRACE("dlogTarget", dlogTarget)
        HMM_TRACE("dlogLoLim", dlogLoLim)
        HMM_TRACE("dlogHiLim", dlogHiLim)

        if( EnablePathError )
        {
            ////////////////////////////
            // CW IF PATH ERROR
            ////////////////////////////

            pDatalogger->DLogTestTitle("HMMVrfHarmIF_Path");

            // Set Digitizer Sampling parameters
            HMM_TRACE_STR("RF.SetDigitizer(msrPorts, freqC0, numC0, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);")
            IF_TESTER RF.SetDigitizer(msrPorts, freqC0, numC0, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
            IF_TESTER RF.Prepare();

            // Loop through IF Filter settings:    RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM
            for( filter = RF_HMM_IF_FILTER_50MHz; filter <= RF_HMM_IF_FILTER_BYPASS; filter = RF_HMM_IF_FILTER(filter + 1) )
            {
                // Skip filter if not selected
                const bool isSelectedFilter = (SelectedFilter == (filter + 1));
                if( SelectedFilter != 0 && !isSelectedFilter )
                {
                    cout << "Skipping Filter " << filter + 1 << endl;
                    continue;
                }
                HMM_TRACE_STR("---------------------------Filter Loop----------------------- " )
                HMM_TRACE("filter",filter)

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
                    HMM_TRACE("INTERNAL ERROR: switch( filter ) default ...shouldn't get here", filter )
                    filterFreq = 800.0e6;
                    break;
                }
                HMM_TRACE("filterType",filterType)
                HMM_TRACE("filterFreq",filterFreq)

                const unsigned int harm = ((freqS > 16.0) ? 3 : 2);
                const double fundFreq = double(freqS) / double(harm);
                HMM_TRACE("harm",harm)
                HMM_TRACE("fundFreq",fundFreq)

                // Loop through measure levels Level1-0dB to Point1-9dB
                for( int LevelNum = 1; LevelNum <= 10; LevelNum++ )
                {
                    // Skip LevelNum setting if not selected
                    const bool isSelectedLevelNum = (SelectedLevelNum == IntS((int)LevelNum));
                    if( SelectedLevelNum != 0 && !isSelectedLevelNum )
                    {
                        cout << "Skipping LevelNum " << IntS((int)LevelNum) << endl;
                        continue;
                    }
                    if ((srcSetLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1)) < -10) continue; 
                    HMM_TRACE_STR("---------------------------LevelNum Loop----------------------- " )
                    HMM_TRACE("LevelNum",LevelNum)

                    // Set the External Source Level
                    HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1), freqS);" )
                    IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1), freqS);


//FloatS msrLevelS =  msrActualLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1);


                    HMM_TRACE_STR("RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);" )
                    IF_TESTER RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1) , fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);

                    IF_TESTER TIME.Wait( 0.1);

                    if( DRVTrace ) 
                        for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) 
                            IF_TESTER RFDIAG.Dump(brick);

                    // Trigger digitizer at msrLevel
                    IF_TESTER TIME.Wait(ExtSourceDelay);
                    HMM_TRACE_STR("RF.StartMeasure(msrPorts);" )
                    IF_TESTER RF.StartMeasure(msrPorts);

                    // Read msrLevel with IF digitizers
                    FloatM1D digRdgsM1D(numMsrPorts, 0.0);
                    FloatM1D simsM1D(digRdgsM1D);

                    HMM_TRACE_STR("RF.ReadPower(msrPorts, digRdgsM1D, simsM1D);" )
                    IF_TESTER RF.ReadPower(msrPorts, digRdgsM1D, simsM1D);
                    IF_SIM digRdgsM1D = simsM1D;
                    HMM_TRACE("digRdgsM1D", digRdgsM1D)

                    // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                    StringS condStr = "";
                    UnsignedS converterOption = 0;

                    GetDlogComment(condStr, "", filter, converterOption, srcSetLevel1M1D[SITE_1][0]);
                    ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotPathError && isSelectedPort && isSelectedFilter && isSelectedLevelNum, msrPorts, condStr);

                    // Calculate Verify Error
                    const FloatM1D levelNumMinus1M1D(numMsrPorts, double(LevelNum-1) );
                    const FloatM1D PathGainErrorM1D = digRdgsM1D - (msrActualLevel1M1D - levelNumMinus1M1D);

                    // Datalog the IF Error
                    const PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                    dlogTestID = GetDlogTestID(0, 0, 0, 0, converterOption + 1, (unsigned int)filter, 0, 0, LevelNum);


                    double dlogValue = dlogTarget;
                    IF_TESTER dlogValue = (double)PathGainErrorM1D[SITE_1][0];
                    StringS dlogComment = "";
                    GetDlogComment(dlogComment, "HMMVrfHarmIF PathError", filter, converterOption, srcSetLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1));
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
                            StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1)).GetText() + StringS(" dBm\n")
                           + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0] - FloatS(LevelNum - 1)).GetText() + StringS(" dB\n")
                           + StringS("                                      Actual Input  Level     = ") + FloatS(msrActualLevel1M1D[SITE_1][0] - FloatS(LevelNum - 1)).GetText() + StringS(" dBm\n")
                           + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                           + StringS("                                      Digitizer Reading       = ") + FloatS(digRdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    if(  IS_SIM ) dlogValue = (double)hmmPortNumS * 0.1;

                    // Collect the plot data
                    int xIndex =  (int)filter * 10 + (int)LevelNum;   if( xIndex > pathErrorPlotLength ) xIndex = 0;
                    HMM_TRACE("xIndex", xIndex)

                    pathErrorPlotArray[0][xIndex] = double(xIndex);         // x-axis xIndex
                    pathErrorPlotArray[hmmPortNumS][xIndex] = dlogValue;              // y-axis Cal factor
                    pathErrorPlotArray[pathErrorPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                    pathErrorPlotArray[pathErrorPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                    // Check for reset until generic datalogger or system throws an exception
                    if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

                } // for LevelNum

                pDatalogger->DLogTestMessage(0, ""); // blank line in output between filters

            } // for filter

            //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
            IntS testID (dlogTestID+10);
            dlogHmmSlot( TaskPass, testID);

        } // if( EnablePathError)

        if( EnableDigError )
        {
            /////////////////////////////////
            // CW IF DIGITIZER ERROR
            /////////////////////////////////

            pDatalogger->DLogTestTitle("HMMVrfHarmIF_Dig");

            // Set up Level1 and frequency - External Source
            IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D, freqM1D);

            IF_TESTER TIME.Wait( 0.1);

            // Setup measure
            IF_TESTER RF.DefineSetup("SetupDig", msrPorts, RF_MEASURE_EXTENDED);
            IF_TESTER RF.ResolveSetup("SetupDig");
            IF_TESTER RF.SelectSetup("SetupDig");
            if( IS_TESTER && !RFDIAG.GetSetupResolved() ) 
                throw TaskIncompleteException("HMMVrfHarmIF SetupDig is Invalid", __FILE__, __LINE__);

            // loop through the Converters Options
            double sampleRates[2];
            int numSampless[2];
            double aliasFilterFreqs[2];

            // Converter Option 1  Tp=1ms, Fres=1KHz
            sampleRates[0] = freqC0; //4.096e6;
            numSampless[0] = numC0; //4096;
            aliasFilterFreqs[0] = 50.0e6;

            // Converter Option 2 Tp=1/3ms, Fres=3KHz
            sampleRates[1] = freqC1; //399.36e6;
            numSampless[1] = numC1; //133120;
            aliasFilterFreqs[1] = 200.0e6;

            for( UnsignedS converterOption = 0; converterOption < 2; ++converterOption )
            {

                // Setup the Digitizer sampling parameters
                HMM_TRACE("sampleRates[converterOption]", sampleRates[converterOption])
                HMM_TRACE("numSampless[converterOption]", numSampless[converterOption])
                HMM_TRACE("aliasFilterFreqs[converterOption]", aliasFilterFreqs[converterOption])
                HMM_TRACE_STR("RF.SetDigitizer(msrPorts, sampleRates[converterOption], numSampless[converterOption], aliasFilterFreqs[converterOption], RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);")
                IF_TESTER RF.SetDigitizer(msrPorts, sampleRates[converterOption], numSampless[converterOption], aliasFilterFreqs[converterOption], RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);

                // selects IF path
                const RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
                filter = RF_HMM_IF_FILTER_50MHz;
                constexpr double filterFreq = 50.0e6;
                constexpr double diplexFreq = 0.0;
                const FloatM loOffsetFreq = 1.101e6;

                const int harm = ((freqS > 16.0) ? 3 : 2);
                const double fundFreq = double(freqS) / double(harm);
                HMM_TRACE_STR("RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);")
                IF_TESTER RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);

                IF_TESTER RF.Prepare();

                if( DRVTrace ) 
                    for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) 
                        IF_TESTER RFDIAG.Dump(brick);

                // Trigger Level1 digitizer for each path
                IF_TESTER TIME.Wait(ExtSourceDelay);
                IF_TESTER RF.StartMeasure(msrPorts);

                // Read Point1 IF digitizers
                FloatM1D digRdg1M1D(numMsrPorts, 0.0);
                FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID;
                simsM1D = digRdg1M1D;
                IF_TESTER RF.ReadPower(msrPorts, digRdg1M1D, simsM1D);
                IF_SIM digRdg1M1D = simsM1D;
                HMM_TRACE("digRdg1M1D", digRdg1M1D)

                // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                StringS condStr = "";
                GetDlogComment(condStr, "", filter, converterOption, srcSetLevel1M1D[SITE_1][0]);
                ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotDigError && isSelectedPort, msrPorts, condStr);

                // Calculate Error
                FloatM1D DigGainErrorM1D = digRdg1M1D - msrActualLevel1M1D;
                HMM_TRACE("digRdg1M1D", DigGainErrorM1D)

                // Datalog the IF Error
                PinM dlogPort = msrPorts[0];
                IntS dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
                constexpr int LevelNum = 1;
                dlogTestID = GetDlogTestID(0, 0, 1, 0, converterOption + 1, (unsigned int)filter, 0, 0, LevelNum);

                double dlogValue = dlogTarget;
                IF_TESTER dlogValue = (double)DigGainErrorM1D[SITE_1][0];
                StringS dlogComment = "";
                GetDlogComment(dlogComment, "HMMVrfHarmIF DigError ", filter, converterOption, srcSetLevel1M1D[SITE_1][0]);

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
                       StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n") // TODO HMM fix
                       + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                       + StringS("                                      Actual Input Level      = ") + FloatS(msrActualLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                       + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                       + StringS("                                      Digitizer Reading       = ") + FloatS(digRdg1M1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                    pDatalogger->DLogTestMessage(0, dlogMessage);
                }

                if(  IS_SIM ) dlogValue = (double)hmmPortNumS * 0.1;

                // Collect the plot data
                int xIndex = 2 * (int)(digOption - 1) + (int)(10 * converterOption); if( xIndex + 1 > digErrorPlotLength || xIndex < 0 ) xIndex = 0;
                digErrorPlotArray[0][xIndex] = double(xIndex);                           // x-axis xIndex
                digErrorPlotArray[hmmPortNumS][xIndex] = dlogValue;                        // y-axis Cal factor
                digErrorPlotArray[pathErrorPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                digErrorPlotArray[pathErrorPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                // Adding duplicate points as a fudge to get gnu plot to plot the axis correctly TODO: fix if possible
                digErrorPlotArray[0][xIndex + 1] = double(xIndex + 1);                       // x-axis xIndex
                digErrorPlotArray[hmmPortNumS][xIndex + 1] = dlogValue;                        // y-axis Cal factor
                digErrorPlotArray[pathErrorPlotWidth - 2][xIndex + 1] = double(dlogLoLim);  // x-axis LowLimit
                digErrorPlotArray[pathErrorPlotWidth - 1][xIndex + 1] = double(dlogHiLim);  // x-axis HiLimit

            } // for converterOption

            //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
            const IntS testID (dlogTestID+10);
            dlogHmmSlot( TaskPass, testID);

        } //  if( EnableDigError)

        if( EnableDetError )
        {
            /////////////////////////////////
            // CW IF DETECTOR  Error
            /////////////////////////////////

            pDatalogger->DLogTestTitle("HMMVrfHarmIF_Det");

            // Setup measure
            IF_TESTER RF.DefineSetup("SetupDet", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
            IF_TESTER RF.ResolveSetup("SetupDet");
            IF_TESTER RF.SelectSetup("SetupDet");
            if( IS_TESTER && !RFDIAG.GetSetupResolved() )       
                throw TaskIncompleteException("HMMVrfHarmIF SetupDet is Invalid", __FILE__, __LINE__);

            // selects IF path
            const RFFilterTypeS filterType = RF_FILTER_LOW_PASS;
            filter = RF_HMM_IF_FILTER_50MHz;
            constexpr double filterFreq = 50.0e6;
            constexpr double diplexFreq = 0.0;
            const FloatM loOffsetFreq = 1.101e6;
            HMM_TRACE("filterType", filterType)
            HMM_TRACE("filter", filter)
            HMM_TRACE("filterFreq", filterFreq)
            HMM_TRACE("loOffsetFreq", loOffsetFreq)
            HMM_TRACE("msrActualLevel1M1D[SITE_1][0]", msrActualLevel1M1D[SITE_1][0])


            const int harm = ((freqS > 16.0) ? 3 : 2);
            const double fundFreq = double(freqS) / double(harm);
            HMM_TRACE("harm", harm)
            HMM_TRACE("fundFreq", fundFreq)

            HMM_TRACE_STR("RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);")
            IF_TESTER RF.SetMeasureUser(msrPorts, RF_REFLECTED, msrActualLevel1M1D[SITE_1][0], fundFreq, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, harm);

            //----------------------------------------------
            // Measure Level1 with Detectors
            //----------------------------------------------

            // Set the Sources to Point1 levels

            // Set up Level1 and frequency - External Source
            HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D, freqM1D);")
            IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel1M1D, freqM1D);

            if( DRVTrace ) 
                for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) 
                    IF_TESTER RFDIAG.Dump(brick);

            IF_TESTER RF.Prepare();

            IF_TESTER TIME.Wait( 0.1);

            HMM_TRACE_STR("RF.StartMeasure( msrPorts);")
            IF_TESTER TIME.Wait(ExtSourceDelay);
            IF_TESTER RF.StartMeasure(msrPorts);

            FloatM1D detRdg1M1D(numMsrPorts, 0.0);
            FloatM1D sims1M1D(numMsrPorts, (double)MsrLevel1BelowMax);

            HMM_TRACE_STR("RF.ReadPower( msrPorts, detRdg1M1D, sims1M1D);")
            IF_TESTER RF.ReadPower(msrPorts, detRdg1M1D, sims1M1D);
            IF_SIM detRdg1M1D = sims1M1D;
            HMM_TRACE("detRdg1M1D", detRdg1M1D)


            FloatS detV1 = 2.0;
            RF_BRICK brick = RF_BRICK_NONE;
            RF_MODULE module = RF_MODULE_NONE;
            RF_HMM_MONITOR monitor = RF_HMM_RF_VOUT_CH1;
           
            GetBrickModuleMonitor(msrPorts, brick, module, monitor); // msrPorts is a single port

            HMM_TRACE_STR("RFDIAG.ReadHmmMonitor(brick, module, monitor);")
            IF_TESTER detV1 = UTL::RFDIAG.ReadHmmMonitor(brick, module, monitor);
            HMM_TRACE("detV1", detV1)

            //----------------------------------------------
            // Measure Level2 with Detector
            //----------------------------------------------

            // Set up Level2 and frequency - External Source
            HMM_TRACE_STR("RF.SetAutoCalLoadBoardExternalSource(srcSetLevel2M1D, freqM1D);")
            IF_TESTER RF.SetAutoCalLoadBoardExternalSource(srcSetLevel2M1D, freqM1D);

            if( DRVTrace ) 
                for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) 
                    IF_TESTER RFDIAG.Dump(brick);

            IF_TESTER RF.Prepare();

            IF_TESTER TIME.Wait( 0.1);

            HMM_TRACE_STR("RF.StartMeasure(msrPorts);")
            IF_TESTER TIME.Wait(ExtSourceDelay);
            IF_TESTER RF.StartMeasure(msrPorts);

            FloatM1D detRdg2M1D(numMsrPorts, 0.0);
            FloatM1D sims2M1D(numMsrPorts, (double)MsrLevel2BelowMax);

            HMM_TRACE_STR("RF.ReadPower( msrPorts, detRdg1M1D, sims1M1D);")
            IF_TESTER RF.ReadPower(msrPorts, detRdg2M1D, sims2M1D);
            IF_SIM detRdg2M1D = sims2M1D;
            HMM_TRACE("detRdg2M1D", detRdg2M1D)

            FloatS detV2 = 2.0;
            HMM_TRACE_STR("RFDIAG.ReadHmmMonitor(brick, module, monitor);")
            IF_TESTER detV2 = RFDIAG.ReadHmmMonitor(brick, module, monitor);
            HMM_TRACE("detV2", detV2)

            //----------------------------------------------
            // Calculate Detector Errors
            //----------------------------------------------

            const FloatM1D detError1M1D = detRdg1M1D - msrActualLevel1M1D;
            const FloatM1D detError2M1D = detRdg2M1D - msrActualLevel2M1D;
            HMM_TRACE("detError1M1D", detError1M1D)
            HMM_TRACE("detError2M1D", detError2M1D)

            //----------------------------------------------
            // Datalog Detector Errors
            //----------------------------------------------
            const PinM dlogPort = msrPorts[0];
            IntS dlogPortNum = GetChanFromPinM(dlogPort); if( dlogPortNum < 1 || dlogPortNum > 32 ) dlogPortNum = 0;
            constexpr unsigned int LevelNum = 1;
            dlogTestID = GetDlogTestID(0, 0, 2, 1, 0, (unsigned int)filter, 0, 0, LevelNum);
            double dlogValue((double)detError1M1D[SITE_1][0]);
            StringS dlogComment = "msrActualLevel1M1D DetError "
               + StringS(" flt") + (UnsignedS(filter)).GetText()
               + StringS(" det ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS("dBm ");
            FloatS IFDetTolAdder = 0;
            GetTaskParameter("IFDetTolAdder", IFDetTolAdder, IFDetTolAdder);

            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogValue,
                                          dlogTarget,
                                          dlogLoLim - IFDetTolAdder,
                                          dlogHiLim + IFDetTolAdder,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_DB,
                                          dlogComment,
                                          3, // numDigits
                                          STDF_RATIO_LINEAR);
            // Show additional info in Factory Mode
            if( ExpandedDatalog == true )
            {
                StringS dlogMessage =
                     StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                   + StringS("                                      Actual Input Level      = ") + FloatS(msrActualLevel1M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Detector Reading       = ") + FloatS(detRdg1M1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                pDatalogger->DLogTestMessage(0, dlogMessage);
            }

            dlogTestID = GetDlogTestID(0, 0, 2, 2, 0, (unsigned int)filter, 0, 0, LevelNum);
            dlogValue = (double)detError2M1D[SITE_1][0];
            dlogComment = "msrActualLevel1M1D DetError "
               + StringS(" flt") + (UnsignedS(filter)).GetText()
               + StringS(" det ") + FloatS(srcSetLevel1M1D[SITE_1][0]).GetText() + StringS("dBm ");

            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogValue,
                                          dlogTarget,
                                          dlogLoLim - IFDetTolAdder,
                                          dlogHiLim + IFDetTolAdder,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_DB,
                                          dlogComment,
                                          3, // numDigits
                                          STDF_RATIO_LINEAR);
            // Show additional info in Factory Mode
            if( ExpandedDatalog == true )
            {
                StringS dlogMessage =
                     StringS("                                      Actual Source Level     = ") + FloatS(srcSetLevel2M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                   + StringS("                                      Actual Input Level      = ") + FloatS(msrActualLevel2M1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                   + StringS("                                      Detector Reading        = ") + FloatS(detRdg2M1D[SITE_1][0]).GetText() + StringS(" dBm\n");
                pDatalogger->DLogTestMessage(0, dlogMessage);
            }

        } // if( EnableDetError)

        IF_TESTER RF.Terminate(msrPorts);
        if( EnableDigError )
            RF.DeleteSetup("SetupDig");
        if( EnableDetError )
            RF.DeleteSetup("SetupDet");
        RF.DeleteSetup("SetupPath");

    } // for ( RFCalPortFreqList::iterator calListIter...




    HMM_TRACE_STR("Wait: Plotting")
    const double timeStart = TIME.GetTimer();

    // Plot Path Error
    PlotFloatS2DArray(pathErrorPlotArray, pathErrorPlotWidth, pathErrorPlotLength, plotArrayEmptyVal,
                      StringS("HMMVrfHarmIFDeltaPathError"),                                         // plotFileName,
                      GetExternalName()+ StringS("HMMVrfHarmIF DeltaPathError "),                 // plotTitle,
                      StringS("IF Paths: 3Filters/10Levels ( X = filterx10 + Levels : zero based )"), // XLabel,
                      StringS("Error(dB)"),                                                   // YLabel,
                      SysIdStr,                                                               // Series Description
                      StringS("HMM_"),                                                        // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotPathError);                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    // Plot Delta Digitizer
    PlotFloatS2DArray(digErrorPlotArray, digErrorPlotWidth, digErrorPlotLength, plotArrayEmptyVal,
                      StringS("HMMVrfHarmIFDeltaDigOptError"),                                    // plotFileName,
                      GetExternalName()+ StringS("HMMVrfHarmIF DeltaDigOptError "),            // plotTitle,
                      StringS("IF Digitizers: 2ConvOpts/1DigOpts ( X = 10*convOpt + DigOption : zero based )"),      // XLabel,
                      StringS("Error(dB)"),                                                // YLabel,
                      SysIdStr,                                                            // Series Description
                      StringS("HMM_"),                                                     // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotDigError);                             // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    const double timeFinish = TIME.GetTimer();
    HMM_TRACE( "Done: Plotting Secs", timeFinish-timeStart )

    // Plot Delta Detector Gain & Offset
    // Not needed

    //dlog pass or fail against the HMM slot so that SMC+ dlog pass/fail slot summary reflect the status of the HMM slot.
    const IntS testID (dlogTestID+10);
    dlogHmmSlot( TaskPass, testID);

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfHarmIF::TaskCleanup(bool is_reset)
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset", is_reset)

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate
// the input values for the characterization parameters.
void HMMVrfHarmIF::UpdateCharParams()
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}

void HMMVrfHarmIF::GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                                  const UTL::StringS& description,    // Describe the test
                                  const RFHmmIFFilterS& filter,
                                  const UnsignedS& converterOption,
                                  const UTL::FloatS& msrlevel         // msrlevel in dBm
                                  )
{
    dlogComment  =  description
       + StringS(" flt") + (UnsignedS(filter)).GetText()
       + StringS(" adc") + (UnsignedS(converterOption) + 1).GetText()
       + StringS(" ") + msrlevel.GetText() + StringS("dBm");
} // GetDlogComment()

UDSTASK_CLASS(HMMVrfHarmIF)
