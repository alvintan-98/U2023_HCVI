// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureRFHF.cpp
// Description: RF32 DCV source file
// 

#include <math.h>
#include "RF32CalScalarMeasureRFHF.h"

using namespace DCV;  // DCV Namespace
using namespace std;


void RF32CalScalarMeasureRFHF::InitParams()				// Used to initialize Task data
{
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

	  // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter( "SelectedPath", "0 = All Paths, Num = Path.", IntS(0));
    AddCharParameter( "SelectedDiscriminator", "0=All, 1=RF_PORT_DISCRIMINATOR_3_2GHZ, 2=RF_PORT_DISCRIMINATOR_1_6GHZ, 3=RF_PORT_DISCRIMINATOR_BYPASS", IntS(0) );
    AddCharParameter( "DebugFreq", "Single Frequency in Hertz to replace the FFF frequencies", FloatS(0));
    AddCharParameter( "NumDebugFreqs", "Number of times to measure at the DebugFreq. Min=2", IntS(2));
    AddCharParameter( "EnablePlotDig", "TRUE=Enable Digitizer Plotting.", BoolS(false));
//    AddCharParameter( "MsrLevelBelowMax", "Measurement Input Level Below the Max Path Level in dB", FloatS(12.0));
    AddCharParameter( "OverrideCalMode", "Override Task RF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0) );

    //initalise all of the arrays
    for (int n = 0; n< gNumPlotArrays;n++ )
    {
         ArrayOfDigGainPathPlotArrays[n]=DigGainPath1PlotArray;
    }
}


void RF32CalScalarMeasureRFHF::TaskSetup()				// Hardware setup
{
	// Hardware setup should be done here.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

}


void RF32CalScalarMeasureRFHF::DCVTaskExecute()		 // Used to execute a Task
{
	// trace Internal Task Name 									
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    if( EnablePlotDig==true)
    {
        for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++)
            for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++)
                for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++)
                    ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
    }
    // task start time
    StartTaskTimeTrace();

	// Note: Global Options are set by RF32CalSetup task
	// Note: TaskTrace and DoSerialMeasure are set by RF32CalSetup task
	// Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_DCV
	// Note: UserCalMode based on ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in RF32CalSetup task.
	// Note: CalObject is configured by RF32CalSetup task
	// Note: RF32 AutoCalLoadBoard is opened by the RF32CalSetup task

	// Use generic datalogger 
	pDatalogger->useRegistry(localRegistry);
	pDatalogger->DLogTestTitle( "RF32CalScalarMeasureRFHF" );

    if( TaskTrace ) cout <<endl<< "ExtSourceDelay: "<<ExtSourceDelay<< "ms"<<endl;

	// Get Characterization Parameters 
	GetCharParameters();
	
//    Point1BelowMaxMeasLevel_dB = MsrLevelBelowMax;	 // dB  
//    if( TaskTrace )	cout << "Point1BelowMaxMeasLevel_dB = " << Point1BelowMaxMeasLevel_dB << endl;


	// determine the CalList of ports and frequencies from the CalObject
	if( TaskTrace )	cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP);" << endl;
	pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); 
	UnsignedS numPinSets = pCalList->size();
	if( TaskTrace )	cout << "numPinSets = " << numPinSets <<  endl;
	if( numPinSets<1 )
		throw TaskIncompleteException( "Cal Port List Has No Ports" );
 
    RF_AUTOCAL_TYPE AutoCalLBType = RF.GetAutoCalLoadBoardType ();
    if ( AutoCalLBType == RF_AUTOCAL_32)
    {

        RF.Initialize();;
    	ResetAll(); 
        RF.SetAutoCalLoadBoardExternalSourceOn();
        TIME.Wait( InitializeDelay*2 );
    
    	// loop through list of ports
    	if( TaskTrace )	cout << "-------------------------------Loop Through the CalList----------------------- " << endl;
        
        RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );
        Get_6GhzTo8GhzSourceFactors();     //ref paths 4 and 3                        RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
        Get_6GhzTo8GhzScalarMeasureCalFactors();

        PlotRFMeasureData(ArrayOfDigGainPathPlotArrays, EnablePlotDig);
    
        // mark task end time
        EndTaskTimeTrace();
    }
    else
        cout << "RF32 Autocal LoadBoard not detected. Skipping task" << endl;
}


void RF32CalScalarMeasureRFHF::TaskCleanup(bool is_reset)	// Cleanup hardware setup
{
	// Undo your hardware cleanup here. This function will be called in case of a user reset.
	if( DCVTrace )
	{
		cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
		cout << endl << "\tis_reset = " << is_reset << endl;
	}

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    //START DownConvert_Disconnect *********************************************** DDC
    DownConvert_Disconnect();
    //END DownConvert_Disconnect *********************************************** DDC

    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

  RF.SetAutoCalLoadBoardExternalSourceOff();
}

