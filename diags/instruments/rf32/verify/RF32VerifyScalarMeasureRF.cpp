// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureRF.cpp
// Description: RF32 DCV source file
//

#include "RF32VerifyScalarMeasureRF.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]



using namespace DCV;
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



void RF32VerifyScalarMeasureRF::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort",     "0 = All Ports, Num = PortNum", IntS(0));
    AddCharParameter( "SelectedLevel",    "0 = All Levels, Num = Level 1..31 is +23 to -70dBm in 3dB steps.", IntS(0));
    AddCharParameter( "SelectedFreq",     "0.0=All, >0.0 the selected frequency only.", FloatS(0.0) );
    AddCharParameter( "DebugFreq",        "Single Frequency in Hertz to replace the FFF frequencies.", FloatS(0.0));
    AddCharParameter( "NumDebugFreqs",    "Number of times to measure at the DebugFreq. Min=2.", IntS(10));
    AddCharParameter( "EnableScalarVerify",  "TRUE = Enable Scalar Verify.", BoolS(true));
    AddCharParameter( "EnableIncidentVerify", "TRUE = Enable Incident Verify.", BoolS(true));
    AddCharParameter( "EnableDig",        "TRUE=Enable Digitizer Subtask.", BoolS(true));
    AddCharParameter( "EnableDet",        "TRUE=Enable Detector Subtask.", BoolS(false));
    AddCharParameter( "EnablePlotDig",    "TRUE=Enable Digitizer Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDet",    "TRUE=Enable Detector Plotting.", BoolS(false));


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


}

void RF32VerifyScalarMeasureRF::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32VerifyScalarMeasureRF::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // trace Internal Task Name
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Note: Global Options are set by RF32VerifySetup task
    // Note: TaskTrace and DoSerialMeasure are set by RF32VerifySetup task
    // Note: DCVTrace is set by environment variable LTXC_DIAG_TRACE_DCV
    // Note: UserCalMode based on ExpandedDatalog, ResumeCal, ForceFullCal and DoSerialMeasure properties are determined in RF32VerifySetup task.
    // Note: CalObject is configured by RF32VerifySetup task
    // Note: RF32 AutoCalLoadBoard is opened by the RF32VerifySetup task

    // Time Tracing
    TIME.StartTimer();
    double tStart=TIME.GetTimer();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Get Characterization Parameters
    GetCharParameters();

    // Open the AutoCalLoadBoard for use if it is not open
    if( TaskTrace ) cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    {
        if( TaskTrace ) cout << "OpenAutoCalLoadBoard" << endl;
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if( TaskTrace ) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "VrfScaMeasRF Auto Cal Loadboard Not Open" );


    /////////////////////////////////////
    // Scalar Measure RF Gain Verify
    /////////////////////////////////////

    if( EnableIncidentVerify==true )
        VerifyIncident();
    double tVerify1=TIME.GetTimer();

    if( EnableScalarVerify==true )
        VerifyScalar();
    double tVerify2=TIME.GetTimer();



    // Datalog the Task Time
    if( TimeTrace ) pDatalogger->DLogTestMessage( 1, "Incident Verify Time = %f\nScalar Verify Time = %f\n", tVerify1-tStart, tVerify2-tVerify1 );

    if( TaskTrace ) cout << "TaskPass = " << TaskPass << ",TaskNoError = " << TaskNoError << ",TaskIncomplete = " << TaskIncomplete <<endl;

    // Leave the AutoCalLoadBoard open for the next task.  It will be closed in RF32VerifyCleanup

    // mark task end time
    EndTaskTimeTrace();

} // DCVTaskExecute()


void RF32VerifyScalarMeasureRF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
	if( TaskTrace ) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
	pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RF32VerifyScalarMeasureRF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    // Get Characterization Parameters
    GetCharParameters();
}

void RF32VerifyScalarMeasureRF::VerifyScalar()
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::RF32VerifyScalarMeasureRF()::VerifyScalar" << endl;
    pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_RF_Scalar" );
    Verify( RF_SCALAR  );
}

void RF32VerifyScalarMeasureRF::VerifyIncident()
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::RF32VerifyScalarMeasureRF()::VerifyIncident" << endl;
    pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_RF_Incident" );
    Verify( RF_INCIDENT );
}


