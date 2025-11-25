// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureRFHFGhz.cpp
// Description: RF32 DCV source file
// 

#include "RF32VerifyScalarMeasureRFHF.h"

using namespace DCV;  // DCV Namespace
using namespace std;

static int gPlotArrayWidth = 35;       // 0=Xaxis, 1..32=Ports, 33=LoLimit, 34=HiLimits
static int gPlotArrayLength = 8000;    // 8GHz/1MHz = 8000, 0=0..<1MHz, 1=1MHz..<2MHz, etc, 8000=8GHz..8.001GHz
static double gPlotArrayEmptyVal = 0.0;
static int gNumPlotArrays = 24; //  3 x 8 levels, one on each discriminator for each of 8 paths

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

static FloatS2D DetGainPath1PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath2PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath3PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath4PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath5PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath6PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath7PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath8PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static FloatS2D DetGainPath9PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath10PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath11PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath12PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath13PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath14PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath15PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath16PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static FloatS2D DetGainPath17PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath18PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath19PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath20PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath21PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath22PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath23PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);
static FloatS2D DetGainPath24PlotArray(gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal);

static ArrayOfFloatS2D ArrayOfDetGainPathPlotArrays(gNumPlotArrays);


void RF32VerifyScalarMeasureRFHF::InitParams()				// Used to initialize Task data
{
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

	// characterization parameters added here.
	AddCharParameter( "SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
	AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedDiscriminator", "0=All, 1=RF_PORT_DISCRIMINATOR_3_2GHZ, 2=RF_PORT_DISCRIMINATOR_1_6GHZ, 3=RF_PORT_DISCRIMINATOR_BYPASS", IntS(0) );
    AddCharParameter( "SelectedFreq",     "0.0=All, Num>0.0 the selected frequency only.", FloatS(0) );
    AddCharParameter( "DebugFreq", "Frequency used when NUM_DEBUG_FREQS <= 5.", FloatS(0));
	AddCharParameter( "NumDebugFreqs", "Divides 0 to 6GHz into N+2 equal Frequency steps and adds all but the 0 and 6GHz.", IntS(10));
    AddCharParameter( "EnablePlotDig", "TRUE=Enable Digitizer Plotting.", BoolS(false));
//    AddCharParameter( "MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(15.0));

		ArrayOfDigGainPathPlotArrays[0]=DigGainPath1PlotArray;
		ArrayOfDigGainPathPlotArrays[1]=DigGainPath2PlotArray;
		ArrayOfDigGainPathPlotArrays[2]=DigGainPath3PlotArray;
		ArrayOfDigGainPathPlotArrays[3]=DigGainPath4PlotArray;
		ArrayOfDigGainPathPlotArrays[4]=DigGainPath5PlotArray;
		ArrayOfDigGainPathPlotArrays[5]=DigGainPath6PlotArray;
		ArrayOfDigGainPathPlotArrays[6]=DigGainPath7PlotArray;
		ArrayOfDigGainPathPlotArrays[7]=DigGainPath8PlotArray;

		ArrayOfDigGainPathPlotArrays[8]=DigGainPath9PlotArray;
		ArrayOfDigGainPathPlotArrays[9]=DigGainPath10PlotArray;
		ArrayOfDigGainPathPlotArrays[10]=DigGainPath11PlotArray;
		ArrayOfDigGainPathPlotArrays[11]=DigGainPath12PlotArray;
		ArrayOfDigGainPathPlotArrays[12]=DigGainPath13PlotArray;
		ArrayOfDigGainPathPlotArrays[13]=DigGainPath14PlotArray;
		ArrayOfDigGainPathPlotArrays[14]=DigGainPath15PlotArray;
		ArrayOfDigGainPathPlotArrays[15]=DigGainPath16PlotArray;

		ArrayOfDigGainPathPlotArrays[16]=DigGainPath17PlotArray;
		ArrayOfDigGainPathPlotArrays[17]=DigGainPath18PlotArray;
		ArrayOfDigGainPathPlotArrays[18]=DigGainPath19PlotArray;
		ArrayOfDigGainPathPlotArrays[19]=DigGainPath20PlotArray;
		ArrayOfDigGainPathPlotArrays[20]=DigGainPath21PlotArray;
		ArrayOfDigGainPathPlotArrays[21]=DigGainPath22PlotArray;
		ArrayOfDigGainPathPlotArrays[22]=DigGainPath23PlotArray;
		ArrayOfDigGainPathPlotArrays[23]=DigGainPath24PlotArray;

		ArrayOfDetGainPathPlotArrays[0]=DetGainPath1PlotArray;
		ArrayOfDetGainPathPlotArrays[1]=DetGainPath2PlotArray;
		ArrayOfDetGainPathPlotArrays[2]=DetGainPath3PlotArray;
		ArrayOfDetGainPathPlotArrays[3]=DetGainPath4PlotArray;
		ArrayOfDetGainPathPlotArrays[4]=DetGainPath5PlotArray;
		ArrayOfDetGainPathPlotArrays[5]=DetGainPath6PlotArray;
		ArrayOfDetGainPathPlotArrays[6]=DetGainPath7PlotArray;
		ArrayOfDetGainPathPlotArrays[7]=DetGainPath8PlotArray;

		ArrayOfDetGainPathPlotArrays[8]=DetGainPath9PlotArray;
		ArrayOfDetGainPathPlotArrays[9]=DetGainPath10PlotArray;
		ArrayOfDetGainPathPlotArrays[10]=DetGainPath11PlotArray;
		ArrayOfDetGainPathPlotArrays[11]=DetGainPath12PlotArray;
		ArrayOfDetGainPathPlotArrays[12]=DetGainPath13PlotArray;
		ArrayOfDetGainPathPlotArrays[13]=DetGainPath14PlotArray;
		ArrayOfDetGainPathPlotArrays[14]=DetGainPath15PlotArray;
		ArrayOfDetGainPathPlotArrays[15]=DetGainPath16PlotArray;

		ArrayOfDetGainPathPlotArrays[16]=DetGainPath17PlotArray;
		ArrayOfDetGainPathPlotArrays[17]=DetGainPath18PlotArray;
		ArrayOfDetGainPathPlotArrays[18]=DetGainPath19PlotArray;
		ArrayOfDetGainPathPlotArrays[19]=DetGainPath20PlotArray;
		ArrayOfDetGainPathPlotArrays[20]=DetGainPath21PlotArray;
		ArrayOfDetGainPathPlotArrays[21]=DetGainPath22PlotArray;
		ArrayOfDetGainPathPlotArrays[22]=DetGainPath23PlotArray;
		ArrayOfDetGainPathPlotArrays[23]=DetGainPath24PlotArray;

		// Clear the plot arrays
		for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++ )
				for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++ )
						for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++ )
								ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;


}