void RF32CalScalarMeasureRFHF::UpdateCharParams()			// Used to update Char parameters
{
	// This function is called when the characterization parameters are
	// modified and should be used to validate the input values for the
	// characterization parameters.
	if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

	GetCharParameters();
}


bool RF32CalScalarMeasureRFHF::GetTaskLimitsDigitizer(                       // will return true if found
									UTL::FloatS &Expected,              // Expected value
									UTL::FloatS &LoLimit,               // Low limit returned value
									UTL::FloatS &HiLimit,               // High limit returned value
									const UTL::FloatS &ExDef,           // Expect default value
									const UTL::FloatS &LoDef,           // Low default value
									const UTL::FloatS &HiDef,           // High default value
									RF_RCV_PATH path,                   // path enum
									RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
									const UTL::FloatS &freq             // frequency Hz
									)
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::GetTaskLimitsDigitizer()" << endl;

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


void RF32CalScalarMeasureRFHF::GetDlogComment( 	UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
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





//Using paths 3 and 4 as reference paths

void RF32CalScalarMeasureRFHF::Get_6GhzTo8GhzSourceFactors()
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
  //  double pathMaxMeasureLevelArray[7]={ -32.0, -18.0, -6.0  ,  6.0,  20.0,  20.0,  20.0};
  //double pathMaxMeasureLevelArray[7]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0};
    double pathMaxMeasureLevelArray[8]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0, 5.0 };



    
    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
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
                RFDIAG.SetSourceMux (brick, mux, 100e6, -120,RF_MUX_ISOLATED);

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

        RF.SelectSetup("EXTSource");

        RF.SetAutoCalLoadBoardExternalSource (0.0,6.1e9);
        RF.ConnectAutoCalLoadBoard(pinMsr,RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
        TIME.Wait(ALBConnectDelay);

        FloatS frequency;
        // loop through FrequencyList Read LB power sensor at each 
        for ( unsigned int freqIndex=0 ; freqIndex < numFreqs ; freqIndex++)
        {
            frequency = msrFreqs[SITE_1][freqIndex]; 
            RF.SetAutoCalLoadBoardExternalSource (refVxLevel,frequency);
            TIME.Wait(ExtSourceDelay); 
            loadBoardPowerReadingAverage =0;

            if (freqIndex ==0)
            {
                TIME.Wait( ExtSourceDelay*20 );
            }


            for (int n=0; n < numOfPowerSensorAverages;n++)
            {
                RF.MeasureAutoCalLoadBoardPower (pinMsr, refVxLevel, frequency, loadBoardPowerReading, simDataFloatM);   //level is adjusted to take into account attenuator and fileter in line wit source
                loadBoardPowerReadingAverage += loadBoardPowerReading[SITE_1];
                if( TaskTrace )  
                {
                    cout << "LBPower1 "<< loadBoardPowerReading  <<endl;
                    RF.MeasureAutoCalLoadBoardPower (pinMsr, refVxLevel, frequency, loadBoardPowerReading, simDataFloatM);
                    cout << "LBPower2 "<< loadBoardPowerReading  <<endl;
                    RF.MeasureAutoCalLoadBoardPower (pinMsr, refVxLevel, frequency, loadBoardPowerReading, simDataFloatM);
                    cout << "LBPower3 "<< loadBoardPowerReading  <<endl;
                }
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
            RF.SetAutoCalLoadBoardExternalSource (refVxLevel,frequency); 

            if (freqIndex ==0)
            {
                TIME.Wait( ExtSourceDelay*20);
            }

            maxMeasLevel = refVxLevel-16;//account for attenuator loss
            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);

            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr  <<"\tRF_RCV_PATH_4.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);

            }



            digAverage=0;
            TIME.Wait(ExtSourceDelay);
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                TIME.Wait(samplingWait);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;

                    if( TaskTrace )  
                    {

                        cout<<"Ext Generator Set Level: " << refVxLevel  <<"\tRef path 1  using path 4 Dig Reading: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;

                        RF.StartMeasure(pinMsr);
                        TIME.Wait(samplingWait);
                        RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                        cout << "DigReading1 "<< digitizerPowerReading  <<endl;

                        RF.StartMeasure(pinMsr);
                        TIME.Wait(samplingWait);
                        RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                        cout << "DigReading2 "<< digitizerPowerReading  <<endl;
                                                RF.StartMeasure(pinMsr);
                        TIME.Wait(samplingWait);
                        RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                        cout << "DigReading3 "<< digitizerPowerReading  <<endl;

                    }





            }
            digitizerPowerReading = digAverage/numRefAverages;
            FloatS digitizerPathCorrectionP1 = levelAtExtInput[freqIndex] - digitizerPowerReading[SITE_1];



            unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(frequency/1.0e6 )); if(mHzindex>7999)	mHzindex=7999;
            unsigned int dlogTestID = GetDlogTestID( 0, 1, 0, 0, 0, 0, 0, 0, mHzindex );

            StringS commentString;
            IO.Print(  commentString, "Power Sensor Reference Measurement. Level %.4edB, Freq: %.2eHz",FloatS(refVxLevel) ,FloatS(frequency)) ;
            TaskPass &= pDatalogger->DLog(  dlogTestID, pinMsr,  digitizerPathCorrectionP1, 0,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString,   1);

            if ( TaskTrace )  cout << "Path Correction for frequency Level 1 Ref path 1: "<< frequency  <<" = "<< digitizerPathCorrectionP1<< endl;



            // Second Path Correction 
            FloatS setSourceLevel = refVxLevel-20;
            maxMeasLevel = setSourceLevel-16;
            RF.SetAutoCalLoadBoardExternalSource (setSourceLevel,frequency);

            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_4, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);

            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr  <<"\tRF_RCV_PATH_4.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);
            }



            TIME.Wait(ExtSourceDelay);
            digAverage=0;
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                TIME.Wait(samplingWait);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;
                if( TaskTrace ) cout<<"Ext Generator Set Level: " << setSourceLevel  <<"/tRef path 4 reference  Dig Reading: "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
            }

            digitizerPowerReading = digAverage/numRefAverages;
            FloatM levelAtExtsource = digitizerPowerReading + digitizerPathCorrectionP1;


            RFDIAG.SetMeasureUser(pinMsr, RF_RCV_PATH_3, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);

            if( RFDumpTrace )
            {   cout <<"SetMeasureUser. Pin: "<< pinMsr   <<"\tRF_RCV_PATH_3.    MeasureLevel: "<<maxMeasLevel<< "\tfrequency: "<< frequency << endl;
                for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                 RFDIAG.Dump(brick);

            }



            TIME.Wait(ExtSourceDelay);
            digAverage=0;
            for (int n=0; n<numRefAverages;n++)
            {
                RF.StartMeasure(pinMsr);
                TIME.Wait(samplingWait);
                RF.ReadPower( pinMsr, digitizerPowerReading, sims);
                digAverage = digitizerPowerReading+digAverage;
                if( TaskTrace ) cout<<"Ext Generator Set Level: " <<  setSourceLevel  <<"\tRef path 2 using path 3 Dig Reading:  "<< digitizerPowerReading  <<"\tat "<<frequency <<"Hz"<<endl;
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


                if (freqIndex ==0)
                {
                    TIME.Wait( ExtSourceDelay *20);
                }

                

                RFDIAG.SetMeasureUser(pinMsr, refPath, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);
                digAverage=0;
                TIME.Wait(ExtSourceDelay);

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
                IO.Print(  commentString, "Port Reference Measurement. Set Gen Level %.2edB, Freq: %.4eHz",FloatS(labBrickLevel) ,FloatS(frequency)) ;
                TaskPass &= pDatalogger->DLog(  dlogTestID, pinMsr,  array_Gen_Level_at_LabrickGenerator[levelIndex][freqIndex], 0,  -100,   100,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  commentString,   4, STDF_RATIO_LINEAR);


                if( TaskTrace ) cout  << "Source Set to Level "<< labBrickLevel <<"\tand Frequency " << frequency <<"\tLevel At Lab Brick "<<  arrayLevelsAtExtSource[levelIndex][freqIndex] << endl;
                if ( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
            }//for level
            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D
        }//for Frequency
    }//For calList Iterator

    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}//end of void RF32CalScalarMeasureRFHF::Get_6GhzTo8GhzSourceFactors2()




























