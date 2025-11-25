// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalScalarMeasureIF.cpp
// Description: RF32 DCV source file
//

#include <math.h>
#include "RF32CalScalarMeasureIF.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

static int gDeltaPathPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaPathPlotLength = 3000;    // 3 diplexers x 5 filters x 128 dsas = 2560 round up to 3000 needed for plot indexing
static double gPlotArrayEmptyVal = 0.0;
static FloatS2D gDeltaPathPlotArray(gDeltaPathPlotWidth, gDeltaPathPlotLength, gPlotArrayEmptyVal);

static int gDeltaDigPlotWidth = 11;       // 0=Xaxis, 1..8=Ports, 9=LoLimit, 10=HiLimits
static int gDeltaDigPlotLength = 35;    // 0 unused, (digOption*2 + ampOption) + 20*converterOption.  Max=(6*2+2=14)+20*1+1=35
static FloatS2D gDeltaDigPlotArray(gDeltaDigPlotWidth, gDeltaDigPlotLength, gPlotArrayEmptyVal);

static int gDigVsDetPlotWidth = 6;       // 0=SrcLevel using path1, 1=digitizerLevel, 2=10*detectorVoltage 3=detectorLevel 4=LoLim 5=HiLim
static int gDigVsDetPlotLength = 200;    // 100 levels
static FloatS2D gDigVsDePlotArray(gDigVsDetPlotWidth, gDigVsDetPlotLength, gPlotArrayEmptyVal);


void RF32CalScalarMeasureIF::InitParams()               // Used to initialize Task data
{
    // Characterization parameters added here.
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    AddCharParameter( "EnableDeltaPath",     "TRUE=Enable Delta IF Path SubTask.", BoolS(true));
    AddCharParameter( "EnableDeltaDig",      "TRUE=Enable Delta IF Digitizer SubTask.", BoolS(true));
    AddCharParameter( "EnableDeltaDet",      "TRUE=Enable Delta IF Detector SubTask.", BoolS(true));
    AddCharParameter( "SelectedModule",      "0 = All Moodules, Num = ModuleNum", IntS(0));
    AddCharParameter( "EnablePlotDeltaPath", "TRUE=Enable Delta IF Path Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDeltaDig",  "TRUE=Enable Delta IF Digitizer Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotDeltaDet",  "TRUE=Enable Delta IF Detector Plotting.", BoolS(false));
    AddCharParameter( "SelectedDiplexer",    "0 = All Diplexers, Diplexer Num 1=7MHz,2=50MHz,3=200MHz,4=Bypass.", IntS(0));
    AddCharParameter( "SelectedFilter",      "0 = All Filters, Filter Num 1=1MHz,2=25MHz,3=50MHz,4=100MHz,5=200MHz.", IntS(0));
    AddCharParameter( "SelectedDSA",         "0 = All DSA settings, DSA Num 1..128 = 0..127.", IntS(0));
    AddCharParameter( "MsrLevel1BelowMax",   "Measurement Input Level 1 Below the Max Path Level in dB", FloatS(3));
    AddCharParameter( "MsrLevel2BelowMax",   "Measurement Input Level 2 Below the Max Path Level in dB", FloatS(15.0));
    AddCharParameter( "OverrideCalMode",     "Override Task IF CalMode 0=No, 1=CalMode, 2=VerifyMode", IntS(0) );

}

void RF32CalScalarMeasureIF::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;


}