void RF32VerifyScalarMeasureRFHF::TaskSetup()				// Hardware setup
{
	// Hardware setup should be done here.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

}


void RF32VerifyScalarMeasureRFHF::DCVTaskExecute()		 // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	// trace Internal Task Name 									
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

	// Note: Global Options are set by RF32CalSetup task
	// Note: TaskTrace and DoSerialMeasure are set by RF32CalSetup task
	// Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_DCV	// Note: RF32 AutoCalLoadBoard is opened by the RF32CalSetup task

    RF_AUTOCAL_TYPE AutoCalLBType = RF.GetAutoCalLoadBoardType ();
    if ( AutoCalLBType == RF_AUTOCAL_32)
    {
	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasureRFHF" );

	// Get Characterization Parameters 
	GetCharParameters();

    bool useDebugFreq = (DebugFreq>0.0);
    if( TaskTrace )	cout << "useDebugFreq = " << useDebugFreq << endl;

//    Point1BelowMaxMeasLevel_dB = MsrLevelBelowMax;	 // dB  
//    if( TaskTrace )	cout << "Point1BelowMaxMeasLevel_dB = " << Point1BelowMaxMeasLevel_dB << endl;


	// determine the Verify List of ports and frequencies from the CalObject
    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
	UnsignedS numPinSets = pCalList->size();
	if( TaskTrace )	cout << "numPinSets = " << numPinSets <<  endl;
	if( numPinSets<1 )
		throw TaskIncompleteException( "Verify Port List Has No Ports" );


	// open the AutoCalLoadBoard for use if it is not open
	if( TaskTrace )	cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "AutoCal Loadboard Not Open" );

    RF.Initialize();
    TIME.Wait( InitializeDelay*2 );
	ResetAll();
    RF.SetAutoCalLoadBoardExternalSourceOn();
    TIME.Wait(1.00);

	// loop through list of ports
	if( TaskTrace )	cout << "-------------------------------Loop Through the CalList----------------------- " << endl;
    
       
    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );
    Get_6GhzTo8GhzSourceFactors();
    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE );
    Verify_6GhzTo8GhzScalarMeasure();

    PlotRFMeasureData(ArrayOfDigGainPathPlotArrays, EnablePlotDig );

    }
    else 
    cout << "RF32 Autocal LoadBoard not detected. Skipping task" << endl;
}


void RF32VerifyScalarMeasureRFHF::TaskCleanup(bool is_reset)	// Cleanup hardware setup
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace )
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}
    RF.SetAutoCalLoadBoardExternalSourceOff();
}

void RF32VerifyScalarMeasureRFHF::UpdateCharParams()			// Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

	GetCharParameters();
}


void RF32VerifyScalarMeasureRFHF::GetDlogComment( 	UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
												const UTL::StringS &description,    // Describe the test
												RF_RCV_PATH path,                   // path enum
												RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
												const UTL::FloatS &freq,            // frequency Hz
                                                const UTL::FloatS &msrlevel         // msrlevel in dBm 
                                                )
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::GetDlogComment()" << endl;

	// TODO: maybe use ??? char suffix[256]=""; IO.Print(suffix, ",path%i,discriminator%i,freq=%f", UnsignedS(path), UnsignedS(discriminator), freq );
	FloatS freqMhz = freq/1.0e6;
	dlogComment  = 	description 
				+ StringS(" path") + UnsignedS(path).GetText()
				+ StringS(" discr") + UnsignedS((unsigned int)discriminator+1).GetText() 
				+ StringS(" ") + freqMhz.GetText() + StringS("MHz")
                + StringS(" ") + msrlevel.GetText() + StringS("dBm");
} // GetDlogComment()








