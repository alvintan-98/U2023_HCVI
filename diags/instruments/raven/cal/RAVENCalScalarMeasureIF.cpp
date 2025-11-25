// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarMeasureIF.cpp
// Description: RAVEN DCV source file
//

#include <math.h>
#include "RAVENCalScalarMeasureIF.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace RAVEN;  // RAVEN idriver Namespace

static int gDeltaPathPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaPathPlotLength = 1000;    // 5 filters x 128 dsas = 740 round up to 1000 needed for plot indexing
static double gPlotArrayEmptyVal = 0.0;
static FloatS2D gDeltaPathPlotArray(1, 1, gPlotArrayEmptyVal);

static int gDeltaDigPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaDigPlotLength = 80;      // (digOptions[1..8]-1)*10 + converterOption[0,1]*4 + digfilters[0,1,2] + 1
static FloatS2D gDeltaDigPlotArray(1, 1, gPlotArrayEmptyVal);

static int gDigVsDetPlotWidth = 6;       // 0=SrcLevel using path1, 1=digitizerLevel, 2=10*detectorVoltage 3=detectorLevel 4=LoLim 5=HiLim
static int gDigVsDetPlotLength = 200;    // 100 levels
static FloatS2D gDigVsDePlotArray(1, 1, gPlotArrayEmptyVal);