//****************************************************************************************************
void RF32CalScalarMeasureRFHF::Get_6GhzTo8GhzScalarMeasureCalFactors()
{

    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::Get_6GhzTo8GhzScalarMeasureCalFactors()" << endl;
    FloatM1D generatorLevel(1);
    double level_at_Generator;
    FloatM1D generatorSetLevel(1);
    FloatM1D srcPoint1Levels(1);    //only one pin per measurement
    FloatM1D levelAtMeasurePort(1);
    IntS Numplots =0;
    double nomLOOffsetFreq = 1.101e6;
    BoolS tmpDownConvertEnabled = DownConvertEnabled;
    DownConvertEnabled = false;



    double LabBrick_To_pinMsr_Gain_dB =0.0;

    int numOfDigitizerAverages=1;
    FloatM1D AllPortFrequencies; 
	int numAllPortFreqs;
    PinML msrPorts;
    UnsignedS numMsrPorts = 0;
    FloatS dlogTarget=0.0;
    FloatS dlogLoLim=-100.0;
    FloatS dlogHiLim=+100.0;

    bool useDebugFreq = ( DebugFreq>=10.0e6 );
    if( TaskTrace )	cout << "useDebugFreq = " << useDebugFreq << endl;
    UnsignedS digNumSamples = 4096;
    FloatS digSampleRate = 4.096e6;
    FloatS samplingWait = 1.1*numOfDigitizerAverages * digNumSamples/digSampleRate;


    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

//TODO remove when API has path levels fixed
                                     
//double pathMaxMeasureLevelArray[7]={ -32.0, -18.0, -6.0  ,  6.0,  20.0,  20.0,  20.0 };
//double pathMaxMeasureLevelArray[7]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0};
    double pathMaxMeasureLevelArray[8]={ -40.0, -40.0, -11.0  ,  0.0,  0.0,  5.0,  5.0, 5.0 };


    // START DownConvert IsDDC  ************************************ DDC
    bool IsDDC = false;
    // END DownConvert IsDDC ************************************ DDC
    if( AutoCalLbStatus!=RF_AUTOCAL_OK)
	{
		if( TaskTrace )	cout << "OpenAutoCalLoadBoard" << endl;
		AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
		if( TaskTrace )	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
	}
	if( AutoCalLbStatus!=RF_AUTOCAL_OK )
		throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    pCompleteCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    for( RFCalPortFreqList::iterator calListIter = pCompleteCalList->begin();  calListIter != pCompleteCalList->end();   calListIter++ )
	{
		TestFreqPortStructure calStruct = (*calListIter);
		msrPorts = calStruct.Ports;
		numMsrPorts = msrPorts.GetNumPins();
		AllPortFrequencies = calStruct.FrequencyList;
		numAllPortFreqs = AllPortFrequencies.GetSize();

        if( TaskTrace ) cout << "Iterate thru cal list: Measure Pin" << msrPorts<<endl;

    }


    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow6GHz_CombineAllFreqsSinglePin); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    //loop through list of ports
	unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();  calListIter != pCalList->end();   calListIter++, portsIndex++ )
	{


        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
        {
            for (UnsignedS mux = 1; mux <= 3; ++mux  )
            {
                RFDIAG.ResetMux(brick,mux);
                RFDIAG.SetSourceMux (brick, mux, 100e6, -120,RF_MUX_ISOLATED);

            }
            RFDIAG.ResetMux(brick,3);
            for (UnsignedS port = 1; port <= 4; ++port  )
                RFDIAG.ResetPort(brick,port);
        }

		TestFreqPortStructure calStruct = (*calListIter);
		PinML msrPorts = calStruct.Ports;
        numMsrPorts = msrPorts.GetNumPins();
        if(TaskTrace) cout << "msrPorts " << msrPorts << endl;
        if(TaskTrace) cout << "numMsrPorts " << numMsrPorts << endl;

        // allow for selecting an individual path (skip non-selected paths)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if(numMsrPorts>1) msrPort2 = msrPorts[1];
        IntS Port1Num=IntS(GetChanFromPinM(msrPort1));
        IntS Port2Num=IntS(GetChanFromPinM(msrPort2));
        bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(msrPort1)) || SelectedPort==IntS(GetChanFromPinM(msrPort2)) );
        if( TaskTrace )	cout << "isSelectedPort = " << isSelectedPort << endl;
		if( SelectedPort!=0  && !isSelectedPort  )
        {
            cout << "Skipping Ports " << msrPorts << endl;
            continue;
        }

        FloatM1D msrFreqs = calStruct.FrequencyList;
		int numFreqs = msrFreqs.GetSize();
        if( TaskTrace )	cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace )	cout << "msrFreqs = " << msrFreqs << endl;

        // Replace freq list with debug frequency (DDC requires a minimum of 2 frequencies to function)
        if( useDebugFreq )
        {
            if(NumDebugFreqs<2)
            {
                NumDebugFreqs = 2;
            }
            msrFreqs.Resize( NumDebugFreqs );
            numFreqs = msrFreqs.GetSize();
            for( int fIndex=0; fIndex<NumDebugFreqs; fIndex++)
            {
                msrFreqs.SetValue( fIndex, DebugFreq );
                if( TaskTrace ) cout << "msrFreqs[" << fIndex << "] = " << msrFreqs[fIndex] << endl;
            }
        }
        if( TaskTrace )	cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace )	cout << "msrFreqs = " << msrFreqs << endl;

		if( TaskTrace )
		{
			cout << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
			cout << "---------------------------msrPorts" << msrPorts << "----------------------------- " << endl;
			cout << "---------------------------------------------------------------------------------- " << endl;
		}

        if( TaskTrace ) cout << "Define Setup: Measure Pin" << msrPorts<<endl;

		RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
		RF.ResolveSetup("Setup");
		if( RFDIAG.GetSetupResolved()==false )		//if valid digitizer
			throw TaskIncompleteException( "ScaMeasRFSetup is invalid" );

        if( DownConvertEnabled )
        {
            //START DownConvert_Connect **************************** DDC	
            DownConvert_Connect( msrPorts );
            //END DownConvert_Connect **************************** DDC
        }

		// Make the AutoCalLoadBoard connections
		RF.ConnectAutoCalLoadBoard( msrPorts, RF_AUTOCAL_EXTERNAL_SOURCE);
        RF.SetAutoCalLoadBoardExternalSource (-10.0,6.0e9);
        RF.SetDigitizer( msrPorts, digSampleRate, digNumSamples,  50.0e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, numOfDigitizerAverages, false); 
        RF.Prepare();    
        TIME.Wait(ALBConnectDelay);


        


		// loop through RF measure paths
        int pathIndex =0;
        

        for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1),pathIndex++ )
		{
			// allow for selecting an individual path (skip non-selected paths)mcollins_UOP_140286_20120510
			if( SelectedPath!=0  && SelectedPath!=IntS((int)path)) continue;
    
			// loop through RF measure path discriminator filter settings
			for( RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;  discriminator >= RF_PORT_DISCRIMINATOR_3_2GHZ; discriminator=RF_PORT_DISCRIMINATOR(discriminator-1))
			{

                // select the discriminators that apply to the path:  Path1-6 are Bypass discriminator only, paths 7,8 are all discriminators
                //if( path<RF_RCV_PATH_7 )
                //{
                //    // only do Bypass for paths 1-6
                //    if( discriminator<RF_PORT_DISCRIMINATOR_BYPASS ) continue;
                //}

                // allow for selecting an individual Discriminators (skip non-selected Discriminators)
                if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminator+1)) continue;

                ArrayOfFloatM1D digitizerPoint1ReadingsArray( numFreqs );
                ArrayOfFloatM1D simsArray( numFreqs );
                ArrayOfFloatM1D maxPoint1LevelsArray( numFreqs);
                ArrayOfFloatM1D msrPoint1LevelsArray( numFreqs);
                ArrayOfFloatM1D srcPoint1LevelsArray( numFreqs);
                ArrayOfFloatM1D frequencyArray( numFreqs);

                if( DownConvertEnabled )
                {
                    //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                    UnsignedS numFreqsS = numFreqs;
                    FloatS ifFreq = nomLOOffsetFreq;  //1.101e6;
                    FloatS sampleFreq = 3.5232e6;
                    UnsignedS numUtps = 511;
                    UnsignedS capturesPerLoop = 1;
                    DownConvert_SetupForLooping( path, msrPorts, numFreqsS, capturesPerLoop, ifFreq, sampleFreq, numUtps, 16, true, true ); 
                    //END DownConvert Setup Digitizer for frequency loop ******************************** DDC
                }

				// loop through FrequencyList to make the measurements (process the measurements later)
				for( unsigned int freqIndex=0 ; freqIndex < numFreqs ; freqIndex++)
				{
                    if( TaskTrace )	cout << "----------------freqIndex" << freqIndex << "------measure digitizer gain----------- " << endl;

                    //determine the frequencies 
					FloatS frequency = msrFreqs[SITE_1][freqIndex]; 
					FloatM1D frequencies(numMsrPorts) ;
					frequencies = double(frequency);  // each port is at the same frequency
					frequencyArray[freqIndex] = frequencies;
                    FloatM frequencyM = frequency;
                    FloatM1D lb_factorsM1D;
                    FloatM2D lb_factorsM2D;
//TODO should remove this 
                    FloatM1D msrPoint1Levels(numMsrPorts);

                    //Find level for this freq and path
                    for (int f = 0; f< numAllPortFreqs; f++)
                    {
                        if (AllPortFrequencies[f] == frequency )
                        {
                            level_at_Generator = array_Gen_Level_at_LabrickGenerator[pathIndex][f];
                            generatorSetLevel[SITE_1][0] = array_Gen_Set_Level[pathIndex][f];
                        }
                        if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                    }
                    srcPoint1LevelsArray[freqIndex] = generatorSetLevel;

                    if( TaskTrace ) cout << " In Cal: " << "Pin  "  << msrPorts <<"  Path "<<  pathIndex << "   Frequency index " <<  freqIndex <<"   Frequency " << frequency <<"    Source Level " << generatorSetLevel <<endl;
                    if( TaskTrace ) cout<<"Set LabBrick " << generatorSetLevel <<"\tFrequency "<< frequency <<endl; 

                    RF.SetAutoCalLoadBoardExternalSource (generatorSetLevel,frequencies);
                    

                    RF.ReadAutoCalLoadBoardFactors(msrPorts,RF_AUTOCAL_EXTERNAL_SOURCE, frequencies, lb_factorsM2D, UTL_VOID );	
                    LabBrick_To_pinMsr_Gain_dB = 10.0*MATH.Log((FloatS)(lb_factorsM2D[SITE_1][0][2] * lb_factorsM2D[SITE_1][0][2] + lb_factorsM2D[SITE_1][0][3] * lb_factorsM2D[SITE_1][0][3]));
                    if( TaskTrace ) cout<<"Autocal LabBrick_To_pinMsr_Gain_dB " << LabBrick_To_pinMsr_Gain_dB <<endl;

                    //this is level at the Measure port    
                    levelAtMeasurePort  =   level_at_Generator + LabBrick_To_pinMsr_Gain_dB;   //Gain is a negetive number so add it to calculate lower power at port
                    msrPoint1LevelsArray[freqIndex] = levelAtMeasurePort;

                    if( TaskTrace ) cout<<endl<<"Calculated Level at Measure Port " << levelAtMeasurePort[0] <<endl; 
                    if( TaskTrace ) cout<<"SetMeasureUser: Level " << levelAtMeasurePort[0] <<"\tFrequency "<< frequency <<"\tPath "<<path <<endl; 

                    FloatS maxMeasLevel = RFDIAG.GetMeasureMaxLevel(path, frequency); 
                    FloatM1D maxPoint1Levels(numMsrPorts);
                    maxPoint1Levels = double( maxMeasLevel);

//TODO remoove when Driver table is correct
maxMeasLevel = pathMaxMeasureLevelArray[int(path)-1]-16; //subtact losss due to attenuator

                    maxPoint1LevelsArray[freqIndex] = maxPoint1Levels;






                   // RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);




                    if (discriminator == 0) //3.2Ghz discriminaror
                        RFDIAG.SetMeasureUser(msrPorts, path, RF_REFLECTED, maxMeasLevel, frequency/4, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6,RF_IF_PATH_AUTO,4);
                    else if (discriminator == 1) //1.6Ghz discriminaror
                        RFDIAG.SetMeasureUser(msrPorts, path, RF_REFLECTED, maxMeasLevel, frequency/10, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6,RF_IF_PATH_AUTO,10);
                    else //bypass
                        RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, maxMeasLevel, frequency, 1.101e6, RF_FILTER_BAND_PASS, 1e6, 7e6);






                    FloatM1D digitizerPoint1Readings(numMsrPorts);
                    digitizerPoint1Readings =0.0;
                    FloatM1D sims(numMsrPorts);	//  = UTL_VOID; 
                    sims = digitizerPoint1Readings;
                    FloatS digitizerAverage = 0.0;

                    // setup rf receive section
                    RFDIAG.SetPortRcvRFDiscriminator( msrPorts, discriminator);	// TODO: Driver's API only does RF_PORT_DISCRIMINATOR_BYPASS for now.


                    if( RFDumpTrace )
                    {   
                        RFDIAG.Dump(1);
                        RFDIAG.Dump(2); 
                    }





                    if( DownConvertEnabled )
                    {   
    					//START DownConverter Trigger *************************** DDC
                        FloatS settlingTime = ExtSourceDelay;
                        if( freqIndex==0 ) settlingTime = ExtSourceDelay*20;

    					DownConvert_ScalarTrigger( settlingTime );
    					//END DownConverter Trigger *************************** DDC
                    }                    
                    else
                    {

                        if (freqIndex ==0)
                        {
                            TIME.Wait(ExtSourceDelay*20);
                        }
                        else
                            TIME.Wait(ExtSourceDelay);

                        IntS numMeasureAverages = 32;
                        FloatM1D digitizerPoint1ReadingsAverage(numMsrPorts);
                        digitizerPoint1ReadingsAverage =0.0;


                        for (int i = 0; i < numMeasureAverages; ++i)
                        {
                           RF.StartMeasure(msrPorts);
                           TIME.Wait(samplingWait);
                           RF.ReadPower( msrPorts, digitizerPoint1Readings, sims);	 //returns digitizerPoint1Readings
                           digitizerPoint1ReadingsAverage += digitizerPoint1Readings;
                           if( TaskTrace ) cout<< "Index: " << i << "\tDig Value: " <<   digitizerPoint1Readings <<endl;
                        }
                        digitizerPoint1ReadingsAverage /= numMeasureAverages;
                        digitizerPoint1Readings = digitizerPoint1ReadingsAverage;
                        if( TaskTrace )  cout<< "Average Dig Value: " <<   digitizerPoint1Readings <<endl<<endl;
                        digitizerPoint1ReadingsArray[freqIndex] = digitizerPoint1Readings;




                        
                        if( TaskTrace ) 
                        {
                            cout<<"digitizerPoint1Readings "<< digitizerPoint1Readings <<endl;



                            for (int n = 0; n<20;n++)
                            {
                                RF.StartMeasure(msrPorts);
                                TIME.Wait(samplingWait);
                                RF.ReadPower( msrPorts, digitizerPoint1Readings, sims);	 //returns digitizerPoint1Readings
                                cout<<"digitizerPoint1Readings "<< digitizerPoint1Readings <<endl;
                            }


                        }






                    }
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                } //for freqIndex  measure  

                if( DownConvertEnabled )
                {
                    if( TaskTrace )	cout << "----------------GetReadingsArray for processing ----------- " << endl;
                    //START Get Digitizer frequency loop readings ****************************************** DDC
                    DownConvert_ScalarGetReadingsArray( digitizerPoint1ReadingsArray );
                    //END Get Digitizer frequency loop readings ****************************************** DDC
                }

                // loop through FrequencyList to process the measurements
				for( unsigned int freqIndex=0 ; freqIndex < numFreqs ; freqIndex++)
				{
                    if( TaskTrace )	cout << "----------------freqIndex" << freqIndex << "------process digitizer gain----------- " << endl;

                    // get readings from frequency loop arrays
                    FloatM1D frequencies(numMsrPorts); frequencies = frequencyArray[freqIndex]; // Hz
                    FloatS frequency = frequencies[SITE_1][0]; // frequency is the same for all ports
                    FloatM1D maxPoint1Levels(numMsrPorts); maxPoint1Levels = maxPoint1LevelsArray[freqIndex]; //dBm 
                    FloatM1D srcPoint1Levels(numMsrPorts); srcPoint1Levels = srcPoint1LevelsArray[freqIndex]; //dBm 
                    FloatM1D msrPoint1Levels(numMsrPorts); msrPoint1Levels = msrPoint1LevelsArray[freqIndex]; //dBm 
                    FloatM1D digitizerPoint1Readings(numMsrPorts); digitizerPoint1Readings = digitizerPoint1ReadingsArray[freqIndex];



if( TaskTrace ) cout<< "digitizerPoint1ReadingsArray[freqIndex];" << digitizerPoint1ReadingsArray<<endl;

                    FloatM1D CalFactor_6_8GhzM1D(numMsrPorts);
                    // datalog each port
                    PinM dlogPort = msrPorts[0];//only one per port list
                    int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(frequency/1.0e6 )); if(mHzindex>7999)	mHzindex=7999;

                    unsigned int dlogTestID = GetDlogTestID( 0, 4, 0, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzindex );
                 //   unsigned int dlogTestID = GetDlogTestID( 0, 4, dlogPortNum, (unsigned int)path, (unsigned int)discriminator, 0, 0, 0, mHzindex );

 

                    //*****************************************************************************************
                    //****************         Calculate the cal factor  and datalog it         ***************
                    //*****************************************************************************************
                     