void RF32VerifyScalarMeasureRFHF::Get_6GhzTo8GhzSourceFactors()
{
if ( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::Get_6GhzTo8GhzSourceFactors()" << endl;

    PinM pinMsr;
    UnsignedS pinIndex;
    UnsignedS numOfPowerSensorAverages =1;
    UnsignedS numMsrPorts;
    UnsignedS numOfDigitizerAverages = 1;
    UnsignedS digNumSamples = 4096;
    FloatS digSampleRate = 4.096e6;
    FloatS samplingWait = 1.1 * digNumSamples * numOfDigitizerAverages/digSampleRate; //wait for sampling to complete
    FloatM digAverage;
    IntS numRefAverages = 16;
    FloatS loadBoardPowerReadingAverage;
    FloatS maxMeasLevel = 0.0;
    FloatS sims;
    FloatS digitizerPathCorrection;

    FloatM simDataFloatM =0.0;
    FloatM loadBoardPowerReading;
    FloatM digitizerPowerReading;
    
    int  maxNumLevels = 8;
    //double pathMaxMeasureLevelArray[7]={ -32.0, -18.0, -6.0  ,  6.0,  20.0,  20.0,  20.0};
    //double pathMaxMeasureLevelArray[7]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0};
    double pathMaxMeasureLevelArray[8]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0, 5.0};

    
    //Set to Serial measurement mode
    RF_ENG_CAL_MODE PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    pinIndex =0;
    for ( RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); ++calListIter,++pinIndex)
    
    {
        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
        {
            for (UnsignedS mux = 1; mux <= 2; ++mux  )
            {
                RFDIAG.ResetMux(brick,mux);
                RFDIAG.SetSourceMux (brick, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);

            }
            RFDIAG.ResetMux(brick,3);
            for (UnsignedS port = 1; port <= 4; ++port  )
                RFDIAG.ResetPort(brick,port);
        }

        //do only one pin
        if (pinIndex > 0) continue;

        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        numMsrPorts = msrPorts.GetNumPins();
        FloatM1D msrFreqs = calStruct.FrequencyList;
        int numFreqs = msrFreqs.GetSize();
        pinMsr = msrPorts[0];

        FloatS1D levelAtExtInput(numFreqs);
        FloatS refVxLevel =0.0;            //max level for Vaunix Source

        RF.DefineSetup("EXTSource", pinMsr,RF_MEASURE);
        RF.ResolveSetup("EXTSource");
        if ( RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException( "ScaMeasRFSetup is invalid" );

        RF.ConnectAutoCalLoadBoard(pinMsr,RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);

        FloatS frequency;
        // loop through FrequencyList Read LB power sensor at each 
        for ( unsigned int freqIndex=0 ; freqIndex < numFreqs ; freqIndex++)
        {
            frequency = msrFreqs[SITE_1][freqIndex]; 

            // Skip Frequency if not selected
            bool isSelectedFreq = ( SelectedFreq==frequency );
            if( SelectedFreq!=0.0 && !isSelectedFreq )
            {
                cout << "Skipping Frequency " << frequency << endl;
                continue;
            }

            RF.SetAutoCalLoadBoardExternalSource (refVxLevel,frequency);
            TIME.Wait(ExtSourceDelay); 

            if (freqIndex ==0)
            {
                TIME.Wait( ExtSourceDelay *20);
            }
            else
                TIME.Wait(ExtSourceDelay);



            loadBoardPowerReadingAverage =0;
            for (int n=0; n < numOfPowerSensorAverages;n++)
            {
                RF.MeasureAutoCalLoadBoardPower (pinMsr, refVxLevel, frequency, loadBoardPowerReading, simDataFloatM);   //level is adjusted to take into account attenuator and fileter in line wit source
                loadBoardPowerReadingAverage += loadBoardPowerReading[SITE_1];
                if ( TaskTrace )  cout <<" Load Board Power Sensor Reading " << loadBoardPowerReading[SITE_1] <<endl;
            }
            loadBoardPowerReadingAverage = loadBoardPowerReadingAverage/numOfPowerSensorAverages;
            //Cal factors are already applied to LoadBoard Power Sensor readings
            levelAtExtInput[freqIndex] = loadBoardPowerReadingAverage;
        }// for frequency


        RF.ConnectAutoCalLoadBoard( pinMsr, RF_AUTOCAL_EXTERNAL_SOURCE);
        RF.SetDigitizer( pinMsr, digSampleRate, digNumSamples, 50e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numOfDigitizerAverages, false); 
        RF.Prepare();
        TIME.Wait(ALBConnectDelay);
        //Get correction levels for calibration
        FloatS2D arrayLevelsAtExtSource(maxNumLevels,numFreqs);

        for ( UnsignedS freqIndex=0 ; freqIndex < numFreqs ; ++freqIndex)
        {
            frequency = msrFreqs[SITE_1][freqIndex]; 

            // Skip Frequency if not selected
            bool isSelectedFreq = ( SelectedFreq==frequency );
            if( SelectedFreq!=0.0 && !isSelectedFreq )
            {
                cout << "Skipping Frequency " << frequency << endl;
                continue;
            }


            RF.SetAutoCalLoadBoardExternalSource (refVxLevel,frequency);


            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr   <<"\tRF_RCV_PATH_4.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);
            }

            if (freqIndex ==0)
            {
                TIME.Wait( ExtSourceDelay *20);
            }
            else
                TIME.Wait(ExtSourceDelay);
                    


            digAverage=0;
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;
                if( TaskTrace ) cout<<"Ref Dig Power Level. Level 1 Ref path 1: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
            }
            digitizerPowerReading = digAverage/numRefAverages;
            if( TaskTrace ) cout<<"levelAtExtInput = " << levelAtExtInput[freqIndex] <<"\tdigitizerPowerReading[SITE_1] = "<< digitizerPowerReading <<endl;

            FloatS digitizerPathCorrectionP1 = levelAtExtInput[freqIndex] - digitizerPowerReading[SITE_1];



            unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(frequency/1.0e6 )); if(mHzindex>7999)	mHzindex=7999;
            unsigned int dlogTestID = GetDlogTestID( 0, 2, 1, 0, 0, 0, 0, 0, mHzindex );

            StringS commentString;
            IO.Print(  commentString, "Port Correctiom Measurement. Set Get Level %.2edB, Freq: %.2eHz",FloatS(refVxLevel) ,FloatS(frequency)) ;
          //  TaskPass &= pDatalogger->DLog(  dlogTestID, pinMsr,  digitizerPathCorrectionP1, 0,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString,   1, STDF_RATIO_LINEAR);

            if ( TaskTrace )  cout << "Path Correction for frequency Level 1 Ref path 1: "<< frequency  <<" = "<< digitizerPathCorrectionP1<< endl;



            // Second Path Correction 
            FloatS setSourceLevel = refVxLevel-20;
            RF.SetAutoCalLoadBoardExternalSource (setSourceLevel,frequency);
            TIME.Wait(ExtSourceDelay);

            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr   <<"\tRF_RCV_PATH_4.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);

            }
            TIME.Wait(SourceDelay);
            digAverage=0;
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;
                if( TaskTrace ) cout<<"Ref Dig Power Level 2 Ref path 1: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
            }



            digitizerPowerReading = digAverage/numRefAverages;
            FloatM levelAtExtsource = digitizerPowerReading + digitizerPathCorrectionP1;



            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_3, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr   <<"\tRF_RCV_PATH_3.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);

            }

            TIME.Wait(SourceDelay);

            digAverage=0;
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                TIME.Wait(samplingWait);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;
                if( TaskTrace ) cout<<"Ref Dig Power Level 2 Ref path 2: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
            }
            digitizerPowerReading = digAverage/numRefAverages;
            FloatM digitizerPathCorrectionP2 = levelAtExtsource - digitizerPowerReading;


            if ( TaskTrace )  cout << "Path Correction for frequency Level 2 Ref path 2: "<< frequency  <<" = "<< digitizerPathCorrectionP2<< endl;

            for ( UnsignedS  levelIndex = 0;levelIndex < maxNumLevels; ++levelIndex )
            {
                double  labBrickLevel = pathMaxMeasureLevelArray[levelIndex];

                RF_RCV_PATH refPath;
                if (labBrickLevel < -20)
                {
                    refPath = RF_RCV_PATH_3;
                    digitizerPathCorrection = digitizerPathCorrectionP2[SITE_1];

                }
                else
                {
                    refPath = RF_RCV_PATH_4;
                    digitizerPathCorrection = digitizerPathCorrectionP1;
                }    
                    

                if (labBrickLevel > 10.0)
                     labBrickLevel = 10.0;
                if (labBrickLevel < -40.0)
                     labBrickLevel = -40.0;
                RF.SetAutoCalLoadBoardExternalSource (labBrickLevel,frequency);
                RFDIAG.SetMeasureUser(pinMsr, refPath, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);

                if (freqIndex ==0)
                {
                    TIME.Wait( ExtSourceDelay *20);
                }
                TIME.Wait(ExtSourceDelay);

                digAverage=0;
                for (int n=0; n<numRefAverages;n++)
                {
                    RF.StartMeasure(pinMsr);
                    TIME.Wait(samplingWait);
                    RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                    digAverage = digitizerPowerReading+digAverage;

                    if( TaskTrace ) cout<<"Cal Dig Power Level: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
                }

                digitizerPowerReading = digAverage/numRefAverages;
                array_Gen_Level_at_LabrickGenerator[levelIndex][freqIndex] =  digitizerPowerReading[SITE_1] + digitizerPathCorrection;
                array_Gen_Set_Level[levelIndex][freqIndex] = labBrickLevel;



                unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(frequency/1.0e6 )); if(mHzindex>7999)	mHzindex=7999;
                unsigned int dlogTestID = GetDlogTestID( 0, 3, levelIndex, 0, 0, 0, 0, 0, mHzindex );

                StringS commentString;
                IO.Print(  commentString, "VrfRFHF SrcReferenceMeasurement Freq: %.2eHz\tLevel: %.2fdBm" ,FloatS(frequency),FloatS(labBrickLevel)-16) ;
                TaskPass &= pDatalogger->DLog(  dlogTestID, pinMsr,  array_Gen_Level_at_LabrickGenerator[levelIndex][freqIndex], 0,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString,   1, STDF_RATIO_LINEAR);


                if( TaskTrace ) cout  << "Source Set to Level "<< labBrickLevel <<"\tand Frequency " << frequency <<"\tLevel At Lab Brick "<<  arrayLevelsAtExtSource[levelIndex][freqIndex] << endl;
                if ( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//for level
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D
        }//for Frequency

    }//For calList Iterator

    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}//end of void RF32CalScalarMeasureRFHF::Get_6GhzTo8GhzSourceFactors()







