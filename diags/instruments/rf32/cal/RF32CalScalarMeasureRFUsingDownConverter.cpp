// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureRFUsingDownConverter.cpp
// Description: RF32 DCV source file
// 

#include <math.h>
#include "RF32CalScalarMeasureRFUsingDownConverter.h"


using namespace DCV;  // DCV Namespace
using namespace std;
static int gPlotArrayWidth = 35;	   // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;	   // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 24;

static FloatS2D DigGainPath1PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath2PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath3PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath4PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath5PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath6PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath7PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath8PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static FloatS2D DigGainPath9PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath10PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath11PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath12PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath13PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath14PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath15PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath16PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static FloatS2D DigGainPath17PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath18PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath19PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath20PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath21PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath22PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath23PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DigGainPath24PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfDigGainPathPlotArrays(gNumPlotArrays);


void RF32CalScalarMeasureRFUsingDownConverter::InitParams()				// Used to initialize Task data
{
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedDiscriminator", "0=All, 1=RF_PORT_DISCRIMINATOR_3_2GHZ, 2=RF_PORT_DISCRIMINATOR_1_6GHZ, 3=RF_PORT_DISCRIMINATOR_BYPASS", IntS(0) );
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(10));
    AddCharParameter( "EnablePlotDig", "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter( "MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(15.0));
    AddCharParameter( "OverrideCalMode", "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0) );

	ArrayOfDigGainPathPlotArrays[0]=DigGainPath1PlotArray;
	ArrayOfDigGainPathPlotArrays[1]=DigGainPath2PlotArray;
	ArrayOfDigGainPathPlotArrays[2]=DigGainPath3PlotArray;
	ArrayOfDigGainPathPlotArrays[3]=DigGainPath4PlotArray;
	ArrayOfDigGainPathPlotArrays[4]=DigGainPath5PlotArray;
	ArrayOfDigGainPathPlotArrays[5]=DigGainPath6PlotArray;
    ArrayOfDigGainPathPlotArrays[6]=DigGainPath7PlotArray;
    ArrayOfDigGainPathPlotArrays[7]=DigGainPath8PlotArray;

    ArrayOfDigGainPathPlotArrays[8]=DigGainPath1PlotArray;
    ArrayOfDigGainPathPlotArrays[9]=DigGainPath2PlotArray;
    ArrayOfDigGainPathPlotArrays[10]=DigGainPath3PlotArray;
    ArrayOfDigGainPathPlotArrays[11]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[12]=DigGainPath5PlotArray;
    ArrayOfDigGainPathPlotArrays[13]=DigGainPath6PlotArray;
    ArrayOfDigGainPathPlotArrays[14]=DigGainPath7PlotArray;
    ArrayOfDigGainPathPlotArrays[15]=DigGainPath8PlotArray;

    ArrayOfDigGainPathPlotArrays[16]=DigGainPath1PlotArray;
    ArrayOfDigGainPathPlotArrays[17]=DigGainPath2PlotArray;
    ArrayOfDigGainPathPlotArrays[18]=DigGainPath3PlotArray;
    ArrayOfDigGainPathPlotArrays[19]=DigGainPath4PlotArray;
    ArrayOfDigGainPathPlotArrays[20]=DigGainPath5PlotArray;
    ArrayOfDigGainPathPlotArrays[21]=DigGainPath6PlotArray;
    ArrayOfDigGainPathPlotArrays[22]=DigGainPath7PlotArray;
    ArrayOfDigGainPathPlotArrays[23]=DigGainPath8PlotArray;

}