//cout<< "Number measure ports "<< numMsrPorts  <<endl;
//cout<< "digitizerPoint1Readings[SITE_1][0] "<< digitizerPoint1Readings[SITE_1][0]  <<endl;
//cout<< "msrPoint1Levels[SITE_1][0] "<< msrPoint1Levels[SITE_1][0]  <<endl;
//cout<< "CalFactor_6_8GhzM1D[SITE_1][0]] "<<  CalFactor_6_8GhzM1D[SITE_1][0]  <<endl;

                    CalFactor_6_8GhzM1D[SITE_1][0] = digitizerPoint1Readings[SITE_1][0] - msrPoint1Levels[SITE_1][0];    //levelAtMeasurePort is the Level at the port cal plane
                    if( TaskTrace ) cout<<"Calibration Factor  " << CalFactor_6_8GhzM1D[SITE_1][0] <<endl; 

                    //Get the Digitzer Gain cal factor limits at this frequency
                    GetTaskLimitsDigitizer( dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim, path, discriminator, frequency );
                    double dlogValue = CalFactor_6_8GhzM1D[SITE_1][0];
                    StringS dlogComment;

//dlogHiLim = 100;
//dlogLoLim = -100;

                    GetDlogComment( dlogComment, "CalRFHFGainDigCalFactor", path, discriminator, frequency,generatorSetLevel[SITE_1][0] );
                    //GetDlogComment( dlogComment, "RFGainDigCalFactor", path, discriminator, frequency, msrPoint1Levels[SITE_1][0] );
                    TaskPass &= pDatalogger->DLog(  dlogTestID, dlogPort,  dlogValue, dlogTarget,  dlogLoLim,   dlogHiLim,   DLOG_SCALE_NONE,  DLOG_UNIT_DBM,  dlogComment,   4);