//****************************************************************************************************
//**********************             Verify the cal factors                ***************************
//****************************************************************************************************
void RF32VerifyScalarMeasureRFHF::Verify_6GhzTo8GhzScalarMeasure()
{
    FloatM1D generatorLevel(1);
    double level_at_Generator;
    FloatM1D generatorSetLevel(1);
    FloatM1D srcPoint1Levels(1);    //only one pin per measurement
    FloatM1D levelAtMeasurePort(1);
    IntS Numplots =0;

    double LabBrick_To_pinMsr_Gain_dB =0.0;

    int numOfDigitizerAverages=1;
    FloatM1D AllPortFrequencies; 
	int numAllPortFreqs;
    PinML msrPorts;
    UnsignedS numPorts;
    FloatS dlogTarget=0.0;
    FloatS dlogLoLim=-100.0;
    FloatS dlogHiLim=+100.0;


    UnsignedS digNumSamples = 4096;
    FloatS digSampleRate = 4.096e6;
    FloatS digSamplingWait = 1.1*numOfDigitizerAverages * digNumSamples/digSampleRate;

    
//TODO remove when API has path levels fixed                                  
//double pathMaxMeasureLevelArray[7]={ -32.0, -18.0, -6.0  ,  6.0,  20.0,  20.0,  20.0 };
//double pathMaxMeasureLevelArray[7]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0};
    double pathMaxMeasureLevelArray[8]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0, 5.0};


    if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

									
    //Set to Serial measurement mode
    RF_ENG_CAL_MODE PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); // fffMap (*myFuncPtr) (fffMap myFFFMaps)

    for( RFCalPortFreqList::iterator verifyListIter = pCalList->begin();  verifyListIter != pCalList->end();   verifyListIter++ )
	{
		TestFreqPortStructure verifyStruct = (*verifyListIter);
		msrPorts = verifyStruct.Ports;
		numPorts = msrPorts.GetNumPins();
		AllPortFrequencies = verifyStruct.FrequencyList;
		numAllPortFreqs = AllPortFrequencies.GetSize();

        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
    }

    //loop through list of ports
	unsigned int portsIndex = 0;


    for( RFCalPortFreqList::iterator verifyListIter = pCalList->begin();  verifyListIter != pCalList->end();   verifyListIter++, portsIndex++ )
	{

        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
        {
            for (UnsignedS mux = 1; mux <= 2; ++mux  )
            {
                RFDIAG.ResetMux(brick,mux);
                RFDIAG.SetSourceMux (brick, mux,offGeneratorFrequency, minGeneratorLevel,RF_MUX_ISOLATED);

            }
            RFDIAG.ResetMux(brick,3);
            for (UnsignedS port = 1; port <= 4; ++port  )
                RFDIAG.ResetPort(brick,port);
        }
		TestFreqPortStructure verifyStruct = (*verifyListIter);
		PinML msrPorts = verifyStruct.Ports;
		UnsignedS numPorts = msrPorts.GetNumPins();
		FloatM1D msrFreqs = verifyStruct.FrequencyList;
		int numFreqs = msrFreqs.GetSize();

        // Allow for selecting an individual port (skip non-selected port)
        PinM msrPort1 = msrPorts[0];
        bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(msrPort1)) );
        if( TaskTrace )	cout << "isSelectedPort = " << isSelectedPort << endl;
		if( SelectedPort!=0  && !isSelectedPort  )
        {
            cout << "Skipping Ports " << msrPorts << endl;
            continue;
        }

		if( TaskTrace )
		{
			cout << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
			cout << "---------------------------msrPorts" << msrPorts << "----------------------------- " << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
		}

		RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
		RF.ResolveSetup("Setup");
		if( RFDIAG.GetSetupResolved()==false )		//if valid digitizer
			throw TaskIncompleteException( "ScaMeasRFSetup is invalid" );

		// Make the AutoCalLoadBoard connections
		RF.ConnectAutoCalLoadBoard( msrPorts, RF_AUTOCAL_EXTERNAL_SOURCE);
        RF.SetDigitizer( msrPorts, digSampleRate, digNumSamples,  50.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numOfDigitizerAverages, false); 
        RF.Prepare();
        TIME.Wait(ALBConnectDelay);

        TIME.Wait(ALBConnectDelay);

        if( TaskTrace ) 
        {   
            for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )
                for (FloatS frequencyCount  = 6e9; frequencyCount< 8.1e9; frequencyCount += 200e6)
                {
                    cout << "MaxMeasureLevel For Path: "<<path << "\t and Frequency : "<<frequencyCount <<"\t is " <<RFDIAG.GetMeasureMaxLevel(path, frequencyCount) <<endl;
                }        
        }




		// loop through RF measure paths
        int pathIndex =0;
		for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1),pathIndex++ )
		{
			// allow for selecting an individual path (skip non-selected paths)
			if( SelectedPath!=0  && SelectedPath!=IntS((int)path)) continue;

			// loop through RF measure path discriminator filter settings not needed verify, this is verified in the Up to 67 GIG verify
			for( RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;  discriminator >= RF_PORT_DISCRIMINATOR_3_2GHZ; discriminator=RF_PORT_DISCRIMINATOR(discriminator-1))
			{
                // skip discriminators that don't apply to the rfmode and path
                // if(path<RF_RCV_PATH_7 && discriminator<RF_PORT_DISCRIMINATOR_BYPASS) continue;

                // allow for selecting an individual Discriminators (skip non-selected Discriminators)
                if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminator+1)) 
                {
                    cout << "Skipping Discriminator " << IntS((int)discriminator)+1 << " on Path" << IntS((int)path) <<  endl;
                    continue;
                }

				ArrayOfFloatM1D digitizerPoint1ReadingsArray( numFreqs );
				ArrayOfFloatM1D simsArray( numFreqs );                      //Array of measurements 
				ArrayOfFloatM1D levelAtMeasurePortArray( numFreqs);         //msrPointLevels are max level for path less some wiggle room.
				ArrayOfFloatM1D srcPoint1LevelsArray( numFreqs);            //srcPoint1Levels are actual levels at the source needed to generate the same level on each port. generatorLevel = (msrPointLevels + portToPortLoss)
				ArrayOfFloatM1D frequencyArray( numFreqs);                  //Frequency array

				// loop through FrequencyList to make and process the measurements
				for( unsigned int freqIndex=0 ; freqIndex < numFreqs ; freqIndex++)
				{
                    //determine the frequencies 
					FloatS frequency = msrFreqs[SITE_1][freqIndex]; 
					FloatM1D frequencies(numPorts) ;
					frequencies = double(frequency);  // each port is at the same frequency
					frequencyArray[freqIndex] = frequencies;
                    FloatM frequencyM = frequency;
                    FloatM1D lb_factorsM1D;
                    FloatM2D lb_factorsM2D;


                    RF.ReadAutoCalLoadBoardFactors(msrPorts,RF_AUTOCAL_EXTERNAL_SOURCE, frequencies, lb_factorsM2D, UTL_VOID );	
                    LabBrick_To_pinMsr_Gain_dB = 10.0*MATH.Log((FloatS)(lb_factorsM2D[SITE_1][0][2] * lb_factorsM2D[SITE_1][0][2] + lb_factorsM2D[SITE_1][0][3] * lb_factorsM2D[SITE_1][0][3]));
                    if( TaskTrace ) cout<<"Autocal LabBrick_To_pinMsr_Gain_dB " << LabBrick_To_pinMsr_Gain_dB <<endl;
                    if( TaskTrace ) cout<<"Array from CalexternalSource = " << array_Gen_Level_at_LabrickGenerator <<endl;

                    //Find level for this freq and path
                    for (int f = 0; f< numAllPortFreqs; f++)
                    {
                        if (AllPortFrequencies[f] == frequency )
                        {
                            level_at_Generator = array_Gen_Level_at_LabrickGenerator[pathIndex][f];
                            generatorSetLevel[SITE_1][0] = array_Gen_Set_Level[pathIndex][f];
                            if( TaskTrace ) cout<<"Found Level for frequency " << level_at_Generator <<endl;
                        }
                    }

                    if( TaskTrace ) cout << " In Cal: " << "Pin  "  << msrPorts <<"  Path "<<  pathIndex << "   Frequency index " <<  freqIndex <<"   Frequency " << frequency <<"    Source Level " << srcPoint1Levels <<endl;
                    if( TaskTrace ) cout<<"Set LabBrick " << generatorSetLevel <<"\tFrequency "<< frequency <<endl; 

                    RF.SetAutoCalLoadBoardExternalSource (generatorSetLevel,frequencies);

                    //this is level at the Measure port    
                    levelAtMeasurePort  =   level_at_Generator + LabBrick_To_pinMsr_Gain_dB;   //Gain is a negetive number so add it to calculate lower power at port
                    levelAtMeasurePortArray[freqIndex] = levelAtMeasurePort;
                    if( TaskTrace ) cout<<endl<<"Calculated Level at Measure Port " << levelAtMeasurePort[0] <<endl; 
                    if( TaskTrace ) cout<<"SetMeasureUser: Level " << levelAtMeasurePort[0] <<"\tFrequency "<< frequency <<"\tPath "<<path <<endl; 


                    FloatS maxMeasLevel = RFDIAG.GetMeasureMaxLevel(path, frequency); 
                    //maxMeasLevel = pathMaxMeasureLevelArray[int(path)-1]-16;    //account for loss due to attenuator

                     if( (path==RF_RCV_PATH_7 || path==RF_RCV_PATH_8) )
                     {
                         // Use SetMeasureHarmonic

                         // Settings when using SetMeasureHarmonic
                         FloatM fundFreqM = 1.0e9;
                         UnsignedS measHarmNum = 1;
                         FloatM resBand;
                         resBand = 1.0e3; // 1ms

                         // Fake out SetMeasureHarmonic to select the discriminator
                         switch(discriminator)
                         {
                            case  RF_PORT_DISCRIMINATOR_3_2GHZ:
                                {
                                    fundFreqM = double(frequency)/4.0;  
                                    measHarmNum = 4;
                                    break;
                                }
                            case RF_PORT_DISCRIMINATOR_1_6GHZ:
                                {
                                    fundFreqM = double(frequency)/10.0;  
                                    measHarmNum = 10;
                                    break;
                                }
                            default: // RF_PORT_DISCRIMINATOR_BYPASS
                                {
                                    fundFreqM = double(frequency); 
                                    measHarmNum = 1;
                                    break;
                                }
                         }

                         // fake out SeMeasureHarmonic to select the desired path
                         FloatM pathMaxLevelM = 0;  
                         if( path==RF_RCV_PATH_8 )
                             pathMaxLevelM = 0.0; // <10.0 selects RF_RCV_PATH_8 in SetMeasureHarmonic
                         else
                             pathMaxLevelM = 20.0; // >=10.0 selects RF_RCV_PATH_7 in SetMeasureHarmonic

                         if( TaskTrace ) cout << "SetMeasureHarmonic( " << msrPorts << ", " << pathMaxLevelM << ", " << fundFreqM << ", " << measHarmNum << ", " << resBand << ", 1 );" <<  endl;
                         RF.SetMeasureHarmonic( msrPorts, pathMaxLevelM, fundFreqM, measHarmNum, resBand, /*avgNum*/1); 
/*
                    if (discriminator == 0) //3.2Ghz discriminaror
                        {
                            //RF.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency/4, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6,RF_IF_PATH_AUTO,4);
                            RF.SetMeasureUser(msrPorts,RF_SCALAR, maxMeasLevel, frequency/4, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
                        }
                    else if (discriminator == 1) //1.6Ghz discriminaror
                        {
                            //RF.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency/10, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6,RF_IF_PATH_AUTO,10);
                            RF.SetMeasureUser(msrPorts, RF_SCALAR, maxMeasLevel, frequency/10, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
                        }
                    else //bypass
                        {
                            //RF.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
                            RF.SetMeasureUser(msrPorts, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
                        }
                       // RFDIAG.SetPortRcvRFDiscriminator( msrPorts, discriminator);	// TODO: Driver's API only does RF_PORT_DISCRIMINATOR_BYPASS for now.
*/
                     }
                     else // paths 1-6
                     {
						 // set HIGH_LINEARITY mode by default
						 RFPerformanceS performance = RF_PERFORMANCE_HIGH_LINEARITY;
						 if( Enable_HIGH_SNR == true ) performance = RF_PERFORMANCE_HIGH_SNR;

                         RF.SetMeasureUser( msrPorts, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6, performance);
                     }
                     RF.Prepare();
                    if(RFDumpTrace) 
                        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                         RFDIAG.Dump(brick);

                    FloatM1D digitizerPoint1Readings(numPorts);
                    digitizerPoint1Readings =0.0;
                    FloatM1D sims(numPorts);	//  = UTL_VOID; 
                    sims = digitizerPoint1Readings;
                    FloatS digitizerAverage = 0.0;

                    if (freqIndex ==0)
                    {
                        TIME.Wait( ExtSourceDelay *20);
                    }
                    else
                        TIME.Wait(ExtSourceDelay);

                    FloatM1D digAverage(numPorts);
                    digAverage=0.0;
                    IntS numDigAverages =16;
                    for(int n = 0;n<numDigAverages;n++)
                    {
                        RF.StartMeasure(msrPorts);
                        RF.ReadPower( msrPorts, digitizerPoint1Readings, sims);	 //returns digitizerPoint1Readings
                        digAverage = digitizerPoint1Readings+digAverage;
                        if( TaskTrace ) cout << "Dig MeasureMents: "<<digitizerPoint1Readings  <<"\t at "<< frequency << "Hz"<<endl;
                    }
                    digitizerPoint1Readings = digAverage/numDigAverages;

                    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF); 
                    digitizerAverage = digitizerPoint1Readings[SITE_1][0]; 
                    if( TaskTrace ) cout<<"Digitizer Reading "<<digitizerAverage <<endl; 

                    // datalog each port
                    PinM dlogPort = msrPorts[0];//only one per port list
                    int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(frequency/1.0e6 )); if(mHzindex>7999)	mHzindex=7999;
                    unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzindex );
                   
                    //Calculate the error
                    FloatS error = digitizerAverage - levelAtMeasurePort[SITE_1][0];

                    //StringS limitString = "RF32Verify_RFHF";
                    //GetTaskLimits (limitString, dlogTarget, dlogLoLim, dlogHiLim, 0.0, -0.5, 0.5);
                    //Get the Digitzer Error limits
                    float freq = frequency;
                    if( TaskTrace) cout << "freq = " << freq << endl;
                    float msrLvl =   levelAtMeasurePort[SITE_1][0];
                    if( TaskTrace) cout << "msrLvl = " << msrLvl << endl;

                    FloatS ScaMsrTol = RF32MeasureVerifyGetTolerance( freq, msrLvl );
                    if( TaskTrace) cout << "ScaMsrTol = " << ScaMsrTol << endl;
                    FloatS dlogTarget = 0.0;
                    FloatS dlogLoLim  = -ScaMsrTol;
                    if( TaskTrace) cout << "dlogLoLim = " << dlogLoLim << endl;
                    FloatS dlogHiLim  = +ScaMsrTol;
                    if( TaskTrace) cout << "dlogHiLim = " << dlogHiLim << endl;