void RF32CalScalarMeasureIF::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // task start time
    StartTaskTimeTrace();

    // local variables
    double nomLOOffsetFreq = 1.101e6;
    double dlogValue = 0.0;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Set All RF Hardware to a know default condition
    RF.Initialize();
    TIME.Wait( InitializeDelay );
    ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

    // Get Task Parameters
    GetTaskParameters();

    // Get Characterization Parameters
    GetCharParameters();

    // clear the plot arrays
    if( EnablePlotDeltaPath )
        for( int plotWidthIndex=0; plotWidthIndex<gDeltaPathPlotWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gDeltaPathPlotLength; plotLenIndex++ )
                gDeltaPathPlotArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    if( EnablePlotDeltaDig )
        for( int plotWidthIndex=0; plotWidthIndex<gDeltaDigPlotWidth; plotWidthIndex++ )
            for( int plotLenIndex=0; plotLenIndex<gDeltaDigPlotLength; plotLenIndex++ )
                gDeltaDigPlotArray[plotWidthIndex][plotLenIndex] = gPlotArrayEmptyVal;

    // Set the RF32 drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
    if( TaskIsInCalMode==true )
        RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR );

    // Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );
    // Note: This task is not designed to be performed with parallel measurements, because of driver complexities to implement this.
    //       Many of the variables are setup to handle parallel measurements, but are limited to a single value at a time, right now.

    // Determine the CalList of ports and frequencies from the CalObject with one port per portmodule
    if( TaskTrace ) cout << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST, &MapFFFToOnePortPerModule);" << endl;
    pCalList = pRF32CalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets(one per portmodule) = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "CalScaMsrIF Cal Port List Has No Ports" );

    // Open the AutoCalLoadBoard for use if it is not open
    if( TaskTrace ) cout << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
    {
        if( TaskTrace ) cout << "OpenAutoCalLoadBoard" << endl;
        AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
        if( TaskTrace ) cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "CalScaMsrIF Auto Cal Loadboard Not Open" );

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;

    //////////////////////////////////////
    // Scalar Measure IF Delta Calibration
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
            throw TaskIncompleteException( "CalScaMsrIF numMsrPorts must be 1" );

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
        RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
        //RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
        RF.DefineSetup("Setup", msrPorts, RF_MEASURE);
        RFDIAG.ResolveSetup("Setup");

        if( !RFDIAG.GetSetupResolved() )        //if valid digOption
            throw TaskIncompleteException( "CalScaMsrIF Delta Path Gain Invalid Digitizer" );

        PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
        if( TaskTrace ) cout << "digPins=" << digPins << endl;

        RF_RCV_PATH path = RF_RCV_PATH_4;  // same path as Verify
        if( ExpandedDatalog) cout << "RF Path=" << path << endl;

        RF_PORT_DIPLEXER diplexer=RF_PORT_DIPLEXER_7MHZ;
        RF_PORT_FILTER filter=RF_PORT_FILTER_BP_1MHZ;
        RF_DSA dsaCode=RF_DSA_0_00_dB;
        FloatM1D refPoint1RdgsM1D(numMsrPorts, 0.0);

        // Connect source to measure through the loadboard
        if( TaskTrace ) cout << "RF.ConnectAutoCalLoadBoard( " << msrPorts << ", RF_AUTOCAL_THRU_10DB);" << endl;
        RF.ConnectAutoCalLoadBoard( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB);
        TIME.Wait( ALBConnectDelay );

        pDatalogger->DLogTestMessage( 1, "" ); // add blank line to dataviewer since message from autoloadboard doesn't have a linefeed

        // Set Reference RF frequency
        FloatS freqS = IFReferenceRFDiagnosticFrequency; // 0.995e9; // 1.0e9;
        FloatM1D frequenciesM1D(numMsrPorts) ;
        frequenciesM1D = double(freqS);  // each port is at the same frequency
        if( ExpandedDatalog ) cout << "frequenciesM1D = " << frequenciesM1D << endl;

        // Determine Max Measure Input Level for the Path
        double maxMeasLevel = RFDIAG.GetMeasureMaxLevel(path, freqS);
        if( ExpandedDatalog ) cout << "maxMeasLevel = " << maxMeasLevel << endl;
        double maxSourceLevel = MaxSourceLevel; // 4.0 was 10.0;
        double max10dBThru = 12.0;
        double maxMsrLevelFromSource = maxSourceLevel - max10dBThru;
        if( ExpandedDatalog )	cout << "maxMsrLevelFromSource = " << maxMsrLevelFromSource << endl;

        // Determine Point1 measure levels
        FloatM1D msrPoint1LevelsM1D(numMsrPorts);
        double msrPoint1Level = double( maxMeasLevel - MsrLevel1BelowMax);
        if( msrPoint1Level>(maxMsrLevelFromSource) ) // The source can only go up to 18dBm, 10 is the thru loss in the loadboard
            msrPoint1Level=maxMsrLevelFromSource;
        msrPoint1LevelsM1D = msrPoint1Level;
        if( ExpandedDatalog )	cout << "msrPoint1LevelsM1D = " << msrPoint1LevelsM1D << endl;

        // Determine Point2 measure levels
        FloatM1D msrPoint2LevelsM1D(numMsrPorts);
        double msrPoint2Level = double( maxMeasLevel - MsrLevel2BelowMax);
        if( msrPoint2Level>(maxMsrLevelFromSource) ) // The source can only go up to 18dBm, 10 is the thru loss in the loadboard
            msrPoint2Level=maxMsrLevelFromSource;
        msrPoint2LevelsM1D = msrPoint2Level;
        if( TaskTrace ) cout << "msrPoint2LevelsM1D = " << msrPoint2LevelsM1D << endl;

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D );
        if( ExpandedDatalog ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        // Determine Point1 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint1LevelsM1D = msrPoint1LevelsM1D - lb_s12MagsM1D;
        if( ExpandedDatalog ) cout << "srcPoint1LevelsM1D = " << srcPoint1LevelsM1D << endl;

        // Determine Point2 source Levels compensated for by the loadboard loss, so that the measure level is the same on all measure ports inputs.
        FloatM1D srcPoint2LevelsM1D = msrPoint2LevelsM1D - lb_s12MagsM1D;
        if( TaskTrace ) cout << "srcPoint2LevelsM1D = " << srcPoint2LevelsM1D << endl;

        if( EnableDeltaPath )
        {
            ////////////////////////////
            // CW IF DELTA PATH GAIN CAL
            ////////////////////////////

            pDatalogger->DLogTestTitle( "RF32CalScalarMeasure_IF_DeltaPath" ); // TOO: move to method

            // Set Digitizer sampling parameters
            RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
            RF.Prepare();

            // Set up Point1 levels and frequency - sources
            if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
            RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);
            TIME.Wait( DigitizerDelay );

            // Loop through IF Diplexer settings:     RF_PORT_DIPLEXER_7MHZ, RF_PORT_DIPLEXER_50MHZ,RF_PORT_DIPLEXER_200MHZ,RF_PORT_DIPLEXER_BYPASS,RF_PORT_DIPLEXER_NUM
            bool refReadingDone=false; // the first condition is for the reference reading.  must always do.
            for( diplexer=RF_PORT_DIPLEXER_7MHZ; diplexer<RF_PORT_DIPLEXER_BYPASS; diplexer=RF_PORT_DIPLEXER(diplexer+1) )
            {
                // Skip diplexer if not selected
                bool isSelectedDiplexer = ( SelectedDiplexer==IntS((int)diplexer)+1 );
                if( refReadingDone==true && SelectedDiplexer!=0 && !isSelectedDiplexer )
                {
                    cout << "Skipping Diplexer " << IntS((int)diplexer)+1 << endl;
                    continue;
                }

                // Loop through IF Filter settings:    RF_PORT_FILTER_BP_1MHZ,RF_PORT_FILTER_LP_25MHZ,RF_PORT_FILTER_LP_50MHZ,RF_PORT_FILTER_LP_100MHZ,RF_PORT_FILTER_LP_200MHZ,RF_PORT_FILTER_NUM
                for( filter=RF_PORT_FILTER_BP_1MHZ; filter<=RF_PORT_FILTER_LP_200MHZ; filter=RF_PORT_FILTER(filter+1) )
                {
                    // Skip filter if not selected
                    bool isSelectedFilter = ( SelectedFilter==IntS( (int)filter)+1 );
                    if( refReadingDone==true && SelectedFilter!=0 && !isSelectedFilter )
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
                    RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, nomLOOffsetFreq, filterType, filterFreq, diplexFreq, RF_IF_PATH_THRU);
                    TIME.Wait( FilterDelay );

                    // Loop through DSA settings: RF_DSA_0_00_dB to RF_DSA_31_75_dB
                    FloatS1D IFDSAForDipl1Fltr1(128);  // RF_DSA_31_75_dB is equivalent to 128
                    double IFAtDSA0 = 0.0;
                    for( dsaCode=RF_DSA_0_00_dB; dsaCode<=RF_DSA_31_75_dB; dsaCode=RF_DSA(dsaCode+1) )
                    {
                        // Skip dsaCode setting if not selected
                        bool isSelectedDSACode = ( SelectedDSA==IntS( (int)dsaCode)+1 );
                        if( refReadingDone==true && SelectedDSA!=0 && !isSelectedDSACode )
                        {
                            cout << "Skipping DSACode " << IntS((int)dsaCode)+1 << endl;
                            continue;
                        }

                        // Determine the dsa attenuation for the selected code
                        double dsaAtten = (double)(dsaCode-RF_DSA_0_00_dB) / 4.0;

                        // evaluate applying delta DSA values from Diplexer1/Filter1 factors to the other Diplexer/Filter options
                        bool eval = false;
                        if(  (eval && TaskIsInCalMode)   &&
                             ( !( diplexer==RF_PORT_DIPLEXER_7MHZ  && filter==RF_PORT_FILTER_BP_1MHZ) && !(dsaCode==RF_DSA_0_00_dB)  )
                             )
                        {
                            //-------------- Use Diplexer1/Filter1 to determine calfactors -----------------
                            dlogValue = IFAtDSA0 + ( IFDSAForDipl1Fltr1[(int)dsaCode] - IFDSAForDipl1Fltr1[0] );

                        }
                        else
                        {
                            //-------------- Measure to determine calfactors (Save factors for ampOption==1 && digOption==1 )-----------------


if(RFDumpTrace) RFDIAG.SetDebug( RF_DEBUG_INFO );
                        // DSA will be always set to 0dB
                        GetBrickAndModule( msrPorts[0], brick, module );
                        RFDIAG.SetPortRcvIF( brick, module, diplexer, dsaAtten, filter);
                        TIME.Wait( ( dsaCode==RF_DSA_0_00_dB ) ? SourceDelay : DSADelay );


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
                        UnsignedS converterOption = 0 ;
                        GetDlogComment( condStr, "", diplexer, filter, dsaCode, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0] );
                        ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDeltaPath && isSelectedModule &&isSelectedDiplexer && isSelectedFilter && isSelectedDSACode, msrPorts, condStr  );


                        // Remember reference power reading
                        if( diplexer==RF_PORT_DIPLEXER_7MHZ && dsaCode==RF_DSA_0_00_dB && filter==RF_PORT_FILTER_BP_1MHZ )
                        {
                            refPoint1RdgsM1D = digPoint1RdgsM1D;
                            if( ExpandedDatalog) cout << "Found Reference Condition, reading = " << refPoint1RdgsM1D << endl;
                            refReadingDone = true;
                        }

                        // Calculate cal factor
                        FloatM1D deltaPathGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;

                        // Datalog the cal factor
                        PinM dlogPort = msrPorts[0];
                        IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                        unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, 0, (unsigned int)diplexer, (unsigned int)filter, 0, 0, (unsigned int)dsaCode );
                        FloatS dlogTarget=0.0, dlogLoLim=-100.0, dlogHiLim=+100.0;
                        GetTaskLimits( "CFDeltaPath_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim );
                        dlogTarget -= dsaAtten;
                        dlogLoLim  -= dsaAtten;
                        dlogHiLim  -= dsaAtten;
                        dlogValue = ( using_sim ? (double)dlogTarget : (double)deltaPathGainCalValM1D[SITE_1][0] );
                        StringS dlogComment ="";
                        GetDlogComment( dlogComment, "CalIF DeltaPathCalFactor", diplexer, filter, dsaCode, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0]  );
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

                        // Collect the plot data
                        int xIndex = (int)diplexer*1000 + (int)filter*200 + (int)dsaCode; if( xIndex>gDeltaPathPlotLength )xIndex=0;
                        if( TaskTrace ) cout << "xIndex=" << xIndex << endl;

                        gDeltaPathPlotArray[0][xIndex]                 = double(xIndex);         // x-axis xIndex
                        gDeltaPathPlotArray[moduleNum][xIndex]         = dlogValue;              // y-axis Cal factor
                        gDeltaPathPlotArray[gDeltaPathPlotWidth-2][xIndex] = double(dlogLoLim);  // x-axis LowLimit
                        gDeltaPathPlotArray[gDeltaPathPlotWidth-1][xIndex] = double(dlogHiLim);  // x-axis HiLimit


                        } // if( eval==true  && !(diplexer==RF_PORT_DIPLEXER_7MHZ  && filter==RF_PORT_FILTER_BP_1MHZ) && TaskIsInCalMode==true ) else

                        // Save cal factors
                        if( TaskIsInCalMode==true )
                        {
                            SetDeltaPathGainCalFactors( msrPorts, diplexer, dsaCode, filter, dlogValue );
                            if( diplexer==RF_PORT_DIPLEXER_7MHZ  && filter==RF_PORT_FILTER_BP_1MHZ )
                            {
                                IFDSAForDipl1Fltr1[(int)dsaCode] = dlogValue;
                            }
                            if( dsaCode==RF_DSA_0_00_dB )
                            {
                                IFAtDSA0 = dlogValue;
                            }
                        }

                        // Check for reset until generic datalogger or system throws an exception
                        if( tr_sp->reset_flag != EVs_RUN_MODE ) throw std::exception();

                    } // for dsaCode

                    pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer

                } // for filter

            } // for ( diplexer

        } // if( EnableDeltaPath)


        if( EnableDeltaDig )
        {
            /////////////////////////////////
            // CW IF DIGITIZER DELTA GAIN CAL
            /////////////////////////////////

            pDatalogger->DLogTestTitle( "RF32CalScalarMeasure_IF_DeltaDig" );

             // Set up Point1 levels and frequency - sources
            if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcPoint1LevelsM1D << ", " << frequenciesM1D << ");" << endl;
            RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

            // loop through Digitizer Options
            for( digOption=1; digOption<=6; ++digOption )
            {
                // Setup source and measure
                RF.DefineSetup("Setup", srcPorts, RF_SOURCE_CW);
                RFDIAG.DefineSetup("Setup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                RFDIAG.ResolveSetup("Setup");

                // Skip digOptions that are not valid
                if( !RFDIAG.GetSetupResolved() )
                {
                    if( ExpandedDatalog ) cout << "Digitizer Option " << digOption << " Cal: Not Required" << endl;
                    continue;
                }
                PinML digPins =  RFDIAG.GetDIGPins(msrPorts);
                if( TaskTrace ) cout << "digPins = " << digPins << endl;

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
                    RF.SetDigitizer( msrPorts, sampleRates[converterOption], numSampless[converterOption], aliasFilterFreqs[converterOption], RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
                    RF.Prepare();
                    TIME.Wait( DigitizerDelay );

                    // loop through the Digitizer Amps
                    for( ampOption = 1 ; ampOption <= 2 ; ++ampOption )
                    {
                        // Setup the reference path conditions
                        GetBrickAndModule( msrPorts[0], brick, module );
                        diplexer=RF_PORT_DIPLEXER_7MHZ;
                        filter=RF_PORT_FILTER_BP_1MHZ;
                        dsaCode=RF_DSA_0_00_dB;

                        // Determine the dsa attenuation for the selected code
                        double dsaAtten = (double)(dsaCode-RF_DSA_0_00_dB) / 4.0;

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
                        RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, msrPoint1LevelsM1D[0], freqS, nomLOOffsetFreq, filterType, filterFreq,diplexFreq, (ampOption==(int)(RF_IF_PATH_THRU) ? RF_IF_PATH_THRU : RF_IF_PATH_GAIN)  );
                        // DSA will be always set to 0dB
                        RFDIAG.SetPortRcvIF( brick, module, diplexer, dsaAtten, filter); 
                        TIME.Wait( DigitizerDelay ); // remove later when in driver calls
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
                        GetDlogComment( condStr, "", diplexer, filter, dsaCode, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0] );
                        ReadTimeAndFreqDomainAndPlot( ExpandedDatalog &&  EnablePlotDeltaDig && isSelectedModule && digOption==1, msrPorts, condStr  );

                        // Remember reference power reading
                        if( digOption==1 && ampOption==1 && converterOption==0 )
                            refPoint1RdgsM1D = digPoint1RdgsM1D;
                        if( TaskTrace ) cout << "refPoint1RdgsM1D = " << refPoint1RdgsM1D << endl;

                        // Calculate cal factor
                        FloatM1D deltaDigGainCalValM1D = digPoint1RdgsM1D - refPoint1RdgsM1D;
                        if( TaskTrace ) cout << "deltaDigGainCalValM1D = " << deltaDigGainCalValM1D << endl;

                        // Datalog the cal factor
                        PinM dlogPort = msrPorts[0];
                        IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
                        unsigned int dlogTestID = GetDlogTestID( 0, 0, 0, 0, (unsigned int)diplexer, (unsigned int)filter, 0, 0, (unsigned int)dsaCode );
                        FloatS dlogTarget=0.0, dlogLoLim=-100.0, dlogHiLim=+100.0;
                        GetTaskLimits( "CFDeltaDig_dB", dlogTarget, dlogLoLim, dlogHiLim, dlogTarget, dlogLoLim, dlogHiLim );
                        dlogValue =  (double)deltaDigGainCalValM1D[SITE_1][0];
                        StringS dlogComment =""; 
                        GetDlogComment( dlogComment, "CalIF DeltaDigCalFactor", diplexer, filter, dsaCode, converterOption, ampOption, digOption, msrPoint1LevelsM1D[SITE_1][0]  );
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

                        // Collect the plot data
                        int xIndex = 2*(int)(digOption-1) + (int)(ampOption-1) + (int)(20*converterOption); if( xIndex>gDeltaDigPlotLength || xIndex<0 ) xIndex=0;
                        if( GetBrickAndModule( msrPorts, brick, module) )
                        {
                            gDeltaDigPlotArray[0][xIndex]                     = double(xIndex);     // x-axis xIndex
                            gDeltaDigPlotArray[moduleNum][xIndex]             = dlogValue;          // y-axis Cal factor
                            gDeltaDigPlotArray[gDeltaPathPlotWidth-2][xIndex] = double(dlogLoLim);  // y-axis LowLimit
                            gDeltaDigPlotArray[gDeltaPathPlotWidth-1][xIndex] = double(dlogHiLim);  // y-axis HiLimit    
                        }
                        // Save cal factors
                        if( TaskIsInCalMode==true )
                            SetDeltaDigGainCalFactor( msrPorts, digPins, ampOption, sampleRates[converterOption], dlogValue ); 
                    } // for ampOption

                } // for convertOptions  
                                
            } // for digOption

            // Save a block of calfactors
            if( TaskIsInCalMode==true )
                pRF32CalObj->Save( false );

        } //  if( EnableDeltaDig)

        if( EnableDeltaDet )
        {
            /////////////////////////////////
            // CW IF DETECTOR DELTA GAIN CAL
            /////////////////////////////////

            pDatalogger->DLogTestTitle( "RF32CalScalarMeasure_IF_DeltaDet" );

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
            IntS diplexerFilter = 0;
            FloatM nomLOOffsetFreqM = nomLOOffsetFreq;
            double digSettleDelay = DigitizerDelay;
            double detSettleDelay = FilterDelay;
            dsaCode=RF_DSA_0_00_dB;
            double dsaAtten = (double)(dsaCode - RF_DSA_0_00_dB) / 4.0;
            int detAvgNum = 256;
            SetSourceAndReadDigitizerAndDetector( srcPorts, srcPoint1LevelsM1D+LevelAdjustM1D, frequenciesM1D, DetectorDelay, msrPorts, msrPoint1LevelsM1D+LevelAdjustM1D,  path, digitizerPoint1Reading, detectorPoint1Voltage, nomLOOffsetFreqM, diplexerFilter, detAvgNum, dsaAtten, digSettleDelay, detSettleDelay );

            //----------------------------------------------
            // Measure Point2 with Digitizer and Detector
            //----------------------------------------------

            FloatS digitizerPoint2Reading = 0.0;
            FloatS detectorPoint2Voltage = 0.0;
            SetSourceAndReadDigitizerAndDetector( srcPorts, srcPoint2LevelsM1D+LevelAdjustM1D, frequenciesM1D, DetectorDelay, msrPorts, msrPoint2LevelsM1D+LevelAdjustM1D,  path, digitizerPoint2Reading, detectorPoint2Voltage, nomLOOffsetFreqM, diplexerFilter, detAvgNum, dsaAtten, digSettleDelay, detSettleDelay  );

            //----------------------------------------------
            // Calculate cal factors
            //----------------------------------------------
            // Nominal: DetRdg(dBm) = (Vdet - 0.6V) / (-0.025V/dBm)
            // IFDetectorGainCoefficient(dB)  = m (dBm/dBm)  =  (DigRdg2 - DigRdg1) / ( DetRdg2 - DetRdg1 )
            // IFDetectorOffsetCoefficent(dB) = b (dB)  =  DigRdg1 - m * DetRdg1
            // DigRdg = m * DetRdg + b

            FloatS detectorPoint1Reading = (detectorPoint1Voltage - 0.6)/(-0.025);
            FloatS detectorPoint2Reading = (detectorPoint2Voltage - 0.6)/(-0.025);
            FloatS IFDetectorGain   = (digitizerPoint2Reading-digitizerPoint1Reading)/(detectorPoint2Reading-detectorPoint1Reading);
            FloatS IFDetectorOffset = digitizerPoint1Reading - IFDetectorGain * detectorPoint1Reading;

            if( TaskTrace ) cout << "detectorPoint1Reading=" << detectorPoint1Reading << endl;
            if( TaskTrace ) cout << "detectorPoint2Reading=" << detectorPoint2Reading << endl;
            if( TaskTrace ) cout << "IFDetectorGain="       << IFDetectorGain << endl;
            if( TaskTrace ) cout << "IFDetectorOffset="     << IFDetectorOffset << endl;

            //----------------------------------------------
            // Datalog cal factors
            //----------------------------------------------
            PinM dlogPort = msrPorts[0];
            IntS dlogPortNum = GetChanFromPinM( dlogPort ); if( dlogPortNum<1 || dlogPortNum>32 ) dlogPortNum = 0;
            unsigned int dlogTestID = 100+(unsigned int)dlogPortNum;
            FloatS dlogGainTarget=0.0, dlogLoLim=-100.0, dlogHiLim=+100.0;
            GetTaskLimits( "CFDeltaDetGain_Ratio", dlogGainTarget, dlogLoLim, dlogHiLim, dlogGainTarget, dlogLoLim, dlogHiLim );
            double dlogGainValue =  (double)IFDetectorGain;
            StringS dlogComment = "CalIFDeltaDetGainCalFactor " + dlogPortNum.GetText();
            TaskPass &= pDatalogger-> DLog(  dlogTestID,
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

            dlogTestID = 200+dlogPortNum;
            FloatS dlogOffsetTarget=0.0;  dlogLoLim=-100.0, dlogHiLim=+100.0;
            GetTaskLimits( "CFDeltaDetOffset_dB", dlogOffsetTarget, dlogLoLim, dlogHiLim, dlogOffsetTarget, dlogLoLim, dlogHiLim );
            double dlogOffsetValue = IFDetectorOffset;
            dlogComment = "CalIFDeltaDetOffsetCalFactor " + dlogPortNum.GetText();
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
                double msrPoint1Level = double( maxMeasLevel - MsrLevel1BelowMax);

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
                pDatalogger->DLogTestMessage( 0, dlogMessage );
            }

            //----------------------------------------------
            // Save cal factor
            //----------------------------------------------
            if( TaskIsInCalMode==true )
                SetDeltaDetGainOffsetCalFactors( msrPorts, dlogGainValue, dlogOffsetValue );

            if( EnablePlotDeltaDet )
                PlotDetecterVsDigitizer( path, srcPorts, msrPorts);

        } // if( EnableDeltaDet)

        ResetMuxesAndPorts(); //TODO: remove when not needed or replace with new driver API call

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

    if( TimeTrace ) cout << "Wait: Plotting" << endl;
    double timeStart=TIME.GetTimer();

    // Plot Delta Path Gain
    PlotFloatS2DArray( gDeltaPathPlotArray, gDeltaPathPlotWidth, gDeltaPathPlotLength, gPlotArrayEmptyVal,
                       StringS("CalIFDeltaPathGain"),                                          // plotFileName,
                       GetExternalName() + StringS("Cal: IFDeltaPathGain "),                   // plotTitle,
                       StringS("IF Paths: 3Diplexers/5Filters/128DSAs ( X = diplexerx1000 + filterx200 + dsa : zero based )"), // XLabel,
                       StringS("Cal Factor(dB)"),                                             // YLabel,
                       SystemIdentificationString,                                             // Series Description
                       StringS("Mod_"),                                                        // SeriesPrefix,
                       true, 0, UTL_VOID, EnablePlotDeltaPath );                               // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    // Plot Delta Digitizer Gain
    PlotFloatS2DArray( gDeltaDigPlotArray, gDeltaDigPlotWidth, gDeltaDigPlotLength, gPlotArrayEmptyVal,
                       StringS("CalIFDeltaDigOptGain"),                              // plotFileName,
                       GetExternalName() + StringS("Cal: IFDeltaDigOptGain "),       // plotTitle,
                       StringS("IF Digitizers: 2Converters/6Digs/2Amps (X = convx20 + digx2 + amp : zero based) "), // XLabel,
                       StringS("Cal Factor(dBm)"),                                  // YLabel,
                       SystemIdentificationString,                                   // Series Description
                       StringS("Mod_"),                                              // SeriesPrefix,
                       true, 0, UTL_VOID, EnablePlotDeltaDig );                       // ShowGrid, LinesPointsStyle, SuffixArray, EnablePlot

    double timeFinish=TIME.GetTimer();
    if( TimeTrace ) cout << "Done: Plotting " << timeFinish-timeStart << "seconds" << endl << endl;


    // Plot Delta Detector Gain & Offset
    // Not needed

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);

    // mark task end time
    EndTaskTimeTrace();

}


