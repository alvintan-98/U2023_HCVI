// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32VerifyScalarMeasureIF.cpp
// Description: RF32 DCV source file
// 

#include "RF32VerifyScalarMeasureIF.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

static int gPathErrorPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gPathErrorPlotLength = 300;    // 3 diplexers x 5 filters x 16 levels = 240 round up to 300 needed for plot indexing
static double gPlotArrayEmptyVal = 0.0;
static FloatS2D gPathErrorPlotArray(gPathErrorPlotWidth, gPathErrorPlotLength, gPlotArrayEmptyVal);

static int gDigErrorPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDigErrorPlotLength = 35;      // 0 unused, 2*digOption + 2 + 20*converterOption .  Max=(6*2=12)+2+20*1+1=35
static FloatS2D gDigErrorPlotArray(gDigErrorPlotWidth, gDigErrorPlotLength, gPlotArrayEmptyVal);


void RF32VerifyScalarMeasureIF::InitParams()               // Used to initialize Task data
{
   // Characterization parameters added here.
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    AddCharParameter( "SelectedModule",      "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter( "SelectedDiplexer",    "0 = All Diplexers, Diplexer Num 1=7MHz,2=50MHz,3=200MHz,4=Bypass.", IntS(0));
    AddCharParameter( "SelectedFilter",      "0 = All Filters, Filter Num 1=1MHz,2=25MHz,3=50MHz,4=100MHz,5=200MHz.", IntS(0));
    AddCharParameter( "SelectedLevelNum",       "0 = All Levels, Level Num 1..10 = Max-1dB Max-10dB.", IntS(0));
    AddCharParameter( "EnablePathError",     "TRUE=Enable IF Path SubTask.", BoolS(true));
    AddCharParameter( "EnableDigError",      "TRUE=Enable IF Digitizer SubTask.", BoolS(true));
    AddCharParameter( "EnableDetError",      "TRUE=Enable IF Detector SubTask.", BoolS(true));
    AddCharParameter( "EnablePlotPathError", "TRUE=Enable IF Path Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDigError",  "TRUE=Enable IF Digitizer Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDetError",  "TRUE=Enable IF Detector Plotting.", BoolS(false));
    AddCharParameter( "MsrLevel1BelowMax",   "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3.0));
    AddCharParameter( "MsrLevel2BelowMax",   "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(9.0));
 }

void RF32VerifyScalarMeasureIF::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32VerifyScalarMeasureIF::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

     // Basic task attributes
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    StringS refTableName = "/tmp/ScaSrcRefTableVrfIF.txt";
    if( TaskTrace) DumpScaSrcRefTable( refTableName );

    // local variables
    double nomLOOffsetFreq = 1.101e6;
    double ts_AutoLoadBoardSeconds = 0.10;
    double ts_SwitchPathSeconds = 0.010;
    double ts_PreparePathSeconds = 0.010;
    double ts_PrepareDigAmpSeconds = 0.050;
    double ts_PrepareDetectSeconds = 0.050;  

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set All RF Hardware to a know default condition
    //RF.Initialize();
    //TIME.Wait( InitializeDelay );
    //ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Get Task Parameters
    GetTaskParameters();

    // Get Characterization Parameters 
    GetCharParameters();

    // clear the plot arrays 
    for( int plotWidthIndex=0; plotWidthIndex<gPathErrorPlotWidth; plotWidthIndex++ )
        for( int plotLenIndex=0; plotLenIndex<gPathErrorPlotLength; plotLenIndex++ )
            gPathErrorPlotArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    for( int plotWidthIndex=0; plotWidthIndex<gDigErrorPlotWidth; plotWidthIndex++ )
        for( int plotLenIndex=0; plotLenIndex<gDigErrorPlotLength; plotLenIndex++ )
            gDigErrorPlotArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time
    // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
    //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

    /////////////////////////////////////
    // Scalar Source RF Ref Measurements
    /////////////////////////////////////

	pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_Path" ); 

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

    // Determine the CalList of ports and freqsM1D from the CalObject with one port per portmodule
    if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);" << endl;
    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets(one per portmodule) = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "VrfScaMeasIF Cal Port List Has No Ports" );

    // Open the AutoCalLoadBoard for use if it is not open
    if( TaskTrace ) cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    {
        if( TaskTrace ) cout << "OpenAutoCalLoadBoard" << endl;
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();    
        if( TaskTrace ) cout << endl << "VrfScaMeasIF AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "VrfScaMeasIF Auto Cal Loadboard Not Open" );

    //////////////////////////////////////
    // Scalar Measure IF  Verification
    //////////////////////////////////////

    // Loop through list of ports (there is one per port module and only one port in the list)
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
       calListIter != pCalList->end();
       calListIter++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML srcPorts = calStruct.PairedPort;
        if( TaskTrace ) cout << "msrPorts=" << msrPorts << endl;
        if( TaskTrace ) cout << "srcPorts=" << srcPorts << endl;

        UnsignedS numMsrPorts =  msrPorts.GetNumPins();
        if( numMsrPorts!=1 )
            throw TaskIncompleteException( "VrfScaMeasIF numMsrPorts must be 1" );

        // allow for selecting an individual Module (skip non-selected Modules)
        PinM msrMod = msrPorts[0];
        IntS moduleNum=IntS(GetChanFromPinM(msrMod)); 
        if( moduleNum>8 ) moduleNum=8; // protect against plotting out of array bounds
        if( TaskTrace ) cout << "moduleNum = " << moduleNum << endl;
        bool isSelectedModule = ( SelectedModule==moduleNum );
        if( TaskTrace ) cout << "isSelectedModule = " << isSelectedModule << endl;
        if( SelectedModule!=0  && !isSelectedModule )
        {
            cout << "Skipping Module " << msrMod << endl;
            continue;
        }

        // Setup source and measure
        UnsignedS digOption = 1;
        UnsignedS ampOption = 1;
        RF.DefineSetup("SetupPath", srcPorts, RF_SOURCE_CW);
        RF.DefineSetup("SetupPath", msrPorts, RF_MEASURE);
        RF.ResolveSetup("SetupPath");

        if( !RFDIAG.GetSetupResolved() )        //if valid digOption
            throw TaskIncompleteException( "VrfScaMeasIF Setup is Invalid" );

        RF_RCV_PATH path = RF_RCV_PATH_4; // was RF_RCV_PATH_1;,  RF_RCV_PATH_4 was selected so that the source can be less that 10dB (through the loadboard 10dB attenuation) to provide the Max Measure Path Input Level
        RF_PORT_DIPLEXER diplexer=RF_PORT_DIPLEXER_7MHZ;
        RF_PORT_FILTER filter=RF_PORT_FILTER_BP_1MHZ;

        // Set RF Hardware to a know default condition
        RF.Initialize(RF_INITIALIZE_PARTIAL);

        // Connect source to measure through the loadboard
        if( TaskTrace ) cout << "RF.ConnectAutoCalLoadBoard( " << msrPorts << ", RF_AUTOCAL_THRU_10DB);" << endl;
        RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait( ALBConnectDelay ); 

        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9; 
        FloatM1D freqsM1D(numMsrPorts) ;
        freqsM1D = double(freqS);  // each port is at the same frequency 
        if( TaskTrace ) cout << "freqsM1D = " << freqsM1D << endl;

        // Get autocal loadboard thru magnitude factors 
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, freqsM1D );       
        if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        // Determine Max Measure Input Level for the Path
        double maxMsrLevel = RFDIAG.GetMeasureMaxLevel(path, freqS); 
        if( TaskTrace ) cout << "maxMsrLevel = " << maxMsrLevel << endl;

        double max10dBThru = 12.0;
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
        FloatM1D correctedSrcPoint1LevelM1D( numMsrPorts,  correctLevel - double(MsrLevel1BelowMax-MeasureLevelBelowMax) ); // MsrLevel1BelowMax is desired measure level below max(+number). MeasureLevelBelowMax=3.0(correted level).
        if( TaskTrace ) cout << "correctedSrcPoint1LevelM1D = " << correctedSrcPoint1LevelM1D << endl; 

        // Determine the Point1 Corrected Measure Input Level
        FloatM1D correctedMsrPoint1LevelM1D(numMsrPorts);
        correctedMsrPoint1LevelM1D = correctedSrcPoint1LevelM1D + lb_s12MagsM1D;
        if( TaskTrace ) cout << "correctedMsrPoint1LevelM1D = " << correctedMsrPoint1LevelM1D << endl; 

        // Determine Point2 source Levels 
        double msrPoint2Level = maxMsrLevel - double(MsrLevel2BelowMax);
        double srcPoint2Level = msrPoint2Level + nom10dBThru;
        if( srcPoint2Level > MaxSourceLevel) srcPoint2Level = MaxSourceLevel;
        FloatM1D srcPoint2LevelsM1D( numMsrPorts, srcPoint2Level);
        if( TaskTrace ) cout << "srcPoint2LevelsM1D = " << srcPoint2LevelsM1D << endl;

        // Determine Point1 measure levels
        msrPoint1LevelsM1D = srcPoint1LevelsM1D - nom10dBThru; 
        if( TaskTrace )	cout << "msrPoint1LevelsM1D = " << msrPoint1LevelsM1D << endl;

        // Determine the Point2 corrected source level
        FloatS Point2BelowPoint1S =  MsrLevel2BelowMax - MsrLevel1BelowMax;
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
        FloatS dlogTarget = 0.0;
        FloatS dlogLoLim  = - ScaMsrTol;
        if( TaskTrace ) cout << "dlogLoLim = " << dlogLoLim << endl;
        FloatS dlogHiLim  = + ScaMsrTol;
        if( TaskTrace ) cout << "dlogHiLim = " << dlogHiLim << endl;
    
		// -------------------------------------------------------------------------------------------------------------------------------------------------------------
		// Lock the source path to match what was done in the MeasureSrcRefLevels routine
		// -------------------------------------------------------------------------------------------------------------------------------------------------------------
		FloatM1D lockFreqM1D( numMsrPorts, lockFreq );
		FloatM1D srcPathLockLevelsM1D( numMsrPorts, lockLevel );

		if( TaskTrace )	cout << "Lock the source path:  RF.SetSource(" << srcPorts << ", " << srcPathLockLevelsM1D << ", " << lockFreqM1D << ");" << endl;
		RF.SetPathMode( srcPorts, RF_PATH_NORMAL );
		RF.SetSource( srcPorts, srcPathLockLevelsM1D, lockFreqM1D);
		RF.SetPathMode(srcPorts, RF_PATH_LOCKED);

        if( EnablePathError )
        {
            ////////////////////////////
            // CW IF PATH ERROR
            ////////////////////////////

            pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_Path" ); 

            // Set Digitizer Sampling parameters
            RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false); 
            TIME.Wait( DigitizerDelay );
            RF.Prepare();

            // Loop through IF Diplexer settings:     RF_PORT_DIPLEXER_7MHZ, RF_PORT_DIPLEXER_50MHZ,RF_PORT_DIPLEXER_200MHZ,RF_PORT_DIPLEXER_BYPASS,RF_PORT_DIPLEXER_NUM
            for( diplexer=RF_PORT_DIPLEXER_7MHZ; diplexer<RF_PORT_DIPLEXER_BYPASS; diplexer=RF_PORT_DIPLEXER(diplexer+1) )
            {
                // Skip diplexer if not selected
                bool isSelectedDiplexer = ( SelectedDiplexer==IntS((int)diplexer)+1 );
                if( SelectedDiplexer!=0 && !isSelectedDiplexer )
                {
                    cout << "Skipping Diplexer " << IntS((int)diplexer)+1 << endl;
                    continue;
                }

                // Loop through IF Filter settings:    RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM
                for( filter=RF_PORT_FILTER_BP_1MHZ; filter<=RF_PORT_FILTER_LP_200MHZ; filter=RF_PORT_FILTER(filter+1) )
                {
                    // Skip filter if not selected
                    bool isSelectedFilter = ( SelectedFilter==IntS( (int)filter)+1 );
                    if( SelectedFilter!=0 && !isSelectedFilter )
                    {
                        cout << "Skipping Filter " << IntS((int)filter)+1 << endl;
                        continue;
                    }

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
                    RF.SetMeasureUser( msrPorts, RF_SCALAR, FloatM(maxMsrLevel), freqS, nomLOOffsetFreq, filterType, filterFreq, diplexFreq);
                    TIME.Wait( FilterDelay );

                    // Loop through measure levels Point1-1dB to Point1-16dB
                    FloatM1D srcLevelsM1D( numMsrPorts, 0.0 );
                    FloatM1D msrLevelsM1D(numMsrPorts, 0.0 );
                    FloatM1D correctedSrcLevelM1D( numMsrPorts, 0.0 );
                    FloatM1D correctedMsrLevelM1D( numMsrPorts, 0.0 );
                    for( int LevelNum=1; LevelNum<=1; LevelNum++ )
                    {
                        // Skip LevelNum setting if not selected
                        bool isSelectedLevelNum = ( SelectedLevelNum==IntS( (int)LevelNum) );
                        if( SelectedLevelNum!=0 && !isSelectedLevelNum )
                        {
                            cout << "Skipping LevelNum " << IntS((int)LevelNum) << endl;
                            continue;
                        }

                        // Set the Level below the MaxLevel
                        double levelBelowMax = (double)LevelNum;
                        FloatM1D levelBelowMaxM1D( numMsrPorts, levelBelowMax);
                        srcLevelsM1D = srcPoint1LevelsM1D - levelBelowMaxM1D;
                        msrLevelsM1D = srcLevelsM1D - nom10dBThruM1D;
                        correctedSrcLevelM1D = correctedSrcPoint1LevelM1D - levelBelowMaxM1D;
                        correctedMsrLevelM1D = correctedMsrPoint1LevelM1D - levelBelowMaxM1D;
                        if( TaskTrace ) cout << "LevelNum = " << LevelNum << endl;
                        if( TaskTrace ) cout << "levelBelowMaxM1D = " << levelBelowMaxM1D << endl;
                        if( TaskTrace ) cout << "srcLevelsM1D = " << srcLevelsM1D << endl;
                        if( TaskTrace ) cout << "msrLevelsM1D = " << msrLevelsM1D << endl;
                        if( TaskTrace ) cout << "correctedSrcLevelM1D = " << correctedSrcLevelM1D << endl;
                        if( TaskTrace ) cout << "correctedMsrLevelM1D = " << correctedMsrLevelM1D << endl;

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
                        if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcLevelsM1D << ", " << freqsM1D << ");" << endl;
                        RF.SetSource(srcPorts, srcLevelsM1D, freqsM1D);
                        TIME.Wait( ((diplexer==RF_PORT_DIPLEXER_7MHZ) && (filter==RF_PORT_FILTER_BP_1MHZ)) ? DigitizerDelay : SourceDelay);

if(RFDumpTrace) 
    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
        RFDIAG.Dump(brick);

                        // Trigger digitizer at msrLevel
                        RF.StartMeasure(msrPorts);

                        // Read msrLevel with IF digitizers
                        FloatM1D digPointRdgsM1D(numMsrPorts, 0.0);
                        FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID; 
                        simsM1D = digPointRdgsM1D;
                        RF.ReadPower( msrPorts, digPointRdgsM1D, simsM1D); 
                        if( TaskTrace ) cout << "digPointRdgsM1D = " << digPointRdgsM1D << endl;
if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                        // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                        StringS condStr = "";
                        GetDlogComment( condStr, "", diplexer, filter, 0, ampOption, digOption, srcLevelsM1D[SITE_1][0] );
                        ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotPathError && isSelectedModule &&isSelectedDiplexer && isSelectedFilter && isSelectedLevelNum, msrPorts, condStr  );

                        // Calculate Verify Error
                        FloatM1D PathGainErrorM1D = digPointRdgsM1D - correctedMsrLevelM1D;

                        // Datalog the IF Error
                        PinM dlogPort = msrPorts[0];
                        IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                        unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, 0, (unsigned int)diplexer, (unsigned int)filter, 0, 0, (unsigned int)LevelNum );

                  
                        StringS dlogComment ="";
                        double dlogValue = (double)PathGainErrorM1D[SITE_1][0];                 
                        GetDlogComment( dlogComment, "VrfIF PathError", diplexer, filter, 0, ampOption, digOption, msrLevelsM1D[SITE_1][0]  );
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
                            StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcLevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                                      + StringS("                                      Actual Input  Level     = ") + FloatS(correctedMsrLevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Digitizer Reading       = ") + FloatS(digPointRdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                     
                            pDatalogger->DLogTestMessage( 0, dlogMessage );
                        }

                        // Collect the plot data
                        int xIndex = (int)diplexer*100 + (int)filter*20 + (int)LevelNum;   if( xIndex>gPathErrorPlotLength )xIndex=0;
                        if( TaskTrace ) cout << "xIndex=" << xIndex << endl;

                        gPathErrorPlotArray[0][xIndex]                     = double(xIndex);         // x-axis xIndex
                        gPathErrorPlotArray[moduleNum][xIndex]             = dlogValue;              // y-axis Cal factor
                        gPathErrorPlotArray[gPathErrorPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                        gPathErrorPlotArray[gPathErrorPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit

                        // Check for reset until generic datalogger or system throws an exception
                        if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

                    } // for LevelNum

                } // for filter

                pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer

            } // for ( diplexer

        } // if( EnablePathError)


        if( EnableDigError )
        {
            /////////////////////////////////
            // CW IF DIGITIZER ERROR
            /////////////////////////////////

            pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_Dig" );  

             // Set up Point1 levels and frequency - sources
            if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << freqsM1D << ");" << endl;
            RF.SetSource(srcPorts, srcPoint1LevelsM1D, freqsM1D);

            // loop through Digitizer Options
            for( digOption=1; digOption<=6; ++digOption )
            {
                // Setup source and measure
                RF.DefineSetup("SetupDig", srcPorts, RF_SOURCE_CW);
                RFDIAG.DefineSetup("SetupDig", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                RFDIAG.ResolveSetup("SetupDig");

                // Skip digOptions that are not valid
                if( !RFDIAG.GetSetupResolved() )
                {
                    if( ExpandedDatalog ) cout << "Digitizer Option " << digOption << " Vrf: Not Applicable" << endl;
                    continue;
                }
                PinML digPins =  RFDIAG.GetDIGPins(msrPorts);

                // loop through the Converters Options
                //                                conv1     conv2
                //                                1ms      1ms
                //                                1Khz     1Khz
                double sampleRates[2];      // = { 4.096e6, 393.216e6 }; 
                int numSampless[2];         // = { 4096,    393216 };
                double aliasFilterFreqs[2]; // = { 50.0e6, 200.0e6 };
                GetDigitizerSamplingArguments( sampleRates, numSampless, aliasFilterFreqs );
                for( UnsignedS converterOption=0; converterOption<(EnableHBHS?2:1); ++converterOption )
                {
                    // Setup the Digitizer sampling parameters
                    RF.SetDigitizer( msrPorts, sampleRates[converterOption], numSampless[converterOption], aliasFilterFreqs[converterOption], RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
                    TIME.Wait( DigitizerDelay );

                    // loop through the Digitizer Amps
                    for( ampOption = 1 ; ampOption <= 1 ; ++ampOption )
                    {
                        // selects Opamp path
                        diplexer=RF_PORT_DIPLEXER_7MHZ;
                        filter=RF_PORT_FILTER_BP_1MHZ;

                        // Set up Point1 levels and frequency - digitizer 
                        FloatM loOffsetFreq = 1.101e6;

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
                        //RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, nomLOOffsetFreq, filterType, filterFreq,diplexFreq, (ampOption==(int)(RF_IF_PATH_THRU) ? RF_IF_PATH_THRU : RF_IF_PATH_GAIN)  );
                        RF.SetMeasureUser(msrPorts, RF_SCALAR, FloatM(maxMsrLevel), freqS, nomLOOffsetFreq, filterType, filterFreq,diplexFreq  );

                        RF.Prepare();
                    //DEBUG ONLY rxrack3 port 5
                    //RFDIAG.SetMuxOutput (2, 1, 3, 0.25, false);
                    //RFDIAG.SetPortSrcInput( 2, 3, RF_PORT_SRC_MODE_A, 0.0, true );

                        TIME.Wait( FilterDelay ); 

    if(RFDumpTrace) 
        for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
            RFDIAG.Dump(brick);


                        // Trigger Point1 digitizer for each path
                        RF.StartMeasure(msrPorts);

                        // Read Point1 IF digitizers
                        FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
                        FloatM1D simsM1D(numMsrPorts); //  = UTL_VOID; 
                        simsM1D = digPoint1RdgsM1D;
                        RF.ReadPower( msrPorts, digPoint1RdgsM1D, simsM1D);
                        if( TaskTrace ) cout << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;
    if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

                        // ExpandedDatalog Plot Point1 Time Domain data using the digitizers for single port/path/discriminator setting
                        StringS condStr = "";
                        GetDlogComment( condStr, "", diplexer, filter, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0] );
                        ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDigError && isSelectedModule && digOption==1, msrPorts, condStr  );

                        // Calculate Error
                        FloatM1D DigGainErrorM1D = digPoint1RdgsM1D - correctedMsrPoint1LevelM1D;
                        if( TaskTrace ) cout << "DigGainErrorM1D = " << DigGainErrorM1D << endl;

                        // Datalog the IF Error
                        PinM dlogPort = msrPorts[0];
                        IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                        unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, 0, (unsigned int)diplexer, (unsigned int)filter, 0, 0, 0 );

                        double dlogValue = (double)DigGainErrorM1D[SITE_1][0];
                        StringS dlogComment =""; 
                        GetDlogComment( dlogComment, "VrfIF DigError ", diplexer, filter, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0]  );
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
                            StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcPoint1LevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                                      + StringS("                                      Actual Input Level      = ") + FloatS(correctedMsrPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                                      + StringS("                                      Digitizer Reading       = ") + FloatS(digPoint1RdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                     
                            pDatalogger->DLogTestMessage( 0, dlogMessage );
                        }

                        // Collect the plot data
                        int xIndex = 2*(int)(digOption-1) + (int)(20*converterOption); if( xIndex+1>gDigErrorPlotLength || xIndex<0 ) xIndex=0;
                        gDigErrorPlotArray[0][xIndex]                     = double(xIndex);     // x-axis xIndex
                        gDigErrorPlotArray[moduleNum][xIndex]             = dlogValue;          // y-axis Cal factor
                        gDigErrorPlotArray[gPathErrorPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                        gDigErrorPlotArray[gPathErrorPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit 

                        // Adding duplicate points as a fudge to get gnu plot to plot the axis correctly TODO: fix if possible
                        gDigErrorPlotArray[0][xIndex+1]                     = double(xIndex+1);   // x-axis xIndex
                        gDigErrorPlotArray[moduleNum][xIndex+1]             = dlogValue;          // y-axis Cal factor
                        gDigErrorPlotArray[gPathErrorPlotWidth-2][xIndex+1] = double(dlogLoLim);  // x-axis LowLimit
                        gDigErrorPlotArray[gPathErrorPlotWidth-1][xIndex+1] = double(dlogHiLim);  // x-axis HiLimit    

                    } // for ampOption

                } // for converterOption

            } // for digOption

        } //  if( EnableDigError)

        if( EnableDetError )
        {
            /////////////////////////////////
            // CW IF DETECTOR  Error
            /////////////////////////////////

            pDatalogger->DLogTestTitle( "RF32VerifyScalarMeasure_IF_Det" ); 

            // Setup source and measure
            digOption = 1;
            ampOption = 1;
            RF.DefineSetup("SetupDet", srcPorts, RF_SOURCE_CW);
            RF.DefineSetup("SetupDet", msrPorts, RF_MEASURE_LOG_AMP, RF_DEFAULT_MODE);
            RF.ResolveSetup("SetupDet");
            if( !RFDIAG.GetSetupResolved() )        //if valid digOption
                throw TaskIncompleteException( "VrfScaMeasIF Setup IFDetector is Invalid" );

            // Set up Point1 levels and frequency - digitizer 
            FloatM loOffsetFreq = 1.101e6;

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
            RF.SetMeasureUser(msrPorts, RF_SCALAR, FloatM(maxMsrLevel), freqS, nomLOOffsetFreq, filterType, filterFreq,diplexFreq  );

            //----------------------------------------------
            // Measure Point1 with Detectors
            //----------------------------------------------

            // Set the Sources to Point1 levels  
            if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << freqsM1D << ");" << endl;
            RF.SetSource( srcPorts, srcPoint1LevelsM1D, freqsM1D);
            TIME.Wait( FilterDelay );

if(RFDumpTrace) 
   for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
       RFDIAG.Dump(brick);

            RF.Prepare();
            if( TaskTrace ) cout << "RF.StartMeasure(" <<  msrPorts << ")" << endl;
            RF.StartMeasure( msrPorts);
            FloatM1D detPoint1RdgsM1D( numMsrPorts , 0.0);
            FloatM1D sims1M1D( numMsrPorts, (double)MsrLevel1BelowMax);  

            if( TaskTrace ) cout << "RF.ReadPower(" << msrPorts << ", " << detPoint1RdgsM1D << ", " << sims1M1D << ");" << endl;
            RF.ReadPower( msrPorts, detPoint1RdgsM1D, sims1M1D);
            if( TaskTrace ) cout << "detPoint1RdgsM1D = " << detPoint1RdgsM1D << endl;

            RF_BRICK brick = RF_BRICK_NONE; 
            RF_MODULE module = RF_MODULE_NONE;
            GetBrickAndModule( msrPorts, brick, module  );
            FloatS detectorVoltage1 = RFDIAG.ReadPortMonitor( brick, module, RF_PORT_DETECTOR_5); 
            if( TaskTrace ) cout << "ReadPortMonitor detectorVoltage1=" << detectorVoltage1 << endl;

            //----------------------------------------------
            // Measure Point2 with Detector
            //----------------------------------------------

            // Set the Sources to Point1 levels  
            if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint2LevelsM1D << ", " << freqsM1D << ");" << endl;
            RF.SetSource( srcPorts, srcPoint2LevelsM1D, freqsM1D);
            TIME.Wait( SourceDelay );

if(RFDumpTrace) 
   for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
       RFDIAG.Dump(brick);

            RF.Prepare();
            RF.StartMeasure( msrPorts);
            FloatM1D detPoint2RdgsM1D( numMsrPorts, 0.0);
            FloatM1D sims2M1D( numMsrPorts, (double)MsrLevel2BelowMax);  

            RF.ReadPower( msrPorts, detPoint2RdgsM1D, sims2M1D);
            if( TaskTrace ) cout << "detPoint2RdgsM1D = " << detPoint2RdgsM1D << endl;

if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

            GetBrickAndModule( msrPorts, brick, module  );
            FloatS detectorVoltage2 = RFDIAG.ReadPortMonitor( brick, module, RF_PORT_DETECTOR_5); 
            if( TaskTrace ) cout << "ReadPortMonitor detectorVoltage2=" << detectorVoltage2 << endl;

            //----------------------------------------------
            // Calculate Detector Errors
            //----------------------------------------------
           
            FloatM1D detError1M1D = detPoint1RdgsM1D - correctedMsrPoint1LevelM1D;
            FloatM1D detError2M1D = detPoint2RdgsM1D - correctedMsrPoint2LevelM1D;
           
            //----------------------------------------------
            // Datalog Detector Errors
            //----------------------------------------------
            PinM dlogPort = msrPorts[0];
            IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
            unsigned int dlogTestID = GetDlogTestID( 0, 0, 1, 0, 0, 0, 0, 0, dlogPortNum );
            double dlogValue = (double)detError1M1D[SITE_1][0];
            StringS dlogComment = "VrfIF DetError " 
                + StringS(" dip") + (UnsignedS(diplexer)+1).GetText()
                + StringS(" flt")  + (UnsignedS(filter)+1).GetText() 
                + StringS(" det ") + FloatS(msrPoint1LevelsM1D[SITE_1][0]).GetText() + StringS("dBm ");
                //+ FloatS(correctedMsrPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n"); 
						FloatS IFDetTolAdder = 0;
						GetTaskParameter( "IFDetTolAdder", IFDetTolAdder, IFDetTolAdder);
            TaskPass &= pDatalogger-> DLog(  dlogTestID, 
                                             dlogPort, 
                                             dlogValue, 
                                             dlogTarget, 
                                             dlogLoLim-IFDetTolAdder, 
                                             dlogHiLim+IFDetTolAdder, 
                                             DLOG_SCALE_NONE, 
                                             DLOG_UNIT_DB, 
                                             dlogComment, 
                                             3, // numDigits
                                             STDF_RATIO_LINEAR);
             // Show additional info in Factory Mode
            if( ExpandedDatalog==true )
            {
                StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcPoint1LevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                          + StringS("                                      Actual Input Level      = ") + FloatS(correctedMsrPoint1LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Detector Reading       = ") + FloatS(detPoint1RdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                     
                pDatalogger->DLogTestMessage( 0, dlogMessage );
            }

						dlogTestID = GetDlogTestID( 0, 0, 1, 1, 0, 0, 0, 0, dlogPortNum );
            dlogValue = (double)detError2M1D[SITE_1][0];
            dlogComment = "VrfIF DetError " 
                + StringS(" dip") + (UnsignedS(diplexer)+1).GetText()
                + StringS(" flt")  + (UnsignedS(filter)+1).GetText() 
                + StringS(" det ") + FloatS( msrPoint2Level ).GetText() + StringS("dBm ");
                //+ FloatS(correctedMsrPoint2LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n"); 
            TaskPass &= pDatalogger-> DLog(  dlogTestID, 
                                             dlogPort, 
                                             dlogValue, 
                                             dlogTarget, 
                                             dlogLoLim-IFDetTolAdder, 
                                             dlogHiLim+IFDetTolAdder, 
                                             DLOG_SCALE_NONE, 
                                             DLOG_UNIT_DB, 
                                             dlogComment, 
                                             3, // numDigits
                                             STDF_RATIO_LINEAR);
             // Show additional info in Factory Mode
            if( ExpandedDatalog==true )
            {
                StringS dlogMessage =       StringS("                                      Programmed Source Level = ") + FloatS(srcPoint2LevelsM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Actual Source Level     = ") + FloatS(correctedSrcPoint2LevelM1D [SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Loadboard Attenuation   = ") + FloatS(lb_s12MagsM1D[SITE_1][0]).GetText() + StringS(" dB\n")
                                          + StringS("                                      Actual Input Level      = ") + FloatS(correctedMsrPoint2LevelM1D[SITE_1][0]).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Maximum Input Level     = ") + FloatS(maxMsrLevel).GetText() + StringS(" dBm\n")
                                          + StringS("                                      Detector Reading        = ") + FloatS(detPoint2RdgsM1D[SITE_1][0]).GetText() + StringS(" dBm\n");                     
                pDatalogger->DLogTestMessage( 0, dlogMessage );
            }

      } // if( EnableDetError)

      RF.SetPathMode( srcPorts, RF_PATH_NORMAL );

    } // for ( RFCalPortFreqList::iterator calListIter...


    if( TaskTrace ) cout << "Wait: Plotting" << endl;
    double timeStart=TIME.GetTimer();

    // Plot Path Error
    PlotFloatS2DArray( gPathErrorPlotArray, gPathErrorPlotWidth, gPathErrorPlotLength, gPlotArrayEmptyVal,  
                       StringS("VrfIFDeltaPathError"),                                         // plotFileName,
                       GetExternalName() + StringS("Vrf: IF DeltaPathError "),                 // plotTitle,
                       StringS("IF Paths: 3Diplexers/5Filters/16Levels ( X = diplexerx100 + filterx20 + Levels : zero based )"), // XLabel,
                       StringS("Error(dB)"),                                                   // YLabel,
                       SystemIdentificationString,                                             // Series Description
                       StringS("Mod_"),                                                        // SeriesPrefix,
                       true, 0, UTL_VOID, EnablePlotPathError );                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 

    // Plot Delta Digitizer 
    PlotFloatS2DArray( gDigErrorPlotArray, gDigErrorPlotWidth, gDigErrorPlotLength, gPlotArrayEmptyVal,  
                       StringS("VrfIFDeltaDigOptError"),                                    // plotFileName,
                       GetExternalName() + StringS("Vrf: IF DeltaDigOptError "),            // plotTitle,
                       StringS("IF Digitizers: 2ConvOpts/6DigOpts ( X = 10*convOpt + DigOption : zero based )"),      // XLabel,
                       StringS("Error(dB)"),                                                // YLabel,
                       SystemIdentificationString,                                          // Series Description
                       StringS("Mod_"),                                                     // SeriesPrefix,
                       true, 0, UTL_VOID, EnablePlotDigError );                             // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot 

    double timeFinish=TIME.GetTimer();
    if( TaskTrace ) cout << "Done: Plotting " << timeFinish-timeStart << "seconds" << endl << endl;

    // Plot Delta Detector Gain & Offset
    // Not needed

    // mark task end time
    EndTaskTimeTrace();

} // end DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyScalarMeasureIF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );
}

