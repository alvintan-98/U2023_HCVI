// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureIFFreq.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalScalarMeasureIFFreq.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

static double gPlotArrayEmptyVal = 0.0;
static int gPortsPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gPlotLength = 128;     // frequencies per diplexerfilter combination
static int gNumFilterComboPlotArrays = 11;
static int gNumModPlotArrays = 8;      // 4 modules x 2 bricks = 8 
static int gAmpDigPlotWidth = 35;       // 0=Xaxis, 1..12=Amp/Dig(ConvLS),21..32Amp/Dig(ConvHS) 33=LoLimit, 34=HiLimits
   
static FloatS2D gDigFilterComboFilter1PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter2PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter3PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter4PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter5PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter6PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter7PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter8PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter9PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter10PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterComboFilter11PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDigFilterComboPlotArrays(gNumFilterComboPlotArrays);

static FloatS2D gDetGainFilterCombo1PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo2PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo3PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo4PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo5PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo6PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo7PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo8PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo9PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo10PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetGainFilterCombo11PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDetGainFilterComboPlotArrays(gNumFilterComboPlotArrays);

static FloatS2D gDetOffsetFilterCombo1PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo2PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo3PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo4PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo5PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo6PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo7PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo8PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo9PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo10PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetOffsetFilterCombo11PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDetOffsetFilterComboPlotArrays(gNumFilterComboPlotArrays);