void RF32CalScalarMeasureIF::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout <<  "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // Return the CalMode back to what it was upon entering this cal. (Serial or Parallel)
    if( TaskTrace ) cout <<  "pRF32CalObj->LoadEngineeringCalMode(" << PreviousCalMode << ")" << endl;
    pRF32CalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RF32CalScalarMeasureIF::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}


void RF32CalScalarMeasureIF::GetCharParameters()
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetCharParameters()" << endl;

    if( !GetCharParameter ("EnableDeltaPath", EnableDeltaPath) )
        cout<<"Internal Error: Characaterization Parameter EnableDeltaPath not found, defaulting to " << EnableDeltaPath << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTAPATH_ENABLE"; EnableDeltaPath = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDeltaPath!=true) cout << "EnableDeltaPath = " << EnableDeltaPath <<  endl;

    if( !GetCharParameter ("EnableDeltaDig", EnableDeltaDig) )
        cout<<"Internal Error: Characaterization Parameter EnableDeltaDig not found, defaulting to " << EnableDeltaDig << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTADIG_ENABLE"; EnableDeltaDig = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDeltaDig!=true) cout << "EnableDeltaDig = " << EnableDeltaDig <<  endl;

    if( !GetCharParameter ("EnableDeltaDet", EnableDeltaDet) )
        cout<<"Internal Error: Characaterization Parameter EnableDeltaDet not found, defaulting to " << EnableDeltaDet << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTADET_ENABLE"; EnableDeltaDet = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnableDeltaDet!=true) cout << "EnableDeltaDet = " << EnableDeltaDet <<  endl;

    if( !GetCharParameter ("SelectedModule", SelectedModule) )
        cout<<"Internal Error: Characaterization Parameter SelectedModule not found, defaulting to " << SelectedModule << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_MODULE"; SelectedModule = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedModule<0 || SelectedModule>8 ) SelectedModule = 0;
    if( TaskTrace || SelectedModule!=0) cout << "SelectedModule = " << SelectedModule <<  endl;

    if( !GetCharParameter ("EnablePlotDeltaPath", EnablePlotDeltaPath) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDeltaPath not found, defaulting to " << EnablePlotDeltaPath << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTAPATH_ENABLE_PLOT"; EnablePlotDeltaPath = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDeltaPath!=false) cout << "EnablePlotDeltaPath = " << EnablePlotDeltaPath <<  endl;

    if( !GetCharParameter ("EnablePlotDeltaDig", EnablePlotDeltaDig) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDeltaDig not found, defaulting to " << EnablePlotDeltaDig << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTADIG_ENABLE_PLOT"; EnablePlotDeltaDig = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDeltaDig!=false) cout << "EnablePlotDeltaDig = " << EnablePlotDeltaDig <<  endl;

    if( !GetCharParameter ("EnablePlotDeltaDet", EnablePlotDeltaDet) )
        cout<<"Internal Error: Characaterization Parameter EnablePlotDeltaDet not found, defaulting to " << EnablePlotDeltaDet << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_DELTADET_ENABLE_PLOT"; EnablePlotDeltaDet = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotDeltaDet!=false) cout << "EnablePlotDeltaDet = " << EnablePlotDeltaDet <<  endl;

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

    if( !GetCharParameter ("SelectedDSA", SelectedDSA) )
        cout<<"Internal Error: Characaterization Parameter SelectedDSA not found, defaulting to " << SelectedDSA << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_SELECTED_DSA"; SelectedDSA = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedDSA<0 || SelectedDSA>128 ) SelectedDSA = 0;
    if( TaskTrace || SelectedDSA!=0) cout << "SelectedDSA = " << SelectedDSA <<  endl;

    if( !GetCharParameter ("MsrLevel1BelowMax", MsrLevel1BelowMax) )
        cout<<"Internal Error: Characaterization Parameter MsrLevel1BelowMax not found, defaulting to " << MsrLevel1BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_MSRLEVEL1_BELOW_MAX"; MsrLevel1BelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || MsrLevel1BelowMax!=6.0) cout << "MsrLevel1BelowMax = " << MsrLevel1BelowMax <<  endl;

    if( !GetCharParameter ("MsrLevel2BelowMax", MsrLevel2BelowMax) )
        cout<<"Internal Error: Characaterization Parameter MsrLevel2BelowMax not found, defaulting to " << MsrLevel2BelowMax << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_MSRLEVEL2_BELOW_MAX"; MsrLevel2BelowMax = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || MsrLevel2BelowMax!=15.0) cout << "MsrLevel2BelowMax = " << MsrLevel2BelowMax <<  endl;

    if( !GetCharParameter ("OverrideCalMode", OverrideCalMode) )
        cout<<"Internal Error: Characaterization Parameter OverrideCalMode not found, defaulting to " << OverrideCalMode << endl;
    if( UseOpToolOpVars ) { OpVarName = "SCA_MEAS_IF_CALMODE"; OverrideCalMode = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( OverrideCalMode<0 || OverrideCalMode>2 ) OverrideCalMode = 0;
    if( TaskTrace || OverrideCalMode!=0) cout << "OverrideCalMode = " << OverrideCalMode <<  endl;
    // Override TaskIsInCalMode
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


void RF32CalScalarMeasureIF::GetTaskParameters()    // Encapsulates getting all of the Task Parameters used in this task
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::GetTaskParameters()" << endl;

    TaskIsInCalMode = false;    // false=verify mode
    if( !GetTaskParameter( "TaskIsInCalMode", TaskIsInCalMode, TaskIsInCalMode) )
        cout << "Shouldn't get here: Characterization parameter TaskIsInCalMode missing from XML file." << endl;
    if( TaskTrace ) cout << "TaskIsInCalMode = " << TaskIsInCalMode << endl;

}