if( TaskTrace ) 
    {
        PinM msrPin = msrPorts[0];
        StringS digInfoString;
        GetDigitizerInfoString(msrPin, digInfoString);
        cout << "DigPin: " << digInfoString <<endl;
    }                

                    FloatM1D FrequenciesM1D(1);
                    FrequenciesM1D[SITE_1][0] = frequency;
                    if (frequency > 6e9)
                        pRF32CalObj->Set(RF32_SCALAR_MEASURE_RF_PATH_GAIN, msrPorts, path, discriminator,  FrequenciesM1D, CalFactor_6_8GhzM1D); 
                   


                    //*****************************************************************
                    //**********************      Save Plot data   ********************
                    //*****************************************************************
                    //The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                    int plotIndex = 3*pathIndex + (int)discriminator;
                    if( useDebugFreq==false )
                    {
                        // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][0][mHzindex]                 = double(frequency);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex]       = CalFactor_6_8GhzM1D[SITE_1][0];		   // y-axis dig power factor
                        ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][mHzindex] = double(dlogLoLim);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][mHzindex] = double(dlogHiLim);  // x-axis frequency
                    }
                    else
                    {
                        // For debug, all of the measurements were made at the same frequency (DebugFreq)
                        ArrayOfDigGainPathPlotArrays[plotIndex][0][freqIndex]                 = double(freqIndex+1);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][freqIndex]       = CalFactor_6_8GhzM1D[SITE_1][0];		   // y-axis dig power factor
                        ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][freqIndex] = double(dlogLoLim);  // x-axis frequency
                        ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][freqIndex] = double(dlogHiLim);  // x-axis frequency

                    }
                    if( tr_sp->reset_flag != EVs_RUN_MODE )    throw std::exception();
                } //for freqIndex  measure 
                pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer
            }//for Discriminnator
        }//for Receive Path
        //START DownConvert_Disconnect *********************************************** DDC
        DownConvert_Disconnect();
        //END DownConvert_Disconnect *********************************************** DDC

      }//for pinlist iterator


    DownConvertEnabled = tmpDownConvertEnabled;
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

    RF.SetAutoCalLoadBoardExternalSourceOff();
    pRF32CalObj->Save(false);   


}//end of Get_6GhzTo8GhzScalarMeasureCalFactors