static FloatS2D gAmpDig1PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig2PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig3PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig4PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig5PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig6PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig7PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gAmpDig8PlotArray(gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfAmpDigPlotArrays(gNumModPlotArrays);

extern  gFilterCombo gFilterComboArray[NUM_FILTER_COMBOS];
/*
See RF32Base.cpp & .h
struct gFilterCombo
{
	RFPortDiplexerS diplexer;
	RFPortFilterS filter;
	double minFreq;
	double cutoffFreq; // max will be 1.4 * cutoffFreq
	char comboName[100];
    double incFreq;
    int hbfilter;
};
#define NUM_FILTER_COMBOS 17  
#define NUM_CALIBRATED_FILTER_COMBOS 11

const double minFreq1 = 800.0e3;
const double minFreq2 = 95.0e3;

gFilterCombo gFilterComboArray[NUM_FILTER_COMBOS] =
{
	//     diplexer                filter               minFreq   cutoffFreq  description           incrFreq     digfilter
	{ RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 7MHz, LPF 1MHz  ", 1000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_25MHZ,  minFreq2, 7.0e6,    "DPLX 7MHz, LPF 25MHz ", 8000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 50MHz, LPF 1MHz  ", 1000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_25MHZ,  minFreq2, 25.0e6,   "DPLX 50MHz, LPF 25MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_50MHZ,  minFreq2, 50.0e6,   "DPLX 50MHz, LPF 50MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_BP_1MHZ,   minFreq1, 1.3e6,    "DPLX 200MHz, LPF 1MHz  ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_25MHZ,  minFreq2, 25.0e6,   "DPLX 200MHz, LPF 25MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_50MHZ,  minFreq2, 50.0e6,   "DPLX 200MHz, LPF 50MHz ", 16000.0, RF_DIG_BYPASS },
	{ RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_100MHZ, minFreq2, 100.0e6,  "DPLX 200MHz, LPF 100MHz", 16000.0, RF_DIG_BYPASS },
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ, minFreq2, 200.0e6,  "DPLX 200MHz, LPF 200MHz", 16000.0, RF_DIG_BYPASS }, // max freq = 1.4xcutoff
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  100.0e6, 194.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 150MHz", 16000.0, RF_DIG_FLT_1 },  // HBIRD Rev 03 Board, minfreq=0.9xminfreq, maxfreq = 1.05xcutoff
                                                                                                                                  
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  250.0e6, 350.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 300MHz", 16000.0, RF_DIG_FLT_2 },  // HBIRD Rev 03 Board not calibrated at this time since RF32 IF doesn't go above 200MHz yet, but store zero in calfactors.

    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_50MHZ,   minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 50MHz ", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_100MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 100MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_200MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 200MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_100MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 100MHz", 16000.0, RF_DIG_BYPASS },  // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_200MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 200MHz", 16000.0, RF_DIG_BYPASS }   // not calibrated, but store zero in calfactors

};
*/

void RF32CalScalarMeasureIFFreq::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "SelectedModule",          "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter( "SelectedFilterCombo",     "0 = All combinations, Num = FilterCombo combination 1=7/1, 2=7/25, 3=50/1, 4=50/25, 5=50/50, 6=200/1, 7=200/25, 8=200/50, 9=200/100, 10=200/200, 11=200/200/35..200", IntS(0));
    AddCharParameter( "SelectedDSACode",         "0 = All DSA Codes, Num = DSA Enum 1=0..128=127.", IntS(32));
    AddCharParameter( "SelectedAmpOption",       "0 = All AmpOptions, Num = AmpOption 1=OpAmp, 2=GainBlock.", IntS(0));
    AddCharParameter( "SelectedDigOption",       "0 = All DigOptions, Num = DigOption 1=Dig1, 2=Dig2, 3=Dig3, 4=Dig4, 5=Dig5, 6=Dig6.", IntS(0));
    AddCharParameter( "SelectedConvOption",      "0 = All ConvOptions, Num = ConvOption 1=adc1(HBLS), 2=adc2(HBHS)(requires 1 first)", IntS(0));
    AddCharParameter( "SelectedIFFreqNum",       "0 = All IF Freqs, Num = FreqNum 1..128.", IntS(0));
    AddCharParameter( "DebugIFFreq",             "When not 0.0, the single Frequency used to assess repeatability 128 times.", FloatS(0.0));
    AddCharParameter( "EnableDigDeltaFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter( "EnableDetDeltaFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter( "EnablePlotDigDeltaFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDetDeltaFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter( "MsrLevel1BelowMax",       "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter( "MsrLevel2BelowMax",       "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(9.0));
    AddCharParameter( "OverrideCalMode",         "Override Task IFFreq CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0) );

	gArrayOfDigFilterComboPlotArrays[0] = gDigFilterComboFilter1PlotArray;
	gArrayOfDigFilterComboPlotArrays[1] = gDigFilterComboFilter2PlotArray;
	gArrayOfDigFilterComboPlotArrays[2] = gDigFilterComboFilter3PlotArray;
	gArrayOfDigFilterComboPlotArrays[3] = gDigFilterComboFilter4PlotArray;
	gArrayOfDigFilterComboPlotArrays[4] = gDigFilterComboFilter5PlotArray;
	gArrayOfDigFilterComboPlotArrays[5] = gDigFilterComboFilter6PlotArray;
	gArrayOfDigFilterComboPlotArrays[6] = gDigFilterComboFilter7PlotArray;
	gArrayOfDigFilterComboPlotArrays[7] = gDigFilterComboFilter8PlotArray;
	gArrayOfDigFilterComboPlotArrays[8] = gDigFilterComboFilter9PlotArray;
    gArrayOfDigFilterComboPlotArrays[9] = gDigFilterComboFilter10PlotArray;
    gArrayOfDigFilterComboPlotArrays[10] = gDigFilterComboFilter11PlotArray;

	gArrayOfDetGainFilterComboPlotArrays[0] = gDetGainFilterCombo1PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[1] = gDetGainFilterCombo2PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[2] = gDetGainFilterCombo3PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[3] = gDetGainFilterCombo4PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[4] = gDetGainFilterCombo5PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[5] = gDetGainFilterCombo6PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[6] = gDetGainFilterCombo7PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[7] = gDetGainFilterCombo8PlotArray;
	gArrayOfDetGainFilterComboPlotArrays[8] = gDetGainFilterCombo9PlotArray;
    gArrayOfDetGainFilterComboPlotArrays[9] = gDetGainFilterCombo10PlotArray;
    gArrayOfDetGainFilterComboPlotArrays[10] = gDetGainFilterCombo11PlotArray;

	gArrayOfDetOffsetFilterComboPlotArrays[0] = gDetOffsetFilterCombo1PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[1] = gDetOffsetFilterCombo2PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[2] = gDetOffsetFilterCombo3PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[3] = gDetOffsetFilterCombo4PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[4] = gDetOffsetFilterCombo5PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[5] = gDetOffsetFilterCombo6PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[6] = gDetOffsetFilterCombo7PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[7] = gDetOffsetFilterCombo8PlotArray;
	gArrayOfDetOffsetFilterComboPlotArrays[8] = gDetOffsetFilterCombo9PlotArray;
    gArrayOfDetOffsetFilterComboPlotArrays[9] = gDetOffsetFilterCombo10PlotArray;
    gArrayOfDetOffsetFilterComboPlotArrays[10] = gDetOffsetFilterCombo11PlotArray;

	gArrayOfAmpDigPlotArrays[0] = gAmpDig1PlotArray;
	gArrayOfAmpDigPlotArrays[1] = gAmpDig2PlotArray;
	gArrayOfAmpDigPlotArrays[2] = gAmpDig3PlotArray;
	gArrayOfAmpDigPlotArrays[3] = gAmpDig4PlotArray;
	gArrayOfAmpDigPlotArrays[4] = gAmpDig5PlotArray;
	gArrayOfAmpDigPlotArrays[5] = gAmpDig6PlotArray;
	gArrayOfAmpDigPlotArrays[6] = gAmpDig7PlotArray;
	gArrayOfAmpDigPlotArrays[7] = gAmpDig8PlotArray;

}

void RF32CalScalarMeasureIFFreq::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

}

void RF32CalScalarMeasureIFFreq::DCVTaskExecute()        // Used to execute a Task
{   
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // clear plot arrays before each Execution
    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterComboPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDigFilterComboPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterComboPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDetGainFilterComboPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int DplxFltrIndex = 0; DplxFltrIndex < gNumFilterComboPlotArrays; DplxFltrIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gPortsPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfDetOffsetFilterComboPlotArrays[DplxFltrIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int modIndex = 0; modIndex < gNumModPlotArrays; modIndex++ ) 
        for( int plotWidthIndex = 0; plotWidthIndex < gAmpDigPlotWidth; plotWidthIndex++ ) 
            for( int plotLenIndex = 0; plotLenIndex < gPlotLength; plotLenIndex++ ) 
                gArrayOfAmpDigPlotArrays[modIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    // task start time
    StartTaskTimeTrace();

    // local variables
    double nomLOOffsetFreq = 1.101e6;
    double dlogValue = 0.0;
    const int numIfFreqs = gPlotLength; // 128

    // Set All RF Hardware to a know default condition
    RF.Initialize();
    TIME.Wait( InitializeDelay );
    ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

	// Get Task Parameters
	GetTaskParameters();

	// Get Characterization Parameters 
	GetCharParameters();

	// Set the RF32 drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
	if( TaskIsInCalMode==true )
		RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );

	// Set to Serial measurement mode
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
	pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
	// Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
	//       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

	// Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
	if( TaskTrace )	cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);" << endl;
	pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
	UnsignedS numPinSets = pCalList->size();
	if( TaskTrace )	cout << "numPinSets(one per portmodule) = " << numPinSets <<  endl;
	if( numPinSets<1 )
		throw TaskIncompleteException( "CalScaMsrIFFreq Cal Port List Has No Ports" );

	// Open the AutoCalLoadBoard for use if it is not open
	if( TaskTrace )	cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "CalScaMsrIFFreq Auto Cal Loadboard Not Open" );

	RF_BRICK brick = RF_BRICK_NONE; 
	RF_MODULE module = RF_MODULE_NONE;

	pDatalogger->DLogTestTitle( "RF32CalScalarMeasure_IF_DeltaFreq" ); // TOO: move to method

	// Loop through list of ports (there is one per port module and only one port in the list)
	for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
		 calListIter != pCalList->end();
		 calListIter++ )
	{
		TestFreqPortStructure calStruct = (*calListIter);
		PinML msrPorts = calStruct.Ports;
		PinML srcPorts = calStruct.PairedPort;;
        if( TaskTrace ) cout << "msrPorts=" << msrPorts << endl;
        if( TaskTrace ) cout << "srcPorts=" << srcPorts << endl;

		UnsignedS numMsrPorts =  msrPorts.GetNumPins();
		if( numMsrPorts!=1) 
			throw TaskIncompleteException( "CalScaMsrIFFreq numMsrPorts must be 1" );

        // allow for selecting an individual Module (skip non-selected Modules)
        PinM msrMod = msrPorts[0];
        IntS moduleNum=IntS(GetChanFromPinM(msrMod)); 
        if( moduleNum>8 ) moduleNum=8; // protect against plotting out of array bounds
        if( TaskTrace )	cout << "moduleNum = " << moduleNum << endl;
        bool isSelectedModule = ( SelectedModule==moduleNum );
        if( TaskTrace )	cout << "isSelectedModule = " << isSelectedModule << endl;
        if( SelectedModule!=0  && !isSelectedModule  )
        {
            cout << "Skipping Module " << msrMod << endl;
            continue;
        }

        // Setup source and measure
		IntS digOption = 1;
		IntS ampOption = 1;
        RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
		RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
		RFDIAG.ResolveSetup("Setup");

		if( !RFDIAG.GetSetupResolved() )		//if valid digOption
			throw TaskIncompleteException( "CalScaMsrIFFreq Delta Path Gain Invalid Digitizer" );
		PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        if( TaskTrace ) cout << "digPins=" << digPins << endl;

		// Define looping index variables
		RF_RCV_PATH      path = RF_RCV_PATH_4;
		RF_PORT_DIPLEXER diplexer=RF_PORT_DIPLEXER_7MHZ;
		RF_PORT_FILTER   filter=RF_PORT_FILTER_BP_1MHZ;
        RF_DIG_FILTER     digfilter=RF_DIG_FLT_1;
        StringS comboNameS = "";
		RF_DSA           dsaCode=RF_DSA_0_00_dB;
		FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);
        IntS             filterCombo = 0;
		FloatS referenceIFDetectorGain = 0.0;
		FloatS referenceIFDetectorOffset = 0.0;

        // create a reference reading array [diplexer,filter,digOption,converterOption,ampOption]
        double refArray[4][6][7][3][3];  // each dimension is 1 larger because options are 1 based
        for(int dip=0;dip<3;dip++) 
            for(int fil=0;fil<5;fil++)
                for(int dop=0;dop<6;dop++)
                    for(int cop=0;cop<2;cop++)
                        for(int aop=0;aop<2;aop++)
                            refArray[dip][fil][dop][cop][aop]=0.0;

        // Set RF Hardware to a know default condition
        RF.Initialize(RF_INITIALIZE_PARTIAL);

		// Connect source to measure through the loadboard
        if( TaskTrace ) cout << "RF.ConnectAutoCalLoadBoard( srcPorts,msrPorts, RF_AUTOCAL_THRU_10DB);" << endl;
		RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait( ALBConnectDelay ); 

        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency 
		FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9;
		FloatM1D frequenciesM1D(numMsrPorts) ;
		frequenciesM1D = double(freqS);  // each port is at the same frequency 
		if( TaskTrace )	cout << "frequenciesM1D = " << frequenciesM1D << endl;

        // Determine Max Measure Input Level for the Path
        double maxMeasLevel = RFDIAG.GetMeasureMaxLevel(path, freqS); 
        if( TaskTrace ) cout << "maxMeasLevel = " << maxMeasLevel << endl;
        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
        double max10dBThru = 12.0;
        double maxMsrLevelFromSource = maxSourceLevel - max10dBThru;
        if( TaskTrace )	cout << "maxMsrLevelFromSource = " << maxMsrLevelFromSource << endl;

        // Determine Point1 measure levels
        FloatM1D msrPoint1LevelsM1D(numMsrPorts);
        double msrPoint1Level = double( maxMeasLevel - MsrLevel1BelowMax); 
        if( msrPoint1Level>(maxMsrLevelFromSource) ) 
            msrPoint1Level=maxMsrLevelFromSource;
        msrPoint1LevelsM1D = msrPoint1Level;  
        if( TaskTrace )	cout << "msrPoint1LevelsM1D = " << msrPoint1LevelsM1D << endl;

        // Determine Point2 measure levels
        FloatM1D msrPoint2LevelsM1D(numMsrPorts);
        double msrPoint2Level = double( maxMeasLevel - MsrLevel2BelowMax);   
        if( msrPoint2Level>(maxMsrLevelFromSource) )
            msrPoint2Level=maxMsrLevelFromSource;
        msrPoint2LevelsM1D = msrPoint2Level;  
        if( TaskTrace ) cout << "msrPoint2LevelsM1D = " << msrPoint2LevelsM1D << endl;

		// Get autocal loadboard thru magnitude factors 
		FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D );		
		if( TaskTrace )	cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

		// Determine Point1 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
		FloatM1D srcPoint1LevelsM1D = msrPoint1LevelsM1D - lb_s12MagsM1D;
		if( TaskTrace )	cout << "srcPoint1LevelsM1D = " << srcPoint1LevelsM1D << endl;

		// Determine Point2 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
		FloatM1D srcPoint2LevelsM1D = msrPoint2LevelsM1D - lb_s12MagsM1D;
		if( TaskTrace )	cout << "srcPoint2LevelsM1D = " << srcPoint2LevelsM1D << endl;

       // Set sources
        if( TaskTrace )	cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
        RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

        ////////////////////////////
		// CW IF DELTA FREQ GAIN CAL
		////////////////////////////


		// Loop through IF FilterCombo combinations:     
		// diplexer settings: RF_PORT_DIPLEXER_7MHZ, RF_PORT_DIPLEXER_50MHZ,RF_PORT_DIPLEXER_200MHZ,RF_PORT_DIPLEXER_BYPASS,RF_PORT_DIPLEXER_NUM
		// filter settings:   RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM



        for( filterCombo=0; filterCombo<NUM_FILTER_COMBOS; ++filterCombo )
        {
            // Determine the IF diplexer, IF filter and Dig filters used for this combination
            diplexer = gFilterComboArray[filterCombo].diplexer;
            filter   = gFilterComboArray[filterCombo].filter;
            digfilter = gFilterComboArray[filterCombo].digfilter;
            comboNameS = gFilterComboArray[filterCombo].comboName;

            // Determine the digitizer filter settings
            DSPFilterTypeS digFilterType = DSP_FILTER_BYPASS; 
            FloatS digFilterFreq = 0.0; 
            if( IsDIGHB)
            {
                if(digfilter==RF_DIG_FLT_1)
                {
                    digFilterType=DSP_FILTER_BANDPASS;
                    digFilterFreq = 150.0e6;
                }
                else if(digfilter==RF_DIG_FLT_2)
                {
                    digFilterType=DSP_FILTER_BANDPASS;
                    digFilterFreq = 300.0e6;
                }
                else // RF_DIG_BYPASS
                { 
                    digFilterType=DSP_FILTER_BYPASS;
                    digFilterFreq = 0.0;
                }            
            }
            else
            {
                // DIGHSB doesn't use digFilterType or digFilterFreq
            }

            // Skip FilterCombos for Non-DIGHB digitizers with the digfilter set to other than BYPASS.
            if( !IsDIGHB && (digfilter!=RF_DIG_BYPASS))
            {
                if( TaskTrace ) cout << "Skipping FilterCombo " << IntS((int)filterCombo) << " for Non-DIGHB Digitizer " <<endl;
                continue;
            }

            // Skip FilterCombo combination if not selected or the Bypass filter combo that corresponds to the selected Bandpass filter combo
            bool isSelectedFilterCombo = ( (SelectedFilterCombo==IntS( (int)filterCombo)+1) || ( SelectedFilterCombo==11 && filterCombo==9) );
            if( SelectedFilterCombo!=0 && !isSelectedFilterCombo )
            {
                cout << "Skipping Non-Selected FilterCombo " << IntS((int)filterCombo) << endl;
                continue;
            }

            if( TaskTrace ) cout << "---------------------------------------------filterCombo = " << filterCombo << "---------------------------" << endl;

            // Determine the frequencies for this FilterCombo combination
            double minFreq = gFilterComboArray[filterCombo].minFreq;
            double cutoffFreq = gFilterComboArray[filterCombo].cutoffFreq;
            double incFreq = gFilterComboArray[filterCombo].incFreq;
            double ifFreqs[numIfFreqs+1];

            FillCalIFFreqArray( ifFreqs, numIfFreqs, nomLOOffsetFreq, incFreq, filterCombo, DebugIFFreq, cutoffFreq, minFreq);

            // Set DSA to RF_DSA_0_00_dB or selected value up to RF_DSA_31_75_dB
            bool isSelectedDSACode = ( SelectedDSACode!=0 );
            if( isSelectedDSACode )
                dsaCode = (RF_DSA)((int)SelectedDSACode-1);
            else
                dsaCode = RF_DSA_0_00_dB;
            double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
            if( TaskTrace ) cout << "\tdsaAtten=" << dsaAtten << ",  dsaCode=" << dsaCode << endl;

            if( EnableDigDeltaFreq )
            {
                ///////////////////////////
                // DELTA DIGITIZER GAIN CAL
                ///////////////////////////

                // loop through Digitizer Options
                for( digOption=1; digOption<=6; ++digOption )
                {
                    // Skip digOptions if not selected
                    bool isSelectedDigOption = ( SelectedDigOption==IntS( (int)digOption) );
                    if( SelectedDigOption!=0 && !isSelectedDigOption ) 
                    {
                        cout << "Skipping DigOption " << IntS((int)digOption) << endl;
                        continue;
                    }

                    // Setup source and measure for this digOption
                    RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                    RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                    RFDIAG.ResolveSetup("Setup");

                    // Skip digOptions that are not valid
                    if( !RFDIAG.GetSetupResolved() )
                    {
                        if( ExpandedDatalog) cout << "Digitizer Option " << digOption << " Cal: Not Applicable" << endl;
                        continue;
                    }
                    digPins =  RFDIAG.GetDIGPins(msrPorts);
                    if( TaskTrace ) cout << "\tdigOption=" << digOption << endl;

                    // Set sources
                    if( TaskTrace )	cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
                    RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

                    // loop through the Converters Options
                    for( UnsignedS converterOption=0; converterOption<(EnableHBHS?2:1); ++converterOption )
                    {
                        if( TaskTrace ) cout << "\tconverterOption=" << converterOption << endl;

                        // Skip converterOptions if not selected
                        bool isSelectedConvOption = ( SelectedConvOption==IntS( (int)converterOption+1) );
                        if( SelectedConvOption!=0 && !isSelectedConvOption ) 
                        {
                            cout << "Skipping ConvOption " << converterOption << ", adc=" << converterOption+1 << endl;
                            continue;
                        }
                        // loop through the Digitizer Amps
                        for( ampOption = 1 ; ampOption <= 2 ; ++ampOption )
                        {
                            // Skip ampOptions if not selected
                            bool isSelectedAmpOption = ( SelectedAmpOption==IntS( (int)ampOption) );
                            if( SelectedAmpOption!=0 && !isSelectedAmpOption ) 
                            {
                                cout << "Skipping AmpOption " << ampOption << endl;
                                continue;
                            }
                            if( TaskTrace ) cout << "\tampOption=" << ampOption << endl;

                            // Loop through the IF frequencies
                            bool setDigitizerWasCalled = false; // has to be called the first time through the loop
                            for( int fIndex=0; fIndex<=numIfFreqs; fIndex++ )
                            {
                                // skip 1.101MHz for FilterCombo11 (BP 150MHz)
                                if (filterCombo >= 10 && fIndex == 0)
                                    continue;

                                // Skip Non-Selected Frequencies
                                bool isSelectedFreq = ( SelectedIFFreqNum==IntS((int)fIndex) );
                                if( SelectedIFFreqNum!=0 && !isSelectedFreq ) 
                                {
                                    cout << "Skipping Non-Selected FreqNum " << IntS(fIndex+1) << endl;
                                    continue;
                                }
                                if( TaskTrace ) cout << "\tfIndex=" << fIndex << endl;

                                // Determine the LO Offset Frequency (fIndex==0 is the reference)
                                FloatM loOffsetFreq = ifFreqs[fIndex];
                                if( TaskTrace ) cout << "\tloOffsetFreq= " << loOffsetFreq<< endl;

                                // Save zero cal factors for combinations of FilterCombo that are not compensated for over frequency
                                if( filterCombo >= NUM_CALIBRATED_FILTER_COMBOS )
                                {
                                   if( TaskIsInCalMode==true )
                                   {
                                       if( TaskTrace ) cout << "\tSetDigDeltaFreqGainCalFactors(...0.0)" << endl;
                                       SetDigDeltaFreqGainCalFactors(  msrPorts, diplexer,  filter,  ampOption, digFilterFreq, digPins, ((converterOption==0) ? 100e6 : 300e6 ), ifFreqs[fIndex], 0.0);
                                   }
                                   continue;
                                }

                                    //-------------- Measure to determine calfactors (Save factors for ampOption==1 && digOption==1 )-----------------
                                    RFFilterTypeS filterType = RF_FILTER_NONE;
                                    double diplexFreq = 0.0;
                                    double filterFreq = 0.0;
                                    switch(filter)
                                    {
                                        case RF_PORT_FILTER_BP_1MHZ:
                                            filterType = RF_FILTER_BAND_PASS;
                                            filterFreq = 1.0e6;
                                            break;
                                        case RF_PORT_FILTER_LP_25MHZ:
                                            filterType = RF_FILTER_LOW_PASS;
                                            filterFreq = 25.0e6;
                                            break;
                                        case RF_PORT_FILTER_LP_50MHZ:
                                            filterType = RF_FILTER_LOW_PASS;
                                            filterFreq = 50.0e6;
                                            break;
                                        case RF_PORT_FILTER_LP_100MHZ:
                                            filterType = RF_FILTER_LOW_PASS;
                                            filterFreq = 100.0e6;
                                            break;
                                        case RF_PORT_FILTER_LP_200MHZ:
                                            filterType = RF_FILTER_LOW_PASS;
                                            filterFreq = 200.0e6;
                                            break;
                                        default:
                                            filterType = RF_FILTER_BAND_PASS;
                                            filterFreq = 1.0e6;
                                            break;
                                    }
                                    switch(diplexer)
                                    {  
                                        case RF_PORT_DIPLEXER_7MHZ:
                                            diplexFreq = 7.0e6;
                                            break;
                                        case RF_PORT_DIPLEXER_50MHZ:
                                            diplexFreq = 50.0e6;
                                            break;
                                        case RF_PORT_DIPLEXER_200MHZ:
                                            diplexFreq = 200.0e6;
                                            break;
                                        default :
                                            diplexFreq = 7.0e6;
                                            break;
                                    }

    if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
                                // Set up Point1 levels and frequency - digitizer 
                                FloatM freqM = freqS;    
                                //RFDIAG.SetMeasureUser( msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqM, loOffsetFreq, RF_FILTER_BAND_PASS, 1e6, 7e6, (ampOption==(int)(RF_IF_PATH_THRU) ? RF_IF_PATH_THRU : RF_IF_PATH_GAIN) );
                                RFDIAG.SetMeasureUser( msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqM, loOffsetFreq, filterType, filterFreq, diplexFreq, (ampOption==(int)(RF_IF_PATH_THRU) ? RF_IF_PATH_THRU : RF_IF_PATH_GAIN) );
                                // DSA will be always set to 0dB
                                GetBrickAndModule( msrPorts[0], brick, module );

                                //SPR170633 and SPR171345
                                if (fIndex == 0)
                                   TIME.Wait(0.010); 

                                RFDIAG.SetPortRcvIF( brick, module, diplexer, dsaAtten, filter);

                                //SPR170633 and SPR171345
                                if (fIndex == 0)
                                   TIME.Wait(0.010); 

                                //SPR170633 and SPR171344 and SPR171345
                                if (fIndex == 0)
                                   TIME.Wait(0.010); 

                                // Set the Digitizer Sampling plan
                                if( TaskTrace ) cout << "\tfIndex= " << fIndex<< endl;
                                if( TaskTrace ) cout << "\tincFreq= " << incFreq<< endl;
                                if( converterOption==0 )
                                {
                                    if( TaskTrace ) cout << "\tDIGHSB and DIGHBLS Sampling plan" << endl;

                                    // DIGHSB and DIGHBLS                                  
                                    if( (setDigitizerWasCalled==false) && (incFreq==1000) )
                                    {    
                                        if( IsDIGHB )
                                        { 
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 6.144e6, 6144, "<< digFilterType <<", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 6.144e6, 6144, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        else
                                        {
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 4.096e6, 4096, 50.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        setDigitizerWasCalled = true;
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                    }
                                    else if( (setDigitizerWasCalled==false) && (incFreq==8000 ) )
                                    {
                                        if( IsDIGHB )
                                        { 
                                        if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 98.304e6, 12288, "<< digFilterType <<", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                        RF.SetDigitizer( msrPorts, 98.304e6, 12288, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        else
                                        {
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 32.768e6, 4096, 200.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 32.768e6, 4096, 50.0e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        setDigitizerWasCalled = true;
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                    }
                                    else if( setDigitizerWasCalled==false )
                                    {
                                        if( IsDIGHB )
                                        {
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 196.608e6, 12288, "<< digFilterType <<", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 245.76e6, 15360, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        else
                                        {
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 65.536e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 65.536e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        }
                                        setDigitizerWasCalled = true;
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                    }
                                 } 
                                else
                                {
                                    if( TaskTrace ) cout << "\tDIGHBHS Sampling plan" << endl;
                                    
                                    if( setDigitizerWasCalled==false )
                                    { 
                                        int numSamples = 393216;
                                        if( incFreq==16000 )
                                        {
                                            numSamples=24576;
                                        }
                                        else if( incFreq==8000 )
                                        {
                                            numSamples=49152;
                                        }
                                        else
                                        {
                                            numSamples=393216;
                                        }
                                        // IDGHBHS
                                        if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 393.216e6, 393216, "<< digFilterType <<", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
                                        RF.SetDigitizer( msrPorts, 393.216e6, numSamples, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
                                        setDigitizerWasCalled = true;
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                    }                                
                                }

                                TIME.Wait( SourceDelay ); 

    if(RFDumpTrace) for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) RFDIAG.Dump(brick);

                                // Trigger Point1 digitizer for each path
                                RF.StartMeasure(msrPorts);

                                // Read Point1 IF digitizers
                                FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                                FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID; 
                                simsM1D = refPoint1RdgsM1D;
                                RF.ReadPower( msrPorts, digPoint1RdgsM1D, simsM1D); 
                                if( TaskTrace ) cout << "\tdigPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;

     if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                                // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                                StringS condStr = "";
                                GetDlogComment( condStr, "", filterCombo, comboNameS, dsaCode, digOption, ampOption, converterOption, fIndex, ifFreqs[fIndex]  );
                                ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDigDeltaFreq && isSelectedModule &&isSelectedFilterCombo 
                                                              && isSelectedDSACode &&isSelectedDigOption && isSelectedAmpOption && isSelectedFreq, 
                                                              msrPorts, condStr  );
    	
                                // Remember power reading when the digitalizer's filter is bypassed.
                                if( fIndex==0 && digfilter==RF_DIG_BYPASS)
                                {
                                    double tmpdouble = digPoint1RdgsM1D[SITE_1][0];
                                    refArray[diplexer][filter][digOption][converterOption][ampOption] =  tmpdouble; 
                                }

                                // Get the reference reading for this combination of IF options
                                refPoint1RdgsM1D = refArray[diplexer][filter][digOption][converterOption][ampOption];

                                // Calculate cal factor
                                FloatM1D deltaFreqGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;

                                // Datalog the cal factor
                                PinM dlogPort = msrPorts[0];
                                int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                                unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, (unsigned int)filterCombo, (unsigned int)digOption, (unsigned int)ampOption, 0, 0, (unsigned int)fIndex );
                                FloatS dlogTarget=0.0, dlogLoLim=-100.0, dlogHiLim=+100.0;
                                FloatS dlogCond = (double)fIndex;  // frequency index = 1 to 100
                                GetPWLTaskLimits( "CFDigDeltaFreq_dB", dlogCond, dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim );
                                dlogValue = (double)deltaFreqGainCalValM1D[SITE_1][0];
                                StringS dlogComment =""; 
                                GetDlogComment( dlogComment, "CalIFFreq DigDeltaCalFactor ", filterCombo, comboNameS, dsaCode, digOption, ampOption, converterOption, fIndex, ifFreqs[fIndex]  );
                                TaskPass &= pDatalogger->DLog(  dlogTestID, 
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
                                if( ExpandedDatalog==true )
                                {

                                    StringS dlogMessage =       StringS("                                      Ref Level  = ") + refPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n")
                                                              + StringS("                                      Meas Level = ") + digPoint1RdgsM1D[SITE_1].GetText() + StringS(" dBm\n");                     
                                    pDatalogger->DLogTestMessage( 0, dlogMessage );
                                }

                                // Collect the plot data for each diplexerfilter combo for the selected ampOption and digOption
                                if( fIndex>0) // don't plot the reference frequency
                                {
                                    bool plotThisAmpOption  = (SelectedAmpOption!=0)? (ampOption==SelectedAmpOption): (ampOption==1) ; 
                                    bool plotThisDigOption  = (SelectedDigOption!=0)? (digOption==SelectedDigOption): (digOption==1) ; 
                                    bool plotThisConvOption = (SelectedConvOption!=0)? (converterOption==(SelectedConvOption-1)): (converterOption==0) ; 
                                    int xIndex = fIndex-1;
                                    int moduleIndex = moduleNum-1;
                                    if( plotThisAmpOption && plotThisDigOption && plotThisConvOption)
                                    {
                                        if(DebugIFFreq==0.0)
                                            gArrayOfDigFilterComboPlotArrays[filterCombo][0][xIndex]                      = ifFreqs[fIndex];    // x-axis IF Frequency
                                        else
                                            gArrayOfDigFilterComboPlotArrays[filterCombo][0][xIndex]                      = fIndex;             // x-axis IF Frequency
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][moduleNum][xIndex]                  = dlogValue;          // y-axis Cal factor
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][gPortsPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][gPortsPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit
        
                                    } // if(
        
                                    // Plot CF vs Freq for each AmpDigOption for referencd FilterCombo/DSA setting. One per Module
                                    bool plotThisDiplexerFilter = (SelectedFilterCombo!=0)? (filterCombo==SelectedFilterCombo): (filterCombo==0) ; 
                                    if( plotThisDiplexerFilter )
                                    {
                                        int AmpDigConvComboNum = 2*(digOption-1)+(ampOption-1)+20*converterOption;
                                        if(DebugIFFreq==0.0)
                                            gArrayOfAmpDigPlotArrays[moduleIndex][0][xIndex]                       = ifFreqs[fIndex];    // x-axis IF Frequency
                                        else                                                                                                              
                                            gArrayOfAmpDigPlotArrays[moduleIndex][0][xIndex]                       = fIndex;             // x-axis IF Frequency
                                        gArrayOfAmpDigPlotArrays[moduleIndex][AmpDigConvComboNum][xIndex]          = dlogValue;          // y-axis Cal factor
                                        gArrayOfAmpDigPlotArrays[moduleIndex][gAmpDigPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                                        gArrayOfAmpDigPlotArrays[moduleIndex][gAmpDigPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit
                                    }
                                }

                                // Save cal factors
                                if( TaskIsInCalMode==true )
                                {
                                    if( TaskTrace ) cout << "\tSetDigDeltaFreqGainCalFactors(..." << dlogValue << ")" << endl;
                                    SetDigDeltaFreqGainCalFactors(  msrPorts, diplexer, filter, ampOption, digFilterFreq, digPins, ((converterOption==0) ? 100e6 : 300e6 ), ifFreqs[fIndex], dlogValue);
                                }

                            } // for fIndex

                            // Separate frequencies in dataviewer
                            pDatalogger->DLogTestMessage(0,"");

                            // Check for reset until generic datalogger or system throws an exception
                            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

                        } // for ampOption

                    } // for convertOptions  

                } // for digOption

            } //if(EnableDigDeltaFreq)

            if( EnableDetDeltaFreq && digfilter==RF_DIG_BYPASS)
            {
                /////////////////////////////////////
                // DELTA DETECTOR GAIN and OFFSET CAL
                /////////////////////////////////////

                //----------------------------------------------
                // Setup the reference path and Point1 level
                //----------------------------------------------
                
                // Setup source and measure
                digOption = 0;
                ampOption = 0;
                RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                RF.DefineSetup("Setup", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
                RF.ResolveSetup("Setup");

                // Make sure digOptions is valid and skip if for some reason it is not
                if( !RFDIAG.GetSetupResolved() )   
                     throw TaskIncompleteException( "CalScaMsrIFFreq Delta Detector: DefineSetup" );  
                digPins =  RFDIAG.GetDIGPins(msrPorts);

                // Save zero cal factors for combinations of FilterCombo that are not compensated for over frequency
                if( filterCombo>9)
                {
                    if( TaskIsInCalMode==true ) 
                        SetDetDeltaFreqGainOffsetCalFactors(  msrPorts, diplexer, filter, nomLOOffsetFreq, 0.0, 0.0);
                    continue;
                }

                // Determine the Source adjustment to make to get readpower to 10 - MsrLevel1BelowMax
                
                // Set up Point1 levels and frequency 
                if( TaskTrace )	cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
                RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

                // Loop through the IF frequencies
                for( int fIndex=0; fIndex<=numIfFreqs; fIndex++ )
                {
                    bool isSelectedFreq = ( SelectedIFFreqNum==IntS((int)fIndex) );
                    if( SelectedIFFreqNum!=0 && !isSelectedFreq ) 
                    {
                        cout << "Skipping FreqNum " << IntS((int)fIndex+1) << endl;
                        continue;
                    }
                    if( TaskTrace ) cout << "\tfIndex=" << fIndex << endl;

                    // Determine the LO Offset Frequency (fIndex==0 is the reference)
                    FloatM loOffsetFreq = ifFreqs[fIndex];
                    if( TaskTrace ) cout << "\tloOffsetFreq= " << loOffsetFreq<< endl;


                    RFFilterTypeS filterType = RF_FILTER_NONE;
                    double diplexFreq = 0.0;
                    double filterFreq = 0.0;
                    switch(filter)
                    {
                        case RF_PORT_FILTER_BP_1MHZ:
                            filterType = RF_FILTER_BAND_PASS;
                            filterFreq = 1.0e6;
                            break;
                        case RF_PORT_FILTER_LP_25MHZ:
                            filterType = RF_FILTER_LOW_PASS;
                            filterFreq = 25.0e6;
                            break;
                        case RF_PORT_FILTER_LP_50MHZ:
                            filterType = RF_FILTER_LOW_PASS;
                            filterFreq = 50.0e6;
                            break;
                        case RF_PORT_FILTER_LP_100MHZ:
                            filterType = RF_FILTER_LOW_PASS;
                            filterFreq = 100.0e6;
                            break;
                        case RF_PORT_FILTER_LP_200MHZ:
                            filterType = RF_FILTER_LOW_PASS;
                            filterFreq = 200.0e6;
                            break;
                        default:
                            filterType = RF_FILTER_BAND_PASS;
                            filterFreq = 1.0e6;
                            break;
                    }
                    switch(diplexer)
                    {  
                        case RF_PORT_DIPLEXER_7MHZ:
                            diplexFreq = 7.0e6;
                            break;
                        case RF_PORT_DIPLEXER_50MHZ:
                            diplexFreq = 50.0e6;
                            break;
                        case RF_PORT_DIPLEXER_200MHZ:
                            diplexFreq = 200.0e6;
                            break;
                        default :
                            diplexFreq = 7.0e6;
                            break;
                    }

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );

                    FloatM freqM = freqS;
                    RFDIAG.SetMeasureUser(msrPorts, path,  RF_SCALAR, msrPoint1LevelsM1D[0], freqM, loOffsetFreq, filterType, filterFreq, diplexFreq  );
                    
                    //Determine Max Measure Input Level for the Path
                    double maxDetLevel = RFDIAG.GetMeasureMaxLevel(path, freqS); 
                    if( TaskTrace ) cout << "\tmaxDetLevel = " << maxDetLevel << endl;

                    //RF.SetMeasureUser(msrPorts, RF_SCALAR, FloatM(maxDetLevel), freqS, loOffsetFreq, filterType, filterFreq, diplexFreq  );
if(RFDumpTrace) RFDIAG.Dump(1);

                    //----------------------------------------------
                    // Measue Point1 Levels with Detectors
                    //----------------------------------------------

                    TIME.Wait( (fIndex<2) ? DigitizerDelay : SourceDelay );

                    RF.StartMeasure( msrPorts);
                    FloatM1D detectorPoint1Reading( numMsrPorts , 0.0);
                    FloatM1D sims1M1D( numMsrPorts, (double)MsrLevel1BelowMax); 

                    // average detector readings
                    FloatS detPower = 0.0;
                    int  detAvgNum = 1;
                    for( int a=0; a<detAvgNum; a++)
                    {
                        RF.ReadPower( msrPorts, detectorPoint1Reading, sims1M1D); 
                        if( TaskTrace ) cout << "\tdetPwr[" << a << "]=" << detectorPoint1Reading[SITE_1][0] << endl;
                        detPower += detectorPoint1Reading[SITE_1][0];
                    }
                    detPower /= (double)detAvgNum;
                    if( TaskTrace ) cout << "\tdetPower = " << detPower << endl;

                    FloatS IFDetectorGain   = 1; // dummy value since the absolute will fall out of the difference measurement
                    FloatS IFDetectorOffset = detPower;

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF );

                    // Remember reference readings
                    if( fIndex==0 )
                    {
                        referenceIFDetectorGain = IFDetectorGain;
                        referenceIFDetectorOffset = IFDetectorOffset;
                    }

                    // Calculate the delta detector factors
                    FloatS deltaIFDetectorGain   = referenceIFDetectorGain / IFDetectorGain ;
                    FloatS deltaIFDetectorOffset =   IFDetectorOffset - referenceIFDetectorOffset;

                    //----------------------------------------------
                    // Datalog cal factors
                    //----------------------------------------------
                    PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    FloatS dlogCond = (double)fIndex;  // frequency index = 1 to 100
                    FloatS dlogGainTarget=0.0, dlogLoLim=-10.0, dlogHiLim=+10.0;
                    StringS dlogComment = ""; 
                    double dlogGainValue = deltaIFDetectorGain;

                    unsigned int  dlogTestID = GetDlogTestID( 0, 2,  0,  (unsigned int)filterCombo, (unsigned int)digOption, (unsigned int)ampOption, 0, 0,  (unsigned int)fIndex );
                    FloatS dlogOffsetTarget=0.0;  dlogLoLim=-100.0, dlogHiLim=+100.0;
                    GetPWLTaskLimits( "CFDetOffsetDeltaFreq_dB", dlogCond, dlogOffsetTarget, dlogLoLim, dlogHiLim, dlogOffsetTarget, dlogLoLim, dlogHiLim );
                    double dlogOffsetValue = deltaIFDetectorOffset;
                    UnsignedS converterOption = 0;
                    GetDlogComment( dlogComment, "CalIFFreq DetDeltaCalFactor ", filterCombo, comboNameS, dsaCode, digOption, ampOption, converterOption, fIndex, ifFreqs[fIndex]  );
                    TaskPass &= pDatalogger-> DLog(  dlogTestID, 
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
                    if( ExpandedDatalog==true )
                    {
                        StringS dlogMessage =         StringS("                                      Det Level1 = ") + detectorPoint1Reading.GetText() + StringS(" dBm\n") 
                                                    + StringS("                                      Det Max    = ") + FloatS(maxDetLevel).GetText() + StringS(" dBm\n")                                                                              
                                                    + StringS("                                      Det Offset = ") + IFDetectorOffset.GetText() + StringS(" dBm\n")                                          
                                                    + StringS("                                      Ref Offset = ") + referenceIFDetectorOffset.GetText() + StringS(" dBm\n");                     
                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }


                    // Collect the plot data
                    if( fIndex>0) // don't plot the reference frequency
                    {
                        int xIndex = fIndex-1;
                        if( GetBrickAndModule( msrPorts, brick, module) )
                        {
                            // plot CF vs Freq for each Module. One per FilterCombo combo.
                            gArrayOfDetOffsetFilterComboPlotArrays[filterCombo][0][xIndex]                     = ifFreqs[fIndex];         // x-axis IF Frequency
                            gArrayOfDetOffsetFilterComboPlotArrays[filterCombo][moduleNum][xIndex]             = deltaIFDetectorOffset;        // y-axis Cal factor
                            gArrayOfDetOffsetFilterComboPlotArrays[filterCombo][gPortsPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                            gArrayOfDetOffsetFilterComboPlotArrays[filterCombo][gPortsPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit
                        }
                    }

                    // Save cal factors
                    if( TaskIsInCalMode==true )
                        SetDetDeltaFreqGainOffsetCalFactors(  msrPorts, diplexer, filter, ifFreqs[fIndex], dlogGainValue, dlogOffsetValue);

                    // Check for reset until generic datalogger or system throws an exception
                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

                } // for fIndex

                // Separate 100 frequencies in dataviewer
                pDatalogger->DLogTestMessage(0,"");

            } // if( EnableDetDeltaFreq )

		} // for ( filterCombo

	} // for ( RFCalPortFreqList::iterator calListIter...

    // Save a block of cal digitizerGainFactors
    if( TaskIsInCalMode==true )
    {
        if( TimeTrace ) cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        double timeStart=TIME.GetTimer();
        pRF32CalObj->Save( false );
        double timeFinish=TIME.GetTimer();
        if( TimeTrace ) cout << "Done: Saving Calfactors to Temp Calfile " << timeFinish-timeStart << "seconds" << endl << endl;
    }

	// plot all FilterCombo combinations
    if( TimeTrace ) cout << "Wait: Plotting" << endl;
    double timeStart=TIME.GetTimer();

    IntS filterCombo;
    for( filterCombo=0; filterCombo<gNumFilterComboPlotArrays; ++filterCombo)
    {
        bool isSelectedFilterCombo = ( SelectedFilterCombo==IntS((int)filterCombo)+1 );
        if( SelectedFilterCombo!=0  && !isSelectedFilterCombo ) 
        {
            continue;
        }

        RF_DSA dsaCode = (SelectedDSACode>0)   ? (RF_DSA)((int)SelectedDSACode-1) : RF_DSA_0_00_dB; 
        IntS ampOption = (SelectedAmpOption!=0) ? SelectedAmpOption : IntS(1) ; 
        IntS digOption = (SelectedDigOption!=0) ? SelectedDigOption : IntS(1) ; 
        IntS converterOption = (SelectedConvOption!=0) ? SelectedConvOption-1 : IntS(0);

        StringS comboNameS = gFilterComboArray[filterCombo].comboName;

        // Plot Digitizer Delta Gain CalFactors
        PlotFloatS2DArray(gArrayOfDigFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("CalIFFreqDeltaDigGain") + IntS((int)filterCombo).GetText(),          // plotFileName,
                          GetExternalName() + StringS("Cal: IFFreqDeltaDigGain - Dipl/Fltr") + (IntS(filterCombo) + 1).GetText()
                          + StringS(" (") + comboNameS + StringS(")")
                          + StringS(" dsa") + (IntS(dsaCode) + 1).GetText()
                          + StringS(" amp") + IntS(ampOption).GetText()
                          + StringS(" dig") + IntS(digOption).GetText()
                          + StringS(" adc") + IntS(converterOption + 1).GetText(),                         // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                            // XLabel,
                          StringS("Cal Factor(dB)"),                                                       // YLabel,
                          SystemIdentificationString,                                                      // Series Description
                          StringS("Mod_"),                                                                 // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigDeltaFreq);                                      // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

        // Plot Detector Delta Offset CalFactors
        IntS digFilter = gFilterComboArray[filterCombo].digfilter;
        if(digFilter==RF_DIG_BYPASS)
            PlotFloatS2DArray(gArrayOfDetOffsetFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("CalIFFreqDeltaDetOffset") + IntS((int)filterCombo).GetText(),          // plotFileName,
                          GetExternalName() + StringS("Cal: IFFreqDeltaDetOffset - Dipl/Fltr") + (IntS(filterCombo) + 1).GetText()
                          + StringS(" dsaCode") + (IntS(dsaCode) + 1).GetText()
                          + StringS(" det"),                                                                // plotTitle,
                          StringS("IF LoOffsetFrequency(Hz)"),                                              // XLabel,
                          StringS("Cal Factor(dB)"),                                                        // YLabel,
                          SystemIdentificationString,                                                       // Series Description
                          StringS("Mod_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDetDeltaFreq);                                       // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
                                                                                                            // Statistic
        if(DebugIFFreq!=0.0)
        {
            if( EnablePlotDigDeltaFreq==true)
                StatisticsOfFloatS2DArray( gArrayOfDigFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal );
            if( (EnablePlotDetDeltaFreq==true) && (digFilter==RF_DIG_BYPASS) )
            {
                StatisticsOfFloatS2DArray( gArrayOfDetGainFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal );
                StatisticsOfFloatS2DArray( gArrayOfDetOffsetFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal );
            }
        }

    }// for( int pathIndex...

    // Plot AmpDigOption Delta Gain CalFactors
    RF_DSA dsaCode;
    if ( SelectedFilterCombo<NUM_FILTER_COMBOS)
        IntS filterCombo = SelectedFilterCombo;
    RFPortDiplexerS diplexer = gFilterComboArray[filterCombo].diplexer;
    RFPortFilterS filter   = gFilterComboArray[filterCombo].filter;
    IntS digfilter = gFilterComboArray[filterCombo].digfilter;
    // Set DSA settings: RF_DSA_0_00_dB to RF_DSA_31_75_dB
    if ( SelectedDSACode<=RF_DSA_31_75_dB )
        dsaCode = (RF_DSA)((int)SelectedDSACode);
    else
        dsaCode	= RF_DSA_0_00_dB;
    double dsaAtten = (double)(dsaCode-RF_DSA_0_00_dB) / 4.0;

    for ( int mod=0; mod<gNumModPlotArrays; mod++)
    {
        PlotFloatS2DArray( gArrayOfAmpDigPlotArrays[mod], gAmpDigPlotWidth, gPlotLength, gPlotArrayEmptyVal,  
                           StringS("CalIFFreqDeltaDataMod")+ IntS(mod).GetText(),								// plotFileName,
                           GetExternalName() + StringS(": IF Freq Digitizer Delta Gain Cal - Module") + IntS(mod+1).GetText() 
                           + StringS("diplexer") + IntS((int)diplexer+1).GetText() 
                           + StringS("filter") + IntS((int)filter+1).GetText() 
                           + StringS("digfilter") + IntS((int)digfilter).GetText() 
                           + StringS("dsaCode") + IntS(dsaCode+1).GetText(),							     // plotTitle,
                           StringS("Frequency(Hz)"),														 // XLabel,
                           StringS("Delta Gain Cal Factors(dB)"),											 // YLabel,
                           StringS("Tester,Time&Date"),														 // Series Description
                           StringS("AmpDig_"),																 // SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDigDeltaFreq );										 // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 
    }

    double timeFinish=TIME.GetTimer();
    if( TimeTrace ) cout << "Done: Plotting " << timeFinish-timeStart << "seconds" << endl << endl;

	// restore cal mode
	pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );

    // mark task end time
    EndTaskTimeTrace();

} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalScalarMeasureIFFreq::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

	// Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	if( TaskTrace ) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RF32CalScalarMeasureIFFreq::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

	GetCharParameters();
}

void RF32CalScalarMeasureIFFreq::GetCharParameters()
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter("SelectedModule", SelectedModule) ) cout << "Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_MODULE"; SelectedModule = GetInt_OpVar(OpVarName); }
    if( SelectedModule < 0 || SelectedModule > 8 ) SelectedModule = 0;
    if( TaskTrace || SelectedModule != 0 ) cout << "SelectedModule = " << SelectedModule <<  endl;

    if( !GetCharParameter("SelectedFilterCombo", SelectedFilterCombo) ) cout << "Internal Error: Characaterization Parameter SelectedFilterCombo not found, defaulting to " << SelectedFilterCombo << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FLTR_COMBO"; SelectedFilterCombo = GetInt_OpVar(OpVarName); }
    if( SelectedFilterCombo < 0 || SelectedFilterCombo > 11 ) SelectedFilterCombo = 0;
    if( TaskTrace || SelectedFilterCombo != 0 )	cout << "SelectedFilterCombo = " << SelectedFilterCombo <<  endl;

    if( !GetCharParameter("SelectedDSACode", SelectedDSACode) ) cout << "Internal Error: Characaterization Parameter SelectedDSACode not found, defaulting to " << SelectedDSACode << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_DSA"; SelectedDSACode = GetInt_OpVar(OpVarName); }
    if( SelectedDSACode < 0 || SelectedDSACode > 128 ) SelectedDSACode = 0;
    if( TaskTrace || SelectedDSACode != 32 )	cout << "SelectedDSACode = " << SelectedDSACode <<  endl;

    if( !GetCharParameter("SelectedAmpOption", SelectedAmpOption) ) cout << "Internal Error: Characaterization Parameter SelectedAmpOption not found, defaulting to " << SelectedAmpOption << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_AMP"; SelectedAmpOption = GetInt_OpVar(OpVarName); }
    if( SelectedAmpOption < 0 || SelectedAmpOption > 2 ) SelectedAmpOption = 0;
    if( TaskTrace || SelectedAmpOption != 0 )	cout << "SelectedAmpOption = " << SelectedAmpOption <<  endl;

    if( !GetCharParameter("SelectedDigOption", SelectedDigOption) ) cout << "Internal Error: Characaterization Parameter SelectedDigOption not found, defaulting to " << SelectedDigOption << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_DIG"; SelectedDigOption = GetInt_OpVar(OpVarName); }
    if( SelectedDigOption < 0 || SelectedDigOption > 6 ) SelectedDigOption = 0;
    if( TaskTrace || SelectedDigOption != 0 )	cout << "SelectedDigOption = " << SelectedDigOption <<  endl;

    if( !GetCharParameter("SelectedConvOption", SelectedConvOption) ) cout << "Internal Error: Characaterization Parameter SelectedConvOption not found, defaulting to " << SelectedConvOption << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_CONV"; SelectedConvOption = GetInt_OpVar(OpVarName); }
    if( SelectedConvOption < 0 || SelectedConvOption > 2 ) SelectedConvOption = 0;
    if( TaskTrace || SelectedConvOption != 0 )	cout << "SelectedConvOption = " << SelectedConvOption <<  endl;

    if( !GetCharParameter("SelectedIFFreqNum", SelectedIFFreqNum) ) cout << "Internal Error: Characaterization Parameter SelectedIFFreqNum not found, defaulting to " << SelectedIFFreqNum << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FREQ_NUM"; SelectedIFFreqNum = GetInt_OpVar(OpVarName); }
    if( SelectedIFFreqNum < 0 || SelectedIFFreqNum > 100 ) SelectedIFFreqNum = 0;
    if( TaskTrace || SelectedIFFreqNum != 0 )	cout << "SelectedIFFreqNum = " << SelectedIFFreqNum <<  endl;

    if( !GetCharParameter("EnableDigDeltaFreq", EnableDigDeltaFreq) ) cout << "Internal Error: Characaterization Parameter EnableDigDeltaFreq not found, defaulting to " << EnableDigDeltaFreq << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE"; EnableDigDeltaFreq = GetBoolOpVar(OpVarName); }
    if( TaskTrace || EnableDigDeltaFreq != true )	cout << "EnableDigDeltaFreq = " << EnableDigDeltaFreq <<  endl;

    if( !GetCharParameter("EnableDetDeltaFreq", EnableDetDeltaFreq) ) cout << "Internal Error: Characaterization Parameter EnableDetDeltaFreq not found, defaulting to " << EnableDetDeltaFreq << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE"; EnableDetDeltaFreq = GetBoolOpVar(OpVarName); }
    if( TaskTrace || EnableDetDeltaFreq != true )	cout << "EnableDetDeltaFreq = " << EnableDetDeltaFreq <<  endl;

    if( !GetCharParameter("EnablePlotDigDeltaFreq", EnablePlotDigDeltaFreq) ) cout << "Internal Error: Characaterization Parameter EnablePlotDigDeltaFreq not found, defaulting to " << EnablePlotDigDeltaFreq << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE_PLOT"; EnablePlotDigDeltaFreq = GetBoolOpVar(OpVarName); }
    if( TaskTrace || EnablePlotDigDeltaFreq != false )	cout << "EnablePlotDigDeltaFreq = " << EnablePlotDigDeltaFreq <<  endl;

    if( !GetCharParameter("EnablePlotDetDeltaFreq", EnablePlotDetDeltaFreq) ) cout << "Internal Error: Characaterization Parameter EnablePlotDetDeltaFreq not found, defaulting to " << EnablePlotDetDeltaFreq << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE_PLOT"; EnablePlotDetDeltaFreq = GetBoolOpVar(OpVarName); }
    if( TaskTrace || EnablePlotDetDeltaFreq != false )	cout << "EnablePlotDetDeltaFreq = " << EnablePlotDetDeltaFreq <<  endl;

    if( !GetCharParameter("DebugIFFreq", DebugIFFreq) ) cout << "Internal Error: Characaterization Parameter DebugIFFreq not found, defaulting to " << DebugIFFreq << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_DEBUG_FREQ"; DebugIFFreq = GetFloatOpVar(OpVarName); }
    if( TaskTrace || DebugIFFreq != 0.0 )	cout << "DebugIFFreq = " << DebugIFFreq <<  endl;

    if( !GetCharParameter("MsrLevel1BelowMax", MsrLevel1BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar(OpVarName); }
    if( TaskTrace || MsrLevel1BelowMax != 6.0 ) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter("MsrLevel2BelowMax", MsrLevel2BelowMax) ) cout << "Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar(OpVarName); }
    if( TaskTrace || MsrLevel2BelowMax != 12.0 ) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

    if( !GetCharParameter("OverrideCalMode", OverrideCalMode) ) cout << "Internal Error: Characaterization Parameter OverrideCalMode not found, defaulting to " << OverrideCalMode << endl;
    if( UseOpToolOpVars ) // TODO: remove when characterization parameters are editable in the TestTool.
    { OpVarName = "SCA_MEAS_IFFREQ_CALMODE"; OverrideCalMode = GetInt_OpVar(OpVarName); }
    if( OverrideCalMode < 0 || OverrideCalMode > 2 ) OverrideCalMode = 0;
    if( TaskTrace || OverrideCalMode != 0 ) cout << "OverrideCalMode = " << OverrideCalMode <<  endl;
    // Override TaskIsInCalMode
    if( OverrideCalMode == 1 )
    {
        TaskIsInCalMode = true;
    }
    else if( OverrideCalMode == 2 )
    {
        TaskIsInCalMode = false;
        TaskPass = false;
    }

} // GetCharParameters()

void RF32CalScalarMeasureIFFreq::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
	if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetTaskParameters()" << endl;

	TaskIsInCalMode = false;	// false=verify mode  
	if( !GetTaskParameter( "TaskIsInCalMode", TaskIsInCalMode, TaskIsInCalMode) )
		cout << "Shouldn't get here: Characterization parameter TaskIsInCalMode missing from XML file." << endl;
	if( TaskTrace )	cout << "TaskIsInCalMode = " << TaskIsInCalMode << endl;

} // GetTaskParameters()


void RF32CalScalarMeasureIFFreq::SetDigDeltaFreqGainCalFactors(  const PinML& msrPort, const RFPortDiplexerS& diplexer, const RFPortFilterS& filter, const IntS& ampOption, const FloatS hbFilterFreqS, const PinML& digPin, const double sampleFreq, const FloatS& ifFreq, const FloatS& deltaFreqCalValue)
{
	RF_BRICK brick = RF_BRICK_NONE;
	RF_MODULE module = RF_MODULE_NONE;
	RFIFAmpSelectionS ampSelection; 
    FloatS sampleFreqS = sampleFreq;           
	if( ampOption==1 )
		ampSelection = OPAMP_SELECTION;
	else
		 ampSelection = GAIN_BLOCK_SELECTION;
	if( GetBrickAndModule( msrPort, brick, module  ) )
	{
		pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, module, brick, diplexer, filter, ampSelection, digPin, hbFilterFreqS, sampleFreqS, ifFreq, deltaFreqCalValue); 
	}
}

void RF32CalScalarMeasureIFFreq::SetDetDeltaFreqGainOffsetCalFactors(  const PinML& msrPort, const RFPortDiplexerS& diplexer, const RFPortFilterS& filter, const FloatS& ifFreq, const FloatS& deltaGainCalValue, const FloatS& deltaOffsetCalValue)
{
	RF_BRICK brick = RF_BRICK_NONE;
	RF_MODULE module = RF_MODULE_NONE;
	if( GetBrickAndModule( msrPort, brick, module  ) )
	{
		//void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFPortDiplexerS Diplexer, const RFPortFilterS Filter, const FloatS IFrequency, const FloatS gainCalValue, const FloatS offsetCalValue, const BoolS calFactorPassed = UTL_VOID);
		pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET, module, brick, diplexer, filter, ifFreq, deltaGainCalValue, deltaOffsetCalValue); 
	}
}


void RF32CalScalarMeasureIFFreq::GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
													const UTL::StringS &description,    // Describe the test
													const IntS& filterCombo,
													const StringS& comboNameS,    		
													const RFDSAS& dsaCode,
													const UnsignedS& digOption,
													const UnsignedS& ampOption,
                                                    const UnsignedS& converterOption,
                                                    const int fIndex,
													const FloatS ifFreq
													)
	{
			dlogComment  = 	description 
				+ StringS(" FilterCombo") + (filterCombo+1).GetText()
				+ StringS(" (") + comboNameS + StringS(")")
				+ StringS(" dsa")  + (UnsignedS(dsaCode)+1).GetText();
            dlogComment +=  StringS(" adc") + (UnsignedS(converterOption)+1).GetText();
            if( ampOption>0 )
				dlogComment +=  StringS(" amp") + UnsignedS(ampOption).GetText(); 

            if(digOption>0) 
                dlogComment +=  StringS(" dig")  + (UnsignedS(digOption).GetText());
            else
                dlogComment += (StringS(" det"));
            dlogComment +=StringS(" freq")  + IntS(fIndex).GetText() + StringS("=") + ifFreq.GetText();
	}

// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.SetDebug( RF_DEBUG_OFF );


UDSTASK_CLASS(RF32CalScalarMeasureIFFreq)