/*
                    FloatS limitTarget;
                    FloatS limitLow;
                    FloatS limitHigh;
                    StringS limitName;
    switch( pathIndex )
    {
        case 0:
            limitName = "RF32Verify_RFHF_PATH1";
            break;
       case 1:
            limitName = "RF32Verify_RFHF_PATH2";
            break;
       case 2:
            limitName = "RF32Verify_RFHF_PATH3";
            break;
       case 3:
            limitName = "RF32Verify_RFHF_PATH4";
            break;
       case 4:
            limitName = "RF32Verify_RFHF_PATH5";
            break;
       case 5:
            limitName = "RF32Verify_RFHF_PATH6";
            break;
       case 6:
            limitName = "RF32Verify_RFHF_PATH7";
            break;
                        case 7:
                             limitName = "RF32Verify_RFHF_PATH8";
                             break;
        default:
            limitName = "RF32Verify_RFHF_PATH1";
            break;
    }
                    GetTaskLimits (limitName, limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
*/
                    double dlogValue = digitizerAverage - levelAtMeasurePort[SITE_1][0];

                   //take 16dB from the set generator level when reporting in datalog  due to the attenuator and filter in line with the Vaunix generator
                    StringS dlogComment;
                    GetDlogComment( dlogComment, "VrfRFHF DigGainError", path, discriminator, frequency, FloatS (generatorSetLevel[SITE_1][0]) -16.0 );
                    TaskPass &= pDatalogger->DLog(  
                                                    dlogTestID, 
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

if( TaskTrace ) 
    {
        PinM msrPin = msrPorts[0];
        StringS digInfoString;
        GetDigitizerInfoString(msrPin, digInfoString);
        cout << "DigPin: " << digInfoString <<endl;
    }              

                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                                                   
                    //*****************************************************************
                    //**********************      Save Plot data   ********************
                    //*****************************************************************
                    //The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                    int plotIndex = 3*pathIndex + (int)discriminator;
                    ArrayOfDigGainPathPlotArrays[plotIndex][0][mHzindex]                 = double(frequency);  // x-axis frequency
                    ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex]       = dlogValue;		   // y-axis dig power factor
                    ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][mHzindex] = double(dlogLoLim);  
                    ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][mHzindex] = double(dlogHiLim);  
                    
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                } //for freqIndex  measure               
                pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D
            }//for Discriminnator
        }//for Receive Path
    }//for pinlist iterator
     pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
    RF.SetAutoCalLoadBoardExternalSourceOff();
}//end of Verify_6GhzTo8GhzScalarMeasure()