void RF32CalScalarMeasureIF::ScalarMeasureIFDeltaPathGain()
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::ScalarMeasureIFDeltaPathGain()" << endl;

}

void RF32CalScalarMeasureIF::ScalarMeasureIFDeltaDigitizerGain()
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::ScalarMeasureIFDeltaDigitizerGain()" << endl;

}

void RF32CalScalarMeasureIF::SetDeltaPathGainCalFactors( const PinML& msrPort, const RFPortDiplexerS& diplexer, const RFDSAS& dsaCode, const RFPortFilterS& filter, const FloatS& gainCalValue)
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::SetDeltaPathGainCalFactors()" << endl;

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    if( GetBrickAndModule( msrPort, brick, module  ) )
    {
        if( TaskTrace ) cout << "pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsaCode, filter, gainCalValue); " << endl;
        pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsaCode, filter, gainCalValue);
    }
}


void RF32CalScalarMeasureIF::SetDeltaDigGainCalFactor( const PinML& msrPort, const PinML digPin, const int ampOption, const double sampleFreq, const FloatS& gainCalValue )
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::SetDeltaDigGainCalFactor()" << endl;

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    RFIFAmpSelectionS ampSelection;
    if( ampOption==1 )
        ampSelection = OPAMP_SELECTION;
    else
        ampSelection = GAIN_BLOCK_SELECTION;
    FloatS sampleFreqS = sampleFreq;
    if( GetBrickAndModule( msrPort, brick, module  ) )
    {
        if( TaskTrace ) cout << "pRF32CalObj->Set( " << RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN << ", " << module << ", " << brick <<", " << ampSelection << ", " << digPin << ", " << sampleFreqS << ", " << gainCalValue << ");" << endl;
        //void Set(const RFFactorTypeS FactorType,  const RFModuleS PortModule, const RFBrickS BrickNum, const RFIFAmpSelectionS Amp, const PinML DigitizerPin, const FloatS CalValue, const BoolS calFactorPassed = UTL_VOID);
        pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, module, brick, ampSelection, digPin, sampleFreqS, gainCalValue);
    }
    if( DCVTrace ) cout << "Exiting -> " << GetInternalName() << "::SetDeltaDigGainCalFactor()" << endl;

}