void RAVENCalScalarMeasureIF::InitParams()               // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::InitParams", "ENTER")

    AddCharParameter("EnableDeltaPath",     "TRUE=Enable Delta IF Path SubTask.", BoolS(true));
    AddCharParameter("EnableDeltaDig",      "TRUE=Enable Delta IF Digitizer SubTask.", BoolS(true));
    AddCharParameter("EnableDeltaDet",      "TRUE=Enable Delta IF Detector SubTask.", BoolS(false));
    AddCharParameter("SelectedModule",      "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter("EnablePlotDeltaPath", "TRUE=Enable Delta IF Path Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDeltaDig",  "TRUE=Enable Delta IF Digitizer Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDeltaDet",  "TRUE=Enable Delta IF Detector Plotting.", BoolS(false));
    AddCharParameter("SelectedFilter",      "0 = All Filters, Filter Num 1=45MHz,2=180MHz,3=ByPass.", IntS(0));
    AddCharParameter("SelectedDSA",         "0 = All DSA settings, DSA Num 1..128 = 0..127.", IntS(0));
    AddCharParameter("MsrLevel1BelowMax",   "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0)); //DSL
    AddCharParameter("MsrLevel2BelowMax",   "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(12.0)); //DSL
    AddCharParameter("OverrideCalMode",     "Override Task IF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0));
    AddCharParameter("NumAvgs", "Number of Measurement Averages", IntS(64));

    RAVEN_TRACE("RAVENCalScalarMeasureIF::InitParams", "EXIT")
}

void RAVENCalScalarMeasureIF::TaskSetup()                // Hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::TaskSetup", "ENTER")

    // Resize arrays to size needed
    RAVEN_TRACE("gDeltaPathPlotArray.Resize(gDeltaPathPlotWidth, gDeltaPathPlotLength);", "CALL")
    gDeltaPathPlotArray.Resize(gDeltaPathPlotWidth, gDeltaPathPlotLength);

    RAVEN_TRACE("gDeltaDigPlotArray.Resize(gDeltaDigPlotWidth, gDeltaDigPlotLength);", "CALL")
    gDeltaDigPlotArray.Resize(gDeltaDigPlotWidth, gDeltaDigPlotLength);

    RAVEN_TRACE("gDigVsDePlotArray.Resize(gDigVsDetPlotWidth, gDigVsDetPlotLength);", "CALL")
    gDigVsDePlotArray.Resize(gDigVsDetPlotWidth, gDigVsDetPlotLength);

    // Clear the arrays
    RAVEN_TRACE("Clear the gDeltaPathPlotArray", "CALL")
    for( int pathIndex=0; pathIndex<gDeltaPathPlotWidth; pathIndex++)
    {
        for( int lenIndex=0; lenIndex<gDeltaPathPlotLength; lenIndex++)
        {
            gDeltaPathPlotArray[pathIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }
    RAVEN_TRACE("Clear the gDeltaDigPlotArray", "CALL")
    for( int digIndex=0; digIndex<gDeltaDigPlotWidth; digIndex++)
    {
        for( int lenIndex=0; lenIndex<gDeltaDigPlotLength; lenIndex++)
        {
            gDeltaDigPlotArray[digIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }
    RAVEN_TRACE("Clear the gDigVsDePlotArray", "CALL")
    for( int detvsDigIndex=0; detvsDigIndex<gDigVsDetPlotWidth; detvsDigIndex++)
    {
       for( int lenIndex=0; lenIndex<gDigVsDetPlotLength; lenIndex++)
        {
           gDigVsDePlotArray[detvsDigIndex][lenIndex] = gPlotArrayEmptyVal;
        }
    }

    RAVEN_TRACE("RAVENCalScalarMeasureIF::TaskSetup", "EXIT")
}

void RAVENCalScalarMeasureIF::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::DCVTaskExecute", "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // local variables
    double nomLOOffsetFreq = 1.101e6;
    double dlogValue = 0.0;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set All RF Hardware to a know default condition
    if( !using_sim) RF.Initialize();
    TIME.Wait(InitializeDelay);

    // Set RF Hardware to a know default condition
    // SPR175917 if( !using_sim) ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Get Task Parameters
    GetTaskParameters();

    // Get Characterization Parameters
    GetCharParameters();

    // Set the RAVEN drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    if(TaskIsInCalMode == true) RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    // Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);
    // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
    //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

    // Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
    RAVEN_TRACE("GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);", "")
    pCalList = pRAVENCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    UnsignedS numPinSets = pCalList->size();
    RAVEN_TRACE("numPinSets(one per portmodule) = ",  numPinSets)
    if(numPinSets < 1) throw TaskIncompleteException("CalScaMsrIF Cal Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) 
        throw TaskIncompleteException("CalScaMsrIF Auto Cal Loadboard Not Open");

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;

    //////////////////////////////////////
    // Scalar Measure IF Delta Calibration
    //////////////////////////////////////
    
    /////////////
    // Port Loop
    /////////////

    // Loop through list of ports (there is one per port module and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        RAVEN_TRACE("msrPorts=",  msrPorts)
        RAVEN_TRACE("srcPorts=",  srcPorts)

        UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        if(numMsrPorts != 1) throw TaskIncompleteException("CalScaMsrIF numMsrPorts must be 1");

        // allow for selecting an individual Module (skip non-selected Modules)
        PinM msrMod = msrPorts[0];
        IntS moduleNum = IntS(GetChanFromPinM(msrMod));
        if(moduleNum > 8) moduleNum = 8; // protect against plotting out of array bounds
        RAVEN_TRACE("moduleNum = ",  moduleNum)
           bool isSelectedModule = (SelectedModule == moduleNum);
        RAVEN_TRACE("isSelectedModule = ",  isSelectedModule)
        if(SelectedModule != 0  && !isSelectedModule)
        {
            cout << "Skipping Module " << msrMod << endl;
            continue;
        }

        // Setup source and measure
        UnsignedS digOption = 1;
        UnsignedS ampOption = 2;
        RAVEN_TRACE("digOption",  digOption)
        RAVEN_TRACE("ampOption",  ampOption)
        if(!using_sim) RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
        //RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
        if(!using_sim) RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
        if(!using_sim) RFDIAG.ResolveSetup("Setup");

        RAVEN_TRACE("if( !using_sim && !RFDIAG.GetSetupResolved() )",  "CALL")
        if( !using_sim && !RFDIAG.GetSetupResolved() )        //if valid digOption
        {
            throw TaskIncompleteException("CalScaMsrIF Delta Path Gain Invalid Digitizer");
        }

        RAVEN_TRACE("Resolved",  "")
        //PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        //RAVEN_TRACE("digPins=",  digPins)

        RF_RCV_PATH path = RF_RCV_PATH_3;  // same path as Verify
        if(ExpandedDatalog) cout << "RF Path=" << path << endl;

        RF_PORT_FILTER ifFilter = RF_PORT_FILTER_BP_1MHZ;
        RF_DSA dsaCode = RF_DSA_0_00_dB;
        FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);

        // Connect source to measure through the loadboard
        if(RavenTrace) cout << "RF.ConnectAutoCalLoadBoard( " << msrPorts << ", RF_AUTOCAL_THRU_10DB);" << endl;
        if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);

        pDatalogger->DLogTestMessage(1, ""); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9;
        FloatM1D frequenciesM1D(numMsrPorts);
        frequenciesM1D = double(freqS);  // each port is at the same frequency
        if(ExpandedDatalog) cout << "frequenciesM1D = " << frequenciesM1D << endl;

        // Determine Max Measure Input Level for the Path
        double maxMeasLevel = GetMeasureMaxLevel(path, freqS); // // TODO: use drive call when ready.......RFDIAG.GetMeasureMaxLevel(path, freqS);
        if(ExpandedDatalog) cout << "maxMeasLevel = " << maxMeasLevel << endl;
        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
        double max10dBThru = 12.0;
        double maxMsrLevelFromSource = maxSourceLevel - max10dBThru;
        if(ExpandedDatalog)	cout << "maxMsrLevelFromSource = " << maxMsrLevelFromSource << endl;

        // Determine Point1 measure levels
        FloatM1D msrPoint1LevelsM1D(numMsrPorts);
        double msrPoint1Level = double(maxMeasLevel - MsrLevel1BelowMax);
        if(msrPoint1Level > (maxMsrLevelFromSource)) // The source can only go up to 18dBm, 10 is the thru loss in the loadboard
            msrPoint1Level = maxMsrLevelFromSource;
        msrPoint1LevelsM1D = msrPoint1Level;
        if(ExpandedDatalog)	cout << "msrPoint1LevelsM1D = " << msrPoint1LevelsM1D << endl;

        // Determine Point2 measure levels
        FloatM1D msrPoint2LevelsM1D(numMsrPorts);
        double msrPoint2Level = double(maxMeasLevel - MsrLevel2BelowMax);
        if(msrPoint2Level > (maxMsrLevelFromSource)) // The source can only go up to 18dBm, 10 is the thru loss in the loadboard
            msrPoint2Level = maxMsrLevelFromSource;
        msrPoint2LevelsM1D = msrPoint2Level;
        RAVEN_TRACE("msrPoint2LevelsM1D = ",  msrPoint2LevelsM1D)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D);
        if(ExpandedDatalog) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        // Determine Point1 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint1LevelsM1D = msrPoint1LevelsM1D - (-10.0); //lb_s12MagsM1D;
        if( srcPoint1LevelsM1D[SITE_1][0]>-20)
        {
            srcPoint1LevelsM1D = -20; // Limit
        }
        if(ExpandedDatalog) cout << "srcPoint1LevelsM1D = " << srcPoint1LevelsM1D << endl;

        // Determine Point2 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint2LevelsM1D = msrPoint2LevelsM1D - (-10.0); //lb_s12MagsM1D;
        RAVEN_TRACE("srcPoint2LevelsM1D = ",  srcPoint2LevelsM1D)

        IF_DIG_FILTER digFilter = IF_DIG_BYPASS;
        UnsignedS converterOption = 0;

        RAVEN_TRACE("EnableDeltaPath",  EnableDeltaPath)
        if(EnableDeltaPath)
        {
            ////////////////////////////
            // CW IF DELTA PATH GAIN CAL
            ////////////////////////////

            pDatalogger->DLogTestTitle("RAVENCalMeasure_IF_DeltaPath"); // TOO: move to method

            // Set Digitizer sampling parameters
            //RF.SetDigitizer(msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);
            if( !using_sim) RF.SetDigitizer(msrPorts, 204.8e6, 204800, 800e6, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);
            //RF.SetDigitizer(msrPorts, 245.76e6, 153600, 800e6, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);
            if( !using_sim) RF.Prepare();

            // Set up Point1 levels and frequency - sources
            if(RavenTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
            if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);
            TIME.Wait(DigitizerDelay);

            bool refReadingDone = false; // the first condition is for the reference reading.  must always do.

            ////////////////
            // Filter Loop
            ////////////////

            // Loop through IF Filter settings:
            for( ifFilter = RF_PORT_FILTER_LP_45MHZ; ifFilter >= RF_PORT_FILTER_HP_180MHZ; ifFilter = RF_PORT_FILTER(ifFilter - 1) ) // RF_PORT_FILTER_HP_180MHZ = 1, RF_PORT_FILTER_BYPASS = 2, RF_PORT_FILTER_LP_45MHZ  = 3
            {
                RAVEN_TRACE("ifFilter",  ifFilter)

                // Skip ifFilter if not selected
                bool isSelectedFilter = (SelectedFilter == IntS((int)ifFilter) );
                if(refReadingDone == true && SelectedFilter != 0 && !isSelectedFilter)
                {
                    cout << "Skipping Filter " << IntS((int)ifFilter) << endl;
                    continue;
                }

                RFFilterTypeS ifFilterType = RF_FILTER_NONE;
                double loOffsetFreq = nomLOOffsetFreq;
                double ifFilterFreq = 0.0;
                switch( ifFilter )
                {
                case RF_PORT_FILTER_BYPASS:
                    ifFilterType = RF_FILTER_NONE;
                    ifFilterFreq = 800.0e6;
                    break;
                case RF_PORT_FILTER_HP_180MHZ:
                    ifFilterType = RF_FILTER_HIGH_PASS;
                    ifFilterFreq = 180.0e6;
                   loOffsetFreq = 299.993e6;
                    break;
                case RF_PORT_FILTER_LP_45MHZ:
                    ifFilterType = RF_FILTER_LOW_PASS;
                    ifFilterFreq = 45.0e6;
                    break;
                default:
                    ifFilterType = RF_FILTER_NONE;
                    ifFilterFreq = 800.0e6;
                    break;
                }
                RAVEN_TRACE("ifFilterType",  ifFilterType)
                RAVEN_TRACE("ifFilterFreq",  ifFilterFreq)
                RAVEN_TRACE("msrPoint1LevelsM1D[0]",  msrPoint1LevelsM1D[0])
                RAVEN_TRACE("freqS",  freqS)
                RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)

                RAVEN_TRACE(" RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN);",  "CALL")
                if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN);
                TIME.Wait(FilterDelay);

                ////////////////
                // DSA Code Loop
                ////////////////

                // Loop through DSA settings: RF_DSA_0_00_dB to RF_DSA_31_75_dB
                FloatS1D IFDSAForFltr1(128);  // RF_DSA_31_75_dB is equivalent to 128
                double IFAtDSA0 = 0.0;
                for( dsaCode = RF_DSA_0_00_dB; dsaCode <= RF_DSA_31_75_dB; dsaCode = RF_DSA(dsaCode + 1) )
                {
                    RAVEN_TRACE("dsaCode",  dsaCode)

                    // Skip dsaCode setting if not selected
                    bool isSelectedDSACode = (SelectedDSA == IntS((int)dsaCode) + 1);
                    if(refReadingDone == true && SelectedDSA != 0 && !isSelectedDSACode)
                    {
                        cout << "Skipping DSACode " << IntS((int)dsaCode) + 1 << endl;
                        continue;
                    }

                    // Determine the dsa attenuation for the selected code
                    double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
                    FloatM1D dsaAttenM1D(numMsrPorts, dsaAtten);
                    RAVEN_TRACE("dsaAtten",  dsaAtten)
                    RAVEN_TRACE("dsaAttenM1D",  dsaAttenM1D)

                    //-------------- Measure to determine calfactors (Save factors for ampOption==1 && digOption==1 )-----------------

                    // DSA will be always set to 0dB
                    GetBrickAndModule(msrPorts[0], brick, module);
                    RAVEN_TRACE("brick",  brick)
                    RAVEN_TRACE("module",  module)
                    RAVEN_TRACE("dsaAtten",  dsaAtten)
                    RAVEN_TRACE("ifFilter",  ifFilter)
                    RAVEN_TRACE("RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);",  "CALL")
                    if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);
                    TIME.Wait((dsaCode == RF_DSA_0_00_dB) ? SourceDelay : DSADelay);

                    // Add Read Delay specified in Setup task, zero otherwise
                    DoDebugReadDelay();

                    // Trigger Point1 digitizer for each path
                    if( !using_sim) RF.StartMeasure(msrPorts);

                    // Read Point1 IF digitizers
                    FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                    FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID;
                    simsM1D = msrPoint1LevelsM1D - dsaAttenM1D;
                    if( !using_sim) 
                    {
                        RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);
                    }
                    else
                    {
                        digPoint1RdgsM1D = simsM1D;
                    }
                    RAVEN_TRACE("digPoint1RdgsM1D",  digPoint1RdgsM1D)

                    // check overrangeM1D
                    BoolM1D overrangeM1D;
                    if( !using_sim) RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
                    RAVEN_TRACE("overrangeM1D",  overrangeM1D)
                    if( !using_sim && overrangeM1D.AnyEqual(true))
                    {
                        int overRangeCount = 0;
                        for(int i=0; i < overrangeM1D.GetSize(); ++i)
                        {              
                            if (overrangeM1D[i] == true )
                                ++overRangeCount;
                        }
                        //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
                    } 

                    // measure time domain for expanded datalog
                    if( ExpandedDatalog)
                    {
                        FloatM2D time_domain; 
                        if( !using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
                        cout << "                                      time_domain = " << time_domain << endl;
                    }

                    // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path setting
                    StringS condStr = "";
                    converterOption = 0;
                    PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 16) dlogPortNum = 1;
                    GetDlogComment(condStr, "", dlogPortNum, ifFilter, dsaCode, converterOption, UnsignedS(digFilter), digOption, msrPoint1LevelsM1D[SITE_1][0]);
                    ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotDeltaPath && isSelectedModule && isSelectedFilter && isSelectedDSACode, msrPorts, condStr);


                    // Remember reference power reading
                    if(dsaCode == RF_DSA_0_00_dB && ifFilter == RF_PORT_FILTER_LP_45MHZ)
                    {
                        refPoint1RdgsM1D = digPoint1RdgsM1D;
                        if(ExpandedDatalog) cout << "                                      Found Reference Condition, reading = " << refPoint1RdgsM1D << endl;
                        refReadingDone = true;
                    }
                    RAVEN_TRACE("digPoint1RdgsM1D",  digPoint1RdgsM1D)
                    RAVEN_TRACE("refPoint1RdgsM1D",  refPoint1RdgsM1D)

                    // Calculate cal factor
                    FloatM1D deltaPathGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;
                    RAVEN_TRACE("deltaPathGainCalValM1D",  deltaPathGainCalValM1D)

                    // Datalog the cal factor
                    //PinM dlogPort = msrPorts[0];
                    //IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 1;
                    unsigned int dlogTestID = GetDlogTestID(0, 0, 0, 0, 0, (unsigned int)ifFilter, 0, 0, (unsigned int)dsaCode);
                    FloatS dlogTarget = 0.0, dlogLoLim = -100.0, dlogHiLim = +100.0;
                    GetTaskLimits("CFDeltaPath_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                    dlogTarget -= dsaAtten;
                    dlogLoLim  -= dsaAtten;
                    dlogHiLim  -= dsaAtten;
                    dlogValue = (double)deltaPathGainCalValM1D[SITE_1][0];
                    StringS dlogComment = "";
                    GetDlogComment(dlogComment, "Cal Msr IF Calfactor DeltaPathCal Scalar(Path1) ", dlogPortNum, ifFilter, dsaCode, converterOption, UnsignedS(digFilter), digOption, msrPoint1LevelsM1D[SITE_1][0]);

                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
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
                    if(ExpandedDatalog==true || thisPass==false)
                    {
                        StringS dlogMessage =       StringS("                                      Ref Level  = ") + refPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Meas Level = ") + digPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    // Collect the plot data
                    int xIndex =  (int)ifFilter * 200 + (int)dsaCode; if(xIndex > gDeltaPathPlotLength) xIndex = 0;
                    RAVEN_TRACE("xIndex=",  xIndex)

                    gDeltaPathPlotArray[0][xIndex] = double(xIndex);         // x-axis xIndex
                    gDeltaPathPlotArray[moduleNum][xIndex] = dlogValue;              // y-axis Cal factor
                    gDeltaPathPlotArray[gDeltaPathPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                    gDeltaPathPlotArray[gDeltaPathPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                    // Save cal factors
                    if(TaskIsInCalMode == true)
                    {
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE) RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN;
                        pRAVENCalObj->Set(factorTypeS, dlogPortNum, ifFilter, dsaCode, 0, 0, 0, 0, 0, 0.0, &dlogValue); // All keys are 1 based

                    }

                    // Check for reset until generic datalogger or system throws an exception
                    if(tr_sp->reset_flag != EVs_RUN_MODE) throw std::exception(); 

                } // for dsaCode

                pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer

            } // for ifFilter

        } // if( EnableDeltaPath)

        RAVEN_TRACE("EnableDeltaDig",  EnableDeltaDig)
        if(EnableDeltaDig)
        {
            /////////////////////////////////
            // CW IF DIGITIZER DELTA GAIN CAL
            /////////////////////////////////

            pDatalogger->DLogTestTitle("RAVENCalMeasure_IF_DeltaDig");

            // Set up Point1 levels and frequency - sources
            if(RavenTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
            if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

            //////////////////
            // Dig Option Loop
            //////////////////

            // loop through Digitizer Options
            digOption = 1; // RavenHVM has only 1 digOption
            //for( digOption = 1; digOption <= 8; ++digOption )
            {
                // Setup source and measure
                if(!using_sim) RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                if(!using_sim) RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                if(!using_sim) RFDIAG.ResolveSetup("Setup");

                // Skip digOptions that are not valid
                if( !using_sim && !RFDIAG.GetSetupResolved() )
                {
                    if(ExpandedDatalog) cout << "                                      Digitizer Option " << digOption << " Cal: Not Required" << endl;
                    break; // continue;
                }
                RAVEN_TRACE("digOption",  digOption)

                //PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
                //RAVEN_TRACE("digPins",  digPins)

                ////////////////
                // Filter Loop
                ////////////////

                // Loop through the Digitizer filters 
                for( digFilter = IF_DIG_BYPASS; digFilter <= IF_DIG_FLT_2; digFilter=(IF_DIG_FILTER)((int)digFilter+1) ) 
                {
                    RAVEN_TRACE("digFilter",  digFilter)

                    // loop through the Converters Options
                    //                                conv1     conv2
                    //                                1ms      1ms
                    //                                1Khz     1Khz
                    double sampleRates[2] =       { 204.8e6, 393.216e6 };
                    int numSampless[2]=           { 204800,  393216 };
                  
                    DSPFilterTypeS digFilterType = DSP_FILTER_BYPASS;
                    FloatS digFilterFreq = 800.0e6;
                    if( digFilter== IF_DIG_FLT_1 )
                    {
                        digFilterType = DSP_FILTER_BANDPASS;
                        digFilterFreq = 150.0e6;

                    }
                    if( digFilter== IF_DIG_FLT_2 )
                    {
                        digFilterType = DSP_FILTER_BANDPASS;
                        digFilterFreq = 300.0e6;

                    }
                    RAVEN_TRACE("digFilterType",  digFilterType)
                    RAVEN_TRACE("digFilterFreq",  digFilterFreq)
                    RAVEN_TRACE("EnableHBHS",  EnableHBHS)

                    for( UnsignedS converterOption = 0; converterOption < (EnableHBHS ? 2 : 1); ++converterOption )
                    {
                        RAVEN_TRACE("converterOption",  converterOption)
                        RAVEN_TRACE("sampleRates[converterOption]",  sampleRates[converterOption])
                        RAVEN_TRACE("numSampless[converterOption]",  numSampless[converterOption])

                        // Amp Option 2 only, RF_IF_PATH_GAIN
                        ampOption = 2;
                        RAVEN_TRACE("ampOption",  ampOption)

                        // Setup the reference path conditions
                        GetBrickAndModule(msrPorts[0], brick, module);

                        // Set the correct IF Path for the reference condition to match Msr RF
                        RAVEN_TRACE("digOption",  digOption)
                        RAVEN_TRACE("ampOption",  ampOption)
                        RAVEN_TRACE("converterOption",  converterOption)
                        RAVEN_TRACE("digFilter",  digFilter)
                        if( digFilter==IF_DIG_BYPASS)
                        {
                            ifFilter = RF_PORT_FILTER_LP_45MHZ;
                        }
                        else
                        {
                            ifFilter = RF_PORT_FILTER_BYPASS;
                        }
                        RAVEN_TRACE("ifFilter",  ifFilter)

                        dsaCode = RF_DSA_0_00_dB;
                        RAVEN_TRACE("dsaCode",  dsaCode)

                        // Determine the dsa attenuation for the selected code
                        double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
                        RAVEN_TRACE("dsaAtten",  dsaAtten)

                        double loOffsetFreq = nomLOOffsetFreq;

                        RFFilterTypeS ifFilterType = RF_FILTER_LOW_PASS;
                        double ifFilterFreq = 0.0;
                        switch( ifFilter )
                        {
                        case RF_PORT_FILTER_BYPASS:
                            ifFilterType = RF_FILTER_NONE;
                            ifFilterFreq = 800.0e6;
                            break;
                        case RF_PORT_FILTER_HP_180MHZ:
                            ifFilterType = RF_FILTER_HIGH_PASS;
                            ifFilterFreq = 180.0e6;
                            loOffsetFreq = 299.993e6;
                            break;
                        case RF_PORT_FILTER_LP_45MHZ:
                            ifFilterType = RF_FILTER_LOW_PASS;
                            ifFilterFreq = 45.0e6;
                            break;
                        default:
                            ifFilterType = RF_FILTER_LOW_PASS;
                            ifFilterFreq = 800.0e6;
                            break;
                        }
                        RAVEN_TRACE("ifFilterType",  ifFilterType)
                        RAVEN_TRACE("ifFilterFreq",  ifFilterFreq)

                        if(digFilter==IF_DIG_FLT_1)
                            loOffsetFreq = 149.993e6; //(double)((int)((150.0e6) / 16.0e3)) * 16.0e3;
                        else if(digFilter==IF_DIG_FLT_2)
                            loOffsetFreq = 299.993e6; //(double)((int)((300.0e6) / 16.0e3)) * 16.0e3;
                        RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)

                        if(ExpandedDatalog) 
                        {
                            cout << "                                      LO Offset Freq = " << loOffsetFreq << endl;
                            cout << "                                      Sampling Freq  = " << sampleRates[converterOption] << endl;
                            cout << "                                      Sample         = " << numSampless[converterOption] << endl;
                            cout << "                                      LO Num Cycles  = " << loOffsetFreq * numSampless[converterOption] / sampleRates[converterOption] << endl;
                        }

                        RAVEN_TRACE("digFilterType",  digFilterType)
                        RAVEN_TRACE("digFilterFreq",  digFilterFreq)
                        RAVEN_TRACE("RF.SetDigitizer(msrPorts, sampleRates[converterOption], numSampless[converterOption], digFilterType, digFilterFreq, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);",  "CALL")
                        if( !using_sim) RF.SetDigitizer(msrPorts, sampleRates[converterOption], numSampless[converterOption], digFilterType, digFilterFreq, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);

                        RAVEN_TRACE("RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN );",  "CALL")
                        if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, ifFilterType, ifFilterFreq, UTL_VOID, RF_IF_PATH_GAIN);
                        // DSA will be always set to 0dB

                        RAVEN_TRACE("RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);",  "CALL")
                        if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, ifFilter);


                        RAVEN_TRACE("RF.Prepare();",  "CALL")
                        if( !using_sim) RF.Prepare();
                        TIME.Wait(DigitizerDelay);

                        if(RFDumpTrace)
                        {
                            int numBricks = RFDIAG.GetNumBricks();
                            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                            for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
                            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
                        }

                        // Add Read Delay specified in Setup task, zero otherwise
                        DoDebugReadDelay();

                        // Trigger Point1 digitizer for each path
                        RAVEN_TRACE("RF.StartMeasure(msrPorts);",  "CALL")
                        if( !using_sim) RF.StartMeasure(msrPorts);

                        // Read Point1 IF digitizers
                        FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                        FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID;
                        simsM1D = msrPoint1LevelsM1D;
                        RAVEN_TRACE("RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);",  "CALL")
                        if( !using_sim) 
                        {
                            RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);
                        }
                        else
                        {
                            digPoint1RdgsM1D = simsM1D;
                        }
                        RAVEN_TRACE("digPoint1RdgsM1D",  digPoint1RdgsM1D)

                        // check overrangeM1D
                        BoolM1D overrangeM1D;
                        if( !using_sim) RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
                        if( !using_sim && overrangeM1D.AnyEqual(true))
                        {
                            int overRangeCount = 0;
                            for( int i = 0; i < overrangeM1D.GetSize(); ++i )
                            {
                                if(overrangeM1D[i] == true) ++overRangeCount;
                            }
                            //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                            cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
                        }

                        // measure time domain for expanded datalog
                        if( ExpandedDatalog)
                        {
                            FloatM2D time_domain; 
                            if( !using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
                            cout << "                                      time_domain = " << time_domain << endl;
                        }

                        // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path setting
                        PinM dlogPort = msrPorts[0];
                        IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 16) dlogPortNum = 1;
                        StringS condStr = "";
                        GetDlogComment(condStr, "", dlogPortNum, ifFilter, dsaCode, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0]);
                        ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotDeltaDig && isSelectedModule && digOption == 1, msrPorts, condStr);

                        // Remember reference power reading
                        RAVEN_TRACE("digOption",  digOption)
                        RAVEN_TRACE("ampOption",  ampOption)
                        RAVEN_TRACE("converterOption",  converterOption)
                        RAVEN_TRACE("digFilter",  digFilter)
                        if(digOption == 1 && ampOption == 2 && converterOption == 0 && digFilter==IF_DIG_BYPASS)
                        {
                            refPoint1RdgsM1D = digPoint1RdgsM1D;
                            RAVEN_TRACE("Assign refPoint1RdgsM1D = ",  refPoint1RdgsM1D)
                        }
                        else
                        {
                            RAVEN_TRACE("Use saved refPoint1RdgsM1D = ",  refPoint1RdgsM1D)
                        }

                        // Calculate cal factor
                        FloatM1D deltaDigGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;
                        RAVEN_TRACE("deltaDigGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D ",  deltaDigGainCalValM1D)

                        // Datalog the cal factor
                        //PinM dlogPort = msrPorts[0];
                        //IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 16) dlogPortNum = 0;
                        unsigned int dlogTestID = GetDlogTestID(0, 0, 0, 0, 0, (unsigned int)ifFilter, 0, 0, (unsigned int)dsaCode);
                        FloatS dlogTarget = 0.0, dlogLoLim = -100.0, dlogHiLim = +100.0;
                        GetTaskLimits("CFDeltaDig_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                        dlogValue =  (double)deltaDigGainCalValM1D[SITE_1][0];
                        StringS dlogComment = "";
                        GetDlogComment(dlogComment, "Cal Msr IF Calfactor DeltaDigGain Scalar", dlogPortNum, ifFilter, dsaCode, converterOption, UnsignedS(digFilter), digOption, msrPoint1LevelsM1D[SITE_1][0]);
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
                        if(ExpandedDatalog == true)
                        {
                            StringS dlogMessage = StringS("                                      Ref Level  = ") + refPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n")
                                                + StringS("                                      Meas Level = ") + digPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n\n");
                            pDatalogger->DLogTestMessage(0, dlogMessage);
                        }

                        // Collect the plot data
                        int xIndex =  (int)( UnsignedS(10) * (digOption - UnsignedS(1))) 
                                    + (int)( UnsignedS(4) * converterOption) 
                                    + (int)( digFilter) +(int)1; 
                        RAVEN_TRACE("xIndex",  xIndex)
                        if(xIndex > gDeltaDigPlotLength || xIndex < 0) xIndex = 0;
                        RAVEN_TRACE("xIndex",  xIndex)
                        //if(GetBrickAndModule(msrPorts, brick, module))
                        {
                            gDeltaDigPlotArray[0][xIndex] = double(xIndex);     // x-axis xIndex
                            gDeltaDigPlotArray[moduleNum][xIndex] = dlogValue;  // y-axis Cal factor
                            gDeltaDigPlotArray[gDeltaDigPlotWidth - 2][xIndex] = double(dlogLoLim);  // y-axis LowLimit
                            gDeltaDigPlotArray[gDeltaDigPlotWidth - 1][xIndex] = double(dlogHiLim);  // y-axis HiLimit
                        }
                        // Save cal factors
                        if(TaskIsInCalMode == true)
                        {
                            UnsignedS digIndex = RFDIAG.DigOptionToDigIndex( (RFPortS)dlogPortNum, digOption);
                            RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN;
                            RAVEN_TRACE("pRAVENCalObj->Set(RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, dlogPortNum, digIndex, converterOption+1, digFilter+1, 0, 0, 0, 0, 0.0, &dlogValue);", "CALL")
                            pRAVENCalObj->Set(factorTypeS, dlogPortNum, digIndex, converterOption+1, digFilter+1, 0, 0, 0, 0, 0.0, &dlogValue);
                        }

                    } // for convertOptions

                } // for digFilter

            } // for digOption

            // Save a block of calfactors
            if(TaskIsInCalMode == true) pRAVENCalObj->Save(false);

        } //  if( EnableDeltaDig)

        RAVEN_TRACE("EnableDeltaDet",  EnableDeltaDet)
        if(EnableDeltaDet)
        {
            /////////////////////////////////
            // CW IF DETECTOR DELTA GAIN CAL
            /////////////////////////////////

            pDatalogger->DLogTestTitle("RAVENCalMeasure_IF_DeltaDet");

            // TODO: Determine the adjustment to the Source to make the Digitizer read exactlty = 10dB - MsrLevel1BelowMax at Point1
            // SetSource to Point1
            // Read Digitizer
            // Calculate adjustment
            FloatM1D LevelAdjustM1D(numMsrPorts, 0.0);

            //----------------------------------------------
            // Measure Point1 with Digitizers and Detectors
            //----------------------------------------------

            FloatS digitizerPoint1Reading = 0.0;
            FloatS detectorPoint1Voltage = 0.0;
            FloatM nomLOOffsetFreqM = nomLOOffsetFreq;
            double digSettleDelay = DigitizerDelay;
            double detSettleDelay = FilterDelay;
            dsaCode = RF_DSA_0_00_dB;
            double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
            int detAvgNum = 256;
            int ifFilterComboIndex = 0;
            RAVEN_TRACE("srcPorts",  srcPorts)
            RAVEN_TRACE("srcPoint1LevelsM1D",  srcPoint1LevelsM1D)
            RAVEN_TRACE("LevelAdjustM1D",  LevelAdjustM1D)
            RAVEN_TRACE("frequenciesM1D",  frequenciesM1D)
            RAVEN_TRACE("DetectorDelay",  DetectorDelay)
            RAVEN_TRACE("msrPorts",  msrPorts)
            RAVEN_TRACE("msrPoint1LevelsM1D",  msrPoint1LevelsM1D)
            RAVEN_TRACE("nomLOOffsetFreqM",  nomLOOffsetFreqM)
            RAVEN_TRACE("ifFilterComboIndex",  ifFilterComboIndex)
            RAVEN_TRACE("detAvgNum",  detAvgNum)
            RAVEN_TRACE("dsaAtten",  dsaAtten)
            RAVEN_TRACE("digSettleDelay",  digSettleDelay)
            RAVEN_TRACE("detSettleDelay",  detSettleDelay)

            SetSourceAndReadDigitizerAndDetector(srcPorts, srcPoint1LevelsM1D + LevelAdjustM1D, frequenciesM1D, DetectorDelay, msrPorts, msrPoint1LevelsM1D + LevelAdjustM1D,  path, digitizerPoint1Reading, detectorPoint1Voltage, nomLOOffsetFreqM, ifFilterComboIndex, detAvgNum, dsaAtten, digSettleDelay, detSettleDelay);

            RAVEN_TRACE("digitizerPoint1Reading",  digitizerPoint1Reading)
            RAVEN_TRACE("detectorPoint1Voltage",  detectorPoint1Voltage)   

            //----------------------------------------------
            // Measure Point2 with Digitizer and Detector
            //----------------------------------------------

            FloatS digitizerPoint2Reading = 0.0;
            FloatS detectorPoint2Voltage = 0.0;
            RAVEN_TRACE("srcPoint2LevelsM1D",  srcPoint2LevelsM1D)
            RAVEN_TRACE("msrPoint2LevelsM1D",  msrPoint2LevelsM1D)

            SetSourceAndReadDigitizerAndDetector(srcPorts, srcPoint2LevelsM1D + LevelAdjustM1D, frequenciesM1D, DetectorDelay, msrPorts, msrPoint2LevelsM1D + LevelAdjustM1D,  path, digitizerPoint2Reading, detectorPoint2Voltage, nomLOOffsetFreqM, ifFilterComboIndex, detAvgNum, dsaAtten, digSettleDelay, detSettleDelay);

            RAVEN_TRACE("digitizerPoint2Reading",  digitizerPoint2Reading)
            RAVEN_TRACE("detectorPoint2Voltage",  detectorPoint2Voltage)   

            //----------------------------------------------
            // Calculate cal factors
            //----------------------------------------------
            // Nominal: DetRdg(dBm) = (Vdet - 0.6V) / (-0.025V/dBm)
            // IFDetectorGainCoefficient(dB)  = m (dBm/dBm)  =  (DigRdg2 - DigRdg1) / ( DetRdg2 - DetRdg1 )
            // IFDetectorOffsetCoefficent(dB) = b (dB)  =  DigRdg1 - m * DetRdg1
            // DigRdg = m * DetRdg + b

            FloatS detectorPoint1Reading = (detectorPoint1Voltage - 0.6) / (-0.025);
            if(using_sim)
            {
                detectorPoint1Reading -= 50.0;
            }
            FloatS detectorPoint2Reading = (detectorPoint2Voltage - 0.6) / (-0.025);
            if(using_sim)
            {
                detectorPoint2Reading -= 50.0;
            }
            FloatS IFDetectorGain   = (digitizerPoint2Reading - digitizerPoint1Reading) / (detectorPoint2Reading - detectorPoint1Reading);
            FloatS IFDetectorOffset = digitizerPoint1Reading - IFDetectorGain * detectorPoint1Reading;

            RAVEN_TRACE("detectorPoint1Reading=",  detectorPoint1Reading)
            RAVEN_TRACE("detectorPoint2Reading=",  detectorPoint2Reading)
            RAVEN_TRACE("IFDetectorGain=",  IFDetectorGain)
            RAVEN_TRACE("IFDetectorOffset=",  IFDetectorOffset)

            //----------------------------------------------
            // Datalog cal factors
            //----------------------------------------------
            PinM dlogPort = msrPorts[0];
            IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
            unsigned int dlogTestID = 100 + (unsigned int)dlogPortNum;
            FloatS dlogGainTarget = 0.0, dlogLoLim = -100.0, dlogHiLim = +100.0;
            GetTaskLimits("CFDeltaDetGain_Ratio", dlogGainTarget, dlogLoLim, dlogHiLim, dlogGainTarget, dlogLoLim, dlogHiLim);
            double dlogGainValue =  (double)IFDetectorGain;
            StringS dlogComment = ""; // "Cal Msr IF Calfactor DeltaDetGain Scalar " + dlogPortNum.GetText();
            GetDlogComment(dlogComment, "Cal Msr IF Calfactor DeltaDetGain Scalar", dlogPortNum, ifFilter, dsaCode, converterOption, UnsignedS(digFilter), digOption, msrPoint1LevelsM1D[SITE_1][0]);
            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogGainValue,
                                          dlogGainTarget,
                                          dlogLoLim,
                                          dlogHiLim,
                                          DLOG_SCALE_NONE,
                                          DLOG_UNIT_NONE,
                                          dlogComment,
                                          3, // numDigits
                                          STDF_RATIO_LINEAR);

            dlogTestID = 200 + dlogPortNum;
            FloatS dlogOffsetTarget = 0.0;  dlogLoLim = -100.0, dlogHiLim = +100.0;
            GetTaskLimits("CFDeltaDetOffset_dB", dlogOffsetTarget, dlogLoLim, dlogHiLim, dlogOffsetTarget, dlogLoLim, dlogHiLim);
            double dlogOffsetValue = IFDetectorOffset;
            dlogComment = ""; //"Cal Msr IF Calfactor DeltaDetOffset Scalar " + dlogPortNum.GetText();
            GetDlogComment(dlogComment, "Cal Msr IF Calfactor DeltaDetOffset Scalar", dlogPortNum, ifFilter, dsaCode, converterOption, UnsignedS(digFilter), digOption, msrPoint1LevelsM1D[SITE_1][0]);
            TaskPass &= pDatalogger->DLog(dlogTestID,
                                          dlogPort,
                                          dlogOffsetValue,
                                          dlogOffsetTarget,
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
            if(ExpandedDatalog == true)
            {
                double msrPoint1Level = double(maxMeasLevel - MsrLevel1BelowMax);

                StringS dlogMessage =
                   StringS("                                  Max Msr Input Level  = ") + FloatS(maxMeasLevel).GetText() + StringS(" dBm using path") + IntS(path).GetText() + StringS("\n")
                   + StringS("                                      Msr Below Max1   = ") + MsrLevel1BelowMax.GetText() + StringS("\n")
                   + StringS("                                      Msr Below Max2   = ") + MsrLevel2BelowMax.GetText() + StringS("\n")
                   + StringS("                                      Msr Input Level1 = ") + msrPoint1LevelsM1D[0].GetText() + StringS("\n")
                   + StringS("                                      Msr Input Level2 = ") + msrPoint2LevelsM1D[0].GetText() + StringS("\n")
                   + StringS("                                      AutoLdBrd Atten  = ") + lb_s12MagsM1D[0].GetText() + StringS("\n")
                   + StringS("                                      Src Prog Level1  = ") + srcPoint1LevelsM1D[0].GetText() + StringS("\n")
                   + StringS("                                      Src Prog Level2  = ") + srcPoint2LevelsM1D[0].GetText() + StringS("\n\n")
                   + StringS("                                      Det Rdg Level1   = ") + detectorPoint1Voltage.GetText() + StringS(" V, ") + detectorPoint1Reading.GetText() + StringS(" dBm\n")
                   + StringS("                                      Det Rdg Level2   = ") + detectorPoint2Voltage.GetText() + StringS(" V, ") + detectorPoint2Reading.GetText() + StringS(" dBm\n")
                   + StringS("                                      Dig Rdg Level1   = ") + digitizerPoint1Reading.GetText() + StringS(" dBm\n")
                   + StringS("                                      Dig Rdg Level2   = ") + digitizerPoint2Reading.GetText() + StringS(" dBm\n");
                pDatalogger->DLogTestMessage(0, dlogMessage);
            }

            //----------------------------------------------
            // Save cal factor
            //----------------------------------------------
            if(TaskIsInCalMode == true) 
            {
                RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE) RAVEN_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET;
                double gainOffsetArray[2];
                gainOffsetArray[0] = dlogGainValue;
                gainOffsetArray[1] = dlogOffsetValue;
                pRAVENCalObj->Set( factorTypeS, dlogPortNum, 0, 0, 0, 0, 0, 0, 0, 0.0, gainOffsetArray);
            }

            if(EnablePlotDeltaDet) PlotDetecterVsDigitizer(path, srcPorts, msrPorts);

        } // if( EnableDeltaDet)

        // Set RF Hardware to a know default condition
        // SPR175917 ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    } // for ( RFCalPortFreqList::iterator calListIter...

    // Save a block of cal digitizerGainFactors
    if(TaskIsInCalMode == true)
    {
        if(TimeTrace) cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        double timeStart = TIME.GetTimer();
        pRAVENCalObj->Save(false);
        double timeFinish = TIME.GetTimer();
        if(TimeTrace) cout << "Done: Saving Calfactors to Temp Calfile " << timeFinish - timeStart << "seconds" << endl << endl;
    }

    if(TimeTrace) cout << "Wait: Plotting" << endl;
    double timeStart = TIME.GetTimer();

    // Plot Delta Path Gain
    PlotFloatS2DArray(gDeltaPathPlotArray, gDeltaPathPlotWidth, gDeltaPathPlotLength, gPlotArrayEmptyVal,
                      StringS("CalRAVENIFDeltaPathGain"),                                          // plotFileName,
                      StringS("Cal RAVEN IF DeltaPathGain "),                   // plotTitle,
                      StringS("IF Paths: 3Filters/128DSAs ( X = filterx200 + dsa : zero based )"), // XLabel,
                      StringS("Cal Factor(dB)"),                                             // YLabel,
                      SystemIdentificationString,                                             // Series Description
                      StringS("Mod_"),                                                        // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotDeltaPath);                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    // Plot Delta Digitizer Gain
    PlotFloatS2DArray(gDeltaDigPlotArray, gDeltaDigPlotWidth, gDeltaDigPlotLength, gPlotArrayEmptyVal,
                      StringS("CalIFDeltaDigOptGain"),                              // plotFileName,
                      GetExternalName()+ StringS("Cal: IFDeltaDigOptGain "),        // plotTitle,
                      StringS("IF Digitizers: (Dig-1)*10+(Adc-1)*4+(DigFlt-1)"),    // XLabel,
                      StringS("Cal Factor(dBm)"),                                   // YLabel,
                      SystemIdentificationString,                                   // Series Description
                      StringS("Mod_"),                                              // SeriesPrefix,
                      true, 0, UTL_VOID, EnablePlotDeltaDig);                       // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    double timeFinish = TIME.GetTimer();
    if(TimeTrace) cout << "Done: Plotting " << timeFinish - timeStart << "seconds" << endl << endl;


    // Plot Delta Detector Gain & Offset
    // Not needed

    // restore cal mode
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    RAVEN_TRACE("RAVENCalScalarMeasureIF::DCVTaskExecute", "EXIT")
}