bool RF32VerifyScalarMeasureRFHF::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{

    bool rtnBool = true;

    if( RFDIAG.GetSetupResolved() )
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        //StringS digPinNameString = digPin.GetName();  // currently returns an empty string
        //cout << "\t\t\trfPinML name = " << rfPin.GetName() << ", digPinNameString = " << digPinNameString << endl;
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if( !ipinsIter.End() )
        {
            UnsignedS res = (*ipinsIter).GetResource();
            //cout << "\t\t\tDigResource = " << res << endl;
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            //cout << "\t\t\tDigSlot = " << slot << endl;
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            //RFDIAG.SetDebug(RF_DEBUG_ON);
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            IsSysCoax = IsSysCoaxM1D[SITE_1][0];
            StringS coaxS = IsSysCoax ? "SysCoax" : "UserCoax";
            //cout << "\t\t\tDigChan = " << channel << coaxS << endl;
            IO.Print(digInfoString, "Dig Slot%i Ch%i %s", slot, channel, coaxS );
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

    return( rtnBool);
}



//**********************************************************************************
//*************************       Pre Plot data  Function        *******************
//**********************************************************************************
void RF32VerifyScalarMeasureRFHF::PlotRFMeasureData(ArrayOfFloatS2D &ArrayOfPlots, BoolS EnablePlotDig )
{
      for( int plotIndex=0; plotIndex<gNumPlotArrays; plotIndex++)
        {
            IntS receivePathNum  =  (plotIndex/3)+ 1;
            int discriminatorNum =  (plotIndex%3) + 1;

			if( SelectedPath!=0  && SelectedPath!=IntS(receivePathNum)) continue;
            if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminatorNum)) continue;

            PlotFloatS2DArray( ArrayOfPlots[plotIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
                               StringS("VrfScaDigRFHFError") + StringS("_Path") + receivePathNum.GetText() + StringS("_Discr") + (IntS(discriminatorNum)).GetText(),	// plotFileName,
                               GetExternalName() + StringS("VrfScaDigRFHFError - Path") +  receivePathNum.GetText()+ StringS(", Discr") + (IntS(discriminatorNum)).GetText(),	 // plotTitle,
                               StringS("Frequency(Hz)"),														 // XLabel,
                               StringS("Digitizer Gain Cal Factors(dB)"),										 // YLabel,
                               SystemIdentificationString,														 // Series Description
                               StringS("RF32_"),																 // SeriesPrefix,
                               true, 0, UTL_VOID, EnablePlotDig );																		 // ShowGrid, LinesPointsStyle 
        }// for( int pathIndex...
}//End of 