void RF32CalScalarMeasureIF::SetDeltaDetGainOffsetCalFactors( const PinML& msrPort, const FloatS& gainCalValue, const FloatS& offsetCalValue )
{
    if( DCVTrace ) cout << "Executing -> " << GetInternalName() << "::SetDeltaDetGainOffsetCalFactors()" << endl;

    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    if( GetBrickAndModule( msrPort, brick, module  ) )
    {
        if( TaskTrace ) cout << "pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET, module, brick, gainCalValue, offsetCalValue);" << endl;
        pRF32CalObj->Set( RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET, module, brick, gainCalValue, offsetCalValue);
    }
}



void RF32CalScalarMeasureIF::GetDlogComment(    UTL::StringS &dlogComment,          // returned Description
                                                const UTL::StringS &description,    // Describe the test
                                                const RFPortDiplexerS& diplexer,
                                                const RFPortFilterS& filter,
                                                const RFDSAS& dsaCode,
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
                    + StringS(" dsa")  + (UnsignedS(dsaCode)+1).GetText()
                    + StringS(" adc")  + (UnsignedS(converterOption)+1).GetText()
                    + StringS(" amp")  + UnsignedS(ampOption).GetText()
                    + StringS(" dig")  + UnsignedS(digOption).GetText()
                    + StringS(" ") + msrlevel.GetText() + StringS("dBm");
} // GetDlogComment()