void RF32CalScalarMeasureRFUsingDownConverter::TaskSetup()				// Hardware setup
{
	// Hardware setup should be done here.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}


void RF32CalScalarMeasureRFUsingDownConverter::DCVTaskExecute()		 // Used to execute a Task
{
	// trace Internal Task Name 
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	// Note: Global Options are set by RF32CalSetup task
	// Note: TaskTrace and DoSerialMeasure are set by RF32CalSetup task
	// Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_START
	// Note: UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in RF32CalSetup task.
	// Note: CalObject is configured by RF32CalSetup task
	// Note: RF32 AutoCalLoadBoard is opened by the RF32CalSetup task

    // Clear the plot arrays when plotting
    for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++)
        for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++)
            for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++)
                ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;


    // task start time
    StartTaskTimeTrace();

    // local variables
    double nomLOOffsetFreq = 1.101e6;

    // Time Tracing
	double tStart=0.0, tMisc=0.0, tGetPortList=0.0, tCheckOpenAutoLB=0.0, tResetMuxes=0.0; // before looping
	double dMisc=0.0, dGetPortList=0.0, dOpenAutoLB=0.0, dResetMuxes=0.0;
	double tStartTopLoopPorts=0.0, tFinishTopLoopPorts=0.0, sumTopLoopPorts=0.0;    // top of port loop 
	double tStartTopLoopPaths=0.0, tFinishTopLoopPaths=0.0, sumTopLoopPaths=0.0;    // top of path loop
	double tStartTopLoopDiscrs=0.0, tFinishTopLoopDiscrs=0.0, sumTopLoopDiscrs=0.0; // top of discriminator loop
	double tStartBottomLoopPorts=0.0, tFinishBottomLoopPorts=0.0, sumBottomLoopPorts=0.0;    // Bottom of port loop 
	double tStartBottomLoopPaths=0.0, tFinishBottomLoopPaths=0.0, sumBottomLoopPaths=0.0;    // Bottom of path loop
	double tStartBottomLoopDiscrs=0.0, tFinishBottomLoopDiscrs=0.0, sumBottomLoopDiscrs=0.0; // Bottom of discriminator loop
	double tStartPlots=0.0, tFinishPlots=0.0, sumPlots=0.0; // Bottom of discriminator loop
	double t0=0.0,tSource=0.0, tMeasure=0.0,t1=0.0, tConvert=0.0, tProcess=0.0;     // freq loop
	double sumSource=0.0, sumMeasure=0.0, sumConvert=0.0, sumProcess=0.0;
	int fCount=0;
	int portsCount=0;
	int pathsCount=0;
	int discrsCount=0;
	double tp1=0.0, tp2=0.0, tp3=0.0, tp4=0.0, tp5=0.0, tp6=0.0;
	double tp41=0.0, tp42=0.0, tp43=0.0;
	double dGetRdg=0.0, dCalCF=0.0, dGetLim=0.0, dDlog=0.0, dSetCF=0.0;
	double sumGetRdg=0.0, sumCalCF=0.0, sumGetLim=0.0, sumDlog=0.0, sumSetCF=0.0;
	double tdx1=0.0, tdx2=0.0, tdxsum=0.0;

	TIME.StartTimer();
	time_t startTime, endTime;
	time( &startTime);

	tStart=TIME.GetTimer();

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle( "RF32CalScalarMeasure_RF" );

    // Set All RF Hardware to a know default condition
    RF.Initialize();
    TIME.Wait( InitializeDelay );
    ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Set Serial/Parallel measurement mode
	PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    BoolS doSerialScaIncMsrRF = false;	// false=parallel mode  
    if( !GetTaskParameter( "DoSerialScaIncMsrRF", doSerialScaIncMsrRF, doSerialScaIncMsrRF) )
        cout << "Shouldn't get here: Task parameter DoSerialScaIncMsrRF missing from XML file." << endl;
    if( TaskTrace )	cout << "doSerialScaIncMsrRF = " << doSerialScaIncMsrRF << endl;
    if( doSerialScaIncMsrRF==true )
    {
        pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
        pDatalogger->DLogTestMessage(1, "SERIAL" );
    }
    else
    {
        pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_PARALLEL );
        pDatalogger->DLogTestMessage(1, "PARALLEL" );
    }

    // Setup for DDC vs NON-DDC
    bool IsDDC = RF32Base::DownConvertEnabled;
    if (IsDDC == true) 
        pDatalogger->DLogTestMessage(1, "DDC");
    else 
        pDatalogger->DLogTestMessage(1, "Non-DDC");


	// Get Characterization Parameters 
	GetCharParameters();
	bool useDebugFreq = ( DebugFreq>=10.0e6 && DebugFreq<=6.0e9);
    if( TaskTrace )	cout << "useDebugFreq = " << useDebugFreq << endl;

    Point1BelowMaxMeasLevel_dB = MsrLevelBelowMax;	 // dB  
    if( TaskTrace )	cout << "Point1BelowMaxMeasLevel_dB = " << Point1BelowMaxMeasLevel_dB << endl;

    // Set the RF32 drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    if( TaskIsInCalMode==true )
        RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );

	tMisc=TIME.GetTimer();


    /////////////////////////////////////
    // Scalar Source RF Ref Measurements
    /////////////////////////////////////

    MeasureSrcRefLevels( RF_SRC_REF_MODE_SCA_CAL, MsrLevelBelowMax, 0.0, 10.0e6, true, int(SelectedPort));

    /////////////////////////////////////
	// Scalar Measure RF Gain Calibration
	/////////////////////////////////////


	// determine the CalList of ports and freqM1D from the CalObject
	if( TaskTrace )	cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP);" << endl;
    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz); 
	UnsignedS numPinSets = pCalList->size();
	if( TaskTrace )	cout << "numPinSets = " << numPinSets <<  endl;
	if( numPinSets<1 )
		throw TaskIncompleteException( "CalScaMeasRFDDC Cal Port List Has No Ports" );

	tGetPortList=TIME.GetTimer();

	// open the AutoCalLoadBoard for use if it is not open
	if( TaskTrace )	cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "CalScaMeasRFDDC Auto Cal Loadboard Not Open" );

	tCheckOpenAutoLB=TIME.GetTimer();

	ResetMuxesAndPorts();

	tResetMuxes=TIME.GetTimer();

	// loop through list of ports
	if( TaskTrace )	cout << "-------------------------------Loop Through the CalList----------------------- " << endl;
	unsigned int portsIndex = 0;
	for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
	   calListIter != pCalList->end();
	   calListIter++, portsIndex++ )
	{
		tStartTopLoopPorts=TIME.GetTimer();

		TestFreqPortStructure calStruct = (*calListIter);
		PinML msrPorts = calStruct.Ports;
		PinML srcPorts = calStruct.PairedPort;
		FloatM1D msrFreqsM1D = calStruct.FrequencyList;
		int numFreqs = msrFreqsM1D.GetSize();
		if( TaskTrace )	cout << "numFreqs = " << numFreqs << endl;
		if( TaskTrace )	cout << "msrFreqsM1D = " << msrFreqsM1D << endl;

		UnsignedS numMsrPorts = msrPorts.GetNumPins();
		UnsignedS numSrcPorts = srcPorts.GetNumPins();

        // allow for selecting an individual path (skip non-selected paths)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if(numMsrPorts>1) msrPort2 = msrPorts[1];
        IntS Port1NumI=IntS(GetChanFromPinM(msrPort1));
        IntS Port2NumI=IntS(GetChanFromPinM(msrPort2));
        bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(msrPort1)) || SelectedPort==IntS(GetChanFromPinM(msrPort2)) );
        if( TaskTrace )	cout << "isSelectedPort = " << isSelectedPort << endl;
		if( SelectedPort!=0  && !isSelectedPort  )
        {
            cout << "Skipping Ports " << msrPorts << endl;
             continue;
        }

        // debug
        if(0) 
        {
            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ msrPorts=" << msrPorts << " @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl;
            for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                RFDIAG.Dump(brick);                
            cout << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@" << endl << endl;
        }

        // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
        if( useDebugFreq )
        {
            if(NumDebugFreqs<2)
            {
                NumDebugFreqs = 2;
            }
            msrFreqsM1D.Resize( NumDebugFreqs );
            numFreqs = msrFreqsM1D.GetSize();
            for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
            {
                msrFreqsM1D.SetValue( fIndex, DebugFreq );
                if( TaskTrace ) cout << "msrFreqsM1D[" << fIndex << "] = " << msrFreqsM1D[fIndex] << endl;
            }
        }
        if( TaskTrace )	cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace )	cout << "msrFreqsM1D = " << msrFreqsM1D << endl;

		if( TaskTrace )
		{
			cout << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
			cout << "---------------------------msrPorts" << msrPorts << "----------------------- " << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
			cout << "msrPorts = " << msrPorts << endl << "srcPorts = " << srcPorts << endl;
		}

		RF.DefineSetup("ScaMeasRFSetup", srcPorts, RF_SOURCE_CW);
		RF.DefineSetup("ScaMeasRFSetup", msrPorts, RF_MEASURE);
		RF.ResolveSetup("ScaMeasRFSetup");
		if( RFDIAG.GetSetupResolved()==false )		//if valid digitizer
			throw TaskIncompleteException( "CalScaMeasRFDDC Setup is invalid" );

        if (IsDDC) 
        {
            //START DownConvert Setup for Triggering**************************** DDC
            PinML sysTrigOut = "SYSTRIGOUT_1";
            PinML digitizerPins =  RFDIAG.GetDIGPins(msrPorts);	
            StringS syncTableName = "DownConvertSyncTable";
            StringS syncOut = "SyncOut1";
            if( TaskTrace )	cout << "Setup Resolved, msrPorts=" << msrPorts << ", digitizerPins="<< digitizerPins << endl;
            DownConvert_Connect( msrPorts );
            //END DownConvert Setup for Triggering**************************** DDC
        }
        // Lock the Source
        double lockLevel = 0.0;
        double lockFreq = 10.0e6;
        FloatM1D lockLevelM1D( numSrcPorts, lockLevel );
        FloatM1D lockFreqM1D( numSrcPorts, lockFreq );
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
        RF.SetSource( srcPorts, lockLevelM1D, lockFreqM1D );
        RF.SetPathMode( srcPorts, RF_PATH_LOCKED );

		// Make the AutoCalLoadBoard connections
        RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB); //RF_AUTOCAL_THRU); 
        TIME.Wait( ALBConnectDelay ); 

		tFinishTopLoopPorts=TIME.GetTimer();
		sumTopLoopPorts += tFinishTopLoopPorts-tStartTopLoopPorts;

		// loop through RF measure paths
		for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) ) 
		{
			tStartTopLoopPaths=TIME.GetTimer();

            // allow for selecting an individual path (skip non-selected paths)
            bool isSelectedPath = SelectedPath==IntS((int)path);
			if( SelectedPath!=0  && !isSelectedPath ) 
            {
                cout << "Skipping Path " << IntS((int)path) << endl;
                continue;
            }

			if( TaskTrace )	cout << "---------------------------path" << path << "----------------------- " << endl;

			tFinishTopLoopPaths=TIME.GetTimer(); 
			sumTopLoopPaths=tFinishTopLoopPaths-tStartTopLoopPaths;    

			// loop through RF measure path discriminator filter settings
            for( RF_PORT_DISCRIMINATOR discriminator=RF_PORT_DISCRIMINATOR_BYPASS;   discriminator>=RF_PORT_DISCRIMINATOR_3_2GHZ;    discriminator=RF_PORT_DISCRIMINATOR(discriminator-1))
			{
				tStartTopLoopDiscrs=TIME.GetTimer();

                // select the discriminators that apply to the path:  Path1-6 are Bypass discriminator only, paths 7,8 are all discriminators
                //if( path<RF_RCV_PATH_7 )
                //{
                //    // only do Bypass for paths 1-6
                //    if( discriminator<RF_PORT_DISCRIMINATOR_BYPASS ) continue;
                //}

                // allow for selecting an individual discriminator (skip non-selected discriminators)
                bool isSelectedDiscriminator = SelectedDiscriminator==IntS((int)discriminator)+1 ;
                if( SelectedDiscriminator!=0  && !isSelectedDiscriminator ) 
                {
                    cout << "Skipping Discriminator " << IntS((int)discriminator)+1 << " on Path" << IntS((int)path) <<  endl;
                    continue;
                }

                if( TaskTrace )	cout << "---------------------------discriminator" << discriminator << "----------------------- " << endl;


                ArrayOfFloatM1D digPoint1RdgsArrayM1D( numFreqs );
                ArrayOfFloatM1D simsArrayM1D( numFreqs );
                ArrayOfFloatM1D maxPoint1LevelsArrayM1D( numFreqs);
                ArrayOfFloatM1D msrPoint1LevelsArrayM1D( numFreqs);
                ArrayOfFloatM1D srcPoint1LevelsArrayM1D( numFreqs);
                ArrayOfFloatM1D frequencyArrayM1D( numFreqs);

                if (IsDDC) 
                {
                    //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                    UnsignedS numFreqsS = numFreqs;
                    FloatS ifFreqS = nomLOOffsetFreq;                                   // IFFreq=1.101e6;
                    FloatS sampleFreqS = 3.5232e6;                                      // DataRate=1.101e6/5=220.2e3   SamplingRate=220.2e3x16=3.5232e6
                    UnsignedS numUtpsU = (path==RF_RCV_PATH_1) ? 1023 : 511; // ResolutionBandWidth=220.2e3/511= ~430hz TODO: increase utps for path7
                    UnsignedS capturesPerLoopU = 1;
                    int ddcCaptureSize =  (path==RF_RCV_PATH_1) ? 64 : 16;
                    DownConvert_SetupForLooping( path, msrPorts, numFreqsS, capturesPerLoopU, ifFreqS, sampleFreqS, numUtpsU, ddcCaptureSize, false, false ); 
                    //END DownConvert Setup Digitizer for frequency loop ******************************** DDC
                }

                // loop through FrequencyList to make measurements  
                tFinishTopLoopDiscrs=TIME.GetTimer(); 
                sumTopLoopDiscrs=tFinishTopLoopDiscrs-tStartTopLoopDiscrs; 

                double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
                double nom10dBThru = -10.0;

				// loop through FrequencyList to make the measurements (process the measurements later)
				for( unsigned int f=0 ; f < numFreqs ; f++)
				{
					t0=TIME.GetTimer();
					if( TaskTrace )	cout << "---------------------------f" << f << "------Measures with Digitizer ----------- " << endl;

					// determine the frequencies 
					FloatS freqS = msrFreqsM1D[SITE_1][f]; 

					FloatM1D freqM1D(numMsrPorts) ;
					freqM1D = double(freqS);  // each port is at the same frequency
					frequencyArrayM1D[f] = freqM1D;
					if( TaskTrace )	cout << "freqS = " << freqS << endl;

                    // Determine Max Measure Input Level for the Path
                    FloatS maxMsrLevelS = RFDIAG.GetMeasureMaxLevel(path, freqS); 

                    FloatM1D msrPoint1LevelsM1D(numMsrPorts);
                    FloatM1D maxPoint1LevelsM1D(numMsrPorts);
                    FloatM1D srcPoint1LevelsM1D(numMsrPorts);
                    maxPoint1LevelsM1D = double( maxMsrLevelS);
                    maxPoint1LevelsArrayM1D[f] = maxPoint1LevelsM1D;

                    // Determine Point1 source Levels .
                    double msrPoint1Level = double( maxMsrLevelS - Point1BelowMaxMeasLevel_dB);
                    double srcPoint1Level = msrPoint1Level - nom10dBThru;
                    if( srcPoint1Level > maxSourceLevel) srcPoint1Level = maxSourceLevel;
                    srcPoint1LevelsM1D = srcPoint1Level;

                    // Get autocal loadboard thru magnitude factors 
                    FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );       
                    if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

                    // Determine Point1 measure levels
                    msrPoint1LevelsM1D = srcPoint1LevelsM1D + lb_s12MagsM1D;

                    srcPoint1LevelsArrayM1D[f] = srcPoint1LevelsM1D;
                    msrPoint1LevelsArrayM1D[f] = msrPoint1LevelsM1D;
                    if( TaskTrace )	cout << "srcPoint1LevelsM1D = "      << srcPoint1LevelsM1D << endl;
                    if( TaskTrace )	cout << "msrPoint1LevelsArrayM1D = " << msrPoint1LevelsArrayM1D << endl;

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
                    // set up Point1 levels and frequency - sources
                    if( TaskTrace ) cout << "RF.SetSource(" << srcPorts <<","<< srcPoint1LevelsM1D << "," << freqM1D << ");" << endl;
                    RF.SetPathMode( srcPorts, RF_PATH_LOCKED); // lock the source to the previous source path
                    RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqM1D);
                    RF.SetPathMode( msrPorts, RF_PATH_NORMAL); // for incident paths make sure that the measurements after this are not locked ( on incident paths there is only one lock...source or measure will set the lock)

                    tSource=TIME.GetTimer();
                    sumSource += (tSource-t0);

                    if (IsDDC) 
                    {
                        //START DownConverter Trigger *************************** DDC
                        FloatS levelS = msrPoint1LevelsM1D[SITE_1][0];
                        FloatS levelSettlingTimeS;
                        if( f==0 ) 
                            levelSettlingTimeS = SourceDelay;
                        else
                            levelSettlingTimeS = FrequencyDelay;

                        DownConvert_ScalarLevelFreq( levelS,freqS ); 
                        RFDIAG.SetPortRcvRFDiscriminator( msrPorts, discriminator); 
    if(RFDumpTrace) 
        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
         RFDIAG.Dump(brick);
                        DownConvert_ScalarTrigger( levelSettlingTimeS );

                        //END DownConverter Trigger *************************** DDC
                    }
                    else
                    {
                         // Measure NON-DDC 
                         if (TaskTrace) cout << "RFDIAG.SetMeasureUser(" << msrPorts << "," << path << "," << RF_SCALAR << "," << msrPoint1LevelsM1D[0] << "," << freqS << "RF_FILTER_BAND_PASS, 1.0e6, 1.0e6);" << endl;
                            RFDIAG.SetMeasureUser( msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, nomLOOffsetFreq, RF_FILTER_BAND_PASS, 1.0e6, 1.0e6 );

                         if (TaskTrace) cout << "RF.SetDigitizer(" << msrPorts << ",4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);" << endl;
                         RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
                         RF.Prepare();
                         TIME.Wait( (f==0) ? SourceDelay : FrequencyDelay );
                         RFDIAG.StartMeasure(msrPorts);

                         if (TaskTrace) cout << "RFDIAG.ReadPower(measurePorts, MeasuredPathPower, FloatM1D(numPorts, m_RefPathNominalMeasuredPower));" << endl;
                         FloatM1D digPoint1RdgsM1D(numMsrPorts);
                         RFDIAG.ReadPower( msrPorts, digPoint1RdgsM1D, msrPoint1LevelsM1D ); 
                         digPoint1RdgsArrayM1D[f] = digPoint1RdgsM1D;

                         if (TaskTrace) cout << "\t digPoint1RdgsArrayM1D[" << f << "]=" << digPoint1RdgsArrayM1D[f] << endl;
                    }

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                    tMeasure=TIME.GetTimer();
                    sumMeasure += (tMeasure-tSource);
                    fCount++;

                    //if( TaskTrace ) cout << "TIME.GetTimer()= " << TIME.GetTimer() << endl;
                    if( TaskTrace ) cout << "Next Frequency " << endl;

                } // for( f  measure

                if( TaskTrace ) cout << "------------------- process digitizer loop data ----------- " << endl;

                t1=TIME.GetTimer();

                if (IsDDC) 
                {
                    //START Get Digitizer frequency loop readings ****************************************** DDC
                    DownConvert_ScalarGetReadingsArray( digPoint1RdgsArrayM1D );
                    //END Get Digitizer frequency loop readings ****************************************** DDC

                    tConvert=TIME.GetTimer();
                    sumConvert += (tConvert-t1);
                }

				// loop through FrequencyList to process digitizer measurements
				for( unsigned int f=0 ; f < numFreqs ; f++)
				{
					tp1=TIME.GetTimer();

					if( TaskTrace )	cout << "----------------f" << f << "------process digitizer gain----------- " << endl;

					// get readings from frequency loop arrays
					FloatM1D freqM1D(numMsrPorts); freqM1D = frequencyArrayM1D[f]; // Hz
					FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports

                    FloatM1D maxPoint1LevelsM1D(numMsrPorts); maxPoint1LevelsM1D = maxPoint1LevelsArrayM1D[f]; //dBm 
                    FloatM1D srcPoint1LevelsM1D(numMsrPorts); srcPoint1LevelsM1D = srcPoint1LevelsArrayM1D[f]; //dBm 
                    FloatM1D msrPoint1LevelsM1D(numMsrPorts); msrPoint1LevelsM1D = msrPoint1LevelsArrayM1D[f]; //dBm 
                    FloatM1D digPoint1RdgsM1D(numMsrPorts); digPoint1RdgsM1D = digPoint1RdgsArrayM1D[f];

					tp2=TIME.GetTimer();
					dGetRdg=tp2-tp1;
					sumGetRdg += dGetRdg;

                    // Determine Corrected Point1 Source Levels
                    FloatM1D correctedSrcPoint1LevelsM1D(numMsrPorts);
                    unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if(mHzNum>7999)	mHzNum=7999;
                    for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                    {
                        // Get the Corrected Source level for each Port
                        PinM srcPort = srcPorts[pinIndex];
                        unsigned int srcPortNum = GetChanFromPinM( srcPort ); if( srcPortNum<1 || srcPortNum>32 ) srcPortNum = 0;
                        int srcLevelNum = (int)(srcPoint1LevelsM1D[SITE_1][pinIndex]);
                        if( TaskTrace )	cout << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << srcLevelNum << ");" << endl;
                        FloatM correctedSrcLevel = GetScaSrcRefTable(srcPortNum,mHzNum,srcLevelNum);
                        correctedSrcPoint1LevelsM1D.SetValue(pinIndex, correctedSrcLevel);
                    }
                    // Get autocal loadboard thru magnitude factors 
                    FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );       
                    if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                    // Calculate the Corrected Measure Input Level
                    FloatM1D correctedMsrPoint1LevelsM1D(numMsrPorts);
                    correctedMsrPoint1LevelsM1D = correctedSrcPoint1LevelsM1D + lb_s12MagsM1D;

                    if( TaskTrace )	cout << "correctedSrcPoint1LevelsM1D = " << correctedSrcPoint1LevelsM1D << endl;
                    if( TaskTrace )	cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                    if( TaskTrace )	cout << "correctedMsrPoint1LevelsM1D = correctedSrcPoint1LevelsM1D + lb_s12MagsM1D =" << correctedMsrPoint1LevelsM1D << endl;

					// calculate Digitizer Gain Cal Factors
					FloatM1D digGainFactorsM1D(numMsrPorts);
					digGainFactorsM1D = digPoint1RdgsM1D - correctedMsrPoint1LevelsM1D; // dBm
                    if( TaskTrace )	cout << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;
					if( TaskTrace )	cout << "digGainFactorsM1D = digPoint1RdgsM1D - correctedMsrPoint1LevelsM1D =" << digGainFactorsM1D << endl;

					tp3=TIME.GetTimer();
					dCalCF=tp3-tp2;
					sumCalCF += dCalCF;

					//Get the Digitzer Gain cal factor limits at this frequency
					FloatS dlogTarget=0.0;
					FloatS dlogLoLim=-100.0;
					FloatS dlogHiLim=+100.0;
					GetTaskLimitsDigitizer( dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim, path, discriminator, freqS );

					// Handle Simulation
					if( using_sim ) digGainFactorsM1D = ((double)(dlogTarget));

					tp4=TIME.GetTimer();
					dGetLim=tp4-tp3;
					sumGetLim += dGetLim;

					// Loop through the Ports and Datalog Cal Factors
					StringS dlogComment ="";    
					for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
					{
                        // datalog each port
                        PinM dlogPort = msrPorts[pinIndex];
                        int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                       // unsigned int mHzNum = (unsigned int)(freqS/1.0e6 ); if(mHzNum>7999)	mHzNum=7999;
                        unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzNum );
                        double dlogValue = digGainFactorsM1D[SITE_1][ pinIndex ];
                        FloatS maxMsrLevelS = maxPoint1LevelsM1D[SITE_1][pinIndex];
                        FloatS srclevelS = srcPoint1LevelsM1D[SITE_1][pinIndex];
                        FloatS correctedSrcS = correctedSrcPoint1LevelsM1D[SITE_1][pinIndex];
                        
                        FloatS lb_s12MagS = lb_s12MagsM1D[SITE_1][pinIndex];
                        FloatS msrlevelS = msrPoint1LevelsM1D[SITE_1][pinIndex];
                        FloatS correctedMsrS = correctedMsrPoint1LevelsM1D[SITE_1][pinIndex];
                        FloatS digRdgS = digPoint1RdgsM1D[SITE_1][pinIndex]; 
                        GetDlogComment( dlogComment, "CalRF GainDigCalFactor", path, discriminator, freqS, srclevelS+FloatS(nom10dBThru) );

						tdx1=TIME.GetTimer();
						TaskPass &= pDatalogger->DLog(  dlogTestID, 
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
						tdx2=TIME.GetTimer();
						tdxsum += (tdx2-tdx1);
						// show additional info in Factory Mode
						if( ExpandedDatalog==true )
						{
                            StringS dlogMessage =       StringS("                                      Max Path Level    = ") + maxMsrLevelS.GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Sourced Level     = ") + srclevelS.GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Source Corrected  = ") + correctedSrcS.GetText() + StringS(" dBm\n")
                                                      + StringS("                                      ALB 10dB Thru     = ") + lb_s12MagS.GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Input Level       = ") + correctedMsrS.GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Digitizer Reading = ") + digRdgS.GetText() + StringS(" dBm\n");                     
                            pDatalogger->DLogTestMessage( 0, dlogMessage );
						}

                        // Collect the digitizer plot data
                        IntS pathIndex = 3*((IntS)path-1) + (IntS)discriminator;

                        if( useDebugFreq==false ) 
                        {
                            // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                            ArrayOfDigGainPathPlotArrays[pathIndex][0][mHzNum]                 = double(freqS);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum][mHzNum]       = dlogValue;		   // y-axis dig digRdgS factor
                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth-2][mHzNum] = double(dlogLoLim);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth-1][mHzNum] = double(dlogHiLim);  // x-axis frequency
                       }
                        else
                        {
                            // For debug, all of the measurements were made at the same frequency (DebugFreq)
                            ArrayOfDigGainPathPlotArrays[pathIndex][0][f]                 = double(f+1);       // x-axis frequency number
                            ArrayOfDigGainPathPlotArrays[pathIndex][dlogPortNum][f]       = dlogValue;		   // y-axis dig digRdgS factor
                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth-2][f] = double(dlogLoLim);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[pathIndex][gPlotArrayWidth-1][f] = double(dlogHiLim);  // x-axis frequency
                                                                                                              
                        }

						if( TaskTrace )	cout << "Next Frequency " << endl;

					} // for( unsigned int pinIndex=0

					tp5=TIME.GetTimer();
					dDlog=tp5-tp4;
					sumDlog += dDlog;

					// save cal digGainFactorsM1D
                    if( TaskIsInCalMode==true )
                    {
					    if( TaskTrace ) cout << "pRF32CalObj->Set(" << RF32_SCALAR_MEASURE_RF_PATH_GAIN << ", " << msrPorts << ", " << path << ", " << discriminator << ", "
										<< freqM1D << ", " << digGainFactorsM1D << "); " << endl;
                        pRF32CalObj->Set(RF32_SCALAR_MEASURE_RF_PATH_GAIN, msrPorts, path, discriminator, freqM1D, digGainFactorsM1D); 
						if( TaskTrace ) cout << "pRF32CalObj->Set() Done" << endl;
                    }

					tp6=TIME.GetTimer();
					dSetCF=tp6-tp5;
					sumSetCF += dSetCF;

					// Check for reset until generic datalogger or system throws an exception
					if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

				}// for( f  process digitizer gain

				tProcess=TIME.GetTimer();
				sumProcess += (tProcess-tConvert);

				pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of frequencies

				if( TaskTrace )	cout << "Next Discriminator " << endl;
				discrsCount++;

			} // for( RF_PORT_DISCRIMINATOR

			tStartBottomLoopPaths=TIME.GetTimer();

			if( TaskTrace )	cout << "Next Path " << endl;

			tFinishBottomLoopPaths=TIME.GetTimer();
			sumBottomLoopPaths += tFinishBottomLoopPaths-tStartBottomLoopPaths;

			pathsCount++;
		} //for( RF_RCV_PATH path  

		// Save a block of cal digGainFactorsM1D
         if( TaskIsInCalMode==true )
             pRF32CalObj->Save( false );  

		tStartBottomLoopPorts=TIME.GetTimer();

		pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer

        if (IsDDC) 
        {
            //START DownConvert_Disconnect *********************************************** DDC
            DownConvert_Disconnect();
            //END DownConvert_Disconnect *********************************************** DDC
            }

		if( TaskTrace )	cout << "Next Ports " << endl;
		ResetMuxesAndPorts();

        // Unlock Source
        RF.SetSource( srcPorts, lockLevelM1D, lockFreqM1D );
        RF.SetPathMode( srcPorts, RF_PATH_NORMAL );

		tFinishBottomLoopPorts=TIME.GetTimer();
		sumBottomLoopPorts += tFinishBottomLoopPorts-tStartBottomLoopPorts;

		portsCount++;

	} // for( RFCalPortFreqList

    // Save a block of cal digGainFactorsM1D
    if( TaskIsInCalMode==true )
    {
        cout << "Wait: Saving Calfactors to Temp Calfile" << endl;
        double timeStart=TIME.GetTimer();
        pRF32CalObj->Save( false );
        double timeFinish=TIME.GetTimer();
        cout << "Done: Saving Calfactors to Temp Calfile " << timeFinish-timeStart << "seconds" << endl << endl;
    }

	// Leave the AutoCalLoadBoard open for the next task.  It will be closed in RF32CalCleanup
	//if( RF32Base::GroupLbStatus==false) LbStatus = RF.CloseAutoCalLoadBoard();

	tStartPlots=TIME.GetTimer();

    // pRF32CalObj->DumpCalfactorMaps(); // enabled by environment variable RF32_DEBUG_CALOBJECT

	// plot all paths and channels for discriminator = RF_PORT_DISCRIMINATOR_BYPASS
    cout << "Wait: Plotting" << endl;
    double timeStart=TIME.GetTimer();

    for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++)
    {

        IntS pathNum  =  (pathIndex/3)+ 1;
        IntS discriminatorNum =  (pathIndex%3) + 1;

        if( SelectedPath!=0  && SelectedPath!=IntS(pathNum)) continue;
        if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminatorNum)) continue;                                                                                                            

        // Plot Digitizer Gain CalFactors
        PlotFloatS2DArray( ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
                           StringS("CalRFDigGainDDC") +StringS("_Path") + IntS((int)pathNum).GetText() + StringS("_Discr") + discriminatorNum.GetText(), // plotFileName,
                           GetExternalName() + StringS(" Cal: RFDigGainDDC - Path") + pathNum.GetText() + StringS(" Discr") + discriminatorNum.GetText(),	 // plotTitle,
                           StringS("Frequency(Hz)"),							                             // XLabel,
                           StringS("Cal Factor(dB)"),										                 // YLabel,
                           SystemIdentificationString,														 // Series Description
                           StringS("RF32_"),																 // SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDig );												 // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 
        // Statistic
        if( useDebugFreq==true && EnablePlotDig==true )
        {
            cout << endl << "Path = " << pathIndex << endl;
            StatisticsOfFloatS2DArray( ArrayOfDigGainPathPlotArrays[pathIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );
        }
    }// for( int pathIndex...

    double timeFinish=TIME.GetTimer();
    cout << "Done: Plotting " << timeFinish-timeStart << "seconds" << endl << endl;

	tFinishPlots=TIME.GetTimer();
	sumPlots += tFinishPlots-tStartPlots;

	// Datalog Message the Task Time
	if( TaskTrace )	cout << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;

    // Time Tracing
    if( TimeTrace==true )
    {
    	double taskTime = TIME.StopTimer();
    	char taskName[256];
    	strncpy( taskName, GetExternalName(), 255 );
    	pDatalogger->DLogTestMessage( 0, "%s time = %f\n", taskName, taskTime );
    
    	time( &endTime);
    	double diffTime = difftime( endTime, startTime);
    	pDatalogger->DLogTestMessage( 0, "%s time = %f\n", taskName, diffTime );

		cout << "----------------TIME TRACE TABULATION DDC----------" << endl;
		dMisc=tMisc-tStart;
		dGetPortList=tGetPortList-tMisc; 
		dOpenAutoLB=tCheckOpenAutoLB-tGetPortList;
		dResetMuxes=tResetMuxes-tCheckOpenAutoLB;

		cout << "dMisc=" << dMisc << endl;
		cout << "dGetPortList     =" << dGetPortList << endl;
		cout << "dOpenAutoLB      =" << dOpenAutoLB << endl;
		cout << "dResetMuxes      =" << dResetMuxes << endl;
		cout << "TotalBeforeLoops =" << dMisc+dGetPortList+dOpenAutoLB+dResetMuxes << endl;
		cout << endl;
		cout << "sumTopLoopPorts  =" << sumTopLoopPorts << endl;
		cout << "sumTopLoopPaths  =" << sumTopLoopPaths << endl;
		cout << "sumTopLoopDiscrs =" << sumTopLoopDiscrs << endl;
		cout << endl;
		cout << "sumSource  =" << sumSource << endl;
		cout << "sumMeasure =" << sumMeasure << endl;
		cout << "sumConvert =" << sumConvert << endl;
		cout << "sumProcess =" << sumProcess << endl;
		cout << "sumTotal   =" << sumSource+sumMeasure+sumConvert+sumProcess << endl;
		cout << endl;
		cout << "sumGetRdg/fCount    =" << sumGetRdg/fCount << endl;
		cout << "sumCalCF/fCount     =" << sumCalCF/fCount << endl;
		cout << "sumGetLim/fCount    =" << sumGetLim/fCount << endl;
		cout << "sumDlog/fCount      =" << sumDlog/fCount << endl;
		cout << "sumSetCF/fCount     =" << sumSetCF/fCount << endl;
		cout << "TotalProcess/fCount =" << (sumGetRdg+sumCalCF+sumGetLim+sumDlog+sumSetCF)/fCount << endl;
		cout << endl;
		cout << "tdxsum/fCount =" << tdxsum/fCount << endl;
		cout << endl;
		cout << "sumBottomLoopDiscrs =" << sumBottomLoopDiscrs << endl;
		cout << "sumBottomLoopPaths  =" << sumBottomLoopPaths << endl;
		cout << "sumBottomLoopPorts  =" << sumBottomLoopPorts << endl;
		cout << endl;
		cout << "fCount      =" << fCount << endl;
		cout << "discrsCount =" << discrsCount << endl;
		cout << "pathsCount  =" << pathsCount << endl;
		cout << "portsCount  =" << portsCount << endl;
		cout << endl;
		cout << "sumSource/fCount  =" << sumSource/fCount << endl;
		cout << "sumMeasure/fCount =" << sumMeasure/fCount << endl;
		cout << "sumConvert/fCount =" << sumConvert/fCount << endl;
		cout << "sumProcess/fCount =" << sumProcess/fCount << endl;
		cout << "sumTotal/fCount   =" << (sumSource+sumMeasure+sumConvert+sumProcess )/fCount << endl;
		cout << endl; 
		cout << "DownConvertTrigOutPins   =" << DownConvertTrigOutPins << endl;
		cout << "DownConvertDigitizerPins =" << DownConvertDigitizerPins << endl;
		cout << "DownConvertSyncTableName =" << DownConvertSyncTableName << endl;
		cout << "DownConvertSyncRef       =" << DownConvertSyncRef << endl;
		cout << "DownConvertMsrPath       =" << DownConvertMsrPath << endl;
		cout << "DownConvertMsrPorts      =" << DownConvertMsrPorts << endl;
		cout << "DownConvertMsrLevel      =" << DownConvertMsrLevel << endl;
		cout << "Last DownConvertFreq     =" << DownConvertFreq << endl;
		cout << "Last DownConvertLOOffset =" << DownConvertLOOffset << endl;
		cout << "DownConvertIfFreq        =" << DownConvertIfFreq << endl;
		cout << "DownConvertSampleFreq    =" << DownConvertSampleFreq << endl;
		cout << "DownConvertNumLoops      =" << DownConvertNumLoops << endl;
		cout << "DownConvertNumUtps       =" << DownConvertNumUtps << endl;
		cout << "Last DownConvertPath     =" << DownConvertPath << endl;
		cout << "DownConvertCaptureTime   =" << DownConvertCaptureTime << endl;
		cout << "DownConvertUtpTime       =" << DownConvertUtpTime << endl;
		cout << "DownConvertNumMsrPorts   =" << DownConvertNumMsrPorts << endl;
		cout << "DownConvertNumCaptures   =" << DownConvertNumCaptures << endl;
		cout << "DownConvertDigM          =" << DownConvertDigM << endl;
		cout << "DownConvertDigN          =" << DownConvertDigN << endl;
		cout << "------------------------------------- ----------" << endl;
	}

    // mark task end time
    EndTaskTimeTrace();

} // end DCVTaskExecute