bool RF32CalScalarMeasureRFHF::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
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















void RF32CalScalarMeasureRFHF::PlotRFMeasureData(ArrayOfFloatS2D &ArrayOfPlots, BoolS EnablePlotDig  )
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::PlotRFMeasureData()" << endl;

    for( int plotIndex=0; plotIndex<gNumPlotArrays; plotIndex++)
        {
            IntS receivePathNum  =  (plotIndex/3) + 1;
            int discriminatorNum =  (plotIndex%3) + 1;

            // only plot discriminator 
            //if( receivePathNum<7 && discriminatorNum<3 ) continue;

			if( SelectedPath!=0  && SelectedPath!=IntS(receivePathNum)) continue;
            if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminatorNum)) continue;

            if(TaskTrace) cout << "PlotFloatS2DArray: " << "plotIndex = " << plotIndex << " receivePathNum = " << receivePathNum << " discriminatorNum = " << discriminatorNum << endl;
            PlotFloatS2DArray( ArrayOfPlots[plotIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,  
                               StringS("CalScaDigRFHFGain") + StringS("_Path") + receivePathNum.GetText() + StringS("_Discr") + (IntS(discriminatorNum)).GetText(),			     // plotFileName,
                               GetExternalName() + StringS(" Cal: Dig RF Gain - Path ") +  receivePathNum.GetText()+ StringS(", Discr") + (IntS(discriminatorNum)).GetText(),	 // plotTitle,
                               StringS("Frequency(Hz)"),														 // XLabel,
                               StringS("Digitizer Gain Cal Factors(dB)"),										 // YLabel,
                               SystemIdentificationString,														 // Series Description
                               StringS("RF32_"),																 // SeriesPrefix,
                               true, 0, UTL_VOID, EnablePlotDig );											         // ShowGrid, LinesPointsStyle 
        }// for( int pathIndex...
}//End of 

