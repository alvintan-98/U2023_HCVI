// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureIFFreq.cpp
// Description: RF32 DCV source file
// 

#include "RF32VerifyScalarMeasureIFFreq.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

static double gPlotArrayEmptyVal = 0.0;
static int gPortsPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gPlotLength = 128;     // frequencies per diplexerfilter combination
static int gNumFilterComboPlotArrays = NUM_CALIBRATED_FILTER_COMBOS; // 11
static int gNumModPlotArrays = 8;      // 4 modules x 2 bricks = 8 
static int gDigPlotWidth = 19;       // 0=Xaxis, 1..6=Dig(ConvLS), 11..16=Dig(ConvHS) 17=LoLimit, 18=HiLimits
										    
static FloatS2D gDigFilterCombo1PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo2PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo3PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo4PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo5PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo6PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo7PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo8PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo9PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo10PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDigFilterCombo11PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDigFilterComboPlotArrays(gNumFilterComboPlotArrays);

static FloatS2D gDetFilterCombo1PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo2PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo3PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo4PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo5PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo6PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo7PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo8PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo9PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo10PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gDetFilterCombo11PlotArray(gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfDetFilterComboPlotArrays(gNumFilterComboPlotArrays);

static FloatS2D gFreqDig1PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig2PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig3PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig4PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig5PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig6PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig7PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static FloatS2D gFreqDig8PlotArray(gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal);
static ArrayOfFloatS2D gArrayOfFreqDigPlotArrays(gNumModPlotArrays);

extern gFilterCombo gFilterComboArray[NUM_FILTER_COMBOS];
/*
See RF32Base.cpp & .h
struct gFilterCombo
{
	RFPortDiplexerS diplexer;
	RFPortFilterS filter;
	double minFreq;
	double cutoffFreq; 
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
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ, minFreq2, 200.0e6,  "DPLX 200MHz, LPF 200MHz", 16000.0, RF_DIG_BYPASS },
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  100.0e6, 194.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 150MHz", 16000.0, RF_DIG_FLT_1 },  // HBIRD Rev 03 Board, minfreq=0.9xminfreq, maxfreq = 1.05xcutoff
                                                                                                                                  
    { RF_PORT_DIPLEXER_200MHZ, RF_PORT_FILTER_LP_200MHZ,  250.0e6, 350.0e6,  "DPLX 200MHz, LPF 200MHz, BPF 300MHz", 16000.0, RF_DIG_FLT_2 },  // HBIRD Rev 03 Board not calibrated at this time since RF32 IF doesn't go above 200MHz yet, but store zero in calfactors.

    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_50MHZ,   minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 50MHz ", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_100MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 100MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_7MHZ,   RF_PORT_FILTER_LP_200MHZ,  minFreq2, 7.0e6,   "DPLX 7MHz,   LPF 200MHz", 8000.0, RF_DIG_BYPASS },   // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_100MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 100MHz", 16000.0, RF_DIG_BYPASS },  // not calibrated, but store zero in calfactors
    { RF_PORT_DIPLEXER_50MHZ,  RF_PORT_FILTER_LP_200MHZ,  minFreq2, 50.0e6,  "DPLX 50MHz,  LPF 200MHz", 16000.0, RF_DIG_BYPASS }   // not calibrated, but store zero in calfactors

};
*/

void RF32VerifyScalarMeasureIFFreq::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter( "SelectedModule",          "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter( "SelectedFilterCombo",     "0 = All combinations, Num = Diplexer/Filter combination 1=7/1, 2=7/25, 3=50/1, 4=50/25, 5=50/50, 6=200/1, 7=200/25, 8=200/50, 9=200/100, 10=200/200, 11=200/200/35..200.", IntS(0));
    AddCharParameter( "SelectedDSACode",         "0 = All DSA Codes, Num = DSA Enum 1=0..128=127.", IntS(0));
    AddCharParameter( "SelectedDigOption",       "0 = All DigOptions, Num = DigOption 1=Dig1, 2=Dig2, 3=Dig3, 4=Dig4, 5=Dig5, 6=Dig6.", IntS(0));
    AddCharParameter( "SelectedIFFreqNum",       "0 = All IF Freqs, Num = FreqNum 1..100.", IntS(0));
    AddCharParameter( "SelectedFreqIncrement",   "0 = 8, Num = Increment 1..8.", IntS(8));
    AddCharParameter( "DebugIFFreq",             "When not 0.0, the single Frequency used to assess repeatability 100 times.", FloatS(0.0));
    AddCharParameter( "EnableDigFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter( "EnableDetFreq",      "TRUE=Enable Delta IF Freq SubTask.", BoolS(true));
    AddCharParameter( "EnablePlotDigFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDetFreq",  "TRUE=Enable Delta IF Freq Plotting.", BoolS(false));
    AddCharParameter( "MsrLevel1BelowMax",       "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter( "MsrLevel2BelowMax",       "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(9.0));

    gArrayOfDigFilterComboPlotArrays[0] = gDigFilterCombo1PlotArray;
    gArrayOfDigFilterComboPlotArrays[1] = gDigFilterCombo2PlotArray;
    gArrayOfDigFilterComboPlotArrays[2] = gDigFilterCombo3PlotArray;
    gArrayOfDigFilterComboPlotArrays[3] = gDigFilterCombo4PlotArray;
    gArrayOfDigFilterComboPlotArrays[4] = gDigFilterCombo5PlotArray;
    gArrayOfDigFilterComboPlotArrays[5] = gDigFilterCombo6PlotArray;
    gArrayOfDigFilterComboPlotArrays[6] = gDigFilterCombo7PlotArray;
    gArrayOfDigFilterComboPlotArrays[7] = gDigFilterCombo8PlotArray;
    gArrayOfDigFilterComboPlotArrays[8] = gDigFilterCombo9PlotArray;
    gArrayOfDigFilterComboPlotArrays[9] = gDigFilterCombo10PlotArray;
    gArrayOfDigFilterComboPlotArrays[10] = gDigFilterCombo10PlotArray;

    gArrayOfDetFilterComboPlotArrays[0] = gDetFilterCombo1PlotArray;
    gArrayOfDetFilterComboPlotArrays[1] = gDetFilterCombo2PlotArray;
    gArrayOfDetFilterComboPlotArrays[2] = gDetFilterCombo3PlotArray;
    gArrayOfDetFilterComboPlotArrays[3] = gDetFilterCombo4PlotArray;
    gArrayOfDetFilterComboPlotArrays[4] = gDetFilterCombo5PlotArray;
    gArrayOfDetFilterComboPlotArrays[5] = gDetFilterCombo6PlotArray;
    gArrayOfDetFilterComboPlotArrays[6] = gDetFilterCombo7PlotArray;
    gArrayOfDetFilterComboPlotArrays[7] = gDetFilterCombo8PlotArray;
    gArrayOfDetFilterComboPlotArrays[8] = gDetFilterCombo9PlotArray;
    gArrayOfDetFilterComboPlotArrays[9] = gDetFilterCombo10PlotArray;
    gArrayOfDetFilterComboPlotArrays[10] = gDetFilterCombo10PlotArray;

    gArrayOfFreqDigPlotArrays[0] = gFreqDig1PlotArray;
    gArrayOfFreqDigPlotArrays[1] = gFreqDig2PlotArray;
    gArrayOfFreqDigPlotArrays[2] = gFreqDig3PlotArray;
    gArrayOfFreqDigPlotArrays[3] = gFreqDig4PlotArray;
    gArrayOfFreqDigPlotArrays[4] = gFreqDig5PlotArray;
    gArrayOfFreqDigPlotArrays[5] = gFreqDig6PlotArray;
    gArrayOfFreqDigPlotArrays[6] = gFreqDig7PlotArray;
    gArrayOfFreqDigPlotArrays[7] = gFreqDig8PlotArray;
 }

void RF32VerifyScalarMeasureIFFreq::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32VerifyScalarMeasureIFFreq::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

     // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // local variables
    double nomLOOffsetFreq = 1.101e6;

    // clear plot arrays
    for( int dfi=0; dfi<gNumFilterComboPlotArrays; dfi++)
        for( int pi=0; pi<gPortsPlotWidth; pi++)
            for( int fi=0; fi<gPlotLength; fi++)
            {
                gArrayOfDigFilterComboPlotArrays[dfi][pi][fi] = gPlotArrayEmptyVal;
                gArrayOfDetFilterComboPlotArrays[dfi][pi][fi] = gPlotArrayEmptyVal;
            }
   for( int mi=0; mi<gNumModPlotArrays; mi++)
       for( int dpi=0; dpi<gDigPlotWidth; dpi++)
           for( int fi=0; fi<gPlotLength; fi++)
            gArrayOfFreqDigPlotArrays[mi][dpi][fi] = gPlotArrayEmptyVal;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

	// Get Task Parameters
	GetTaskParameters();

	// Get Characterization Parameters 
	GetCharParameters();

  //Set to Serial measurement mode
  PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
  pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time
	// Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
	//       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

  /////////////////////////////////////
  // Scalar Source RF Ref Measurements
  /////////////////////////////////////

  pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_DigFreq" ); // TOO: move to method

  FloatS msrLevelBelowMax = MeasureLevelBelowMax; 
  RF_SRC_REF_MODE srcRefMode = RF_SRC_REF_MODE_SCA_VRF;
  double lockFreq = 10.0e6;
  double lockLevel = 0.0;
  RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
  bool doIFRefRFDiagFreqOnly = true;
  MeasureSrcRefLevels( srcRefMode, msrLevelBelowMax, lockLevel, lockFreq, true, int(SelectedModule), doIFRefRFDiagFreqOnly );
  RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); // turn off the use of nominal cal factors

  ///////////////////////////////////////
  // Scalar Measure IF Error Verification
  ///////////////////////////////////////

	// Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
	if( TaskTrace )	cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);" << endl;
	pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
	UnsignedS numPinSets = pCalList->size();
	if( TaskTrace )	cout << "numPinSets(one per portmodule) = " << numPinSets <<  endl;
	if( numPinSets<1 )
		throw TaskIncompleteException( "VrfScaMeasIFFreq Cal Port List Has No Ports" );

	// Open the AutoCalLoadBoard for use if it is not open
	if( TaskTrace )	cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "VrfScaMeasIFFreq Auto Cal Loadboard Not Open" );

	RF_BRICK brick = RF_BRICK_NONE; 
	RF_MODULE module = RF_MODULE_NONE;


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
			throw TaskIncompleteException( "VrfScaMeasIFFreq numMsrPorts must be 1" );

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
        RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
		RF.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE);
		RF.ResolveSetup("Setup");

		if( !RFDIAG.GetSetupResolved() )		//if valid digOption
			throw TaskIncompleteException( "VrfScaMeasIFFreq Invalid Digitizer Resolve Setup" );

		PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        if( TaskTrace ) cout << "digPins=" << digPins << endl;

		// Define looping index variables
		RF_RCV_PATH      path = RF_RCV_PATH_4; // was RF_RCV_PATH_1;
		RF_PORT_DIPLEXER diplexer=RF_PORT_DIPLEXER_7MHZ;
		RF_PORT_FILTER   filter=RF_PORT_FILTER_BP_1MHZ;
        RF_DIG_FILTER     digfilter=RF_DIG_FLT_1;
        StringS comboNameS = "";

		FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);
        IntS             filterCombo = 0;
		FloatS referenceIFDetectorGain = 0.0;
		FloatS referenceIFDetectorOffset = 0.0;

        // Set RF Hardware to a know default condition 
        RF.Initialize(RF_INITIALIZE_PARTIAL);

		// Connect source to measure through the loadboard
        if( ExpandedDatalog ) cout << "RF.ConnectAutoCalLoadBoard( srcPorts,msrPorts, RF_AUTOCAL_THRU_10DB);" << endl;
		RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait( ALBConnectDelay ); 

        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
		FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9; 
		FloatM1D freqsM1D(numMsrPorts) ;
		freqsM1D = double(freqS);  // each port is at the same frequency 
		if( TaskTrace )	cout << "freqsM1D = " << freqsM1D << endl;

        // Get autocal loadboard thru magnitude factors 
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqsM1D );		
        if( TaskTrace )	cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        // Determine Max Measure Input Level for the Path
        double maxMsrLevel = RFDIAG.GetMeasureMaxLevel(path, freqS); 
        if( TaskTrace ) cout << "maxMsrLevel = " << maxMsrLevel << endl;

        double maxSourceLevel =  MaxSourceLevel; // 4.0;
        double nom10dBThru = 10.0;
        FloatM1D nom10dBThruM1D( numMsrPorts,nom10dBThru);

        // Determine Point1 source Levels 
        double msrPoint1Level = maxMsrLevel - double(MsrLevel1BelowMax);
        double srcPoint1Level = msrPoint1Level + nom10dBThru;
        if( srcPoint1Level > MaxSourceLevel) srcPoint1Level = MaxSourceLevel;
        FloatM1D srcPoint1LevelsM1D(numMsrPorts, srcPoint1Level);
        if( TaskTrace ) cout << "srcPoint1LevelsM1D = " << srcPoint1LevelsM1D << endl;

        // Determine Point1 measure levels
        FloatM1D msrPoint1LevelsM1D(numMsrPorts); 
        msrPoint1LevelsM1D = srcPoint1LevelsM1D - nom10dBThru; 
        if( TaskTrace )	cout << "msrPoint1LevelsM1D = " << msrPoint1LevelsM1D << endl;

        // Determine the Point1 corrected source Point1 level
        unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzNum>7999 ) mHzNum=7999;
        unsigned int srcPortNum = GetChanFromPinM( srcPorts[0] ); if( srcPortNum<1 || srcPortNum>32 ) srcPortNum = 0;
       // int srcLevel1Num = (int)(srcPoint1LevelsM1D[SITE_1][0]);
        int srcLevel1Num = (int)(maxMsrLevel + nom10dBThru - double(MeasureLevelBelowMax) );
        if( TaskTrace ) cout << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << srcLevel1Num << ");" << endl;
        double correctLevel = GetScaSrcRefTable(srcPortNum,mHzNum,srcLevel1Num);
        FloatM1D correctedSrcPoint1LevelM1D( numMsrPorts,  correctLevel - double(MsrLevel1BelowMax-MeasureLevelBelowMax) );
        if( TaskTrace ) cout << "correctedSrcPoint1LevelM1D = " << correctedSrcPoint1LevelM1D << endl; 

        // Determine the Point1 Corrected Measure Input Level
        FloatM1D correctedMsrPoint1LevelM1D(numMsrPorts);
        correctedMsrPoint1LevelM1D = correctedSrcPoint1LevelM1D + lb_s12MagsM1D;
        if( TaskTrace ) cout << "correctedMsrPoint1LevelM1D = " << correctedMsrPoint1LevelM1D << endl; 


        // Determine Point2 source Levels 
        double msrPoint2Level = maxMsrLevel - double(MsrLevel2BelowMax);
        double srcPoint2Level = msrPoint2Level - nom10dBThru;
        if( srcPoint2Level > MaxSourceLevel) srcPoint2Level = MaxSourceLevel;
        FloatM1D srcPoint2LevelsM1D( numMsrPorts, srcPoint2Level);
        if( TaskTrace ) cout << "srcPoint2LevelsM1D = " << srcPoint2LevelsM1D << endl;

        // Determine Point1 measure levels
        FloatM1D msrPoint2LevelsM1D(numMsrPorts);
        msrPoint2LevelsM1D = srcPoint2LevelsM1D - nom10dBThru; 
        if( TaskTrace )	cout << "msrPoint2LevelsM1D = " << msrPoint2LevelsM1D << endl;

        // Determine the Point2 corrected source level
        FloatS Point2BelowPoint1S =  MsrLevel1BelowMax - MsrLevel2BelowMax;
        double Point2BelowPoint1 = Point2BelowPoint1S;
        FloatM1D Point2BelowPoint1M1D( numMsrPorts, Point2BelowPoint1 );
        FloatM1D correctedSrcPoint2LevelM1D = correctedSrcPoint1LevelM1D - Point2BelowPoint1M1D ;
        if( TaskTrace ) cout << "Point2BelowPoint1M1D = " << Point2BelowPoint1M1D << endl; 
        if( TaskTrace ) cout << "correctedSrcPoint2LevelM1D = " << correctedSrcPoint2LevelM1D << endl; 

        // Determine the Point2 Corrected Measure Input Level
        FloatM1D correctedMsrPoint2LevelM1D(numMsrPorts);
        correctedMsrPoint2LevelM1D = correctedSrcPoint2LevelM1D + lb_s12MagsM1D;
        if( TaskTrace ) cout << "correctedMsrPoint2LevelM1D = " << correctedMsrPoint2LevelM1D << endl; 


        //Get the Digitzer Error limits
        float freq = freqS;
        if( TaskTrace ) cout << "freq = " << freq << endl;
        float msrLvl =   msrPoint1Level;
        if( TaskTrace ) cout << "msrLvl = " << msrLvl << endl;

        FloatS ScaMsrTol = RF32MeasureVerifyGetTolerance( freq, msrLvl );
        if( TaskTrace ) cout << "ScaMsrTol = " << ScaMsrTol << endl;

        FloatS IFFreqDigTolAdder = 0.0;  // This additional tolerance will be added to the RF freq/level SVM limit to create the IFFreq limit
        GetTaskParameter( "IFFreqDigTolAdder", IFFreqDigTolAdder, IFFreqDigTolAdder);
        if( TaskTrace ) cout << "IFFreqDigTolAdder = " << IFFreqDigTolAdder << endl;

        FloatS dlogNomTarget = 0.0;
        FloatS dlogNomLoLim  = -ScaMsrTol - IFFreqDigTolAdder; 
        if( TaskTrace ) cout << "dlogNomLoLim = " << dlogNomLoLim << endl;
        FloatS dlogNomHiLim  = +ScaMsrTol + IFFreqDigTolAdder; 
        if( TaskTrace ) cout << "dlogNomHiLim = " << dlogNomHiLim << endl;

        FloatS IFFreqDigCombo11CutoffTol = 2.0;  // This additional tolerance is added or subtracted to the nom to get the limits greater than 191MHz for combo11
        GetTaskParameter( "IFFreqDigCombo11CutoffTol", IFFreqDigCombo11CutoffTol, IFFreqDigCombo11CutoffTol);
        if( TaskTrace ) cout << "IFFreqDigCombo11CutoffTol = " << IFFreqDigCombo11CutoffTol << endl;

		// -------------------------------------------------------------------------------------------------------------------------------------------------------------
		// Lock the source path to match what was done in the MeasureSrcRefLevels routine
		// -------------------------------------------------------------------------------------------------------------------------------------------------------------
		FloatM1D lockFreqM1D( numMsrPorts, lockFreq );
		FloatM1D srcPathLockLevelsM1D( numMsrPorts, lockLevel );

		if( TaskTrace )	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
		RF.SetSource( srcPorts, srcPathLockLevelsM1D, lockFreqM1D);
		RF.SetPathMode(srcPorts, RF_PATH_LOCKED);

        ////////////////////////////
		// CW IF FREQ ERROR
		////////////////////////////

		// Loop through IF Diplexer/Filter combinations:     
		// diplexer settings: RF_PORT_DIPLEXER_7MHZ, RF_PORT_DIPLEXER_50MHZ,RF_PORT_DIPLEXER_200MHZ,RF_PORT_DIPLEXER_BYPASS,RF_PORT_DIPLEXER_NUM
		// filter settings:   RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM
        for( filterCombo=0; filterCombo<NUM_CALIBRATED_FILTER_COMBOS; ++filterCombo )
        {
            // Determine the diplexer and filters used for this combination
            diplexer = gFilterComboArray[filterCombo].diplexer;
            filter   = gFilterComboArray[filterCombo].filter;
            digfilter   = gFilterComboArray[filterCombo].digfilter;
            comboNameS   = gFilterComboArray[filterCombo].comboName;

            // Determine the digitizer filter settings
            DSPFilterTypeS digFilterType = DSP_FILTER_BYPASS; 
            FloatS digFilterFreq = 50.0e6; 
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
                    digFilterFreq = 200.0e6;
                }            
            }
            else
            {
                // DIGHSB doesn't use digFilterType or digFilterFreq
            }

            // Skip HB_FILTER_120 and 250 if digitizer not HB
            if( !IsDIGHB && (digfilter!=RF_DIG_BYPASS))
            {
                if( TaskTrace ) cout << "Skipping FilterCombo " << IntS((int)filterCombo) << " with DIGHSB " <<endl;
                continue;
            }

            // Skip diplexer/filter combination if not selected
            bool isSelectedFilterCombo = ( SelectedFilterCombo==IntS( (int)filterCombo)+1 );
            if( SelectedFilterCombo!=0 && !isSelectedFilterCombo )
            {
                cout << "Skipping FilterCombo " << IntS((int)filterCombo) << endl;
                continue;
            }

            if( TaskTrace ) cout << "---------------------------------------------filterCombo = " << filterCombo << "---------------------------" << endl;

            // Determine the frequencies for this diplexer/filter combination
            double minFreq = gFilterComboArray[filterCombo].minFreq;
            double cutoffFreq = gFilterComboArray[filterCombo].cutoffFreq;
            StringS comboName = gFilterComboArray[filterCombo].comboName;
            double incFreq = gFilterComboArray[filterCombo].incFreq;
            const int numIfFreqs = gPlotLength; // 128
            double ifFreqs[numIfFreqs+1];

            FillCalIFFreqArray( ifFreqs, numIfFreqs, nomLOOffsetFreq, incFreq, filterCombo, DebugIFFreq, cutoffFreq, minFreq);

            if( EnableDigFreq )
            {
                ///////////////////////////
                // DIGITIZER FREQ ERROR
                ///////////////////////////

                pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_DigFreq" ); 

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
                    RF.DefineSetup("SetupDigFreq", srcPorts, RF_SOURCE_CW);
                    RFDIAG.DefineSetup("SetupDigFreq", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                    RFDIAG.ResolveSetup("SetupDigFreq");

                    // Skip digOptions that are not valid
                    if( !RFDIAG.GetSetupResolved() )
                    {
                        if( ExpandedDatalog ) cout << "Digitizer Option " << digOption << " Cal: Not Required" << endl;
                        continue;
                    }
                    digPins =  RFDIAG.GetDIGPins(msrPorts);
                    if( TaskTrace ) cout << "digOption=" << digOption << endl;

                    // Set sources
                    if( TaskTrace )	cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << freqsM1D << ");" << endl;
                    RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqsM1D);

                    // loop through the Converters Options
                    for( UnsignedS converterOption=0; converterOption<(EnableHBHS?2:1); ++converterOption )
                    {
                        if( TaskTrace ) cout << "\tconverterOption=" << converterOption << endl;

                        bool using1MHzBPFilter = false;
                        int startFIndex =  2;
                        if( filterCombo==0 || filterCombo==2 || filterCombo==5 )
                        {
                            using1MHzBPFilter = true;
                            startFIndex =  3;
                        }
                        if( filterCombo==10 ) startFIndex =  5;

                            // Loop through the IF frequencies
                            bool setDigitizerWasCalled = false; // has to be called the first time through the loop
                            int fIncr = SelectedFreqIncrement;  // 1..8
                            for( int fIndex = startFIndex; fIndex<=numIfFreqs; fIndex=fIndex+fIncr )
                            {
                                bool isSelectedFreq = ( SelectedIFFreqNum==IntS((int)fIndex) );
                                if( SelectedIFFreqNum!=0 && !isSelectedFreq ) 
                                {
                                    cout << "Skipping FreqNum " << IntS((int)fIndex+1) << endl;
                                    continue;
                                }

                                // Verify only frequencies between min frequency and cutoff frequency
                                if( (ifFreqs[fIndex] > cutoffFreq) || (ifFreqs[fIndex]<minFreq)  )
                                    continue;

                                // Verify only frequencies, for combos that use the 1MHz BP filter, in the PassBand 850KHz to 1.25MHz
                                if( (using1MHzBPFilter) && ( (ifFreqs[fIndex]>1.25e6) || (ifFreqs[fIndex]<850.0e3) )  ) 
                                {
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
                                // Set up Point1 levels and frequency - digitizer 
                                //FloatM freqM = freqS;    
                                //RF.SetMeasureUser( msrPorts, RF_SCALAR, msrPoint1LevelsM1D[0], freqM, loOffsetFreq, RF_FILTER_BAND_PASS, 1e6, 7e6, (ampOption==(int)(RF_IF_PATH_THRU) ? RF_IF_PATH_THRU : RF_IF_PATH_GAIN) ); 
                                RF.SetMeasureUser( msrPorts, RF_SCALAR, FloatM(maxMsrLevel), freqS, loOffsetFreq, filterType, filterFreq, diplexFreq);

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
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 6.144e6, 6144, " << digFilterType << ", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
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
                                    else if( (setDigitizerWasCalled==false) && (incFreq==8000) )
                                    {
                                        if( IsDIGHB )
                                        {
                                            if( ExpandedDatalog ) cout << "RF.SetDigitizer( " << msrPorts << ", 98.304e6, 12288, " << digFilterType << ", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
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
                                        if(  IsDIGHB )
                                        { 
                                            if( TaskTrace ) cout << "RF.SetDigitizer( " << msrPorts << ", 196.608e6, 12288, " << digFilterType << ", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;                                      
                                            RF.SetDigitizer( msrPorts, 196.608e6, 12288, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);                                      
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

                                    if( (setDigitizerWasCalled==false) )
                                    { 
                                        // IDGHBHS
                                        if( TaskTrace ) cout << "RF.SetDigitizer( " << msrPorts << ", 393.216e6, 393216, " << digFilterType << ", " << digFilterFreq << ", RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
                                        RF.SetDigitizer( msrPorts, 393.216e6, 393216, digFilterType, digFilterFreq, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false); 
                                        setDigitizerWasCalled = true;                                     
                                        RF.Prepare();
                                        TIME.Wait( DigitizerDelay );
                                    }                                
                                }
                                                               
                                TIME.Wait( SourceDelay );
                                if(RFDumpTrace) 
                                    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                                     RFDIAG.Dump(brick);

                                // Trigger Point1 digitizer for each path
                                RF.StartMeasure(msrPorts);

                                // Read Point1 IF digitizers
                                FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                                FloatM1D sims(numMsrPorts); //  = UTL_VOID; 
                                sims = refPoint1RdgsM1D;
                                RF.ReadPower( msrPorts, digPoint1RdgsM1D, sims); 
                                if( TaskTrace ) cout << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;
    if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                                // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                                StringS condStr = "";
                                GetDlogComment( condStr, "", filterCombo, comboNameS, digOption, converterOption, fIndex, ifFreqs[fIndex]  );
                                ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDigFreq && isSelectedModule &&isSelectedFilterCombo 
                                                               &&isSelectedDigOption  && isSelectedFreq, 
                                                              msrPorts, condStr  );
                               // Calculate cal factor
                                FloatM1D FreqGainErrorM1D = digPoint1RdgsM1D - correctedMsrPoint1LevelM1D;

                                // Datalog the cal factor
                                PinM dlogPort = msrPorts[0];
                                int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                                unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, 0, (unsigned int)filterCombo, (unsigned int)digOption, 0, 0, (unsigned int)fIndex );

                                FloatS dlogDigTarget = dlogNomTarget;
                                FloatS dlogDigLoLim = ( (filterCombo == 10) && (loOffsetFreq > (cutoffFreq - 6.0e6/*188.0e6*/) ) ) ? dlogNomTarget - IFFreqDigCombo11CutoffTol : dlogNomLoLim ;
                                FloatS dlogDigHiLim = ( (filterCombo == 10) && (loOffsetFreq > (cutoffFreq - 6.0e6/*188.0e6*/) ) ) ? dlogNomTarget + IFFreqDigCombo11CutoffTol : dlogNomHiLim ;

                                double dlogValue = (double)FreqGainErrorM1D[SITE_1][0];
                                StringS dlogComment =""; 
                                GetDlogComment( dlogComment, "VrfIFFreq DigError", filterCombo, comboNameS, digOption, converterOption, fIndex, ifFreqs[fIndex]  );
                                TaskPass &= pDatalogger->DLog(  dlogTestID, 
                                                                dlogPort, 
                                                                dlogValue, 
                                                                dlogDigTarget, 
                                                                dlogDigLoLim, 
                                                                dlogDigHiLim, 
                                                                DLOG_SCALE_NONE, 
                                                                DLOG_UNIT_DBM, 
                                                                dlogComment, 
                                                                3, // numDigits
                                                                STDF_RATIO_LINEAR);
                                // Show additional info in Factory Mode
                                if( ExpandedDatalog==true )
                                {
                                    StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcPoint1LevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                              + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                              + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                                              + StringS("                                      Actual Input  Level     = ") + FloatS(correctedMsrPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                              + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                                              + StringS("                                      Digitizer Reading       = ") + FloatS(digPoint1RdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                     
                                    pDatalogger->DLogTestMessage( 0, dlogMessage );                    
                                }

                                // Collect the plot data for each diplexerfilter combo for the selected digOption
                                if( fIndex>0) // don't plot the reference frequency
                                { 
                                    // Plot Error vs Freq for each Module for SelectedDigOption
                                    bool plotThisDigOption = (SelectedDigOption!=0) ? ( isSelectedDigOption ) : ( digOption==1) ; 
                                    int xIndex = fIndex-1;
                                    int moduleIndex = moduleNum-1;
                                    if(TaskTrace) cout << "SelectedDigOption=" << SelectedDigOption << ", filterCombo=" << filterCombo << ", moduleNum=" << moduleNum << ", xIndex=" << xIndex << ", plotThisDigOption=" << plotThisDigOption << endl;
                                    if( plotThisDigOption )
                                    {
                                        if( TaskTrace ) cout << "filterCombo=" << filterCombo << ", xIndex=" << xIndex << ", ifFreqs[fIndex]=" << ifFreqs[fIndex] << ", dlogValue=" << dlogValue << endl;
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][0][xIndex]                     = ifFreqs[fIndex];         // x-axis IF Frequency
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][moduleNum][xIndex]             = dlogValue;               // y-axis Cal factor
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][gPortsPlotWidth-2][xIndex] = double(dlogDigLoLim);  // x-axis LowLimit
                                        gArrayOfDigFilterComboPlotArrays[filterCombo][gPortsPlotWidth-1][xIndex] = double(dlogDigHiLim);  // x-axis HiLimit
        
                                    } // if(
        
                                    // Plot Error vs Freq for each DigOption for selected Diplexer/Filter setting. One per Module
                                    bool plotThisDiplexerFilter = (SelectedFilterCombo!=0) ? (isSelectedFilterCombo) : (filterCombo==0) ; 
                                    if(TaskTrace) cout << "SelectedFilterCombo=" << SelectedFilterCombo << ", moduleIndex=" << moduleIndex << ", digOption" << digOption << ", xIndex=" << xIndex << ", plotThisDiplexerFilter=" << plotThisDiplexerFilter << endl;
                                    if( plotThisDiplexerFilter )
                                    {
                                        gArrayOfFreqDigPlotArrays[moduleIndex][0][xIndex]                   = ifFreqs[fIndex];    // x-axis IF Frequency
                                        gArrayOfFreqDigPlotArrays[moduleIndex][(digOption-1)+10*converterOption][xIndex]           = dlogValue;          // y-axis Cal factor
                                        gArrayOfFreqDigPlotArrays[moduleIndex][gDigPlotWidth-2][xIndex] = double(dlogDigLoLim);  // x-axis LowLimit
                                        gArrayOfFreqDigPlotArrays[moduleIndex][gDigPlotWidth-1][xIndex] = double(dlogDigHiLim);  // x-axis HiLimit
                                    }
                                }

                            } // for fIndex

                            // Separate 100 frequencies in dataviewer
                            pDatalogger->DLogTestMessage(0,"");

                        } // for converterOption
                      
                    } // for digOption

            } //if(EnableDigFreq)

            if( EnableDetFreq && digfilter==RF_DIG_BYPASS)
            {
                /////////////////////////////////////
                // DETECTOR ERROR
                /////////////////////////////////////

                pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_DetFreq" ); // TOO: move to method

                //----------------------------------------------
                // Setup the reference path and Point1 level
                //----------------------------------------------
                
                // Setup source and measure
                UnsignedS digOption = 0; // detector
                RF.DefineSetup("SetupDetFreq", srcPorts, RF_SOURCE_CW);
                RF.DefineSetup("SetupDetFreq", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
                RF.ResolveSetup("SetupDetFreq");

                // Make sure digOptions is valid and skip if for some reason it is not
                if( !RFDIAG.GetSetupResolved() )   
                     throw TaskIncompleteException( "VrfScaMeasIFFreq Invalid Detector ResolveSetup" );  

                // Determine the Source adjustment to make to get readpower to 10 - MsrLevel1BelowMax
                
                // Set up Point1 levels and frequency 
                RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqsM1D);

                bool using1MHzBPFilter = false;
                int startFIndex =  2;
                if( filterCombo==0 || filterCombo==2 || filterCombo==5 )
                {
                    using1MHzBPFilter = true;
                    startFIndex =  3;
                }

                // Loop through the IF frequencies
                int fIncr = SelectedFreqIncrement;  // 1..8
                for( int fIndex = startFIndex; fIndex<=numIfFreqs; fIndex=fIndex+fIncr )
                {
                    bool isSelectedFreq = ( SelectedIFFreqNum==IntS((int)fIndex) );
                    if( SelectedIFFreqNum!=0 && !isSelectedFreq ) 
                    {
                        cout << "Skipping FreqNum " << IntS((int)fIndex+1) << endl;
                        continue;
                    }

                    // Verify only frequencies <= cut off frequency 
                    if( ifFreqs[fIndex] > cutoffFreq)
                        continue;
                    if( TaskTrace ) cout << "fIndex=" << fIndex << endl;

                    // Verify only frequencies, for combos that use the 1MHz BP filter, in the PassBand 850KHz to 1.25MHz
                    if( (using1MHzBPFilter) && ( (ifFreqs[fIndex]>1.25e6) || (ifFreqs[fIndex]<850.0e3) )  ) 
                    {
                        continue;
                    }


                    // Determine the LO Offset Frequency (fIndex==0 is the reference)
                    FloatM loOffsetFreq = ifFreqs[fIndex];
                    if( TaskTrace ) cout << "loOffsetFreq= " << loOffsetFreq<< endl;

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
                    // Determine Max Measure Input Level for the Path
                    double maxDetLevel = RFDIAG.GetMeasureMaxLevel(path, freqS); 
                    if( TaskTrace ) cout << "maxDetLevel = " << maxDetLevel << endl;

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );

                    RF.SetMeasureUser(msrPorts, RF_SCALAR, FloatM(maxDetLevel), freqS, loOffsetFreq, filterType, filterFreq,diplexFreq  );
RF.Prepare();
                    //----------------------------------------------
                    // Measue Point1 Levels with Detectors
                    //----------------------------------------------
if(RFDumpTrace) 
    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
     RFDIAG.Dump(brick);

                    TIME.Wait( SourceDelay );
                    if( fIndex==0 ) TIME.Wait( DetectorDelay );

                    RF.StartMeasure( msrPorts);
                    FloatM1D detPoint1RdgsM1D( numMsrPorts , 0.0);
                    FloatM1D sims1M1D( numMsrPorts, (double)MsrLevel1BelowMax);  
                    RF.ReadPower( msrPorts, detPoint1RdgsM1D, sims1M1D);
                    if( TaskTrace ) cout << "detPoint1RdgsM1D = " << detPoint1RdgsM1D << endl;
if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                    //----------------------------------------------
                    // Calculate cal factors
                    //----------------------------------------------
                    FloatM1D detError1 = detPoint1RdgsM1D - correctedMsrPoint1LevelM1D;

                    //----------------------------------------------
                    // Datalog cal factors
                    //----------------------------------------------
                    PinM dlogPort = msrPorts[0];
                    IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int dlogTestID = GetDlogTestID( 0, 0, 1, 0, (unsigned int)filterCombo, 0, 0, 0, (unsigned int)fIndex );
                    FloatS dlogDetTarget = dlogNomTarget;
                    FloatS dlogDetLoLim = dlogNomLoLim;
                    FloatS dlogDetHiLim = dlogNomHiLim;
                    if( filterCombo+1>6 ) 
                       GetTaskLimits( "DetIFFreqErrorLimit_dB_IFPath7-10", dlogDetTarget, dlogDetLoLim, dlogDetHiLim, dlogDetTarget, dlogDetLoLim, dlogDetHiLim );
                    else
                       GetTaskLimits( "DetIFFreqErrorLimit_dB_IFPath1-6", dlogDetTarget, dlogDetLoLim, dlogDetHiLim, dlogDetTarget, dlogDetLoLim, dlogDetHiLim );

                    double dlogValue = (double)detError1[SITE_1][0];
                    StringS dlogComment = ""; 
                    GetDlogComment( dlogComment, "VrfIFFreq DetError", filterCombo, comboNameS, digOption, 0, fIndex, ifFreqs[fIndex]  );
                    TaskPass &= pDatalogger-> DLog(  dlogTestID, 
                                                     dlogPort, 
                                                     dlogValue, 
                                                     dlogDetTarget, 
                                                     dlogDetLoLim, 
                                                     dlogDetHiLim, 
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
                        StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcPoint1LevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                                  + StringS("                                      Actual Input  Level     = ") + FloatS(correctedMsrPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                                  + StringS("                                      Detector Reading        = ") + FloatS(detPoint1RdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                                         
                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }


                    // Collect the plot data
                    if( EnablePlotDetFreq==true )
                    {
                        if( fIndex>0) // don't plot the reference frequency
                        {
                            int xIndex = fIndex-1;
                            // plot CF vs Freq for each Module. One per Diplexer/Filter combo.
                            gArrayOfDetFilterComboPlotArrays[filterCombo][0][xIndex]                     = ifFreqs[fIndex];     // x-axis IF Frequency
                            gArrayOfDetFilterComboPlotArrays[filterCombo][moduleNum][xIndex]             = dlogValue;           // y-axis Det Error
                            gArrayOfDetFilterComboPlotArrays[filterCombo][gPortsPlotWidth-2][xIndex] = double(dlogDetLoLim);   // x-axis LowLimit
                            gArrayOfDetFilterComboPlotArrays[filterCombo][gPortsPlotWidth-1][xIndex] = double(dlogDetHiLim);   // x-axis HiLimit

                        }
                    }
                } // for fIndex

            } // if( EnableDetFreq )

            // Check for reset until generic datalogger or system throws an exception
            if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

		} // for ( filterCombo

		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );

	} // for ( RFCalPortFreqList::iterator calListIter...

	// plot all diplexer/filter combinations
    if( TaskTrace ) cout << "Wait: Plotting" << endl;
    double timeStart=TIME.GetTimer();

    IntS filterCombo;
    for( filterCombo=0; filterCombo<gNumFilterComboPlotArrays; ++filterCombo)
    {
        bool isSelectedFilterCombo = ( SelectedFilterCombo==IntS((int)filterCombo)+1 );
        if( TaskTrace ) cout << "IntS((int)filterCombo)+1=" << IntS((int)filterCombo)+1 << endl; 
        if( TaskTrace ) cout << "SelectedDiplexerFilterr=" << SelectedFilterCombo << endl; 
        if( TaskTrace ) cout << "isSelectedFilterCombo=" << isSelectedFilterCombo << endl; 
        if( TaskTrace ) cout << "EnablePlotDigFreqr=" << EnablePlotDigFreq << endl; 
        if( SelectedFilterCombo!=0  && !isSelectedFilterCombo ) 
        {
            if( TaskTrace ) cout << "Skip Plot filterCombo=" << filterCombo << endl << endl; 
             continue;
        }
        if( TaskTrace ) cout << "Plot filterCombo=" << filterCombo << endl << endl; 

        IntS digOption = (SelectedDigOption!=0) ? SelectedDigOption : IntS(1) ; 
        if( TaskTrace ) cout << "digOption=" << digOption << endl; 

        // Plot Digitizer Error
        PlotFloatS2DArray(gArrayOfDigFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("VrfIFFreqDeltaDigGain") + IntS((int)filterCombo).GetText(),          // plotFileName,
                          GetExternalName() + StringS("Vrf: IFFreqDeltaDigGain - Dipl/Fltr") + (IntS(filterCombo) + 1).GetText()
                          + StringS(" dig") + IntS(digOption).GetText(),                                    // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                             // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          SystemIdentificationString,                                                       // Series Description
                          StringS("Mod_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

        // Plot Detector Error
        PlotFloatS2DArray(gArrayOfDetFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("VrfIFFreqDeltaDetGain") + IntS((int)filterCombo).GetText(),          // plotFileName,
                          GetExternalName() + StringS("Vrf: IFFreqDeltaDetGain - Dipl/Fltr") + (IntS(filterCombo) + 1).GetText()
                          + StringS("digOpt") + IntS(digOption).GetText(),                                  // plotTitle,
                          StringS("IF LoOffset Frequency(Hz)"),                                             // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          SystemIdentificationString,                                                       // Series Description
                          StringS("Mod_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDetFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 

        // Statistic
        if(DebugIFFreq!=0.0)
        {
            if( EnablePlotDigFreq==true)
                StatisticsOfFloatS2DArray( gArrayOfDigFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal );
            if( EnablePlotDetFreq==true)
                StatisticsOfFloatS2DArray( gArrayOfDetFilterComboPlotArrays[filterCombo], gPortsPlotWidth, gPlotLength, gPlotArrayEmptyVal );
        }

    }// for( int filterCombo...

    // Plot DigOption Error
    if ( SelectedFilterCombo<NUM_CALIBRATED_FILTER_COMBOS)
        IntS filterCombo = SelectedFilterCombo;
    RFPortDiplexerS diplexer = gFilterComboArray[filterCombo].diplexer;
    RFPortFilterS filter   = gFilterComboArray[filterCombo].filter;

    for ( int mod=0; mod<gNumModPlotArrays; mod++)
    {
        PlotFloatS2DArray(gArrayOfFreqDigPlotArrays[mod], gDigPlotWidth, gPlotLength, gPlotArrayEmptyVal,
                          StringS("VrfIFFreqDeltaDigOptGain") + IntS(mod).GetText(),                    // plotFileName,
                          GetExternalName() + StringS("Vrf: IFFreqDeltaDigOptGain - Module") + IntS(mod + 1).GetText()
                          + StringS("diplexer") + IntS((int)diplexer + 1).GetText()
                          + StringS("filter") + IntS((int)filter + 1).GetText(),                            // plotTitle,
                          StringS("Frequency(Hz) note: Series = Dig + 10xadc : zero based"),                // XLabel,
                          StringS("Error(dB)"),                                                             // YLabel,
                          StringS("Tester,Time&Date"),                                                      // Series Description
                          StringS("Dig_"),                                                                  // SeriesPrefix,
                          true, 0, UTL_VOID, EnablePlotDigFreq);                                            // ShowGrid, LinesPointsStyle, SuffixArray, EnabkePlot 
    }

    double timeFinish=TIME.GetTimer();
    if( TaskTrace ) cout << "Done: Plotting " << timeFinish-timeStart << "seconds" << endl << endl;

    // mark task end time
    EndTaskTimeTrace();

} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyScalarMeasureIFFreq::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}

void RF32VerifyScalarMeasureIFFreq::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    // Get Characterization Parameters 
    GetCharParameters();
}

void RF32VerifyScalarMeasureIFFreq::GetCharParameters()
{
	if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter ("SelectedModule", SelectedModule))
        cout<<"Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_MODULE"; SelectedModule = GetInt_OpVar( OpVarName ); } 
    if( SelectedModule<0 || SelectedModule>8 ) SelectedModule = 0;
    if( TaskTrace || SelectedModule!=0) cout << "SelectedModule = " << SelectedModule <<  endl;

    if( !GetCharParameter ("SelectedFilterCombo", SelectedFilterCombo))
		cout<<"Internal Error: Characaterization Parameter SelectedFilterCombo not found, defaulting to " << SelectedFilterCombo << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FLTR_COMBO"; SelectedFilterCombo = GetInt_OpVar( OpVarName ); } 
	if( SelectedFilterCombo<0 || SelectedFilterCombo>11 ) SelectedFilterCombo = 0;
	if( TaskTrace || SelectedFilterCombo!=0)	cout << "SelectedFilterCombo = " << SelectedFilterCombo <<  endl;

	if( !GetCharParameter ("SelectedDSACode", SelectedDSACode))
		cout<<"Internal Error: Characaterization Parameter SelectedDSACode not found, defaulting to " << SelectedDSACode << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_DSA"; SelectedDSACode = GetInt_OpVar( OpVarName ); } 
	if( SelectedDSACode<0 || SelectedDSACode>128 ) SelectedDSACode = 0;
	if( TaskTrace || SelectedDSACode!=0)	cout << "SelectedDSACode = " << SelectedDSACode <<  endl;

	if( !GetCharParameter ("SelectedDigOption", SelectedDigOption))
		cout<<"Internal Error: Characaterization Parameter SelectedDigOption not found, defaulting to " << SelectedDigOption << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_DIG"; SelectedDigOption = GetInt_OpVar( OpVarName ); } 
	if( SelectedDigOption<0 || SelectedDigOption>6 ) SelectedDigOption = 0;
	if( TaskTrace || SelectedDigOption!=0)	cout << "SelectedDigOption = " << SelectedDigOption <<  endl;

    if( !GetCharParameter ("SelectedIFFreqNum", SelectedIFFreqNum))
        cout<<"Internal Error: Characaterization Parameter SelectedIFFreqNum not found, defaulting to " << SelectedIFFreqNum << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_SELECTED_FREQ_NUM"; SelectedIFFreqNum = GetInt_OpVar( OpVarName ); } 
    if( SelectedIFFreqNum<0 || SelectedIFFreqNum>100 ) SelectedIFFreqNum = 0;
    if( TaskTrace || SelectedIFFreqNum!=0)	cout << "SelectedIFFreqNum = " << SelectedIFFreqNum <<  endl;

    if( !GetCharParameter("SelectedFreqIncrement", SelectedFreqIncrement) ) cout << "Internal Error: Characaterization Parameter SelectedFreqIncrement not found, defaulting to " << SelectedIFFreqNum << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_FREQ_INCREMENT"; SelectedFreqIncrement = GetInt_OpVar(OpVarName); }
    if( SelectedFreqIncrement < 1 || SelectedFreqIncrement > 8 ) SelectedFreqIncrement = 8;
    if( DCVTrace || SelectedFreqIncrement != 8 )	cout << "SelectedFreqIncrement = " << SelectedFreqIncrement <<  endl;

    if( !GetCharParameter ("EnableDigFreq", EnableDigFreq))
        cout<<"Internal Error: Characaterization Parameter EnableDigFreq not found, defaulting to " << EnableDigFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE"; EnableDigFreq = GetBoolOpVar( OpVarName ); } 
    if( TaskTrace || EnableDigFreq!=true)	cout << "EnableDigFreq = " << EnableDigFreq <<  endl;

    if( !GetCharParameter ("EnableDetFreq", EnableDetFreq))
        cout<<"Internal Error: Characaterization Parameter EnableDetFreq not found, defaulting to " << EnableDetFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE"; EnableDetFreq = GetBoolOpVar( OpVarName ); } 
    if( TaskTrace || EnableDetFreq!=true)	cout << "EnableDetFreq = " << EnableDetFreq <<  endl;

    if( !GetCharParameter ("EnablePlotDigFreq", EnablePlotDigFreq))
        cout<<"Internal Error: Characaterization Parameter EnablePlotDigFreq not found, defaulting to " << EnablePlotDigFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_DELTADIG_ENABLE_PLOT"; EnablePlotDigFreq = GetBoolOpVar( OpVarName ); } 
    if( TaskTrace || EnablePlotDigFreq!=false)	cout << "EnablePlotDigFreq = " << EnablePlotDigFreq <<  endl;

    if( !GetCharParameter ("EnablePlotDetFreq", EnablePlotDetFreq))
        cout<<"Internal Error: Characaterization Parameter EnablePlotDetFreq not found, defaulting to " << EnablePlotDetFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_DELTADET_ENABLE_PLOT"; EnablePlotDetFreq = GetBoolOpVar( OpVarName ); } 
    if( TaskTrace || EnablePlotDetFreq!=false)	cout << "EnablePlotDetFreq = " << EnablePlotDetFreq <<  endl;

	if( !GetCharParameter ("DebugIFFreq", DebugIFFreq))
		cout<<"Internal Error: Characaterization Parameter DebugIFFreq not found, defaulting to " << DebugIFFreq << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_DEBUG_FREQ"; DebugIFFreq = GetFloatOpVar( OpVarName ); } 
	if( TaskTrace || DebugIFFreq!=0.0)	cout << "DebugIFFreq = " << DebugIFFreq <<  endl;

    if( !GetCharParameter ("MsrLevel1BelowMax", MsrLevel1BelowMax))
        cout<<"Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar( OpVarName ); } 
    if( TaskTrace || MsrLevel1BelowMax!=3.0) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter ("MsrLevel2BelowMax", MsrLevel2BelowMax))
        cout<<"Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IFFREQ_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar( OpVarName ); } 
    if( TaskTrace || MsrLevel2BelowMax!=9.0) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

} // GetCharParameters()

void RF32VerifyScalarMeasureIFFreq::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
	if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetTaskParameters()" << endl;

} // GetTaskParameters()


void RF32VerifyScalarMeasureIFFreq::GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
													const UTL::StringS &description,    // Describe the test
													const IntS& filterCombo,
													const StringS& comboNameS,		
													const UnsignedS& digOption,
                                                    const UnsignedS& converterOption,
                                                    const int fIndex,
													const FloatS ifFreq
													)
	{
        StringS digDetString = (digOption>0) ? (StringS(" dig")) : (StringS(" det") ) ;
        if(digOption>0) digDetString += UnsignedS(digOption).GetText();
        if(digOption>0) digDetString +=  StringS(" adc") + (UnsignedS(converterOption)+1).GetText();
			dlogComment  = 	description 
				+ StringS(" FilterCombo") + (filterCombo+1).GetText()
                + StringS(" (") + comboNameS + StringS(")")
				+ digDetString 
				+ StringS(" freq")  + IntS(fIndex).GetText() + StringS("=") + ifFreq.GetText();
	}

// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.SetDebug( RF_DEBUG_OFF );


UDSTASK_CLASS(RF32VerifyScalarMeasureIFFreq)


