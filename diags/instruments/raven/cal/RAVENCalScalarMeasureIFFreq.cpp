// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarMeasureIFFreq.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCalScalarMeasureIFFreq.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace RAVEN;  // RAVEN idriver Namespace

static double gPlotArrayEmptyVal = 0.0;
static int gPortsPlotWidth = 11;          // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gPlotLength = 128;             // frequencies per filter
static int gNumFilterPlotArrays = 7;
static int gNumModPlotArrays = 8;         // 4 modules x 2 bricks = 8
static int gAmpDigPlotWidth = 7;         // 0=Xaxis, 1..2=Dig(ConvLS),3..4Dig(ConvHS) 5=LoLimit, 6=HiLimits

static FloatS2D gDigFilter1PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter2PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter3PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter4PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter5PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter6PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDigFilter7PlotArray( 1, 1, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDigFilterPlotArrays(gNumFilterPlotArrays);

static FloatS2D gDetGainFilter1PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter2PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter3PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter4PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter5PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter6PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilter7PlotArray( 1, 1, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDetGainFilterPlotArrays(gNumFilterPlotArrays);

static FloatS2D gDetOffsetFilter1PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter2PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter3PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter4PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter5PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter6PlotArray( 1, 1, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilter7PlotArray( 1, 1, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDetOffsetFilterPlotArrays(gNumFilterPlotArrays);

extern  gFilterCombo gIFFilterArray[NUM_FILTER_COMBOS];

void RAVENCalScalarMeasureIFFreq::InitParams()               // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedModule",          "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter("SelectedFilter",          "0 = All combinations, Num = FilterCombo combination 1=Bypass, 2=180MHz, 3=45MHz", IntS(0));
    AddCharParameter("SelectedDSACode",         "0 = All DSA Codes, Num = DSA Enum 1=0..128=127.", IntS(32));
    AddCharParameter("SelectedConvOption",      "0 = All ConvOptions, Num = ConvOption 1=adc1(HBLS), 2=adc2(HBHS)", IntS(0));
    AddCharParameter("SelectedIFFreqNum",       "0 = All IF Freqs, Num = FreqNum 1..128.", IntS(0));
    AddCharParameter("DebugIFFreq",             "When not 0.0, the single Frequency used to assess repeatability 128 times.", FloatS(0.0));
    AddCharParameter("EnableDigDeltaFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter("EnableDetDeltaFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(false));
    AddCharParameter("EnablePlotDigDeltaFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter("EnablePlotDetDeltaFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter("MsrLevel1BelowMax",       "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0)); //DSL
    AddCharParameter("MsrLevel2BelowMax",       "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(12.0)); //DSL
    AddCharParameter("OverrideCalMode",         "Override Task IFFreq CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0));
    AddCharParameter("NumDigAvgs", "Number of Measurement Averages", IntS(64));



    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::InitParams", "EXIT")
}

void RAVENCalScalarMeasureIFFreq::TaskSetup()                // Hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::TaskSetup", "ENTER")

    // Set Plot arrays to required size
    gDigFilter1PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter2PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter3PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter4PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter5PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter6PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDigFilter7PlotArray.Resize(gPortsPlotWidth, gPlotLength);

    gDetGainFilter1PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter2PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter3PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter4PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter5PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter6PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetGainFilter7PlotArray.Resize(gPortsPlotWidth, gPlotLength);

    gDetOffsetFilter1PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter2PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter3PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter4PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter5PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter6PlotArray.Resize(gPortsPlotWidth, gPlotLength);
    gDetOffsetFilter7PlotArray.Resize(gPortsPlotWidth, gPlotLength);

    gArrayOfDigFilterPlotArrays[0] = gDigFilter1PlotArray;
    gArrayOfDigFilterPlotArrays[1] = gDigFilter2PlotArray;
    gArrayOfDigFilterPlotArrays[2] = gDigFilter3PlotArray;
    gArrayOfDigFilterPlotArrays[3] = gDigFilter4PlotArray;
    gArrayOfDigFilterPlotArrays[4] = gDigFilter5PlotArray;
    gArrayOfDigFilterPlotArrays[5] = gDigFilter6PlotArray;
    gArrayOfDigFilterPlotArrays[6] = gDigFilter7PlotArray;

    gArrayOfDetGainFilterPlotArrays[0] = gDetGainFilter1PlotArray;
    gArrayOfDetGainFilterPlotArrays[1] = gDetGainFilter2PlotArray;
    gArrayOfDetGainFilterPlotArrays[2] = gDetGainFilter3PlotArray;
    gArrayOfDetGainFilterPlotArrays[3] = gDetGainFilter4PlotArray;
    gArrayOfDetGainFilterPlotArrays[4] = gDetGainFilter5PlotArray;
    gArrayOfDetGainFilterPlotArrays[5] = gDetGainFilter6PlotArray;
    gArrayOfDetGainFilterPlotArrays[6] = gDetGainFilter7PlotArray;

    gArrayOfDetOffsetFilterPlotArrays[0] = gDetOffsetFilter1PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[1] = gDetOffsetFilter2PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[2] = gDetOffsetFilter3PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[3] = gDetOffsetFilter4PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[4] = gDetOffsetFilter5PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[5] = gDetOffsetFilter6PlotArray;
    gArrayOfDetOffsetFilterPlotArrays[6] = gDetOffsetFilter7PlotArray;

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::TaskSetup", "EXIT")
}

void RAVENCalScalarMeasureIFFreq::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::DCVTaskExecute", "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // clear plot arrays before each Execution
    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDigFilterPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDetGainFilterPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDetOffsetFilterPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    // task start time
    StartTaskTimeTrace();

    // local variables
    // double nomLOOffsetFreqs[NUM_FILTER_COMBOS] = {1.101e6, 1.101e6,  299.993e6, 149.993e6, 299.993e6, 299.993e6 }; // Needs to agree with size of gIFFilterArray[NUM_FILTER_COMBOS] in RAVENBase.cpp
    double dlogValue = 0.0;
    const int numIfFreqs = gPlotLength; // 128

    // Set All RF Hardware to a know default condition
    if( !using_sim) RF.Initialize();
    TIME.Wait(InitializeDelay);
    // SPR175917 if( !using_sim) ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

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
    if(numPinSets < 1) throw TaskIncompleteException("CalScaMsrIFFreq Cal Port List Has No Ports");

    // Open the AutoCalLoadBoard for use if it is not open
    RAVEN_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
    if(AutoCalLbStatus != RF_AUTOCAL_OK)
    {
        RAVEN_TRACE("OpenAutoCalLoadBoard", "")
        if( !using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if(RavenTrace)	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( (AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim ) throw TaskIncompleteException("CalScaMsrIFFreq Auto Cal Loadboard Not Open");

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;

    pDatalogger->DLogTestTitle("RAVENCalScalarMeasure_IF_DeltaFreq"); // TOO: move to method

    //----------
    // Port Loop
    //----------
    
    // Loop through list of ports (there is one per port module and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;;
        RAVEN_TRACE("msrPorts=",  msrPorts)
        RAVEN_TRACE("srcPorts=",  srcPorts)

        UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        if(numMsrPorts != 1) throw TaskIncompleteException("CalScaMsrIFFreq numMsrPorts must be 1");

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
        IntS digOption = 1;
        if( !using_sim)RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
        if( !using_sim)RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
        if( !using_sim)RFDIAG.ResolveSetup("Setup");

        if( !using_sim && !RFDIAG.GetSetupResolved())       
            throw TaskIncompleteException("CalScaMsrIFFreq Delta Path Gain Invalid Digitizer");
        //PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        //RAVEN_TRACE("digPins=",  digPins)

        // Define looping index variables
        RF_RCV_PATH      path = RF_RCV_PATH_3;
        RF_PORT_FILTER   filter = RF_PORT_FILTER_LP_45MHZ;
        //IF_DIG_FILTER     digfilter = IF_DIG_FLT_1;
        IF_DIG_FILTER digfilter = IF_DIG_BYPASS;
        IF_DIG_CONV digconverter = IF_DIG_CONV_1;
        double loOffsetFreq = gIFFilterArray[0].loOffsetFreq;

        StringS comboNameS = "";
        RF_DSA           dsaCode = RF_DSA_0_00_dB;
        FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);
        IntS             comboIndex = 0;
        FloatS referenceIFDetectorGain = 0.0;
        FloatS referenceIFDetectorOffset = 0.0;

        // create a reference reading array [filter,convIndex,digFilter]
        double refArray[4][3][3];  // each dimension is 1 larger because options are 1 based
        for( int fil = 0; fil < 4; fil++ ) 
        {
            for( int cop = 0; cop < 3; cop++ ) 
            {
                for( int aop = 0; aop < 3; aop++ ) 
                    refArray[fil][cop][aop] = 0.0;
            }
        }

        // Set RF Hardware to a know default condition
        if( !using_sim) RF.Initialize(RF_INITIALIZE_PARTIAL);

        // Connect source to measure through the loadboard
        RAVEN_TRACE("RF.ConnectAutoCalLoadBoard( srcPorts,msrPorts, RF_AUTOCAL_THRU_10DB);", "")
        if( !using_sim) RF.ConnectAutoCalLoadBoard(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);

        pDatalogger->DLogTestMessage(0, ""); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9;
        FloatM1D frequenciesM1D(numMsrPorts);
        frequenciesM1D = double(freqS);  // each port is at the same frequency
        RAVEN_TRACE("frequenciesM1D",  frequenciesM1D)

        // Determine Max Measure Input Level for the Path
        //double maxMeasLevel = RFDIAG.GetMeasureMaxLevel(path, freqS);
        double maxMeasLevel = GetMeasureMaxLevel(path, freqS); // TODO: use drive call when ready
        RAVEN_TRACE("maxMeasLevel",  maxMeasLevel)
        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
        double max10dBThru = 12.0;
        double maxMsrLevelFromSource = maxSourceLevel - max10dBThru;
        RAVEN_TRACE("maxMsrLevelFromSource",  maxMsrLevelFromSource)

        // Determine Point1 measure levels
        FloatM1D msrPoint1LevelsM1D(numMsrPorts);
        double msrPoint1Level = double(maxMeasLevel - MsrLevel1BelowMax);
        if(msrPoint1Level > (maxMsrLevelFromSource)) msrPoint1Level = maxMsrLevelFromSource;
        msrPoint1LevelsM1D = msrPoint1Level;
        RAVEN_TRACE("msrPoint1LevelsM1D",  msrPoint1LevelsM1D)

        // Determine Point2 measure levels
        FloatM1D msrPoint2LevelsM1D(numMsrPorts);
        double msrPoint2Level = double(maxMeasLevel - MsrLevel2BelowMax);
        if(msrPoint2Level > (maxMsrLevelFromSource)) msrPoint2Level = maxMsrLevelFromSource;
        msrPoint2LevelsM1D = msrPoint2Level;
        RAVEN_TRACE("msrPoint2LevelsM1D",  msrPoint2LevelsM1D)

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag(srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D);
        RAVEN_TRACE("lb_s12MagsM1D",  lb_s12MagsM1D)

        // Determine Point1 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint1LevelsM1D = msrPoint1LevelsM1D - (-10.0); //lb_s12MagsM1D;
        RAVEN_TRACE("srcPoint1LevelsM1D",  srcPoint1LevelsM1D)

        // Determine Point2 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint2LevelsM1D = msrPoint2LevelsM1D - lb_s12MagsM1D;
        RAVEN_TRACE("srcPoint2LevelsM1D = ",  srcPoint2LevelsM1D)

        // Set sources
        if(RavenTrace)	cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
        if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

        ////////////////////////////
        // CW IF DELTA FREQ GAIN CAL
        ////////////////////////////

        //-----------
        // Combo Loop
        //-----------

        // Loop through IF FilterCombo combinations:
        // filter settings:   RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM
        for( comboIndex = 0; comboIndex < NUM_CALIBRATED_FILTER_COMBOS; ++comboIndex )
        {
            // Determine the IF filter and Dig filters used for this combination
            filter   = gIFFilterArray[comboIndex].filter;
            digfilter = gIFFilterArray[comboIndex].digfilter;
            comboNameS = gIFFilterArray[comboIndex].comboName;
            digconverter = gIFFilterArray[comboIndex].digconverter;
            loOffsetFreq = gIFFilterArray[comboIndex].loOffsetFreq;

            // Determine the digitizer filter settings
            DSPFilterTypeS digFilterType = DSP_FILTER_BYPASS;
            FloatS digFilterFreq = 800.0e6;
            if(IsDIGHB)
            {
                if(digfilter == IF_DIG_FLT_1)
                {
                    digFilterType = DSP_FILTER_BANDPASS;
                    digFilterFreq = 150.0e6;
                }
                else if(digfilter == IF_DIG_FLT_2)
                {
                    digFilterType = DSP_FILTER_BANDPASS;
                    digFilterFreq = 300.0e6;
                }
                else // IF_DIG_BYPASS
                {
                    digFilterType = DSP_FILTER_BYPASS;
                    digFilterFreq = 800.0e6;
                }
            }
            else
            {
                // DIGHSB doesn't use digFilterType or digFilterFreq
            }

            // Skip FilterCombos for Non-DIGHB digitizers with the digfilter set to other than BYPASS.
            if(!IsDIGHB && (digfilter != IF_DIG_BYPASS))
            {
                if(RavenTrace) cout << "Skipping FilterCombo " << IntS((int)comboIndex) << " for Non-DIGHB Digitizer " << endl;
                continue;
            }

            // Skip FilterCombo combination if not selected or the Bypass filter combo that corresponds to the selected Bandpass filter combo
            // Also since comboIndex0 makes the reference measurement always do comboIndex0
            bool isSelectedFilterCombo = ((SelectedFilter == IntS((int)comboIndex) + 1) || (SelectedFilter == 11 && comboIndex == 9));
            if( (SelectedFilter!=0 && !isSelectedFilterCombo) && ((int)comboIndex!=0)    )
            {
                cout << "Skipping Non-Selected FilterCombo " << IntS((int)comboIndex) << endl;
                continue;
            }

            if(RavenTrace) cout << "---------------------------------------------comboIndex = " << comboIndex << "---------------------------" << endl;

            // Determine the frequencies for this FilterCombo combination
            double minFreq = gIFFilterArray[comboIndex].minFreq;
            double cutoffFreq = gIFFilterArray[comboIndex].cutoffFreq;
            double incFreq = gIFFilterArray[comboIndex].incFreq;

            double ifFreqs[numIfFreqs + 1];
                       

            RAVEN_TRACE("cutoffFreq ", cutoffFreq)
            RAVEN_TRACE("minFreq    ",  minFreq)
            RAVEN_TRACE("incFreq    ", incFreq)
            RAVEN_TRACE("numIfFreqs ", numIfFreqs)
            RAVEN_TRACE("DebugIFFreq", DebugIFFreq)
            RAVEN_TRACE("loOffsetFreq", loOffsetFreq);
            //RAVEN_TRACE("nomLOOffsetFreqs[comboIndex]", nomLOOffsetFreqs[comboIndex])

            //FillCalIFFreqArray(ifFreqs, numIfFreqs, nomLOOffsetFreqs[comboIndex], incFreq, comboIndex, DebugIFFreq, cutoffFreq, minFreq);
            FillCalIFFreqArray(ifFreqs, numIfFreqs, loOffsetFreq, incFreq, comboIndex, DebugIFFreq, cutoffFreq, minFreq);
            RAVEN_TRACE("numIfFreqs", numIfFreqs)

            // Set DSA to RF_DSA_0_00_dB or selected value up to RF_DSA_31_75_dB
            bool isSelectedDSACode = (SelectedDSACode != 0);
            if(isSelectedDSACode) dsaCode = (RF_DSA)((int)SelectedDSACode - 1);
            else dsaCode = RF_DSA_0_00_dB;
            double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
            if(RavenTrace) cout << "\tdsaAtten=" << dsaAtten << ",  dsaCode=" << dsaCode << endl;

            //-------------------------
            // DELTA DIGITIZER GAIN CAL
            //-------------------------
            
            RAVEN_TRACE("EnableDigDeltaFreq", EnableDigDeltaFreq)
            if(EnableDigDeltaFreq)
            {
                RAVEN_TRACE("DELTA DIGITIZER GAIN CAL", "DOING")

                //---------------
                // digOption Loop
                //---------------

                digOption = 1;
                // loop through Digitizer Options
                //for( digOption = 1; digOption <= 8; ++digOption ) 
                {
                    RAVEN_TRACE("digOption", digOption)

                    // Setup source and measure for this digOption
                    if( !using_sim)RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                    if( !using_sim)RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);

                    RAVEN_TRACE("RFDIAG.ResolveSetup(\"Setup\");", "CALL")
                    if( !using_sim)RFDIAG.ResolveSetup("Setup");

                    // Skip digOptions that are not valid
                    if( !using_sim &&!RFDIAG.GetSetupResolved())
                    {
                        if(ExpandedDatalog) cout << "Digitizer Option " << digOption << " Cal: Not Applicable" << endl;
                        break; // continue;
                    }
                    //digPins =  RFDIAG.GetDIGPins(msrPorts);
                    //RAVEN_TRACE("digPins",  digPins)
                    RAVEN_TRACE("digOption",  digOption)

                    // Set sources
                    RAVEN_TRACE("srcPorts",  srcPorts)
                    RAVEN_TRACE("srcPoint1LevelsM1D",  srcPoint1LevelsM1D)
                    RAVEN_TRACE("frequenciesM1D",  frequenciesM1D)
                    RAVEN_TRACE("RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);",  "CALL")
                    if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

                    //---------------
                    // Converter Loop
                    //---------------
                    SelectedConvOption = IntS(digconverter); // TODO Refactor Later

                    // loop through the Converters Options
                    for( UnsignedS convIndex = 0; convIndex < (EnableHBHS ? 2 : 1); ++convIndex )
                    {
                        RAVEN_TRACE("convIndex",  convIndex)

                        // Skip converterOptions if not selected
                        bool isSelectedConvOption = (SelectedConvOption == IntS((int)convIndex + 1));
                        if(SelectedConvOption != 0 && !isSelectedConvOption)
                        {
                            //cout << "Skipping ConvOption " << convIndex << ", adc=" << convIndex + 1 << endl;
                            continue;
                        }

                            //---------------
                            // Frequency Loop
                            //---------------

                            // Loop through the IF frequencies
                            bool setDigitizerWasCalled = false; // has to be called the first time through the loop
                            for( int fIndex = 0; fIndex <= numIfFreqs; fIndex++ )
                            {
                                // Skip Non-Selected Frequencies
                                bool isSelectedFreq = (SelectedIFFreqNum == IntS((int)fIndex));
                                if(SelectedIFFreqNum != 0 && !isSelectedFreq)
                                {
                                    cout << "Skipping Non-Selected FreqNum " << IntS(fIndex + 1) << endl;
                                    continue;
                                }
                                RAVEN_TRACE("fIndex",  fIndex) 

                                // Determine the LO Offset Frequency (fIndex==0 is the reference)
                                double loOffsetFreq = ifFreqs[fIndex];
                                RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)

                                //-------------- Measure to determine calfactors -----------------
                                RFFilterTypeS filterType = RF_FILTER_NONE;
                                double filterFreq = 0.0;
                                switch( filter )
                                {
                                case RF_PORT_FILTER_BYPASS:
                                    filterType = RF_FILTER_LOW_PASS;
                                    filterFreq = 800.0e6;
                                    break;
                                case RF_PORT_FILTER_HP_180MHZ:
                                    filterType = RF_FILTER_HIGH_PASS;
                                    filterFreq = 180.0e6;
                                    break;
                                case RF_PORT_FILTER_LP_45MHZ:
                                    filterType = RF_FILTER_LOW_PASS;
                                    filterFreq = 45.0e6;
                                    break;
                                default:
                                    filterType = RF_FILTER_LOW_PASS;
                                    filterFreq = 45.0e6;
                                    break;
                                }

                                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);

                                ///////////////
                                // SetDigitizer
                                ///////////////

                                if(setDigitizerWasCalled == false)
                                {
                                    // Set the Digitizer Sampling plan
                                    RAVEN_TRACE("\tfIndex",  fIndex)
                                    RAVEN_TRACE("\tincFreq",  incFreq)
                                       double sampleRate;
                                    int numSamples;
                                    if(convIndex == 0)
                                    {
                                        RAVEN_TRACE("\tDIGHBLS Sampling plan", "") // 16KHz
                                        sampleRate = 204.8e6;
                                        numSamples = 204800;
                                    }
                                    else
                                    {
                                        RAVEN_TRACE("\tDIGHBHS Sampling plan", "") // 16KHz
                                        sampleRate = 393.216e6; //245.76e6;
                                        numSamples = 393216; //15360;
                                    }
                                    if(ExpandedDatalog) 
                                    {
                                        cout << "LO Offset Freq = " << loOffsetFreq << endl;
                                        cout << "Sampling Freq  = " << sampleRate << endl;
                                        cout << "Sample         = " << numSamples << endl;
                                        cout << "LO Num Cycles  = " << loOffsetFreq * numSamples / sampleRate << endl;
                                        cout << "NumDigAvgs        = " << NumDigAvgs << endl;
                                    }

                                    if(RavenTrace) cout << "RF.SetDigitizer( " << msrPorts << ", " << sampleRate << ", " << numSamples << ", " << digFilterType << ", " << digFilterFreq << ", RF_HIGH_PRECISION, " << NumDigAvgs << ", RF_AVERAGE_UTP, 1, false);" << endl;
                                    if( !using_sim) RF.SetDigitizer(msrPorts, sampleRate, numSamples, digFilterType, digFilterFreq, RF_HIGH_PRECISION, NumDigAvgs, RF_AVERAGE_UTP, 1, false);
                                    setDigitizerWasCalled = true;
                                    if( !using_sim) RF.Prepare();
                                    TIME.Wait(DigitizerDelay);
                                }

                                /////////////////
                                // SetMeasureUser
                                /////////////////

                                // Set up Point1 levels and frequency - digitizer
                                FloatM freqM = freqS;
                                if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, filterType, filterFreq, UTL_VOID, RF_IF_PATH_GAIN );

                                // DSA will be always set to 0dB
                                GetBrickAndModule(msrPorts[0], brick, module);
                                if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, filter);




                                TIME.Wait((fIndex == 0) ? SourceDelay : FrequencyDelay);

                                if(RFDumpTrace)
                                {
                                    int numBricks = RFDIAG.GetNumBricks();
                                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                                    for( UnsignedS brickNum = 1, ravenBrick = 3 - numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
                                    cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
                                }

                                //////////////////////
                                // Wait & StartMeasure
                                //////////////////////

                                // Add Read Delay specified in Setup task, zero otherwise
                                DoDebugReadDelay();

                                // Trigger Point1 digitizer for each path
                                if( !using_sim) RF.StartMeasure(msrPorts);

                                /////////////
                                // ReadPower
                                /////////////

                                // Read Point1 IF digitizers
                                FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                                FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID;
                                simsM1D = msrPoint1LevelsM1D;
                                if( !using_sim) 
                                {
                                    RF.ReadPower(msrPorts, digPoint1RdgsM1D, simsM1D);
                                }
                                else
                                {
                                    digPoint1RdgsM1D = simsM1D;
                                }
                                RAVEN_TRACE("\tdigPoint1RdgsM1D = ",  digPoint1RdgsM1D)

                                // check overrangeM1D
                                BoolM1D overrangeM1D;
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
                                    RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);
                                    cout << "                                      time_domain = " << time_domain << endl;
                                }                                  

                                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

                                StringS condStr = "";
                                GetDlogComment(condStr, "", comboIndex, comboNameS, dsaCode, digOption,  convIndex, fIndex, ifFreqs[fIndex]);
                                ReadTimeAndFreqDomainAndPlot(ExpandedDatalog &&  EnablePlotDigDeltaFreq && isSelectedModule && isSelectedFilterCombo
                                                             && isSelectedDSACode && isSelectedFreq,
                                                             msrPorts, condStr);

                                ////////////////////////////
                                // Calculate Delta Freq Gain
                                ////////////////////////////

                                // Remember reference power readings  
                                if(fIndex == 0 )
                                {
                                    double tmpdouble = digPoint1RdgsM1D[SITE_1][0];
                                    refArray[filter][convIndex][digfilter] =  tmpdouble;
                                }

                                // Get the reference reading for this combination of IF options ( RF_PORT_FILTER_LP_45MHZ, converterOption0 and AmpOption2 )
                                // For Raven the reference is the frequency index 0
                                refPoint1RdgsM1D = refArray[filter][convIndex][digfilter];

                                // Calculate cal factor
                                FloatM1D deltaFreqGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;

                                //////////
                                // DataLog
                                //////////

                                // Datalog the cal factor
                                PinM dlogPort = msrPorts[0];
                                int dlogPortNum = GetChanFromPinM(dlogPort);
                                if(dlogPortNum < 1 || dlogPortNum > 8) dlogPortNum = 0;
                                unsigned int dlogTestID = GetDlogTestID(0, 0, (unsigned int)comboIndex, digOption, convIndex, 0, 0, 0, (unsigned int)fIndex);
                                FloatS dlogTarget = 0.0, dlogLoLim = -100.0, dlogHiLim = +100.0;
                                FloatS dlogCond = (double)fIndex;  // frequency index = 1 to 100
                                GetPWLTaskLimits("CFDigDeltaFreq_dB", dlogCond, dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim);
                                if( comboIndex==3)
                                {
                                    dlogLoLim -= 15.0;
                                }
                                dlogValue = (double)deltaFreqGainCalValM1D[SITE_1][0];
                                StringS dlogComment = "";
                                GetDlogComment(dlogComment, "CalIFFreq DigDeltaCalFactor ", comboIndex, comboNameS, dsaCode, digOption, convIndex, fIndex, ifFreqs[fIndex]);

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

                                    StringS dlogMessage = StringS("                                      Ref Level  = ") + refPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n")
                                                        + StringS("                                      Meas Level = ") + digPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n");
                                    pDatalogger->DLogTestMessage(0, dlogMessage);
                                }

                                /////////////
                                // Plot Data
                                /////////////

                                // Collect the plot data for each filter combo 
                                if(fIndex > 0) // don't plot the reference frequency
                                {
                                    bool plotThisDigOption  = (digOption == 1);
                                    bool plotThisConvOption = (SelectedConvOption != 0) ? (convIndex == (SelectedConvOption - 1)) : (convIndex == 0);
                                    int xIndex = fIndex - 1;
                                    int moduleIndex = moduleNum - 1;
                                    if(plotThisDigOption && plotThisConvOption)
                                    {
                                        RAVEN_TRACE("comboIndex",  comboIndex)
                                        RAVEN_TRACE("moduleNum",  moduleNum)
                                        RAVEN_TRACE("xIndex",  xIndex)
                                        RAVEN_TRACE("gPortsPlotWidth-1",  gPortsPlotWidth-1)
                                        RAVEN_TRACE("gPortsPlotWidth-2",  gPortsPlotWidth-2)
                                        if(DebugIFFreq == 0.0) 
                                            gArrayOfDigFilterPlotArrays[comboIndex][0][xIndex] = ifFreqs[fIndex];    // x-axis IF Frequency
                                        else 
                                            gArrayOfDigFilterPlotArrays[comboIndex][0][xIndex] = fIndex;             // x-axis IF Frequency

                                        gArrayOfDigFilterPlotArrays[comboIndex][moduleNum][xIndex] = dlogValue;          // y-axis Cal factor
                                        gArrayOfDigFilterPlotArrays[comboIndex][gPortsPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                                        gArrayOfDigFilterPlotArrays[comboIndex][gPortsPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                                    } // if(
                                }

                                //////////////////
                                // Save Calfactors
                                //////////////////

                                // Save cal factors
                                if(TaskIsInCalMode == true)
                                {
                                        UnsignedS digIndex = RFDIAG.DigOptionToDigIndex( (RFPortS)dlogPortNum, digOption);
                                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN;
                                        RAVEN_TRACE("pRAVENCalObj->Set( RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, dlogPortNum, filter,digIndex,convIndex+1,0,0,0,0,freq, &dlogValue);", "CALL")
                                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, filter,digIndex,digfilter+1, convIndex+1,0,0,0,ifFreqs[fIndex], &dlogValue);
                                }

                            } // for fIndex

                            // Separate frequencies in dataviewer
                            pDatalogger->DLogTestMessage(0, "");

                            // Check for reset until generic datalogger or system throws an exception
                            if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();

                    } // for convertOptions

                } // for digOption

            } //if(EnableDigDeltaFreq)

            /////////////////////////////////////
            // DELTA DETECTOR GAIN and OFFSET CAL
            /////////////////////////////////////

            if(EnableDetDeltaFreq && digfilter == IF_DIG_BYPASS)
            {
                RAVEN_TRACE("DELTA DETECTOR GAIN and OFFSET CAL", "DOING")

                //----------------------------------------------
                // Setup the reference path and Point1 level
                //----------------------------------------------

                // Setup source and measure
                digOption = 0;

                if( !using_sim)RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                if( !using_sim)RF.DefineSetup("Setup", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
                RAVEN_TRACE("RF.ResolveSetup(\"Setup\");",  "CALL")
                if( !using_sim)RF.ResolveSetup("Setup");

                // Make sure digOptions is valid and skip if for some reason it is not
                if( !using_sim && !RFDIAG.GetSetupResolved()) 
                {
                    throw TaskIncompleteException("CalScaMsrIFFreq Delta Detector: DefineSetup");
                }
                //digPins =  RFDIAG.GetDIGPins(msrPorts);
                //RAVEN_TRACE("digPins",  digPins)
                RAVEN_TRACE("digOption",  digOption)

                // Set up Point1 levels and frequency
                RAVEN_TRACE("srcPorts",  srcPorts)
                RAVEN_TRACE("srcPoint1LevelsM1D",  srcPoint1LevelsM1D)
                RAVEN_TRACE("frequenciesM1D",  frequenciesM1D)
                RAVEN_TRACE("RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);",  "CALL")
                if( !using_sim) RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

                /////////////////
                // Frequency Loop
                /////////////////
                
                // Loop through the IF frequencies
                for( int fIndex = 0; fIndex <= numIfFreqs; fIndex++ )
                {
                    // Skip fIndex0 for non-reference paths
                    if( fIndex==0 && comboIndex!=0)
                    {
                        RAVEN_TRACE("Skipping Non-Reference Path Reference Frequency Index",  fIndex)
                        continue;
                    }

                    // Skip Non-Selected Frequencies
                    bool isSelectedFreq = (SelectedIFFreqNum == IntS((int)fIndex));
                    if(SelectedIFFreqNum != 0 && !isSelectedFreq)
                    {
                        cout << "Skipping FreqNum " << IntS((int)fIndex + 1) << endl;
                        continue;
                    }
                    RAVEN_TRACE("fIndex",  fIndex)

                    // Determine the LO Offset Frequency (fIndex==0 is the reference)
                    double loOffsetFreq = ifFreqs[fIndex];
                    RAVEN_TRACE("loOffsetFreq",  loOffsetFreq)

                    RFFilterTypeS filterType = RF_FILTER_NONE;
                    double filterFreq = 0.0;
                    switch( filter )
                    {
                    case RF_PORT_FILTER_BYPASS:
                        filterType = RF_FILTER_LOW_PASS;
                        filterFreq = 800.0e6;
                        break;
                    case RF_PORT_FILTER_HP_180MHZ:
                         filterType = RF_FILTER_HIGH_PASS;
                         filterFreq = 180.0e6;
                         break;
                    case RF_PORT_FILTER_LP_45MHZ:
                        filterType = RF_FILTER_LOW_PASS;
                        filterFreq = 45.0e6;
                        break;
                    default:
                        filterType = RF_FILTER_LOW_PASS;
                        filterFreq = 45.0e6;
                        break;
                    }
                    RAVEN_TRACE("filterType",  filterType)
                    RAVEN_TRACE("filterFreq",  filterFreq)

                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);

                    if(RavenTrace) cout << "RFDIAG.SetMeasureUser( " << msrPorts << ", " << path << ", " <<  RF_SCALAR << ", " << msrPoint1LevelsM1D[0] << ", " << freqS << ", " << loOffsetFreq << ", " << filterType << ", " << filterFreq << ", " << "UTL_VOID, RF_IF_PATH_GAIN );" << endl;
                    if( !using_sim) RFDIAG.SetMeasureUser(msrPorts, path,  RF_SCALAR, msrPoint1LevelsM1D[0], freqS, loOffsetFreq, filterType, filterFreq, UTL_VOID, RF_IF_PATH_GAIN );

                    // DSA will be always set to 0dB
                    GetBrickAndModule(msrPorts[0], brick, module);
                    if( !using_sim) RFDIAG.SetPortRcvIF(brick, module, UTL_VOID, dsaAtten, filter);

                    //Determine Max Measure Input Level for the Path
                    // double maxDetLevel = RFDIAG.GetMeasureMaxLevel(path, freqS);
                    double maxDetLevel = GetMeasureMaxLevel(path, freqS); // TODO: Use driver call when ready
                    RAVEN_TRACE("maxDetLevel = ",  maxDetLevel)

                    if( RFDumpTrace)
                    {
                        int numBricks = RFDIAG.GetNumBricks();
                        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
                        for( UnsignedS brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick ) RFDIAG.Dump(ravenBrick);
                        cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
                    }

                    //////////////////////////////////////
                    // Measue Point1 Levels with Detectors
                    //////////////////////////////////////

                    TIME.Wait((fIndex < 2) ? SourceDelay : FrequencyDelay);

                    // Add Read Delay specified in Setup task, zero otherwise
                    DoDebugReadDelay();

                    /////////////////
                    // StartMeasure
                    /////////////////

                    RAVEN_TRACE("RF.StartMeasure(msrPorts);",  "CALL")
                    if( !using_sim) RF.StartMeasure(msrPorts);
                    FloatM1D detectorPoint1Reading(numMsrPorts, 0.0);
                    FloatM1D sims1M1D(numMsrPorts, (double)MsrLevel1BelowMax);

                    ////////////
                    // ReadPower
                    ////////////

                    // average detector readings
                    FloatS detPower = 0.0;
                    int  detAvgNum = 4;
                    for( int a = 0; a < detAvgNum; a++ )
                    {
                        RAVEN_TRACE("RF.ReadPower(msrPorts, detectorPoint1Reading, sims1M1D);",  "CALL")
                        if( !using_sim) 
                        {
                            RAVEN_TRACE("RF.StartMeasure(msrPorts);",  "CALL")
                            RF.StartMeasure(msrPorts);
                            RF.ReadPower(msrPorts, detectorPoint1Reading, sims1M1D);
                        }
                        else
                        {
                            detectorPoint1Reading = sims1M1D;
                        }
                        if(RavenTrace) cout << "\tdetPwr[" << a << "]=" << detectorPoint1Reading[SITE_1][0] << endl;
                        detPower += detectorPoint1Reading[SITE_1][0];
                    }
                    detPower /= (double)detAvgNum;
                    RAVEN_TRACE("detPower",  detPower)

                    ///////////////////////////////////
                    // Calculate Delta Freq Gain&Offset
                    ///////////////////////////////////

                    FloatS IFDetectorGain   = 1; // dummy value since the absolute will fall out of the difference measurement
                    FloatS IFDetectorOffset = detPower;
      
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

                    // Remember reference readings
                    if(fIndex == 0)
                    {
                        referenceIFDetectorGain = IFDetectorGain;
                        referenceIFDetectorOffset = IFDetectorOffset;
                        RAVEN_TRACE("referenceIFDetectorGain",  referenceIFDetectorGain)
                        RAVEN_TRACE("referenceIFDetectorOffset",  referenceIFDetectorOffset)
                    }

                    // Calculate the delta detector factors
                    FloatS deltaIFDetectorGain   = referenceIFDetectorGain / IFDetectorGain;
                    FloatS deltaIFDetectorOffset =   IFDetectorOffset - referenceIFDetectorOffset;
                    RAVEN_TRACE("deltaIFDetectorGain",  deltaIFDetectorGain)
                    RAVEN_TRACE("deltaIFDetectorOffset",  deltaIFDetectorOffset)

                    //////////
                    // Datalog 
                    //////////

                    PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM(dlogPort); if(dlogPortNum < 1 || dlogPortNum > 32) dlogPortNum = 0;
                    FloatS dlogCond = (double)fIndex;  // frequency index = 1 to 100
                    FloatS dlogGainTarget = 0.0, dlogLoLim = -10.0, dlogHiLim = +10.0;
                    StringS dlogComment = "";
                    double dlogGainValue = deltaIFDetectorGain;

                    unsigned int  dlogTestID = GetDlogTestID(0, 2, (unsigned int)comboIndex, digOption, 0,  0, 0, 0, (unsigned int)fIndex);
                    FloatS dlogOffsetTarget = 0.0;  dlogLoLim = -100.0, dlogHiLim = +100.0;
                    GetPWLTaskLimits("CFDetOffsetDeltaFreq_dB", dlogCond, dlogOffsetTarget, dlogLoLim, dlogHiLim, dlogOffsetTarget, dlogLoLim, dlogHiLim);
                    double dlogOffsetValue = deltaIFDetectorOffset;
                    UnsignedS convIndex = 0;
                    GetDlogComment(dlogComment, "CalIFFreq DetDeltaCalFactor ", comboIndex, comboNameS, dsaCode, digOption, convIndex, fIndex, ifFreqs[fIndex]);

                    bool thisPass = false;
                    TaskPass &= thisPass = pDatalogger->DLog(dlogTestID,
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
                    if(ExpandedDatalog==true || thisPass==false)
                    {
                        StringS dlogMessage =  StringS("                                      Det Level1 = ") + detectorPoint1Reading.GetText() + StringS(" dBm\n")
                                             + StringS("                                      Det Max    = ") + FloatS(maxDetLevel).GetText() + StringS(" dBm\n")
                                             + StringS("                                      Det Offset = ") + IFDetectorOffset.GetText() + StringS(" dBm\n")
                                             + StringS("                                      Ref Offset = ") + referenceIFDetectorOffset.GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }

                    ////////////
                    // Plot Data
                    ////////////

                    // Collect the plot data
                    if(fIndex > 0) // don't plot the reference frequency
                    {
                        int xIndex = fIndex - 1;
                        if(GetBrickAndModule(msrPorts, brick, module))
                        {
                            // plot CF vs Freq for each Module. One per FilterCombo combo.
                            gArrayOfDetOffsetFilterPlotArrays[comboIndex][0][xIndex] = ifFreqs[fIndex];         // x-axis IF Frequency
                            gArrayOfDetOffsetFilterPlotArrays[comboIndex][moduleNum][xIndex] = deltaIFDetectorOffset;        // y-axis Cal factor
                            gArrayOfDetOffsetFilterPlotArrays[comboIndex][gPortsPlotWidth - 2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                            gArrayOfDetOffsetFilterPlotArrays[comboIndex][gPortsPlotWidth - 1][xIndex] = double(dlogHiLim);  // x-axis HiLimit
                        }
                    }

                    ///////////////////
                    // Save Calfactors
                    ///////////////////

                    // Save cal factors
                    if(TaskIsInCalMode == true) 
                    {

                        RAVEN_TRACE("pRAVENCalObj->Set( factorTypeS, dlogPortNum, filter,digOption,0,0,0,0,0,freq, &dlogValue);", "CALL")
                        RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RAVEN_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET;
                        double gainOffsetArray[2];
                        gainOffsetArray[0] = dlogGainValue;
                        gainOffsetArray[1] = dlogOffsetValue;
                        pRAVENCalObj->Set( factorTypeS, dlogPortNum, filter,0,0,0,0,0,0,ifFreqs[fIndex], gainOffsetArray);
                    }

                    // Check for reset until generic datalogger or system throws an exception
                    if(tr_sp->reset_flag != EVs_RUN_MODE)	throw std::exception();

                } // for fIndex

                // Separate 100 frequencies in dataviewer
                pDatalogger->DLogTestMessage(0, "");

            } // if( EnableDetDeltaFreq )

        } // for ( comboIndex

    } // for ( RFCalPortFreqList::iterator calListIter...

    ///////////////////////////
    // Save Block of Calfactors
    ///////////////////////////

    // Save a block of cal digitizerGainFactors
    if(TaskIsInCalMode == true)
    {
        if(TimeTrace) cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        double timeStart = TIME.GetTimer();
        pRAVENCalObj->Save(false);
        double timeFinish = TIME.GetTimer();
        if(TimeTrace) cout << "Done: Saving Calfactors to Temp Calfile " << timeFinish - timeStart << "seconds" << endl << endl;
    }

    ////////
    // Plot
    ////////

    // plot all FilterCombo combinations
    if(TimeTrace) cout << "Wait: Plotting" << endl;
    double timeStart = TIME.GetTimer();

    IntS comboIndex;
    for( comboIndex = 0; comboIndex < gNumFilterPlotArrays; ++comboIndex )
    {
        bool isSelectedFilterCombo = (SelectedFilter == IntS((int)comboIndex) + 1);
        if(SelectedFilter != 0  && !isSelectedFilterCombo)
        {
            continue;
        }

        RF_DSA dsaCode = (SelectedDSACode > 0) ? (RF_DSA)((int)SelectedDSACode - 1) : RF_DSA_0_00_dB;
        IntS digOption =  IntS(1);
        IntS convIndex = (SelectedConvOption != 0) ? SelectedConvOption - 1 : IntS(0);

        StringS comboNameS = gIFFilterArray[comboIndex].comboName;

        // Plot Digitizer Delta Gain CalFactors
        PlotFloatS2DArray(gArrayOfDigFilterPlotArrays[comboIndex], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("CalRAVENIFFreqDeltaDigGain") + IntS((int)comboIndex).GetText(),          // plotFileName,
                          StringS("Cal RAVEN IFFreq DeltaDigGain - FilterCombo") + (IntS(comboIndex) + 1).GetText()
                          + StringS(" (") + comboNameS + StringS(")")
                          + StringS(" dsa") + (IntS(dsaCode) + 1).GetText()
                          + StringS(" dig") + + IntS(digOption).GetText()
                          + StringS(" adc") + IntS(convIndex + 1).GetText(),                         // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                            // XLabel,
                          StringS("Cal Factor(dB)"),                                                       // YLabel,
                          SystemIdentificationString,                                                      // Series Description
                          StringS("Mod_"),                                                                 // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigDeltaFreq);                                      // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

        // Plot Detector Delta Offset CalFactors
        IntS digFilter = gIFFilterArray[comboIndex].digfilter;
        if(digFilter == IF_DIG_BYPASS) PlotFloatS2DArray(gArrayOfDetOffsetFilterPlotArrays[comboIndex], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                                                         StringS("CalIFFreqDeltaDetOffset") + IntS((int)comboIndex).GetText(),          // plotFileName,
                                                         GetExternalName() + StringS(": IFFreqDeltaDetOffset - FilterCombo") + (IntS(comboIndex) + 1).GetText()
                                                         + StringS(" dsaCode") + (IntS(dsaCode) + 1).GetText()
                                                         + StringS(" det"),                                                                // plotTitle,
                                                         StringS("IF LoOffsetFrequency(Hz)"),                                              // XLabel,
                                                         StringS("Cal Factor(dB)"),                                                        // YLabel,
                                                         SystemIdentificationString,                                                       // Series Description
                                                         StringS("Mod_"),                                                                  // SeriesPrefix,
                                                         true, 0, UTL_VOID, EnablePlotDetDeltaFreq);                                       // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                                                           // Statistic
        if(DebugIFFreq != 0.0)
        {
            if(EnablePlotDigDeltaFreq == true) StatisticsOfFloatS2DArray(gArrayOfDigFilterPlotArrays[comboIndex], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
            if((EnablePlotDetDeltaFreq == true) && (digFilter == IF_DIG_BYPASS))
            {
                StatisticsOfFloatS2DArray(gArrayOfDetGainFilterPlotArrays[comboIndex], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
                StatisticsOfFloatS2DArray(gArrayOfDetOffsetFilterPlotArrays[comboIndex], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
            }
        }

    } // for( int pathIndex...

    // restore cal mode
    pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

    // mark task end time
    EndTaskTimeTrace();

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::DCVTaskExecute", "EXIT")
} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalScalarMeasureIFFreq::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    DSP.DeleteAllWaveforms();

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    if(RavenTrace) cout <<  "pRAVENCalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
    pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);

    // Resize arrays to small size
    gDigFilter1PlotArray.Resize( 1, 1 );
    gDigFilter2PlotArray.Resize( 1, 1 );
    gDigFilter3PlotArray.Resize( 1, 1 );
    gDigFilter4PlotArray.Resize( 1, 1 );
    gDigFilter5PlotArray.Resize( 1, 1 );
    gDigFilter6PlotArray.Resize( 1, 1 );
    gDigFilter7PlotArray.Resize( 1, 1 );

    gDetGainFilter1PlotArray.Resize( 1, 1 );
    gDetGainFilter2PlotArray.Resize( 1, 1 );
    gDetGainFilter3PlotArray.Resize( 1, 1 );
    gDetGainFilter4PlotArray.Resize( 1, 1 );
    gDetGainFilter5PlotArray.Resize( 1, 1 );
    gDetGainFilter6PlotArray.Resize( 1, 1 );
    gDetGainFilter7PlotArray.Resize( 1, 1 );

    gDetOffsetFilter1PlotArray.Resize( 1, 1 );
    gDetOffsetFilter2PlotArray.Resize( 1, 1 );
    gDetOffsetFilter3PlotArray.Resize( 1, 1 );
    gDetOffsetFilter4PlotArray.Resize( 1, 1 );
    gDetOffsetFilter5PlotArray.Resize( 1, 1 );
    gDetOffsetFilter6PlotArray.Resize( 1, 1 );
    gDetOffsetFilter7PlotArray.Resize( 1, 1 );

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::TaskCleanup", "EXIT")
}

void RAVENCalScalarMeasureIFFreq::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    GetCharParameters();

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::UpdateCharParams", "EXIT")
}

void RAVENCalScalarMeasureIFFreq::GetCharParameters()
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::GetCharParameters", "ENTER")

    if(!GetCharParameter("SelectedModule", SelectedModule)) cout << "Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if(SelectedModule < 0 || SelectedModule > 8) SelectedModule = 0;
    RAVEN_TRACE("SelectedModule = ",  SelectedModule)

    if(!GetCharParameter("SelectedFilter", SelectedFilter)) cout << "Internal Error: Characaterization Parameter SelectedFilter not found, defaulting to " << SelectedFilter << endl;
    if(SelectedFilter < 0 || SelectedFilter > 11) SelectedFilter = 0;
    RAVEN_TRACE("SelectedFilter = ",  SelectedFilter)

    if(!GetCharParameter("SelectedDSACode", SelectedDSACode)) cout << "Internal Error: Characaterization Parameter SelectedDSACode not found, defaulting to " << SelectedDSACode << endl;
    if(SelectedDSACode < 0 || SelectedDSACode > 128) SelectedDSACode = 0;
    RAVEN_TRACE("SelectedDSACode = ",  SelectedDSACode)

    if(!GetCharParameter("SelectedConvOption", SelectedConvOption)) cout << "Internal Error: Characaterization Parameter SelectedConvOption not found, defaulting to " << SelectedConvOption << endl;
    if(SelectedConvOption < 0 || SelectedConvOption > 2) SelectedConvOption = 0;
    RAVEN_TRACE("SelectedConvOption = ",  SelectedConvOption)

    if(!GetCharParameter("SelectedIFFreqNum", SelectedIFFreqNum)) cout << "Internal Error: Characaterization Parameter SelectedIFFreqNum not found, defaulting to " << SelectedIFFreqNum << endl;
    if(SelectedIFFreqNum < 0 || SelectedIFFreqNum > 100) SelectedIFFreqNum = 0;
    RAVEN_TRACE("SelectedIFFreqNum = ",  SelectedIFFreqNum)

    if(!GetCharParameter("EnableDigDeltaFreq", EnableDigDeltaFreq)) cout << "Internal Error: Characaterization Parameter EnableDigDeltaFreq not found, defaulting to " << EnableDigDeltaFreq << endl;
    RAVEN_TRACE("EnableDigDeltaFreq = ",  EnableDigDeltaFreq)

    if(!GetCharParameter("EnableDetDeltaFreq", EnableDetDeltaFreq)) cout << "Internal Error: Characaterization Parameter EnableDetDeltaFreq not found, defaulting to " << EnableDetDeltaFreq << endl;
    RAVEN_TRACE("EnableDetDeltaFreq = ",  EnableDetDeltaFreq)

    if(!GetCharParameter("EnablePlotDigDeltaFreq", EnablePlotDigDeltaFreq)) cout << "Internal Error: Characaterization Parameter EnablePlotDigDeltaFreq not found, defaulting to " << EnablePlotDigDeltaFreq << endl;
    RAVEN_TRACE("EnablePlotDigDeltaFreq = ",  EnablePlotDigDeltaFreq)

    if(!GetCharParameter("EnablePlotDetDeltaFreq", EnablePlotDetDeltaFreq)) cout << "Internal Error: Characaterization Parameter EnablePlotDetDeltaFreq not found, defaulting to " << EnablePlotDetDeltaFreq << endl;
    RAVEN_TRACE("EnablePlotDetDeltaFreq = ",  EnablePlotDetDeltaFreq)

    if(!GetCharParameter("DebugIFFreq", DebugIFFreq)) cout << "Internal Error: Characaterization Parameter DebugIFFreq not found, defaulting to " << DebugIFFreq << endl;
    RAVEN_TRACE("DebugIFFreq = ",  DebugIFFreq)

    if(!GetCharParameter("MsrLevel1BelowMax", MsrLevel1BelowMax)) cout << "Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    RAVEN_TRACE("MsrLevel1BelowMax = ",  MsrLevel1BelowMax)

    if(!GetCharParameter("MsrLevel2BelowMax", MsrLevel2BelowMax)) cout << "Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    RAVEN_TRACE("MsrLevel2BelowMax = ",  MsrLevel2BelowMax)

    GetCharParameter("NumDigAvgs", NumDigAvgs);
    RAVEN_TRACE("NumDigAvgs",  NumDigAvgs)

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

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::GetCharParameters", "EXIT")
} // GetCharParameters()

void RAVENCalScalarMeasureIFFreq::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::GetTaskParameters", "ENTER")

    TaskIsInCalMode = false;    // false=verify mode
    if(!GetTaskParameter("TaskIsInCalMode", TaskIsInCalMode, TaskIsInCalMode)) cout << "Shouldn't get here: Characterization parameter TaskIsInCalMode missing from XML file." << endl;
    RAVEN_TRACE("TaskIsInCalMode = ",  TaskIsInCalMode)

    RAVEN_TRACE("RAVENCalScalarMeasureIFFreq::GetTaskParameters", "EXIT")
} // GetTaskParameters()


void RAVENCalScalarMeasureIFFreq::GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                                                 const UTL::StringS& description,    // Describe the test
                                                 const IntS& comboIndex,
                                                 const StringS& comboNameS,
                                                 const RFDSAS& dsaCode,
                                                 const UnsignedS& digOption,
                                                 const UnsignedS& convIndex,
                                                 const IntS& fIndex,
                                                 const FloatS ifFreq
                                                 )
{
    dlogComment  = 	description
       + StringS(" FilterCombo") + (comboIndex + 1).GetText()
       + StringS(" (") + comboNameS + StringS(")")
       + StringS(" dsa") + (UnsignedS(dsaCode) + 1).GetText();
    dlogComment +=  StringS(" adc") + (UnsignedS(convIndex) + 1).GetText();
    if(digOption > 0) 
        dlogComment +=  StringS(" dig") + digOption.GetText();
    else 
        dlogComment += (StringS(" det"));
    dlogComment += StringS(" freq") + IntS(fIndex).GetText() + StringS("=") + ifFreq.GetText();
}

// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.SetDebug( RF_DEBUG_OFF );


UDSTASK_CLASS(RAVENCalScalarMeasureIFFreq)