void RF32CalScalarMeasureRFUsingDownConverter::TaskCleanup(bool is_reset)	// Cleanup hardware setup
{
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace )
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}

    bool IsDDC = RF32Base::DownConvertEnabled;
    if (IsDDC) 
    {    //START DownConvert_Disconnect *********************************************** DDC
        DownConvert_Disconnect();
        //END DownConvert_Disconnect *********************************************** DDC
    }

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	if( TaskTrace ) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);

}

void RF32CalScalarMeasureRFUsingDownConverter::UpdateCharParams()			// Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


bool RF32CalScalarMeasureRFUsingDownConverter::GetTaskLimitsDigitizer(                       // will return true if found
																							 UTL::FloatS &Expected,				 // Expected value
																							 UTL::FloatS &LoLimit,				 // Low limit returned value
																							 UTL::FloatS &HiLimit,				 // High limit returned value
																							 const UTL::FloatS &ExDef,			 // Expect default value
																							 const UTL::FloatS &LoDef,			 // Low default value
																							 const UTL::FloatS &HiDef,			 // High default value
																							 RF_RCV_PATH path,					 // path enum
																							 RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
																							 const UTL::FloatS &freq			 // frequency Hz
																	 )
{
	bool rtnBool = false;

    switch( discriminator )
    {
        case UTL::RF_PORT_DISCRIMINATOR_BYPASS:
            switch( path )
            {
                case UTL::RF_RCV_PATH_1:
                    rtnBool = GetPWLTaskLimits("CFDigPath1D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_2:
                    rtnBool = GetPWLTaskLimits("CFDigPath2D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_3:
                    rtnBool = GetPWLTaskLimits("CFDigPath3D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_4:
                    rtnBool = GetPWLTaskLimits("CFDigPath4D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_5:
                    rtnBool = GetPWLTaskLimits("CFDigPath5D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_6:
                    rtnBool = GetPWLTaskLimits("CFDigPath6D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_7:
                    rtnBool = GetPWLTaskLimits("CFDigPath7D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_8:
                    rtnBool = GetPWLTaskLimits("CFDigPath8D3_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                default:
                    rtnBool = GetPWLTaskLimits("CFDigPathDEFAULT_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
            }
            break;
        case UTL::RF_PORT_DISCRIMINATOR_1_6GHZ:
            switch( path )
            {
                case UTL::RF_RCV_PATH_1:
                    rtnBool = GetPWLTaskLimits("CFDigPath1D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_2:
                    rtnBool = GetPWLTaskLimits("CFDigPath2D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_3:
                    rtnBool = GetPWLTaskLimits("CFDigPath3D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_4:
                    rtnBool = GetPWLTaskLimits("CFDigPath4D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_5:
                    rtnBool = GetPWLTaskLimits("CFDigPath5D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_6:
                    rtnBool = GetPWLTaskLimits("CFDigPath6D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_7:
                    rtnBool = GetPWLTaskLimits("CFDigPath7D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_8:
                    rtnBool = GetPWLTaskLimits("CFDigPath8D2_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                default:
                    rtnBool = GetPWLTaskLimits("CFDigPathDEFAULT_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
            }
            break;
        case UTL::RF_PORT_DISCRIMINATOR_3_2GHZ:
            switch( path )
            {
                case UTL::RF_RCV_PATH_1:
                    rtnBool = GetPWLTaskLimits("CFDigPath1D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_2:
                    rtnBool = GetPWLTaskLimits("CFDigPath2D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_3:
                    rtnBool = GetPWLTaskLimits("CFDigPath3D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_4:
                    rtnBool = GetPWLTaskLimits("CFDigPath4D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_5:
                    rtnBool = GetPWLTaskLimits("CFDigPath5D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_6:
                    rtnBool = GetPWLTaskLimits("CFDigPath6D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_7:
                    rtnBool = GetPWLTaskLimits("CFDigPath7D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                case UTL::RF_RCV_PATH_8:
                    rtnBool = GetPWLTaskLimits("CFDigPath8D1_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
                default:
                    rtnBool = GetPWLTaskLimits("CFDigPathDEFAULT_dB", freq, Expected, LoLimit, HiLimit, ExDef, LoDef, HiDef);
                    break;
            }
            break;
        default:
            break;
    }

	return( rtnBool);
} // GetTaskLimitsDigitizer()




void RF32CalScalarMeasureRFUsingDownConverter::GetDlogComment( 	UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
												const UTL::StringS &description,    // Describe the test
												RF_RCV_PATH path,                   // path enum
												RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
												const UTL::FloatS &freq,            // frequency Hz
                                                const UTL::FloatS &msrlevelS         // msrlevelS in dBm 
                                                )

{
	// TODO: maybe use ??? char suffix[256]=""; IO.Print(suffix, ",path%i,discriminator%i,freq=%f", UnsignedS(path), UnsignedS(discriminator), freq );
	FloatS freqMhz = freq/1.0e6;
	dlogComment  = 	description 
				+ StringS(" path") + UnsignedS(path).GetText()
				+ StringS(" discr") + UnsignedS((unsigned int)discriminator+1).GetText() 
				+ StringS(" ") + freqMhz.GetText() + StringS("MHz")
                + StringS(" ") + msrlevelS.GetText() + StringS("dBm");
} // GetDlogComment()



void RF32CalScalarMeasureRFUsingDownConverter::GetCharParameters()
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter ("EnablePlotDig", EnablePlotDig))
        cout<<"Internal Error: Characaterization Parameter EnablePlotDig not found, defaulting to " << EnablePlotDig << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_DIG_ENABLE_PLOT"; EnablePlotDig = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDig!=false) cout << "EnablePlotDig = " << EnablePlotDig <<  endl;

    if( !GetCharParameter ("SelectedPort", SelectedPort))
        cout<<"Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_SELECTED_PORT"; SelectedPort = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedPort<0 || SelectedPort>32 ) SelectedPort = 1;
    if( TaskTrace || SelectedPort!=0) cout << "SelectedPort = " << SelectedPort <<  endl;

    if( !GetCharParameter ("SelectedPath", SelectedPath))
        cout<<"Internal Error: Characaterization Parameter SelectedPath not found, defaulting to " << SelectedPath << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_SELECTED_PATH"; SelectedPath = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedPath<0 || SelectedPath>7 ) SelectedPath = 0;
    if( TaskTrace || SelectedPath!=0) cout << "SelectedPath = " << SelectedPath <<  endl;

    if( !GetCharParameter ("SelectedDiscriminator", SelectedDiscriminator))
        cout<<"Internal Error: Characaterization Parameter SelectedDiscriminator not found, defaulting to " << SelectedDiscriminator << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_SELECTED_DISCRIMINATOR"; SelectedDiscriminator = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || SelectedDiscriminator!=0) cout << "SelectedDiscriminator = " << SelectedDiscriminator <<  endl;

    if( !GetCharParameter ("NumDebugFreqs", NumDebugFreqs))
        cout<<"Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_NUM_DEBUG_FREQS"; NumDebugFreqs = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
        if( NumDebugFreqs<2 ) NumDebugFreqs=2;
    if( TaskTrace || NumDebugFreqs!=10) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

    if( !GetCharParameter ("DebugFreq", DebugFreq))
        cout<<"Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_DEBUG_FREQ"; DebugFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

    if( !GetCharParameter ("MsrLevelBelowMax", MsrLevelBelowMax))
        cout<<"Internal Error: Characaterization Parameter MsrLevelBelowMax not found, defaulting to " << MsrLevelBelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_MSRLEVEL_BELOW_MAX"; MsrLevelBelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || MsrLevelBelowMax!=15.0) cout << "MsrLevelBelowMax = " << MsrLevelBelowMax <<  endl;

    if( !GetCharParameter ("OverrideCalMode", OverrideCalMode) )
        cout<<"Internal Error: Characaterization Parameter OverrideCalMode not found, defaulting to " << OverrideCalMode << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_CALMODE"; OverrideCalMode = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( OverrideCalMode<0 || OverrideCalMode>2 ) OverrideCalMode = 0;
    if( TaskTrace || OverrideCalMode!=0) cout << "OverrideCalMode = " << OverrideCalMode <<  endl;
    // Override TaskIsInCalMode
    TaskIsInCalMode = true;
    if( OverrideCalMode==1)
    {
        TaskIsInCalMode=true;
    }
    else if( OverrideCalMode==2)
    {
        TaskIsInCalMode=false;
        TaskPass=false;
    }

} // GetCharParameters()



//RFDIAG.SetDebug( RF_DEBUG_INFO );
//RFDIAG.SetDebug( RF_DEBUG_OFF);



UDSTASK_CLASS(RF32CalScalarMeasureRFUsingDownConverter)