void RF32CalScalarMeasureRFHF::GetCharParameters()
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
    if( NumDebugFreqs<2) NumDebugFreqs = 2;
    if( TaskTrace || NumDebugFreqs!=2) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

	if( !GetCharParameter ("DebugFreq", DebugFreq))
		cout<<"Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
	if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_DEBUG_FREQ"; DebugFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
	if( TaskTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

//    if( !GetCharParameter ("MsrLevelBelowMax", MsrLevelBelowMax))
//        cout<<"Internal Error: Characaterization Parameter MsrLevelBelowMax not found, defaulting to " << MsrLevelBelowMax << endl;
//    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_RF_MSRLEVEL_BELOW_MAX"; MsrLevelBelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
//    if( TaskTrace || MsrLevelBelowMax!=12.0) cout << "MsrLevelBelowMax = " << MsrLevelBelowMax <<  endl;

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



void RF32CalScalarMeasureRFHF::ResetAll()
{
    ResetMuxesAndPorts();
    for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
    {
            for (UnsignedS mux = 1; mux <= 3; ++mux  )
            {
                RFDIAG.ResetMux(brickNum,mux);
                RFDIAG.SetSourceMux (brickNum, mux, 100e6, -120,RF_MUX_ISOLATED);

            }
    }
    
}







UDSTASK_CLASS(RF32CalScalarMeasureRFHF)
 


 