void RF32VerifyScalarMeasureIF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32VerifyScalarMeasureIF::GetCharParameters()
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter ("EnablePathError", EnablePathError) )
        cout<<"Internal Error: Characaterization Parameter EnablePathError not found, defaulting to " << EnablePathError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_PATH_ENABLE"; EnablePathError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePathError!=true) cout << "EnablePathError = " << EnablePathError <<  endl;

    if( !GetCharParameter ("EnableDigError", EnableDigError) )
        cout<<"Internal Error: Characaterization Parameter EnableDigError not found, defaulting to " << EnableDigError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DIG_ENABLE"; EnableDigError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDigError!=true) cout << "EnableDigError = " << EnableDigError <<  endl;

    if( !GetCharParameter ("EnableDetError", EnableDetError) )
        cout<<"Internal Error: Characaterization Parameter EnableDetError not found, defaulting to " << EnableDetError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DET_ENABLE"; EnableDetError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDetError!=true) cout << "EnableDetError = " << EnableDetError <<  endl;

    if( !GetCharParameter ("SelectedModule", SelectedModule) )
        cout<<"Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_MODULE"; SelectedModule = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedModule<0 || SelectedModule>8 ) SelectedModule = 0;
    if( TaskTrace || SelectedModule!=0) cout << "SelectedModule = " << SelectedModule <<  endl;

    if( !GetCharParameter ("EnablePlotPathError", EnablePlotPathError) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotPathError not found, defaulting to " << EnablePlotPathError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_PATH_ENABLE_PLOT"; EnablePlotPathError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotPathError!=false) cout << "EnablePlotPathError = " << EnablePlotPathError <<  endl;

    if( !GetCharParameter ("EnablePlotDigError", EnablePlotDigError) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDigError not found, defaulting to " << EnablePlotDigError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DIG_ENABLE_PLOT"; EnablePlotDigError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDigError!=false) cout << "EnablePlotDigError = " << EnablePlotDigError <<  endl;

    if( !GetCharParameter ("EnablePlotDetError", EnablePlotDetError) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDetError not found, defaulting to " << EnablePlotDetError << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DET_ENABLE_PLOT"; EnablePlotDetError = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDetError!=false) cout << "EnablePlotDetError = " << EnablePlotDetError <<  endl;

    if( !GetCharParameter ("SelectedDiplexer", SelectedDiplexer) )
        cout<<"Internal Error: Characaterization Parameter SelectedDiplexer not found, defaulting to " << SelectedDiplexer << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_DIPLEXER"; SelectedDiplexer = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedDiplexer<0 || SelectedDiplexer>4 ) SelectedDiplexer = 0;
    if( TaskTrace || SelectedDiplexer!=0) cout << "SelectedDiplexer = " << SelectedDiplexer <<  endl;

    if( !GetCharParameter ("SelectedFilter", SelectedFilter) )
        cout<<"Internal Error: Characaterization Parameter SelectedFilter not found, defaulting to " << SelectedFilter << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_FILTER"; SelectedFilter = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedFilter<0 || SelectedFilter>5 ) SelectedFilter = 0;
    if( TaskTrace || SelectedFilter!=0) cout << "SelectedFilter = " << SelectedFilter <<  endl;

    if( !GetCharParameter ("SelectedLevelNum", SelectedLevelNum) )
        cout<<"Internal Error: Characaterization Parameter SelectedLevelNum not found, defaulting to " << SelectedLevelNum << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_LEVELNUM"; SelectedLevelNum = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedLevelNum<0 || SelectedLevelNum>16 ) SelectedLevelNum = 0;
    if( TaskTrace || SelectedLevelNum!=0) cout << "SelectedLevelNum = " << SelectedLevelNum <<  endl;

    if( !GetCharParameter ("MsrLevel1BelowMax", MsrLevel1BelowMax) )
        cout<<"Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || MsrLevel1BelowMax!=3.0) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter ("MsrLevel2BelowMax", MsrLevel2BelowMax) )
        cout<<"Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || MsrLevel2BelowMax!=9.0) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

} // GetCharParameters()