void RAVENCalScalarMeasureIF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::TaskCleanup", "ENTER")

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    if(RavenTrace) cout <<  "pRAVENCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    DSP.DeleteAllWaveforms();

    // Resize arrays to small size
    gDeltaPathPlotArray.Resize(1, 1);
    gDeltaDigPlotArray.Resize(1, 1);
    gDigVsDePlotArray.Resize(1, 1);

    RAVEN_TRACE("RAVENCalScalarMeasureIF::TaskCleanup", "EXIT")
}

void RAVENCalScalarMeasureIF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    RAVEN_TRACE("RAVENCalScalarMeasureIF::UpdateCharParams", "ENTER")

    GetCharParameters();

    RAVEN_TRACE("RAVENCalScalarMeasureIF::UpdateCharParams", "EXIT")
}


void RAVENCalScalarMeasureIF::GetCharParameters()
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetCharParameters", "ENTER")

    if(!GetCharParameter("EnableDeltaPath", EnableDeltaPath)) cout << "Internal Error: Characaterization Parameter EnableDeltaPath not found, defaulting to " << EnableDeltaPath << endl;
    RAVEN_TRACE("EnableDeltaPath = ",  EnableDeltaPath)

    if(!GetCharParameter("EnableDeltaDig", EnableDeltaDig)) cout << "Internal Error: Characaterization Parameter EnableDeltaDig not found, defaulting to " << EnableDeltaDig << endl;
    RAVEN_TRACE("EnableDeltaDig = ",  EnableDeltaDig)

    if(!GetCharParameter("EnableDeltaDet", EnableDeltaDet)) cout << "Internal Error: Characaterization Parameter EnableDeltaDet not found, defaulting to " << EnableDeltaDet << endl;
    RAVEN_TRACE("EnableDeltaDet = ",  EnableDeltaDet)

    if(!GetCharParameter("SelectedModule", SelectedModule)) cout << "Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if(SelectedModule < 0 || SelectedModule > 8) SelectedModule = 0;
    RAVEN_TRACE("SelectedModule = ",  SelectedModule)

    if(!GetCharParameter("EnablePlotDeltaPath", EnablePlotDeltaPath)) cout << "Internal Error: Characaterization Parameter EnablePlotDeltaPath not found, defaulting to " << EnablePlotDeltaPath << endl;
    RAVEN_TRACE("EnablePlotDeltaPath = ",  EnablePlotDeltaPath)

    if(!GetCharParameter("EnablePlotDeltaDig", EnablePlotDeltaDig)) cout << "Internal Error: Characaterization Parameter EnablePlotDeltaDig not found, defaulting to " << EnablePlotDeltaDig << endl;
    RAVEN_TRACE("EnablePlotDeltaDig = ",  EnablePlotDeltaDig)

    if(!GetCharParameter("EnablePlotDeltaDet", EnablePlotDeltaDet)) cout << "Internal Error: Characaterization Parameter EnablePlotDeltaDet not found, defaulting to " << EnablePlotDeltaDet << endl;
    RAVEN_TRACE("EnablePlotDeltaDet = ",  EnablePlotDeltaDet)

    if(!GetCharParameter("SelectedFilter", SelectedFilter)) cout << "Internal Error: Characaterization Parameter SelectedFilter not found, defaulting to " << SelectedFilter << endl;
    if(SelectedFilter < 0 || SelectedFilter > 5) SelectedFilter = 0;
    RAVEN_TRACE("SelectedFilter = ",  SelectedFilter)

    if(!GetCharParameter("SelectedDSA", SelectedDSA)) cout << "Internal Error: Characaterization Parameter SelectedDSA not found, defaulting to " << SelectedDSA << endl;
    if(SelectedDSA < 0 || SelectedDSA > 128) SelectedDSA = 0;
    RAVEN_TRACE("SelectedDSA = ",  SelectedDSA)

    if(!GetCharParameter("MsrLevel1BelowMax", MsrLevel1BelowMax)) cout << "Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    RAVEN_TRACE("MsrLevel1BelowMax = ",  MsrLevel1BelowMax)

    if(!GetCharParameter("MsrLevel2BelowMax", MsrLevel2BelowMax)) cout << "Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    RAVEN_TRACE("MsrLevel2BelowMax = ",  MsrLevel2BelowMax)

    GetCharParameter("NumAvgs", NumAvgs);
    RAVEN_TRACE("NumAvgs",  NumAvgs)


    if(!GetCharParameter("OverrideCalMode", OverrideCalMode)) cout << "Internal Error: Characaterization Parameter OverrideCalMode not found, defaulting to " << OverrideCalMode << endl;
    if(OverrideCalMode < 0 || OverrideCalMode > 2) OverrideCalMode = 0;
    RAVEN_TRACE("OverrideCalMode = ",  OverrideCalMode)
    // Override TaskIsInCalMode
    if(OverrideCalMode == 1)
    {
        TaskIsInCalMode = true;
    }
    else if(OverrideCalMode == 2)
    {
        TaskIsInCalMode = false;
    }

    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetCharParameters", "EXIT")
} // GetCharParameters()