//***********************************************************************************************
//*************************       Get the Characterisation parameters         *******************
//***********************************************************************************************
void RF32VerifyScalarMeasureRFHF::GetCharParameters()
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
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RFHF_SELECTED_PATH"; SelectedPath = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( SelectedPath<0 || SelectedPath>8 ) SelectedPath = 0;
	if( TaskTrace || SelectedPath!=0) cout << "SelectedPath = " << SelectedPath <<  endl;

    if( !GetCharParameter ("SelectedDiscriminator", SelectedDiscriminator))
        cout<<"Internal Error: Characaterization Parameter SelectedDiscriminator not found, defaulting to " << SelectedDiscriminator << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_SELECTED_DISCRIMINATOR"; SelectedDiscriminator = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || SelectedDiscriminator!=0) cout << "SelectedDiscriminator = " << SelectedDiscriminator <<  endl;

    if( !GetCharParameter ("SelectedFreq", SelectedFreq) )
        cout<<"Internal Error: Characaterization Parameter SelectedFreq not found, defaulting to " << SelectedFreq << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_SELECTED_FREQ"; SelectedFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedFreq<0.0 ) SelectedFreq = 0.0;
    if( TaskTrace || SelectedFreq!=0.0) cout << "SelectedFreq = " << SelectedFreq <<  endl;

	if( !GetCharParameter ("NumDebugFreqs", NumDebugFreqs))
		cout<<"Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_NUM_DEBUG_FREQS"; NumDebugFreqs = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( NumDebugFreqs<2) NumDebugFreqs = 10;
    if( TaskTrace || NumDebugFreqs!=10) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

	if( !GetCharParameter ("DebugFreq", DebugFreq))
		cout<<"Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_DEBUG_FREQ"; DebugFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( TaskTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

//    if( !GetCharParameter ("MsrLevelBelowMax", MsrLevelBelowMax))
//        cout<<"Internal Error: Characaterization Parameter MsrLevelBelowMax not found, defaulting to " << MsrLevelBelowMax << endl;
//    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_MSRLEVEL_BELOW_MAX"; MsrLevelBelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
//    if( TaskTrace || MsrLevelBelowMax!=15.0) cout << "MsrLevelBelowMax = " << MsrLevelBelowMax <<  endl;
   
} // GetCharParameters()

void RF32VerifyScalarMeasureRFHF::ResetAll()
{


    for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
    {
        for (UnsignedS mux = 1; mux <= 2; ++mux  )
        {
            RFDIAG.ResetMux(brickNum,mux);
            RFDIAG.SetSourceMux (brickNum, mux, offGeneratorFrequency,minGeneratorLevel,RF_MUX_ISOLATED);
        
        }
    }

    ResetMuxesAndPorts();
}





UDSTASK_CLASS(RF32VerifyScalarMeasureRFHF)