void RF32VerifyScalarMeasureIF::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetTaskParameters()" << endl;

}

void RF32VerifyScalarMeasureIF::GetDlogComment(    UTL::StringS &dlogComment,          // returned Description
                                                const UTL::StringS &description,    // Describe the test
                                                const RFPortDiplexerS& diplexer,    
                                                const RFPortFilterS& filter, 
                                                const UnsignedS& converterOption,       
                                                const UnsignedS& ampOption,
                                                const UnsignedS& digOption,
                                                const UTL::FloatS &msrlevel         // msrlevel in dBm 
                                           )
{
    // TODO: maybe use ??? char suffix[256]=""; IO.Print(suffix, ",path%i,discriminator%i,freq=%f", UnsignedS(path), UnsignedS(discriminator), freq );
    dlogComment  =  description 
                    + StringS(" dip") + (UnsignedS(diplexer)+1).GetText()
                    + StringS(" flt")  + (UnsignedS(filter)+1).GetText() 
                    + StringS(" adc")  + (UnsignedS(converterOption)+1).GetText()
                    + StringS(" amp")  + UnsignedS(ampOption).GetText()
                    + StringS(" dig")  + UnsignedS(digOption).GetText()
                    + StringS(" ") + msrlevel.GetText() + StringS("dBm");
} // GetDlogComment()
//RFDIAG.SetDebug( RF_DEBUG_INFO );
//RFDIAG.Dump(1);
//RFDIAG.SetDebug( RF_DEBUG_OFF );
// 
// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
// if(RFDumpTrace) 
//    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); brick++  )
//        RFDIAG.Dump(brick);
// if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_OFF);

UDSTASK_CLASS(RF32VerifyScalarMeasureIF)