void RF32CalScalarMeasureIF::PlotDetecterVsDigitizer( RF_RCV_PATH& path, PinML& srcPorts, PinML& msrPorts)
{
    RF_BRICK brick = RF_BRICK_NONE;
    RF_MODULE module = RF_MODULE_NONE;
    PinM msrMod = msrPorts[0];
    IntS moduleNum=IntS(GetChanFromPinM(msrMod));
    cout << "Collecting Digitize and Detector data for Module" << moduleNum << endl;

    // Setup source and measure
    UnsignedS digOption = 1;
    UnsignedS ampOption = 1;
    RF.DefineSetup("PlotSetup", srcPorts, RF_SOURCE_CW);
    RFDIAG.DefineSetup("PlotSetup", msrPorts, RF_MEASURE, RF_DEFAULT_MODE, digOption);
    RFDIAG.ResolveSetup("PlotSetup");
    if( !RFDIAG.GetSetupResolved() )        //if valid digOption
        throw TaskIncompleteException( "CalScaMsrIF Delta Path Gain Invalid Digitizer" );

    UnsignedS numMsrPorts =  msrPorts.GetNumPins();
    FloatS freqS = IFReferenceRFDiagnosticFrequency; // 1.0e9; // 3.0e9;
    FloatM1D frequenciesM1D(numMsrPorts) ;
    frequenciesM1D = double(freqS);  // each port is at the same frequency

    FloatS1D detArr(gDigVsDetPlotLength);
    FloatS1D digArr(gDigVsDetPlotLength);
    FloatS1D srcArr(gDigVsDetPlotLength);
    double startSrcLevel = -120.0;
    double endSrcLevel = -0.0;
    double incSrcLevel = (endSrcLevel - startSrcLevel) / gDigVsDetPlotLength;

    RF.SetDigitizer( msrPorts, 4.096e6, 4096, 50e6, RF_HIGH_PRECISION, 16, RF_AVERAGE_UTP, 1, false);
    RF.Prepare();
    TIME.Wait(DigitizerDelay );

    // clear the plot arrays
    for( int i=0; i<gDigVsDetPlotLength; i++ )
    {
        gDigVsDePlotArray[0][i] = gPlotArrayEmptyVal ;
        gDigVsDePlotArray[1][i] = gPlotArrayEmptyVal;
        gDigVsDePlotArray[2][i] = gPlotArrayEmptyVal;
        gDigVsDePlotArray[3][i] = gPlotArrayEmptyVal;
    }

    // 0=SrcLevel using path1, 1=digitizerLevel, 2=detectorLevel
    for( int i=0; i<gDigVsDetPlotLength; i++ )
    {
        double srcLevel = startSrcLevel + i*incSrcLevel;

        FloatM1D srcPoint1LevelsM1D( numMsrPorts, srcLevel);
        if( TaskTrace ) cout << "RF.SetSource(" << srcPorts << ", " << srcLevel << ", " << frequenciesM1D << ");" << endl;
        RF.SetSource(srcPorts, srcPoint1LevelsM1D, frequenciesM1D);

        FloatM loOffsetFreq = 1.101e6;
        RFDIAG.SetMeasureUser(msrPorts, path, RF_SCALAR, srcPoint1LevelsM1D[0], freqS, loOffsetFreq, RF_FILTER_BAND_PASS, 1.0e6, 7.0e6, RF_IF_PATH_THRU);
        // DSA will be always set to 0dB
        TIME.Wait( DigitizerDelay );

        // Trigger Point1 digitizer for each path
        RF.StartMeasure(msrPorts);

        // Read Point1 IF digitizers
        FloatM1D digPoint1RdgsM1D(numMsrPorts, 0.0);
        FloatM1D simsM1D(numMsrPorts);
        simsM1D = digPoint1RdgsM1D;
        RF.ReadPower( msrPorts, digPoint1RdgsM1D, simsM1D);
        if( TaskTrace ) cout << "digPoint1RdgsM1D = " << digPoint1RdgsM1D << endl;

        // Read Point1 IF detectors
        FloatS detectorPoint1Voltage;
        GetBrickAndModule( msrPorts, brick, module  );
        if( TaskTrace ) cout << "RFDIAG.ReadPortMonitor( "<< brick << ", " << module << ", RF_PORT_DETECTOR_5); " <<  endl;
        detectorPoint1Voltage = RFDIAG.ReadPortMonitor( brick, module, RF_PORT_DETECTOR_5, 0.100 ); // const FloatS& DetectorWait = 50e-3);
        if( TaskTrace ) cout << "detectorPoint1Voltage = " << detectorPoint1Voltage << endl;
        FloatS detectorPoint1Reading = (detectorPoint1Voltage - 0.6)/(-0.025);
        if( TaskTrace ) cout << "detectorPoint1Reading = " << detectorPoint1Reading << endl;

        // Get autocal loadboard thru magnitude factors
        FloatM1D lb_s12MagsM1D = GetAutoCalLbS12Mag( srcPorts, msrPorts, RF_AUTOCAL_THRU_10DB, frequenciesM1D );
        if( TaskTrace ) cout << "lb_s12MagsM1D = " << lb_s12MagsM1D << endl;

        gDigVsDePlotArray[0][i] = srcLevel + lb_s12MagsM1D[SITE_1][0] ;
        gDigVsDePlotArray[1][i] = digPoint1RdgsM1D[SITE_1][0];
        gDigVsDePlotArray[2][i] = 10.0*detectorPoint1Voltage;
        gDigVsDePlotArray[3][i] = detectorPoint1Reading;


    }
    PlotFloatS2DArray( gDigVsDePlotArray, gDigVsDetPlotWidth, gDigVsDetPlotLength, gPlotArrayEmptyVal,
                       StringS("CalDigVsDetPlot"),                                   // plotFileName,
                       GetExternalName() + StringS(" Module") + moduleNum.GetText() + StringS(": Digitizer Vs Detector, (X=SrcdBm, 1=DigdBm, 2=10*DetV, 3=DetdBm) Module" ) ,    // plotTitle,
                       StringS("Measure Input Level( Source + AutoLB Atten) applied to Port using Path") + ((IntS)path).GetText() ,                                                      // XLabel,
                       StringS("Digitizer and Detector Measure Levels"),             // YLabel,
                       SystemIdentificationString,                                   // Series Description
                       StringS(""),                                                  // SeriesPrefix,
                       true, 0 );                                                    // ShowGrid, LinesPointsStyle

} // PlotDetecterVsDigitizer



// RFDIAG.SetDebug( RF_DEBUG_INFO );
// RFDIAG.Dump(1);
// RFDIAG.Dump(2);
// RFDIAG.SetDebug( RF_DEBUG_OFF );



UDSTASK_CLASS(RF32CalScalarMeasureIF)