// Scalar Mode uses a connection with a 10dB loss throught the Autoloadboard to source and measure..
// Incident Mode uses a single port connection with a 50Ohm termination to the Autoloadboard to source and measure.
void RF32VerifyScalarMeasureRF::Verify(RF_MEASURE_MODE rfmode)
{

    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::RF32VerifyScalarMeasureRF()::Verify(RF_MEASURE_MODE=" <<  rfmode << ")" << endl;

    // Local variables
    double ts_AutoLoadBoardSeconds = 0.10;
    double ts_PrepareSeconds =  0.001;

    bool useDebugFreq = (DebugFreq>0.0);
    if( TaskTrace ) cout << "useDebugFreq = " << useDebugFreq << endl;

    // Clear the plot arrays
    for( int pathIndex=0; pathIndex<gNumPlotArrays; pathIndex++ )
        for( int plotWidthIndex=0; plotWidthIndex<gPlotArrayWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gPlotArrayLength; plotLenIndex++ )
            {
                ArrayOfDigGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
                ArrayOfDetGainPathPlotArrays[pathIndex][plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;
            }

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
    pDatalogger->DLogTestMessage(1, "Non-DDC" );

    /////////////////////////////////////
    // Scalar Source RF Ref Measurements
    /////////////////////////////////////

    FloatS msrLevelBelowMax = MeasureLevelBelowMax; // was 3.0; note: IF and IFFreq also use MeasureLevelBelowMax
    RF_SRC_REF_MODE srcRefMode = ( rfmode==RF_SCALAR ? RF_SRC_REF_MODE_SCA_VRF : RF_SRC_REF_MODE_INC_VRF );
    double lockFreq = ( rfmode==RF_SCALAR ? 10.0e6 : 1000e6 );
    double lockLevel = 0.0;
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    MeasureSrcRefLevels( srcRefMode, msrLevelBelowMax, lockLevel, lockFreq, true, int(SelectedPort) );
    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_NONE ); // turn off the use of nominal cal factors


    /////////////////////////////////////
    // Scalar Measure RF Gain Verification
    /////////////////////////////////////

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Determine the CalList of ports and freqM1D from the CalObject
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    if( rfmode==RF_SCALAR )
    {
        if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFRemoveAbove6GHz);" << endl;
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveAbove6GHz);
    }
    else
    {
        if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFRemoveBelow100MHzAbove6GHz);" << endl;
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz);
    }
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "VrfScaMeasRF Cal Port List Has No Ports" );

    // Determine the Diagnostic Frequency List
    char rfSetupModeString[100] = "RF_SETUP_MEASURE";
    doubleSet diagFreqMeasList = GetDiagnoticFrequencyList( NULL, rfSetupModeString, false);


    // Determine Max Levels of the Measure Ranges ( highes levels first in the array)
    // Note that freq = 1.0 GHz is passed into RFDIAG.GetMeasureMaxLevel(path, freq) in order to build a levels array
    // so that each path will be excercised when RF.SetMeasure is called because each path has a unique max level at 1.0 GHz
    const int numScaMsrPaths = 8;
    const int numMaxScaMsrFreq = 5;
    FloatS2D maxScaMsrPathLevelsS2D(numScaMsrPaths, numMaxScaMsrFreq);
    const double frequencies[numMaxScaMsrFreq] = { 100e6, 1000e6, 2000e6, 4000e6, 6000e6 };
    int scaIndex = 0;
    for( RF_RCV_PATH path = RF_RCV_PATH_1 ; path <= RF_RCV_PATH_8; path=RF_RCV_PATH(path+1) )
    {
        scaIndex = (int)(RF_RCV_PATH_8) - (int)(path);
        for(int freqIndex = 0; freqIndex<numMaxScaMsrFreq; freqIndex++)
        {
            maxScaMsrPathLevelsS2D[scaIndex][freqIndex] = RFDIAG.GetMeasureMaxLevel(path, frequencies[freqIndex]);
            if( TaskTrace ) cout << "maxScaMsrPathLevelsS2D[" << scaIndex << "]" << "[" << freqIndex << "]=" << maxScaMsrPathLevelsS2D[scaIndex][freqIndex] << endl;
        }
    }

    const int numIncMsrPaths = 3;
    FloatS1D maxIncMsrPathLevelsS1D(numIncMsrPaths);
    int incIndex = 0;
    FloatS freq1GHz = 1.0e9;
    for( RF_RCV_PATH path = RF_RCV_PATH_9 ; path <= RF_RCV_PATH_11; path=RF_RCV_PATH(path+1) )
    {
        incIndex = (int)(RF_RCV_PATH_11) - (int)(path);
        maxIncMsrPathLevelsS1D[incIndex] = RFDIAG.GetMeasureMaxLevel(path, freq1GHz);
    }

    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Calculate Levels based on PathLevels and SubLevels and max that the source can provide (+23dBm to -70dBm)
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    const int numScaMsrLevels = numScaMsrPaths;
    const int numIncMsrLevels = numIncMsrPaths;

    FloatS2D scalarMsrLevelsS2D(numScaMsrLevels, numMaxScaMsrFreq);
    FloatS1D incidentMsrLevelsS1D(numIncMsrLevels);

    int levelIndex=0;
    FloatS maxSourceLevel = MaxSourceLevel; // 4.0;
    FloatS nomThruLB = - 10.0;
    for( int scaIndex=0; scaIndex<numScaMsrPaths; scaIndex++ )
    {
        FloatS maxMsrLevelThruLB = maxSourceLevel + nomThruLB;
        for(int freqIndex = 0; freqIndex<numMaxScaMsrFreq; freqIndex++)
        {
            scalarMsrLevelsS2D[levelIndex][freqIndex] = maxScaMsrPathLevelsS2D[scaIndex][freqIndex] - msrLevelBelowMax;
            if(  scalarMsrLevelsS2D[levelIndex][freqIndex]  > maxMsrLevelThruLB)
            {
                scalarMsrLevelsS2D[levelIndex][freqIndex] = maxMsrLevelThruLB;
            }
            if( TaskTrace ) cout << "scalarMsrLevelsS2D[" << levelIndex << "]" << "[" << freqIndex << "]=" << scalarMsrLevelsS2D[levelIndex][freqIndex] << endl;
        }
        levelIndex++;
    }
    levelIndex=0;
    for( int incIndex=0; incIndex<numIncMsrPaths; incIndex++ )
    {
        incidentMsrLevelsS1D[levelIndex] = maxIncMsrPathLevelsS1D[incIndex] - msrLevelBelowMax;
        if( incidentMsrLevelsS1D[levelIndex] > maxSourceLevel)
        {
            incidentMsrLevelsS1D[levelIndex] = maxSourceLevel;
        }
        if( TaskTrace ) cout << "incidentMsrLevelsS1D[" << levelIndex << "] = " << incidentMsrLevelsS1D[levelIndex] << endl;
        levelIndex++;
    }


    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Loop through list of ports
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------

    if( TaskTrace ) cout << "-------------------------------Loop Through the CalList----------------------- " << endl;
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
       calListIter != pCalList->end();
       calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts;
        if( rfmode==RF_SCALAR )
            srcPorts = calStruct.PairedPort;
        else
            srcPorts = calStruct.Ports;
        FloatM1D msrFreqsM1D = calStruct.FrequencyList;
        int numFreqs = msrFreqsM1D.GetSize();
        if( TaskTrace ) cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace ) cout << "msrFreqsM1D = " << msrFreqsM1D << endl;

        unsigned int numMsrPorts = msrPorts.GetNumPins();
        unsigned int numSrcPorts = srcPorts.GetNumPins();

        // Allow for selecting an individual port (skip non-selected port)
        PinM msrPort1 = msrPorts[0];
        PinM msrPort2 = msrPorts[0];
        if( numMsrPorts>1 ) msrPort2 = msrPorts[1];
        IntS Port1Num=IntS(GetChanFromPinM(msrPort1));
        IntS Port2Num=IntS(GetChanFromPinM(msrPort2));
        bool isSelectedPort = ( SelectedPort==IntS(GetChanFromPinM(msrPort1)) || SelectedPort==IntS(GetChanFromPinM(msrPort2)) );
        if( TaskTrace ) cout << "isSelectedPort = " << isSelectedPort << endl;
        if( SelectedPort!=0  && !isSelectedPort )
        {
            cout << "Skipping Ports " << msrPorts << endl;
            continue;
        }

        // Add some freqM1D to the list for debug purposes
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

        // Check freqM1D to make sure they are between 10MHz and 6GHz
        for( int fIndex=0; fIndex<numFreqs; fIndex++ )
        {
            if( msrFreqsM1D[fIndex] < 10.0e6 )
            {
                msrFreqsM1D.SetValue(fIndex,  10.0e6 );
                if( ExpandedDatalog ) cout << "Frequency " << msrFreqsM1D[fIndex] << " is Out of 10MHz to 6GHz Range on Ports "<< msrPorts << endl;
            }
            if( msrFreqsM1D[fIndex] > 6.0e9 )
            {
                msrFreqsM1D.SetValue(fIndex, 6.0e9 );
                if( ExpandedDatalog ) cout << "Frequency " << msrFreqsM1D[fIndex] << " is Out of 10MHz to 6GHz Range on Ports "<< msrPorts << endl;
            }
        }
        if( TaskTrace ) cout << "numFreqs = " << numFreqs << endl;
        if( TaskTrace ) cout << "msrFreqsM1D = " << msrFreqsM1D << endl;

        if( TaskTrace )
        {
            cout << endl;
            cout << "---------------------------------------------------------------------------------- " << endl;
            cout << "---------------------------msrPorts" << msrPorts << "----------------------- " << endl;
            cout << "---------------------------------------------------------------------------------- " << endl;
            cout << "msrPorts = " << msrPorts << endl << "srcPorts = " << srcPorts << endl;
        }

        // Define Setup the source and digitizer measure ports
        RF.DefineSetup("SetupMsrDig", srcPorts, RF_SOURCE_CW);;
        RF.DefineSetup("SetupMsrDig", msrPorts, RF_MEASURE);
        RF.ResolveSetup("SetupMsrDig");
        if( RFDIAG.GetSetupResolved()==false )      //if valid digitizer
            throw TaskIncompleteException( "VrfScaMeasRF Setup Digitizer is invalid" );

        // Define Setup the source and detector measure ports
        RF.DefineSetup("SetupMsrDet", srcPorts, RF_SOURCE_CW);;
        RF.DefineSetup("SetupMsrDet", msrPorts, RF_MEASURE_LOG_AMP );
        RF.ResolveSetup("SetupMsrDet");
        if( RFDIAG.GetSetupResolved()==false )      //if valid detector
            throw TaskIncompleteException( "VrfScaMeasRF Setup Detector is invalid" );

        RF.SelectSetup( "SetupMsrDig" );

        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Loop through Levels
        // -------------------------------------------------------------------------------------------------------------------------------------------------------------
        int numMsrLevels = 0;
        if( rfmode==RF_SCALAR )
            numMsrLevels = numScaMsrLevels;
        else
            numMsrLevels = numIncMsrLevels;
        for( int levelIndex = 0; levelIndex<numMsrLevels; levelIndex++ )
        {

            RFRcvPathS rcvPath;
            if( rfmode==RF_SCALAR )
                rcvPath = RFRcvPathS(RF_RCV_PATH_8 - levelIndex);
            else
                rcvPath = RFRcvPathS(RF_RCV_PATH_11 - levelIndex);


            if( TaskTrace )
            {
                cout << endl;
                cout << "---------------------------------------------------------------------------------- " << endl;
                cout << "---------------------------LEVEL" << levelIndex+1 << "----------------------- " << endl;
                cout << "---------------------------------------------------------------------------------- " << endl;
                cout << endl;
            }

            // Skip LevelNum setting if not selected
            int levelNum = levelIndex+1;
            bool isSelectedLevel = ( SelectedLevel==IntS(levelIndex+1) );
            if( SelectedLevel!=0 && !isSelectedLevel )
            {
                cout << "Skipping levelNum " << IntS((int)levelNum) << endl;
                continue;
            }

            // loop through RF measure path discriminator filter settings
            for( RF_PORT_DISCRIMINATOR discriminator=RF_PORT_DISCRIMINATOR_BYPASS;   discriminator>=RF_PORT_DISCRIMINATOR_3_2GHZ;    discriminator=RF_PORT_DISCRIMINATOR(discriminator-1) )
            {
/*                // skip discriminators that don't apply to the rfmode and path
                if( rfmode==RF_SCALAR )
                {// scalar
                   // do Bypass only for path1-6, do all discriminators for paths 7,8
                   if( rcvPath<RF_RCV_PATH_7 && discriminator<RF_PORT_DISCRIMINATOR_BYPASS ) continue;
                }
                else
                {// incident
                    // do Bypass only for all paths
                    if( discriminator<RF_PORT_DISCRIMINATOR_BYPASS ) continue;
                 }
*/
                // allow for selecting an individual discriminator (skip non-selected discriminators)
                bool isSelectedDiscriminator = SelectedDiscriminator==IntS((int)discriminator)+1 ;
                if( SelectedDiscriminator!=0  && !isSelectedDiscriminator )
                {
                    cout << "Skipping Discriminator " << IntS((int)discriminator)+1 << " on Path" << IntS((int)rcvPath) <<  endl;
                    continue;
                }

                if( TaskTrace ) cout << "---------------------------discriminator" << discriminator << "----------------------- " << endl;

            // Arrays to hold measurement data until the measurements are processed
            ArrayOfFloatM1D digitizerPointReadingsArrayM1D( numFreqs );
            ArrayOfFloatM1D powerSensorPointReadingsArrayM1D( numFreqs );
            ArrayOfFloatM1D detectorPointReadingsArrayM1D( numFreqs );
            ArrayOfFloatM1D simsArrayM1D( numFreqs );
            ArrayOfFloatM1D srcPointLevelsArrayM1D( numFreqs);
            ArrayOfFloatM1D maxPointLevelsArrayM1D( numFreqs);
            ArrayOfFloatM1D msrPointLevelsArrayM1D( numFreqs);
            ArrayOfFloatM1D frequencyArrayM1D( numFreqs);

            IntS plotIndex;
            bool isNotADiagLevel = IsFFLevelIndexOnly( levelIndex, plotIndex );
            if( TaskTrace )   cout << "isNotADiagLevel = " << isNotADiagLevel << endl;

            // Make the AutoCalLoadBoard connections
            if( rfmode==RF_SCALAR )
                RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
            else
                RF.ConnectAutoCalLoadBoard( msrPorts, RF_AUTOCAL_POWER_SENSOR); // power sensor is 50 Ohm termination equivalent to RF_AUTOCAL_50OHM);
            TIME.Wait( ALBConnectDelay);

            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Lock the source path to match what was done in the MeasureSrcRefLevels routine
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            FloatM resBand = 1.0e3;
            const int freq1GHzIndex = 1;
                double maxLockMsrLevel =  (rfmode==RF_SCALAR ? maxScaMsrPathLevelsS2D[levelIndex][freq1GHzIndex] : maxIncMsrPathLevelsS1D[levelIndex] );
            FloatM1D lockFreqM1D( numMsrPorts, lockFreq );
                FloatM1D srcPathLockLevelM1D( numMsrPorts, lockLevel );
                FloatM1D maxLockMsrLevelM1D( numMsrPorts, maxLockMsrLevel );
            FloatM1D nomLOOffsetM1D( numSrcPorts, 1.101e6 );
            FloatM1D filterFreqM1D( numSrcPorts, 1.0e6 );
            FloatM1D diplexFreqM1D( numSrcPorts, 7.0e6 );


								RF.SetPathMode( srcPorts, RF_PATH_NORMAL);
                if( TaskTrace )   cout << "RF.SetSource( srcPorts, srcPathLockLevelM1D, lockFreqM1D);" <<  endl;
                RF.SetSource( srcPorts, srcPathLockLevelM1D, lockFreqM1D);
            RF.SetPathMode(srcPorts, RF_PATH_LOCKED);

                double maxSourceLevel = MaxSourceLevel; // 4.0;
            double nom10dBThru = ( rfmode==RF_SCALAR ? -10.0 : 0.0);
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and make the measurements (process the measurements later)
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            TIME.StartTimer();
            for( unsigned int f=0 ; f < numFreqs ; f++ )
            {
                if( TaskTrace ) cout << "---------------------------f" << f << "------MEASURER WITH DIGITIZER AND DETECTOR----------- " << endl;

                // Determine the freqM1D
                FloatS freqS = msrFreqsM1D[SITE_1][f];
                FloatM1D freqM1D(numMsrPorts) ;
                freqM1D = double(freqS);  // each port is at the same frequency
                frequencyArrayM1D[f] = freqM1D;
                if( TaskTrace ) cout << "freqS = " << freqS << endl;

                    // Do not test frequencies below the Discriminator pass frequency
                    if( discriminator==RF_PORT_DISCRIMINATOR_3_2GHZ && freqS<3.2e9 ) continue;
                    if( discriminator==RF_PORT_DISCRIMINATOR_1_6GHZ && freqS<1.6e9 ) continue;

                    // Skip frequencies below 100MHz in the Incident Mode and Scalar Mode using path 7 or 8 (levelIndex = 0 or 1)
                    if( freqS<100.0e6 && ( rfmode==RF_INCIDENT || (levelIndex==0 || levelIndex==1)  ) )
                    {
                        continue;
                    }

                // Skip Frequency if not selected
                bool isSelectedFreq = ( SelectedFreq==freqS );
                if( SelectedFreq!=0.0 && !isSelectedFreq )
                {
                    cout << "Skipping Frequency " << freqS << endl;
                    continue;
                }

                // Determine Max Measure Input Level for the Path
                FloatS maxMsrLevelS = RFDIAG.GetMeasureMaxLevel(rcvPath, freqS);
                    if( TaskTrace ) cout << "maxMsrLevelS = " << maxMsrLevelS << endl;

                FloatM1D msrPointLevelsM1D(numMsrPorts);
                FloatM1D maxPointLevelsM1D(numMsrPorts);
                FloatM1D srcPointLevelsM1D(numMsrPorts);
                maxPointLevelsM1D = double( maxMsrLevelS);
                maxPointLevelsArrayM1D[f] = maxPointLevelsM1D;

                    // Determine Point source Levels .
                double msrPointLevel = double( maxMsrLevelS - msrLevelBelowMax);
                double srcPointLevel = msrPointLevel - nom10dBThru;
                    if( srcPointLevel > maxSourceLevel ) srcPointLevel = maxSourceLevel;
                srcPointLevelsM1D = srcPointLevel;

                // Get autocal loadboard thru 10dB magnitude factors
                FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
                if( rfmode==RF_SCALAR && !using_sim)
                {
                    lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                }
                else
                {
                    // nothing to do for Incident
                }
                if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

                // Determine Point measure levels
                msrPointLevelsM1D = srcPointLevelsM1D + lb_s12MagsM1D;

                srcPointLevelsArrayM1D[f] = srcPointLevelsM1D;
                msrPointLevelsArrayM1D[f] = msrPointLevelsM1D;
                if( TaskTrace ) cout << "srcPointLevelsM1D = "      << srcPointLevelsM1D << endl;
                if( TaskTrace ) cout << "msrPointLevelsArrayM1D = " << msrPointLevelsArrayM1D << endl;

if( RFDumpTrace ) RFDIAG.SetDebug( RF_DEBUG_INFO );

                // Set up Point levels and frequency - sources
                    RF.SetPathMode( srcPorts, RF_PATH_LOCKED); // lock the source to the previous source path
                RF.SetSource(srcPorts, srcPointLevelsM1D, freqM1D);
                    RF.SetPathMode( msrPorts, RF_PATH_NORMAL); // for incident paths make sure that the measurements after this are not locked ( on incident paths there is only one lock...source or measure will set the lock)

                // Set up Point levels and frequency - digitizer
                int scaMsrFreqIndex = GetScaMsrFreqIndex( freqS);
                double msrLevel = ( rfmode==RF_SCALAR ? scalarMsrLevelsS2D[levelIndex][scaMsrFreqIndex] : incidentMsrLevelsS1D[levelIndex] );
                FloatM1D msrLevelM1D( numMsrPorts, msrLevel );
                    if( TaskTrace ) cout << "msrLevelM1D = " << msrLevelM1D << endl;



                if( EnableDig )
                {
                    //-------Measures with Digitizers -----------
                        RF.SelectSetup( "SetupMsrDig" );

                        UnsignedS avgNum = ( (rfmode==RF_SCALAR) && (levelIndex>=numMsrLevels-1)  ? 16 : 1);
                        if( (rcvPath==RF_RCV_PATH_7 || rcvPath==RF_RCV_PATH_8) && rfmode!=RF_INCIDENT )
                        {
                            // Use SetMeasureHarmonic

                            // Settings when using SetMeasureHarmonic
                            FloatM1D fundFreqM1D( numMsrPorts);
                            UnsignedS measHarmNum = 1;
                            FloatM1D resBand( numMsrPorts);
                            resBand = 1.0e3; // 1ms

                            // Fake out SetMeasureHarmonic to select the discriminator
                            switch(discriminator)
                            {
                               case  RF_PORT_DISCRIMINATOR_3_2GHZ:
                                   {
                                       fundFreqM1D = double(freqS)/2.0;
                                       measHarmNum = 2;
                                       break;
                                   }
                               case RF_PORT_DISCRIMINATOR_1_6GHZ:
                                   {
                                       fundFreqM1D = double(freqS)/5.0;
                                       measHarmNum = 5;
                                       break;
                                   }
                               default: // RF_PORT_DISCRIMINATOR_BYPASS
                                   {
                                       fundFreqM1D = double(freqS);
                                       measHarmNum = 1;
                                       break;
                                   }
                            }

                            // fake out SeMeasureHarmonic to select the desired path
                            FloatM1D digRcvPathMaxLevelM1D( numMsrPorts);
                            double digRcvPathMaxLevel = 0.0;
                            if( rcvPath==RF_RCV_PATH_8 )
                                digRcvPathMaxLevel = 0.0; // <10.0 selects RF_RCV_PATH_8 in SetMeasureHarmonic
                            else
                                digRcvPathMaxLevel = 20.0; // >=10.0 selects RF_RCV_PATH_7 in SetMeasureHarmonic
                            digRcvPathMaxLevelM1D = digRcvPathMaxLevel;

                            if( TaskTrace )   cout << "SetMeasureHarmonic( " << msrPorts << ", " << digRcvPathMaxLevelM1D << ", " << fundFreqM1D << ", " << measHarmNum << ", " << resBand << ", " << avgNum << ");" <<  endl;
                            RF.SetMeasureHarmonic( msrPorts, digRcvPathMaxLevelM1D, fundFreqM1D, measHarmNum, resBand, avgNum);
                        }
                        else
                        {
                            // Use SetMeasureUser
                            UnsignedS digNumSamplesU = 4096;
                            FloatS digSampleRateS = 4.096e6;
                            RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
                            RF.SetDigitizer( msrPorts, digSampleRateS, digNumSamplesU, 50e6, RF_HIGH_PRECISION, avgNum, digAvgMode, 1, false);

                            FloatM1D digRcvPathMaxLevelM1D( numMsrPorts);
                            FloatS digRcvPathMaxLevelS = RFDIAG.GetMeasureMaxLevel(rcvPath, freqS, false); // false is using Digitizer, true is using Detector
                            digRcvPathMaxLevelM1D = double(digRcvPathMaxLevelS);

                            // set HIGH_LINEARITY mode by default
                            RFPerformanceS performance = RF_PERFORMANCE_HIGH_LINEARITY;
                            if( Enable_HIGH_SNR == true ) performance = RF_PERFORMANCE_HIGH_SNR;

                            //RFDIAG.SetMeasureUser( msrPorts, rcvPath, rfmode, msrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                            //RF.SetMeasureUser( msrPorts, rfmode, msrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                            RF.SetMeasureUser( msrPorts, rfmode, digRcvPathMaxLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D, performance);
                        }

                        RF.Prepare();
                        TIME.Wait( SourceDelay *2); // TODO Remove multiplier when Glitch error source is fixed
if( RFDumpTrace )
    for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick )
        RFDIAG.Dump(brick);

                    RF.StartMeasure(msrPorts);
                    FloatM1D digPointReadingsM1D(numMsrPorts);
                    FloatM1D simsM1D = msrPointLevelsM1D;
                    RF.ReadPower( msrPorts, digPointReadingsM1D, simsM1D);
                        if( TaskTrace ) cout << "digPointReadingsM1D = " << digPointReadingsM1D <<  " avgNum=" << avgNum << endl;
                    digitizerPointReadingsArrayM1D[f] = digPointReadingsM1D;
                }

                    if( FactoryMode==true && rfmode==RF_INCIDENT )
                {
                    // ----Measure with the AutoLoadBoard Power Sensors -----
                    FloatM1D powerSensorPointReadingsM1D(numMsrPorts);
                    FloatM1D simsM1D = msrPointLevelsM1D;
                    RFDIAG.MeasureAutoCalLoadBoardPower(msrPorts, srcPointLevelsM1D, freqM1D, powerSensorPointReadingsM1D, simsM1D );
                    powerSensorPointReadingsArrayM1D[f] = powerSensorPointReadingsM1D;
                }

                    if( EnableDet && rcvPath!=RF_RCV_PATH_7 && rcvPath!=RF_RCV_PATH_8)
                {
                    //-------Measures with Detector -----------
                        RF.SelectSetup( "SetupMsrDet" );

                        //FloatM1D detRcvPathMaxLevelM1D( numMsrPorts);
                        //FloatS detRcvPathMaxLevelS = RFDIAG.GetMeasureMaxLevel(rcvPath, freqS, true); // true Using Detector
                        //detRcvPathMaxLevelM1D = double(detRcvPathMaxLevelS);

                        UnsignedS avgNum = ( (rfmode==RF_SCALAR) && (levelIndex>=numMsrLevels-1)  ? 16 : 1);
                        int  numReads = 1;
                        if( (rcvPath==RF_RCV_PATH_7 || rcvPath==RF_RCV_PATH_8) && rfmode!=RF_INCIDENT )
                        {
                            // Use SetMeasureHarmonic

                            // Settings when using SetMeasureHarmonic
                            FloatM1D fundFreqM1D( numMsrPorts);
                            UnsignedS measHarmNum = 1;
                            FloatM1D resBand( numMsrPorts);
                            resBand = 1.0e3; // 1ms

                            // Fake out SetMeasureHarmonic to select the discriminator
                            switch(discriminator)
                            {
                               case  RF_PORT_DISCRIMINATOR_3_2GHZ:
                                   {
                                       fundFreqM1D = double(freqS)/2.0;
                                       measHarmNum = 2;
                                       break;
                                   }
                               case RF_PORT_DISCRIMINATOR_1_6GHZ:
                                   {
                                       fundFreqM1D = double(freqS)/5.0;
                                       measHarmNum = 5;
                                       break;
                                   }
                               default: // RF_PORT_DISCRIMINATOR_BYPASS
                                   {
                                       fundFreqM1D = double(freqS);
                                       measHarmNum = 1;
                                       break;
                                   }
                            }

                            // fake out SetMeasureHarmonic to select the desired path
                            FloatM1D digRcvPathMaxLevelM1D( numMsrPorts);
                            double digRcvPathMaxLevel = 0.0;
                            if( rcvPath==RF_RCV_PATH_8 )
                                digRcvPathMaxLevel = 0.0; // <10.0 selects RF_RCV_PATH_8 in SetMeasureHarmonic
                            else
                                digRcvPathMaxLevel = 20.0; // >=10.0 selects RF_RCV_PATH_7 in SetMeasureHarmonic
                            digRcvPathMaxLevelM1D = digRcvPathMaxLevel;

                            if( TaskTrace )   cout << "SetMeasureHarmonic( " << msrPorts << ", " << digRcvPathMaxLevelM1D << ", " << fundFreqM1D << ", " << measHarmNum << ", " << resBand << ", " << avgNum << ");" <<  endl;
                            RF.SetMeasureHarmonic( msrPorts, digRcvPathMaxLevelM1D, fundFreqM1D, measHarmNum, resBand, avgNum);
                        }
                        else
                        {
                            // Use SetMeasureUser with Detector

                            // set HIGH_LINEARITY mode by default
                            RFPerformanceS performance = RF_PERFORMANCE_HIGH_LINEARITY;
                            if( Enable_HIGH_SNR == true ) performance = RF_PERFORMANCE_HIGH_SNR;

                            //RFDIAG.SetMeasureUser( msrPorts, rcvPath, rfmode, msrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D);
                            if( TaskTrace )   cout << "RF.SetMeasureUser( " << msrPorts << ", " << rfmode << ", " << msrLevelM1D << ", " << freqM1D << ", " << nomLOOffsetM1D << ", RF_FILTER_BAND_PASS, " << filterFreqM1D << ", " << diplexFreqM1D << ");" << endl;
                            RF.SetMeasureUser( msrPorts, rfmode, msrLevelM1D, freqM1D, nomLOOffsetM1D, RF_FILTER_BAND_PASS, filterFreqM1D, diplexFreqM1D, performance);
                            numReads = avgNum;
                        }
                        RF.Prepare();
                        TIME.Wait( SourceDelay *2); // TODO Remove multiplier when Glitch error source is fixed
if( RFDumpTrace )
    for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick )
        RFDIAG.Dump(brick);

                        FloatM1D detPointReadingM1D( numMsrPorts, 0.0);
                        FloatM1D simsM1D( numMsrPorts, 0.0);

                        // average detector readings
                        FloatM1D detPower( numMsrPorts, 0.0);
                        FloatM1D sims1M1D( numMsrPorts, 0.0);
                        for( int a=0; a<numReads; a++)
                        {
                            RF.StartMeasure(msrPorts);
                            RF.ReadPower( msrPorts, detPointReadingM1D, sims1M1D);
                            if( TaskTrace ) cout << "detPwr[" << a << "]=" << detPointReadingM1D << endl;
                            detPower += detPointReadingM1D;
                        }
                        detPower /= (double)numReads;
                        if( TaskTrace ) cout << "detPower = " << detPower << endl;

                        detectorPointReadingsArrayM1D[f] = detPower;

                    } // end  if( EnableDet


                    RF.SelectSetup( "SetupMsrDig" );

if( RFDumpTrace )RFDIAG.SetDebug( RF_DEBUG_OFF );

                    // FactoryMode Plot of Time Domain data using the digitizers for single port/level/freq setting
                StringS condStr = "";
                StringS condPrefix = StringS("Port") +  Port1Num.GetText() + StringS(" ") + StringS(" msrLevel ") + FloatS(msrLevel);
                    GetDlogComment( condStr, condPrefix, RF_PORT_DISCRIMINATOR_BYPASS, freqS, levelIndex+1, rcvPath, msrPointLevelsM1D[SITE_1][0] );
                    ReadTimeAndFreqDomainAndPlot(  FactoryMode &&  EnablePlotDig  && isSelectedPort && isSelectedLevel && isSelectedFreq, msrPorts, condStr  );


                if( TaskTrace ) cout << "Next Frequency " << endl;

                } // for( f

            FloatS freqLoopTime =  TIME.GetTimer();
                if( useDebugFreq ) cout << "SelectedLevel = " << SelectedLevel << endl;
                if( useDebugFreq ) cout << "levelIndex+1  = " << levelIndex+1 << endl;
                if( useDebugFreq ) cout << "SelectedFreq  = " << SelectedFreq << endl;
                if( useDebugFreq ) cout << "DebugFreq     = " << DebugFreq << endl;
                if( useDebugFreq ) cout << "numFreqs      = " << numFreqs << endl;
                if( useDebugFreq ) cout << "freqLoopTime  = " << freqLoopTime << endl;
                if( useDebugFreq ) cout << "Time/Loop     = " << freqLoopTime/numFreqs << endl;

            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and process digitizer measurements
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------

                for( unsigned int f=0 ; f<numFreqs && EnableDig; f++ )
            {
                if( TaskTrace ) cout << "----------------f" << f << "------PROCESS DIGITIZER ERROR----------- " << endl;

                // Get readings from frequency loop arrays
                FloatM1D freqM1D(numMsrPorts); freqM1D = frequencyArrayM1D[f]; // Hz
                FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports

                    // Do not test frequencies below the Discriminator pass frequency
                    if( discriminator==RF_PORT_DISCRIMINATOR_3_2GHZ && freqS<3.2e9 ) continue;
                    if( discriminator==RF_PORT_DISCRIMINATOR_1_6GHZ && freqS<1.6e9 ) continue;

                    // Skip frequencies below 100MHz in the Incident Mode and Scalar Mode using path 7 or 8 (levelIndex = 0 or 1)
                    if( freqS<100.0e6 && ( rfmode==RF_INCIDENT || (levelIndex==0 || levelIndex==1)  ) )
                    {
                        continue;
                    }

                    // Skip Frequency if not selected
                    bool isSelectedFreq = ( SelectedFreq==freqS );
                    if( SelectedFreq!=0 && !isSelectedFreq )
                    {
                        if( TaskTrace ) cout << "Skipping Frequency: Processing Digitizer " << freqS << endl;
                        continue;
                    }

                    // Get the measurement data from the arrays for each frequency
                    FloatM1D srcPointLevelsM1D(numMsrPorts); srcPointLevelsM1D = srcPointLevelsArrayM1D[f]; //dBm
                    FloatM1D maxPointLevelsM1D(numMsrPorts); maxPointLevelsM1D = maxPointLevelsArrayM1D[f]; //dBm
                    FloatM1D msrPointLevelsM1D(numMsrPorts); msrPointLevelsM1D = msrPointLevelsArrayM1D[f]; //dBm
                    FloatM1D correctedSrcPointLevelsM1D(numMsrPorts);
                FloatM1D digPointReadingsM1D(numMsrPorts); digPointReadingsM1D = digitizerPointReadingsArrayM1D[f];
                FloatM1D powerSensorPointReadingsM1D(numMsrPorts);
                    if( FactoryMode==true && rfmode==RF_INCIDENT ) powerSensorPointReadingsM1D = powerSensorPointReadingsArrayM1D[f];

                if( TaskTrace ) cout << "srcPointLevelsM1D = " << srcPointLevelsM1D << endl;
                if( TaskTrace ) cout << "digPointReadingsM1D = " << digPointReadingsM1D << endl;
                    if( TaskTrace && FactoryMode==true && rfmode==RF_INCIDENT ) cout << "powerSensorPointReadingsM1D = " << powerSensorPointReadingsM1D << endl;

                    // Determine Corrected Point1 Source Levels
                    FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
                    unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzNum>7999 ) mHzNum=7999;
                    for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                    {
                        // Get the Corrected Source level for each Port
                        PinM srcPort = srcPorts[pinIndex];
                        unsigned int srcPortNum = GetChanFromPinM( srcPort ); if( srcPortNum<1 || srcPortNum>32 ) srcPortNum = 0;
                        int srcLevelNum = (int)(srcPointLevelsM1D[SITE_1][pinIndex]);

                        if( TaskTrace ) cout << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << srcLevelNum << ");" << endl;
                        FloatM correctedSrcLevel = GetScaSrcRefTable(srcPortNum,mHzNum,srcLevelNum);
                        if( rfmode==RF_SCALAR && !using_sim)
                        {
                            // Get autocal loadboard thru magnitude factors
                            lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                            if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                        }
                        correctedSrcPointLevelsM1D.SetValue(pinIndex, correctedSrcLevel);
                    }
                    // Calculate the Corrected Measure Input Level
                    FloatM1D correctedMsrPointLevelsM1D(numMsrPorts);
                    correctedMsrPointLevelsM1D = correctedSrcPointLevelsM1D + lb_s12MagsM1D;

                    if( TaskTrace ) cout << "correctedSrcPointLevelsM1D = " << correctedSrcPointLevelsM1D << endl;
                    if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                    if( TaskTrace ) cout << "correctedMsrPointLevelsM1D = correctedSrcPointLevelsM1D + lb_s12MagsM1D =" << correctedMsrPointLevelsM1D << endl;

                // Calculate Digitizer Gain Error
                FloatM1D digitizerGainErrorsM1D(numMsrPorts);
                digitizerGainErrorsM1D = digPointReadingsM1D - correctedMsrPointLevelsM1D; //dB get
                if( TaskTrace ) cout << "digitizerGainErrorsM1D = " << digitizerGainErrorsM1D << endl;

                //Get the Digitzer Error limits
                float freq = freqS;
                if( TaskTrace ) cout << "freq = " << freq << endl;
                float msrLvl =   msrPointLevelsM1D[SITE_1][0];
                if( TaskTrace ) cout << "msrLvl = " << msrLvl << endl;

                FloatS ScaMsrTol = RF32MeasureVerifyGetTolerance( freq, msrLvl );
                if( TaskTrace ) cout << "ScaMsrTol = " << ScaMsrTol << endl;

                FloatS IncMsrTolAdder = 0.0; // this additional tolerance is added to the RF freq/level SVM limit to create the Incident RF limit.
                if( rfmode==RF_INCIDENT )
                    GetTaskParameter( "IncMsrTolAdder", IncMsrTolAdder, IncMsrTolAdder);
                 if( TaskTrace ) cout << "IncMsrTolAdder = " << IncMsrTolAdder << endl;

                    FloatS DiscrMsrTolAdder = 0.0; // this additional tolerance is added to the RF freq/level SVM limit to create the Discriminator RF limit.
                    if( rcvPath==RF_RCV_PATH_8 || discriminator!=RF_PORT_DISCRIMINATOR_BYPASS)
                        GetTaskParameter( "DiscrMsrTolAdder", DiscrMsrTolAdder, DiscrMsrTolAdder);
                    if( TaskTrace ) cout << "DiscrMsrTolAdder = " << DiscrMsrTolAdder << endl;

                FloatS dlogTargetS = 0.0;
                    FloatS dlogLoLimS  = -ScaMsrTol - IncMsrTolAdder - DiscrMsrTolAdder;
                if( TaskTrace ) cout << "dlogLoLimS = " << dlogLoLimS << endl;
                    FloatS dlogHiLimS  = +ScaMsrTol + IncMsrTolAdder + DiscrMsrTolAdder;
                if( TaskTrace ) cout << "dlogHiLimS = " << dlogHiLimS << endl;

                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Loop through the Ports and Datalog the Digitizer Error
                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                StringS dlogComment ="";
                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // datalog digitizer on each port
                    PinM dlogPort = msrPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzindex>7999 ) mHzindex=7999;
                        unsigned int dlogTestID = GetDlogTestID(  0, 0, (unsigned int)rfmode, 0, levelIndex, 0, 0, 0, mHzindex );
                    double dlogValue = digitizerGainErrorsM1D[SITE_1][ pinIndex ];
					FloatS dlogValueS = dlogValue;
                    FloatS progSrcLevel = srcPointLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedSrclevel = correctedSrcPointLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedMsrlevel = correctedMsrPointLevelsM1D[SITE_1][pinIndex];
                    FloatS maxInLevel = maxPointLevelsM1D[SITE_1][pinIndex];
                    FloatS digReading = digPointReadingsM1D[SITE_1][pinIndex];
                    FloatS pwrSensorReading;
                        if( FactoryMode==true && rfmode==RF_INCIDENT ) pwrSensorReading = powerSensorPointReadingsM1D[SITE_1][pinIndex];

                    if( rfmode==RF_SCALAR )
                            GetDlogComment( dlogComment, "VrfRFSca DigGainError",  discriminator, freqS, levelIndex+1, rcvPath, progSrcLevel+nomThruLB );
                    else
                            GetDlogComment( dlogComment, "VrfRFInc DigGainError",  discriminator, freqS, levelIndex+1, rcvPath, progSrcLevel );


                    TaskPass &= pDatalogger->DLog(  dlogTestID,
                                                    dlogPort,
                                                    dlogValueS,
                                                    dlogTargetS,
                                                    dlogLoLimS,
                                                    dlogHiLimS,
                                                    DLOG_SCALE_NONE,
                                                    DLOG_UNIT_DB,
                                                    dlogComment,
                                                    3,
                                                    STDF_RATIO_LINEAR);

                    // Show additional info in Factory Mode
                    if( ExpandedDatalog==true )
                    {
                        StringS dlogMessage =         StringS("                                      Programmed Source Level = ") + progSrcLevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Actual Source Level     = ") + correctedSrclevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Loadboard Attenuation   = ") + (correctedSrclevel-correctedMsrlevel).GetText() + StringS(" dB\n")
                                                    + StringS("                                      Actual Input Level      = ") + correctedMsrlevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Digitizer Reading       = ") + digReading.GetText() + StringS(" dBm\n");
                        if( rfmode==RF_INCIDENT )
                            dlogMessage +=            StringS("                                      AutoLB Mtr Reading      = ") + pwrSensorReading.GetText() + StringS(" dB\n");

                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }

                    // Collect the digitizer plot data
                        IntS plotIndex = 3*(IntS)levelIndex + (IntS)discriminator;

                        if( useDebugFreq==false )
                        {
                            // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                            ArrayOfDigGainPathPlotArrays[plotIndex][0][mHzindex]                 = double(freqS);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex]       = dlogValue;          // y-axis dig power error
                            ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                        }
                        else
                        {
                            // For debug, all of the measurements were made at the same frequency (DebugFreq)
                            ArrayOfDigGainPathPlotArrays[plotIndex][0][f]                 = double(f+1);       // x-axis frequency number
                            ArrayOfDigGainPathPlotArrays[plotIndex][dlogPortNum][f]       = dlogValue;         // y-axis dig power error
                            ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][f] = double(dlogLoLimS);  // x-axis frequency
                            ArrayOfDigGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][f] = double(dlogHiLimS);  // x-axis frequency
                        }

                    if( TaskTrace ) cout << "Next Frequency " << endl;

                } // for( unsigned int pinIndex=0

                // Check for reset until generic datalogger or system throws an exception
                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

            }// for( f  process digitizer gain

                if( TaskTrace ) cout << "start of Loop through freqM1D and process detector measurements.  "<< "numFreqs=" << numFreqs << " EnableDet=" << EnableDet << endl;
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Loop through freqM1D and process detector measurements
            // -------------------------------------------------------------------------------------------------------------------------------------------------------------
            for( unsigned int f=0 ; (f<numFreqs && EnableDet) && rcvPath!=RF_RCV_PATH_7 && rcvPath!=RF_RCV_PATH_8 ; f++)
            {
                if( TaskTrace ) cout << "----------------f" << f << "------PROCESS DETECTOR ERROR----------- " << endl;

                // Get readings from frequency loop arrays
                FloatM1D freqM1D(numMsrPorts); freqM1D = frequencyArrayM1D[f]; // Hz
                FloatS freqS = freqM1D[SITE_1][0]; // frequency is the same for all ports

                // Do not test frequencies below the Discriminator pass frequency
                if( discriminator==RF_PORT_DISCRIMINATOR_3_2GHZ && freqS<3.2e9 ) continue;
                if( discriminator==RF_PORT_DISCRIMINATOR_1_6GHZ && freqS<1.6e9 ) continue;

                // Skip frequencies below 100MHz in the Incident Mode and Scalar Mode using path 7 or 8 (levelIndex = 0 or 1)
                if( freqS<100.0e6 && ( rfmode==RF_INCIDENT || (levelIndex==0 || levelIndex==1) ) )
                {
                    continue;
                }

                // Skip Frequency if not selected
                bool isSelectedFreq = ( SelectedFreq==freqS );
                if( SelectedFreq!=0 && !isSelectedFreq )
                {
                    if( TaskTrace ) cout << "Skipping Frequency: Processing Detector " << freqS << endl;
                    continue;
                }

                // Get the measurement data from the arrays for each frequency
                FloatM1D srcPointLevelsM1D(numMsrPorts); srcPointLevelsM1D = srcPointLevelsArrayM1D[f]; //dBm
                FloatM1D maxPointLevelsM1D(numMsrPorts); maxPointLevelsM1D = maxPointLevelsArrayM1D[f]; //dBm
                FloatM1D msrPointLevelsM1D(numMsrPorts); msrPointLevelsM1D = msrPointLevelsArrayM1D[f]; //dBm
                FloatM1D detPointReadingsM1D(numMsrPorts); detPointReadingsM1D = detectorPointReadingsArrayM1D[f];
                FloatM1D correctedSrcPointLevelsM1D(numMsrPorts);
                FloatM1D powerSensorPointReadingsM1D(numMsrPorts);
                if( FactoryMode==true && rfmode==RF_INCIDENT ) powerSensorPointReadingsM1D = powerSensorPointReadingsArrayM1D[f];

                if( TaskTrace ) cout << "srcPointLevelsM1D = " << srcPointLevelsM1D << endl;
                if( TaskTrace ) cout << "detPointReadingsM1D = " << detPointReadingsM1D << endl;
                if( TaskTrace && FactoryMode==true && rfmode==RF_INCIDENT ) cout << "powerSensorPointReadingsM1D = " << powerSensorPointReadingsM1D << endl;

                // Determine Corrected Point1 Source Levels
                FloatM1D lb_s12MagsM1D(numMsrPorts, 0.0);
                unsigned int mHzNum = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzNum>7999 ) mHzNum=7999;
                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // Get the Corrected Source level for each Port
                    PinM srcPort = srcPorts[pinIndex];
                    unsigned int srcPortNum = GetChanFromPinM( srcPort ); if( srcPortNum<1 || srcPortNum>32 ) srcPortNum = 0;
                    int srcLevelNum = (int)(srcPointLevelsM1D[SITE_1][pinIndex]);

                    if( TaskTrace ) cout << "GetScaSrcRefTable( " << srcPortNum << ", " << mHzNum << ", " << srcLevelNum << ");" << endl;
                    FloatM correctedSrcLevel = GetScaSrcRefTable(srcPortNum,mHzNum,srcLevelNum);
                    if( rfmode==RF_SCALAR && !using_sim)
                    {
                        // Get autocal loadboard thru magnitude factors
                        lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqM1D );
                        if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                    }
                    correctedSrcPointLevelsM1D.SetValue(pinIndex, correctedSrcLevel);
                }
                // Calculate the Corrected Measure Input Level
                FloatM1D correctedMsrPointLevelsM1D(numMsrPorts);
                correctedMsrPointLevelsM1D = correctedSrcPointLevelsM1D + lb_s12MagsM1D;

                if( TaskTrace ) cout << "correctedSrcPointLevelsM1D = " << correctedSrcPointLevelsM1D << endl;
                if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;
                if( TaskTrace ) cout << "correctedMsrPointLevelsM1D = correctedSrcPointLevelsM1D + lb_s12MagsM1D =" << correctedMsrPointLevelsM1D << endl;

                // Calculate Digitizer Gain Error
                FloatM1D detectorGainErrorsM1D(numMsrPorts);
                detectorGainErrorsM1D = detPointReadingsM1D - correctedMsrPointLevelsM1D; //dB
                if( TaskTrace ) cout << "detectorGainErrorsM1D = " << detectorGainErrorsM1D << endl;

                //Get the detector Error limits
                FloatS dlogTargetS=0.0;
                FloatS dlogLoLimS=-100.0;
                FloatS dlogHiLimS=+100.0;
                if( rfmode==RF_SCALAR )
                {
                    if( levelNum==8 && freqS>3.0e9 )
                        GetTaskLimits( "DetScaRFError_dB_Level8_3-6GHz", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
                    else
                        GetTaskLimits( "DetScaRFError_dB", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
                }
                else
                {
                    if( (freqS>3.0e9 || freqS<0.5e9) && levelNum==3 )
										{
											GetTaskLimits( "DetIncRFError_dB_Level3_3-6GHz", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
										}
										else if( freqS>3.0e9  && levelNum==2)
										{
											GetTaskLimits( "DetIncRFError_dB_Level2_3-6GHz", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
										}
										else
										{
											GetTaskLimits( "DetIncRFError_dB_0-3GHz", dlogTargetS, dlogLoLimS, dlogHiLimS, dlogTargetS, dlogLoLimS, dlogHiLimS );
										}
                }

                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Loop through the Ports and Datalog the Detector Error
                // -------------------------------------------------------------------------------------------------------------------------------------------------------------
                StringS dlogComment ="";
                for( unsigned int pinIndex=0; pinIndex < numMsrPorts; pinIndex++ )
                {
                    // datalog detector on each port
                    PinM dlogPort = msrPorts[pinIndex];
                    int dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                    unsigned int mHzindex = static_cast<unsigned int>(static_cast<int>(freqS/1.0e6 )); if( mHzindex>7999 ) mHzindex=7999;
                    unsigned int dlogTestID = GetDlogTestID(  0, 1, (unsigned int)rfmode, 0, levelIndex, 0, 0, 0, mHzindex );
                    double dlogValue = detectorGainErrorsM1D[SITE_1][ pinIndex ];
					FloatS dlogValueS = dlogValue;
                    FloatS progSrcLevel = srcPointLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedSrclevel = correctedSrcPointLevelsM1D[SITE_1][pinIndex];
                    FloatS correctedMsrlevel = correctedMsrPointLevelsM1D[SITE_1][pinIndex];
                    FloatS maxInLevel = maxPointLevelsM1D[SITE_1][pinIndex];
                    FloatS detReading = detPointReadingsM1D[SITE_1][pinIndex];
                    UnsignedS pathN = 0;
                    if( rfmode==RF_SCALAR )
                        GetDlogComment( dlogComment, "VrfRFSca DetGainError",  discriminator, freqS, levelIndex+1, 0, progSrcLevel+nomThruLB );
                    else
                        GetDlogComment( dlogComment, "VrfRFInc DetGainError",  discriminator, freqS, levelIndex+1, 0, progSrcLevel );
                    TaskPass &= pDatalogger->DLog(  dlogTestID,
                                                    dlogPort,
                                                    dlogValueS,
                                                    dlogTargetS,
                                                    dlogLoLimS,
                                                    dlogHiLimS,
                                                    DLOG_SCALE_NONE,
                                                    DLOG_UNIT_DB,
                                                    dlogComment,
                                                    3,
                                                    STDF_RATIO_LINEAR);

                    // Show additional info in Factory Mode
                    if( ExpandedDatalog==true )
                    {
                        StringS dlogMessage =         StringS("                                      Programmed Source Level = ") + progSrcLevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Actual Source Level     = ") + correctedSrclevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Loadboard Attenuation   = ") + (correctedSrclevel-correctedMsrlevel).GetText() + StringS(" dB\n")
                                                    + StringS("                                      Actual Input  Level     = ") + correctedMsrlevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Maximum Input Level     = ") + maxInLevel.GetText() + StringS(" dBm\n")
                                                    + StringS("                                      Detector Reading        = ") + detReading.GetText() + StringS(" dBm\n");
                        pDatalogger->DLogTestMessage( 0, dlogMessage );
                    }

                    // Collect the detector plot data
                    IntS plotIndex = 3*(IntS)levelIndex + (IntS)discriminator;

                        if( useDebugFreq==false )
                        {
                            // The array has 8000 possible mHzindexes so there will be a place for each possible frequency
                            ArrayOfDetGainPathPlotArrays[plotIndex][0][mHzindex]                 = double(freqS);  // x-axis frequency
                            ArrayOfDetGainPathPlotArrays[plotIndex][dlogPortNum][mHzindex]       = dlogValue;          // y-axis det power error
                            ArrayOfDetGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][mHzindex] = double(dlogLoLimS);  // x-axis frequency
                            ArrayOfDetGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][mHzindex] = double(dlogHiLimS);  // x-axis frequency
                        }
                        else
                        {
                            // For debug, all of the measurements were made at the same frequency (DebugFreq)
                            ArrayOfDetGainPathPlotArrays[plotIndex][0][f]                 = double(f+1);       // x-axis frequency number
                            ArrayOfDetGainPathPlotArrays[plotIndex][dlogPortNum][f]       = dlogValue;         // y-axis det power error
                            ArrayOfDetGainPathPlotArrays[plotIndex][gPlotArrayWidth-2][f] = double(dlogLoLimS);  // x-axis frequency
                            ArrayOfDetGainPathPlotArrays[plotIndex][gPlotArrayWidth-1][f] = double(dlogHiLimS);  // x-axis frequency
                        }

                    if( TaskTrace ) cout << "Next Frequency " << endl;

                } // for( unsigned int pinIndex=0

                // Check for reset until generic datalogger or system throws an exception
                if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

            }// for( f  process detector gain

            RF.SetSource( srcPorts, srcPathLockLevelM1D, lockFreqM1D);
            RF.SetPathMode(srcPorts, RF_PATH_NORMAL); // Unlock src paths

            pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each series of freqM1D

			} // for( discriminator
        } // for( levelIndex


        if( TaskTrace ) cout << "Next Ports " << endl;
        RF.SetSource( srcPorts, using_sim?0.0:-160.0, 10.0e6); 
        ResetMuxesAndPorts();

    } // for( RFCalPortFreqList


    // -------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Plot
    // -------------------------------------------------------------------------------------------------------------------------------------------------------------


    int numMsrPlotArrays = 0;
    if( rfmode==RF_SCALAR )
        numMsrPlotArrays = 8*3;
    else
        numMsrPlotArrays = 3*3;
    for( int plotLevelIndex=0; plotLevelIndex<numMsrPlotArrays; plotLevelIndex++ )
    {

        IntS levelNum  =  (plotLevelIndex/3)+ 1;
        IntS discriminatorNum =  (plotLevelIndex%3) + 1;

        if( SelectedLevel!=0  && SelectedLevel!=IntS(levelNum)) continue;
        if( SelectedDiscriminator!=0  && SelectedDiscriminator!=IntS(discriminatorNum)) continue;

        IntS levelIndex =  levelNum-1;
        IntS freq1GHzIndex = 1;
        FloatS actualDBLevel = 0.0;
        if( rfmode==RF_SCALAR )
            actualDBLevel = scalarMsrLevelsS2D[levelIndex][freq1GHzIndex];
        else
            actualDBLevel = incidentMsrLevelsS1D[levelIndex];

        // Plot Digitizer Gain Errors
        StringS plotFileName = "";
        if( rfmode==RF_SCALAR )
            plotFileName = StringS("VrfScaDigRFError") +  StringS("_lvl") + levelNum.GetText() + StringS("_path") + (-levelNum+9).GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");
        else
            plotFileName = StringS("VrfIncDigRFError") +  StringS("_lvl") + levelNum.GetText() + StringS("_path") + (-levelNum+12).GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");

        PlotFloatS2DArray( ArrayOfDigGainPathPlotArrays[plotLevelIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                           plotFileName,                                                                     // plotFileName,
                           GetExternalName() + plotFileName ,                                                // plotTitle,
                           StringS("RF Frequency(Hz)"),                                                      // XLabel,
                           StringS("Errors(dB)"),                                                            // YLabel,
                           StringS(SystemIdentificationString),                                              // Series Description
                           StringS("RF32_"),                                                                 // SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDig );                                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
        // Statistic
        if( useDebugFreq==true && EnablePlotDig==true )
            StatisticsOfFloatS2DArray( ArrayOfDigGainPathPlotArrays[plotLevelIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );

        // Plot Digitizer Gain Errors
        plotFileName = "";
        if( rfmode==RF_SCALAR )
            plotFileName = StringS("VrfScaDetRFError_")  +  StringS("_lvl") + levelNum.GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");
                                          //+ StringS("_Discr3") + IntS(plotLevelIndex).GetText()  + StringS("_lvl") + levelIndex.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");
        else
            plotFileName = StringS("VrfIncDetRFError_") +  StringS("_lvl") + levelNum.GetText() + StringS("_Discr") + discriminatorNum.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");
                                        //+ StringS("_Discr3") + IntS(plotLevelIndex).GetText()  + StringS("_lvl") + levelIndex.GetText() + StringS("_") + actualDBLevel.GetText() + StringS("dB");

        PlotFloatS2DArray( ArrayOfDetGainPathPlotArrays[plotLevelIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal,
                           plotFileName,                                                                     // plotFileName,
                           GetExternalName() + plotFileName,                                                 // plotTitle,
                           StringS("RF Frequency(Hz)"),                                                      // XLabel,
                           StringS("Errors(dB)"),                                                            // YLabel,
                           StringS(SystemIdentificationString),                                              // Series Description
                           StringS("RF32_"),                                                                 // SeriesPrefix,
                           true, 0, UTL_VOID, EnablePlotDet );                                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot
        // Statistic
        if( useDebugFreq==true && EnablePlotDet==true )
            StatisticsOfFloatS2DArray( ArrayOfDetGainPathPlotArrays[plotLevelIndex], gPlotArrayWidth, gPlotArrayLength, gPlotArrayEmptyVal );

	} // for( int plotLevelIndex

} // RF32VerifyScalarMeasureRF::Verify(RF_MEASURE_MODE rfmode)



void RF32VerifyScalarMeasureRF::GetDlogComment( UTL::StringS &dlogComment,          // returned with Description, path, discriminator, and frequency in the string
                                                const UTL::StringS &description,    // Describe the test
                                                RF_PORT_DISCRIMINATOR discriminator,// discriminator enum
                                                const UTL::FloatS &freq,            // frequency Hz
                                                const UTL::IntS &levelNum,          // level number
                                                const UTL::IntS &pathNum,           // path associated with the level number ( different for Scalar and Incident)
                                                const UTL::FloatS &msrlevel         // msrlevel in dBm
                                              )
{
    FloatS freqMhz = freq/1.0e6;
    dlogComment  =  description
                    + StringS(" discr") + (UnsignedS(discriminator)+1).GetText()
                    + StringS(" lvl") + levelNum.GetText()
                    + ( (pathNum>0) ? StringS("(path") + pathNum.GetText() : StringS("") )
                    + ( (pathNum>0) ? StringS(") ") : StringS("") )
                    + StringS(" ") + msrlevel.GetText() + StringS("dBm")
                    + StringS(" ") + freqMhz.GetText() + StringS("MHz");
} // GetDlogComment()


bool RF32VerifyScalarMeasureRF::IsFFLevelIndexOnly( int levelIndex, IntS& plotIndex)
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::IsFFLevelIndexOnly()" << endl;

    bool rtnBool = false;

    // Identify 7 of the 32 levels to be Focus Freq levels only
    switch( levelIndex )
    {
        case 0:
            plotIndex=0;
            rtnBool = true;
            break;
        case 4:
            plotIndex=1;
            rtnBool = true;
            break;
        case 9:
            plotIndex=2;
            rtnBool = true;
            break;
        case 14:
            plotIndex=3;
            rtnBool = true;
            break;
        case 19:
            plotIndex=4;
            rtnBool = true;
            break;
        case 24:
            plotIndex=5;
            rtnBool = true;
            break;
        case 29:
            plotIndex=6;
            rtnBool = true;
            break;
        default:
            plotIndex=0;
            rtnBool = true;
            break;
    }
    return( rtnBool );
}
void RF32VerifyScalarMeasureRF::GetCharParameters()
{
    if( TaskTrace ) cout << endl << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter ("EnableScalarVerify", EnableScalarVerify) )
        cout<<"Internal Error: Characaterization Parameter EnableScalarVerify not found, defaulting to " << EnableScalarVerify << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_ENABLE_SCALAR"; EnableScalarVerify = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "EnableScalarVerify = " << EnableScalarVerify <<  endl;

    if( !GetCharParameter ("EnableIncidentVerify", EnableIncidentVerify) )
        cout<<"Internal Error: Characaterization Parameter EnableIncidentVerify not found, defaulting to " << EnableIncidentVerify << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_ENABLE_INCIDENT"; EnableIncidentVerify = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableIncidentVerify!=true) cout << "EnableIncidentVerify = " << EnableIncidentVerify <<  endl;

    if( !GetCharParameter ("EnableDig", EnableDig) )
        cout<<"Internal Error: Characaterization Parameter EnableDig not found, defaulting to " << EnableDig << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DIG_ENABLE"; EnableDig = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDig!=true) cout << "EnableDig = " << EnableDig <<  endl;

    if( !GetCharParameter ("EnablePlotDig", EnablePlotDig) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDig not found, defaulting to " << EnablePlotDig << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DIG_ENABLE_PLOT"; EnablePlotDig = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDig!=false) cout << "EnablePlotDig = " << EnablePlotDig <<  endl;

    if( !GetCharParameter ("EnableDet", EnableDet) )
        cout<<"Internal Error: Characaterization Parameter EnableDet not found, defaulting to " << EnableDet << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DET_ENABLE"; EnableDet = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDet!=false) cout << "EnableDet = " << EnableDet <<  endl;

    if( !GetCharParameter ("EnablePlotDet", EnablePlotDet) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDet not found, defaulting to " << EnablePlotDet << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DET_ENABLE_PLOT"; EnablePlotDet = GetBoolOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDet!=false) cout << "EnablePlotDet = " << EnablePlotDet <<  endl;

    if( !GetCharParameter ("SelectedPort", SelectedPort) )
        cout<<"Internal Error: Characaterization Parameter SelectedPort not found, defaulting to " << SelectedPort << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_PORT"; SelectedPort = GetInt_OpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedPort<0 || SelectedPort>32 ) SelectedPort = 1;
    if( TaskTrace || SelectedPort!=0) cout << "SelectedPort = " << SelectedPort <<  endl;

    if( !GetCharParameter ("SelectedLevel", SelectedLevel) )
        cout<<"Internal Error: Characaterization Parameter SelectedLevel not found, defaulting to " << SelectedLevel << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_LEVEL"; SelectedLevel = GetInt_OpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedLevel<0 || SelectedLevel>32 ) SelectedLevel = 0;
    if( TaskTrace || SelectedLevel!=0) cout << "SelectedLevel = " << SelectedLevel <<  endl;

    if( !GetCharParameter ("SelectedFreq", SelectedFreq) )
        cout<<"Internal Error: Characaterization Parameter SelectedFreq not found, defaulting to " << SelectedFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_SELECTED_FREQ"; SelectedFreq = GetFloatOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedFreq<0.0 || SelectedFreq>6.0e9 ) SelectedFreq = 0.0;
    if( TaskTrace || SelectedFreq!=0.0) cout << "SelectedFreq = " << SelectedFreq <<  endl;

    if( !GetCharParameter ("NumDebugFreqs", NumDebugFreqs) )
        cout<<"Internal Error: Characaterization Parameter NumDebugFreqs not found, defaulting to " << NumDebugFreqs << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_NUM_DEBUG_FREQS"; NumDebugFreqs = GetInt_OpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( NumDebugFreqs<0 ) NumDebugFreqs=10;
    if( TaskTrace || NumDebugFreqs!=10) cout << "NumDebugFreqs = " << NumDebugFreqs <<  endl;

    if( !GetCharParameter ("DebugFreq", DebugFreq) )
        cout<<"Internal Error: Characaterization Parameter DebugFreq not found, defaulting to " << DebugFreq << endl;
    if( UseOpToolOpVars )
    {
        OpVarName = "SCA_MEAS_RF_DEBUG_FREQ"; DebugFreq = GetFloatOpVar( OpVarName );
    } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || DebugFreq!=0.0) cout << "DebugFreq = " << DebugFreq <<  endl;

} // GetCharParameters()

int RF32VerifyScalarMeasureRF::GetScaMsrFreqIndex(FloatS freqS)
{
    int freqIndex;
    const int numScaMsrFreq = 5;
    const double frequencies[numScaMsrFreq] = { 100e6, 1000e6, 2000e6, 4000e6, 6000e6};

    // find frequency index
    for( freqIndex = 0 ; freqIndex < numScaMsrFreq ; freqIndex++ )
        if( freqS <= frequencies[freqIndex] )
            break;

    return freqIndex;
} // GetScaMsrFreqLevelIndex

// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.SetDebug( RF_DEBUG_OFF );


UDSTASK_CLASS(RF32VerifyScalarMeasureRF)