void RAVENCalScalarMeasureIF::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetTaskParameters", "ENTER")

    TaskIsInCalMode = false;    // false=verify mode
    if(!GetTaskParameter("TaskIsInCalMode", TaskIsInCalMode, TaskIsInCalMode)) cout << "Shouldn't get here: Characterization parameter TaskIsInCalMode missing from XML file." << endl;
    RAVEN_TRACE("TaskIsInCalMode = ",  TaskIsInCalMode)

    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetTaskParameters", "EXIT")
}
void RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaPathGain()
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaPathGain", "ENTER")
    RAVEN_TRACE("RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaPathGain", "EXIT")
}


void RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain()
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain", "ENTER")
    RAVEN_TRACE("RAVENCalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain", "EXIT")
}











void RAVENCalScalarMeasureIF::GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                                             const UTL::StringS& description,    // Describe the test
                                             const IntS dlogPortNum,
                                             const RFPortFilterS& ifFilter,
                                             const RFDSAS& dsaCode,
                                             const UnsignedS& converterOption,
                                             const UnsignedS& digFilter,
                                             const UnsignedS& digOption,
                                             const UTL::FloatS& msrlevel         // msrlevel in dBm
                                             )
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetDlogComment", "ENTER")

    UnsignedS digIndex = RFDIAG.DigOptionToDigIndex( (RFPortS)dlogPortNum, digOption);
    if(digOption>0)
    {
    dlogComment  =  description
       + StringS(" flt") + (UnsignedS(ifFilter) ).GetText()
       + StringS(" dsa") + (UnsignedS(dsaCode) + 1).GetText()
       + StringS(" adc") + (UnsignedS(converterOption) + 1).GetText()
       + StringS(" digFlt") + (UnsignedS)(digFilter+1).GetText() 
       + StringS(" digOpt") + UnsignedS(digOption).GetText()
       + StringS(" digIdx") + UnsignedS(digIndex).GetText()
       + StringS(" ") + msrlevel.GetText() + StringS("dBm");    
    }
    else
    {
       dlogComment  =  description
       + StringS(" flt") + (UnsignedS(ifFilter) ).GetText()
       + StringS(" dsa") + (UnsignedS(dsaCode) + 1).GetText()
       + StringS(" det")
       + StringS(" ") + msrlevel.GetText() + StringS("dBm");    
    }


    RAVEN_TRACE("RAVENCalScalarMeasureIF::GetDlogComment", "EXIT")
} // GetDlogComment()

void RAVENCalScalarMeasureIF::PlotDetecterVsDigitizer(RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts)
{
    RAVEN_TRACE("RAVENCalScalarMeasureIF::PlotDetecterVsDigitizer", "ENTER")

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    PinM msrMod = msrPorts[0];
    IntS moduleNum = IntS(GetChanFromPinM(msrMod));
    cout << "Collecting Digitize and Detector data for Module" << moduleNum << endl;

    // Setup source and measure
    UnsignedS digOption = 1;
    UnsignedS ampOption = 2;
    RF.DefineSetup("PlotSetup", srcPorts, RF_SOURCE_CW);
    RFDIAG.DefineSetup("PlotSetup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    RFDIAG.ResolveSetup("PlotSetup");
    if( !RFDIAG.GetSetupResolved() && !using_sim )        //if valid digOption
        throw TaskIncompleteException("CalScaMsrIF Delta Path Gain Invalid Digitizer");

    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatS freqS = IFReferenceRFDiagnosticFrequency; // 1.0e9; // 3.0e9;
    FloatM1D frequenciesM1D(numMsrPorts);
    frequenciesM1D = double(freqS);  // each port is at the same frequency

    FloatS1D detArr(gDigVsDetPlotLength);
    FloatS1D digArr(gDigVsDetPlotLength);
    FloatS1D srcArr(gDigVsDetPlotLength);
    double startSrcLevel = -90.0;
    double endSrcLevel = +10.0;
    double incSrcLevel = (endSrcLevel - startSrcLevel) / gDigVsDetPlotLength;

    if( !using_sim) RF.SetDigitizer(msrPorts, 204.8e6, 204800, 50e6, RF_HIGH_PRECISION, NumAvgs, RF_AVERAGE_UTP, 1, false);
    if( !using_sim) RF.Prepare();
    TIME.Wait(DigitizerDelay);

    // clear the plot arrays
    for( int i = 0; i < gDigVsDetPlotLength; i++ )
    {
        gDigVsDePlotArray[0][i] = gPlotArrayEmptyVal;
        gDigVsDePlotArray[1][i] = gPlotArrayEmptyVal;
        gDigVsDePlotArray[2][i] = gPlotArrayEmptyVal;
        gDigVsDePlotArray[3][i] = gPlotArrayEmptyVal;
    }

    // 0=SrcLevel using path1, 1=digitizerLevel, 2=detectorLevel
    for( int i = 0; i < gDigVsDetPlotLength; i++ )
    {
        double srcLevel = startSrcLevel + i * incSrcLevel;

        FloatM1D srcPoint1LevelsM1D(numMsrPorts, srcLevel);
        if(RavenTrace) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << frequenciesM1D << ");" << endl;
        if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

        FloatM loOffsetFreq = 1.101e6;
        RAVEN_TRACE("RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, srcPoint1LevelsM1D[0], freqS, loOffsetFreq, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);",  "CALL")
        if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, srcPoint1LevelsM1D[0], freqS, loOffsetFreq, RF_FILTER_LOW_PASS, 1.0e6, 7.0e6, RF_IF_PATH_GAIN);
        // DSA will be always set to 0dB
        TIME.Wait(DigitizerDelay);

        // Add Read Delay specified in Setup task, zero otherwise
        DoDebugReadDelay();

        // Trigger Point1 digitizer for each path
        RAVEN_TRACE("RF.StartMeasure(msrPorts);",  "CALL")
        if( !using_sim) RF.StartMeasure(msrPorts);

        // Read Point1 IF digitizers
        FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
        FloatM1D simsM1D(numMsrPorts);
        simsM1D = digPoint1RdgsM1D;
        RAVEN_TRACE("RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);",  "CALL")
        if( !using_sim) 
        {
            RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);
        }
        else
        {
            digPoint1RdgsM1D = simsM1D;
        }
        RAVEN_TRACE("digPoint1RdgsM1D = ",  digPoint1RdgsM1D)

        // check overrangeM1D
        BoolM1D overrangeM1D;
        RAVEN_TRACE("RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);",  "CALL")
        if( !using_sim) RF.ReadDigitizerOverrangeFlag(msrPorts, overrangeM1D, UTL_VOID);
        if( !using_sim && overrangeM1D.AnyEqual(true))
        {
            int overRangeCount = 0;
            for(int i=0; i < overrangeM1D.GetSize(); ++i)
            {              
                if (overrangeM1D[i] == true )
                    ++overRangeCount;
            }
            //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
            cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
        } 

        // measure time domain for expanded datalog
        if( ExpandedDatalog)
        {
            FloatM2D time_domain; 
            if( !using_sim) RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
            cout << "                                      time_domain = " << time_domain << endl;
        }

        // Read Point1 IF detectors
        FloatS detectorPoint1Voltage;
        GetBrickAndModule(msrPorts, brick, module);
        if(RavenTrace) cout << "RFDIAG.ReadPortMonitor( " << brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        if( !using_sim) 
            detectorPoint1Voltage = RFDIAG.ReadPortMonitor(brick, module, RF_PORT_DETECTOR_5, 0.100); // const FloatS& DetectorWait = 50e-3);
        else
            detectorPoint1Voltage = 0.0; // in sim all detector readings are zero
        RAVEN_TRACE("detectorPoint1Voltage = ",  detectorPoint1Voltage)
        FloatS detectorPoint1Reading = (detectorPoint1Voltage - 0.6) / (-0.025);
        RAVEN_TRACE("detectorPoint1Reading = ",  detectorPoint1Reading)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D);
        RAVEN_TRACE("lb_s12MagsM1D = ",  lb_s12MagsM1D)

        gDigVsDePlotArray[0][i] = srcLevel + lb_s12MagsM1D[SITE_1][0];
        gDigVsDePlotArray[1][i] = digPoint1RdgsM1D[SITE_1][0];
        gDigVsDePlotArray[2][i] = 10.0 * detectorPoint1Voltage;
        gDigVsDePlotArray[3][i] = detectorPoint1Reading;


    }
    PlotFloatS2DArray(gDigVsDePlotArray, gDigVsDetPlotWidth, gDigVsDetPlotLength, gPlotArrayEmptyVal,
                      StringS("CalDigVsDetPlot"),                                   // plotFileName,
                      GetExternalName() + StringS(" Module") + moduleNum.GetText() + StringS(": Digitizer Vs Detector, (X=SrcdBm, 1=DigdBm, 2=10*DetV, 3=DetdBm) Module"),    // plotTitle,
                      StringS("Measure Input Level( Source + AutoLB Atten) applied to Port using Path") + ((IntS)path).GetText(),                                                      // XLabel,
                      StringS("Digitizer and Detector Measure Levels"),             // YLabel,
                      SystemIdentificationString,                                   // Series Description
                      StringS(""),                                                  // SeriesPrefix,
                      true, 0);                                                    // ShowGrid, LinesPointsStyle

    RAVEN_TRACE("RAVENCalScalarMeasureIF::PlotDetecterVsDigitizer", "EXIT")
} // PlotDetecterVsDigitizer



// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.Dump(2);
// RFDIAG.SetDebug( RF_DEBUG_OFF );



UDSTASK_CLASS(RAVENCalScalarMeasureIF)


