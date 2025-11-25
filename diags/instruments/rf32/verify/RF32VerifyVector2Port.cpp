// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32VerifyVector2Port.cpp
// Description: RF32 DCV source file
// 
#include <RunTimeData.hxx>

#include "RF32VerifyVector2Port.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"

using namespace DCV;
using namespace std;

void RF32VerifyVector2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter( "SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter( "SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "EnablePlotOppositeOrientation", "TRUE=Plot Opposite Port Pair Orientation Only When All Ports Selected, FALSE=Plot Forward Orientation Only.", BoolS(false));
    AddCharParameter( "EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter( "EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
} 

void RF32VerifyVector2Port::TaskSetup()                // Hardware setup
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay);
    if(!using_sim) TIME.EnableSystemDelays();
}

void RF32VerifyVector2Port::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32VerifyVector2Port" );

    // Get Characterization Parameters
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32 Two-Port Vector Verify
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    if(!using_sim) TIME.Wait( InitializeDelay );

    PinM    msrPin;
    PinM    msrPairedPin;

    double t,t_total = 0.0;   
    timeval t0, t1;
    gettimeofday(&t0,NULL);

    // determine the CalList of ports and frequencies from the CalObject
    if( TaskTrace ) cout << "GetPortList" << endl;
    if( getenv("RF32_DCV_VEC_DISABLE_FFF_FILTER") )
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP); 
        cout << "\tFocus Frequency File filter is disabled.\n\tFrequencies below 300MHz and above 6GHz will not be filtered out.\n" << endl;
    }
    else
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow300MHzAbove6GHz); 
    }
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "Cal Port List Has No Ports" );

    IntS numPorts = numPinSets;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    FloatM digSampleRate = 3.5232e6; //3.2e6; //3.2MHz;
    FloatS sampleFreq = digSampleRate[SITE_1];
    FloatS IFfreq = 1.101e6;
    UnsignedM CaptureSize = 16;
    UnsignedS complexData = 2;
    UnsignedS capturesPerFreq = 2;
    UnsignedS numUtps = SelectedNumUTPs;
    FloatS captureTime = ((double)(CaptureSize[SITE_1]*numUtps)/sampleFreq);
    FloatS utpTime = ((double)(CaptureSize[SITE_1])/sampleFreq);
    if( TaskTrace ) cout << "captureTime = " << captureTime << endl;
    if( TaskTrace ) cout << "utpTime = " << utpTime << endl;

    int digM = (int)(CaptureSize[SITE_1]*IFfreq/digSampleRate[SITE_1]); 
    int digN    = CaptureSize[SITE_1]*complexData;
    if( TaskTrace ) cout << "digM(num cycles/UTP) = " << digM << endl;
    if( TaskTrace ) cout << "digN(num samples/UTP) = " << digN << endl;

    FloatS srcLevel;
    FloatS IF_atten = 0.0;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS StructureVariablesAreInitialized = false;     // Set to true if class member structured variables are initialized
    BoolS1D LBCalFactorsAreReadForPin(numPorts, false); // Set to true if AutoCalLoadBoard Cal Factors of the 3 standards have been read for pin

    TestedPortPairSet.clear();
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
       calListIter != pCalList->end();
       calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;
        msrPin = msrPorts[0]; // TODO: currently calStruct.Ports only returns a single port, may need to loop on ports later.
        msrPairedPin = msrPairedPorts[0]; // TODO: currently calStruct.PairedPort only returns a single port, may need to loop on ports later.

        UnsignedS numberOfPorts = msrPorts.GetNumPins();
        if( TaskTrace ) cout << "--------------------------- VrfVector2  msrPorts " << msrPorts << ", msrPairedPorts " << msrPairedPorts << ", numberOfPorts " << numberOfPorts << ", freqList " << freqList << " ----------------------- " << endl;

        if (SelectedPort != 0  && msrPin != GetGabPin(SelectedPort) ) continue; 

        PinML mpins = msrPin.GetText()+"+"+msrPairedPin.GetText();  // pins for measuring with digitizer

        // Define Setups for msrPin 
        if( TaskTrace ) cout << "\n--------------------------- VrfVector2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;

        if ( getenv("RF32_DCV_VEC_DEBUG_FFFMAPS") )	continue;

        // Check validity of measure pin
        if( !mpins.ValidGroup() )
            throw TaskIncompleteException( mpins.GetName()+" are not valid" );

        Set_Brick_PortModule_PortPath_Variables(mpins);

        msrFreqs = freqList[SITE_1];
        numFreqs = msrFreqs.GetSize(); 
        ResizeAndInitializeStructuredVarables(numPorts, numFreqs, complexData, capturesPerFreq);
        ReadAutoCalLoadBoardCalFactors( mpins);

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // For each Digitizer Option
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        IsDigOptionSelected.Resize(MAX_NUM_DIG_OPTIONS, false, SV_CONTENT_LOSE);  // Set to true if it is an option and it is selected
        for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; ++digitizerOption )
        {
            if( TaskTrace ) cout << "NumberofDigitizers = " << RFDIAG.GetNumDIGs() << endl;
            if( TaskTrace ) cout << "digitizerOption = " << digitizerOption << endl;

            // Define Setups for source pins
            if( TaskTrace ) cout << "---------------------------Define Setup " << mpins << "----------------------- " << endl;

            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
            RF.DefineSetup("VectorSetup", msrPin, RF_SOURCE_CW, RF_GEN_SHARED);
            RFDIAG.DefineSetup("VectorSetup", msrPin, RF_MEASURE, RF_DIG_SAME_BOARD, digitizerOption);
            RF.DefineSetup("VectorSetup", msrPairedPin, RF_SOURCE_CW, RF_GEN_SHARED);
            RF.DefineSetup("VectorSetup", msrPairedPin, RF_MEASURE, RF_DIG_SAME_BOARD);
            RF.ResolveSetup("VectorSetup");
            if( RFDIAG.GetSetupResolved() == false ) continue;
            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

            IsDigOptionSelected[digitizerOption-1] = true;

            RF.ConnectAutoCalLoadBoard (msrPin, msrPairedPin, RF_AUTOCAL_THRU_10DB);
            if( TaskTrace ) cout << "Connected port "+msrPin.GetText()+" and port "+msrPairedPin.GetText()+" to autocalibration fixture through 10dB standard" << endl << endl;
            if(!using_sim) TIME.Wait( ALBConnectDelay );


            UnsignedS numLoops = capturesPerFreq*numFreqs; 
            if( TaskTrace ) cout << "numFreqs = " << numFreqs << endl;
            if( TaskTrace ) cout << "numLoops = " << numLoops << endl;


            RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin); // TODO: 
            if( TaskTrace ) cout << "GeneratorID = " << GeneratorID << endl;
            if( TaskTrace ) cout << "Generator " << UnsignedS(GeneratorID[SITE_1][0]) << endl;

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Measure Range
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
            for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; msrRange++ )
            {
                // allow for selecting an individual msrRange (skip non-selected msrRange)
                if( SelectedMsrRange!=0  && SelectedMsrRange != msrRange ) continue;

                // Receive path variable
                RFRcvPathS rfMeasurePath = RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1));

                IsMsrRangeSelected[msrRange-1] = true;

                TerminateOutputsOfAllMuxes();

                // Time Tracing
                TIME.StartTimer();
                double tStart=TIME.GetTimer();

                //if( TaskTrace ) cout << "SetMeasure2PortVector("<< msrPin << ", " << msrPairedPin << ", "<< 6.0 -16.0*(msrRange-1) << ", " << msrFreqs << ", 0.0, 512) " << endl;
                if( TaskTrace ) cout << "SetMeasure2PortVector("<< msrPin << ", " << msrPairedPin << ", "<< 6.0 -16.0*(msrRange-1) << ", DUTGain = -10.0, " << msrFreqs << ", 0.0, 512) " << endl;
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                //RF.SetMeasure2PortVector(msrPin, msrPairedPin, + 6.0 -16.0*(msrRange-1), msrFreqs, 0.0, numUtps, 1e-3);
                RF.SetMeasure2PortVector(msrPin, msrPairedPin, + 6.0 -16.0*(msrRange-1), -10.0, msrFreqs, 0.0, numUtps, 1e-3);
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
                if( TaskTrace ) cout << "RF.Prepare();"  << endl;
                RF.Prepare();
                if( TaskTrace ) cout << "RF.StartMeasure("<< msrPin << ");"  << endl;
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                if(!using_sim) TIME.Wait( SourceDelay );

                double tVerify1=TIME.GetTimer();

                // Datalog the Task Time
                if( TimeTrace ) pDatalogger->DLogTestMessage( 1, "RF.SetMeasure2PortVector RF.Prepare Time = %f  for numFreqs = %u\n", tVerify1-tStart, (unsigned int) numFreqs );

                RF.StartMeasure(msrPin);
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
                if( TaskTrace ) RFDIAG.Dump( BrickNum);
                if( TaskTrace )
                {
                  FloatM1D data;
                  RF.ReadTimeDomain(msrPin, RF_DATA_RAW, data, UTL_VOID);
                    for(int i = 0; i<data[SITE_1].GetSize() ; i++)
                        cout << "data[SITE_1]["<<i<<"] " << data[SITE_1][i] << endl;
                }

                FloatM2D sData;
                FloatM2D simDataM2D(1 ,numFreqs * 2 * 8, 0.1);
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                RF.Read2PortVector( msrPin, msrPairedPin, RF_VECTOR_CARTESIAN, sData, simDataM2D);
                if( TaskTrace ) cout << "RF.Read2PortVector("<< msrPin << ", " << msrPairedPin << ", RF_VECTOR_CARTESIAN, " << sData << ", " <<  simDataM2D <<" );"  << endl;
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                double tVerify2=TIME.GetTimer();

                // Datalog the Task Time
                if( TimeTrace ) pDatalogger->DLogTestMessage( 1, "RF.StartMeasure RF.Read2PortVector Time = %f  for numFreqs = %u\n", tVerify2-tVerify1, (unsigned int) numFreqs );

                // extract actual S-parameters and store into arrays
                for (short frequency_index = 0 ; frequency_index < numFreqs ; frequency_index++)
                {
                  unsigned short sfreq_index = frequency_index * 2;
                  unsigned short index = frequency_index * 8;
                  S11act[sfreq_index]   = sData[SITE_1][PinIndex][index];
                  S11act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 1];
                  S21act[sfreq_index]     = sData[SITE_1][PinIndex][index + 2];
                  S21act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 3];
                  S12act[sfreq_index]     = sData[SITE_1][PinIndex][index + 4];
                  S12act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 5];
                  S22act[sfreq_index]     = sData[SITE_1][PinIndex][index + 6];
                  S22act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 7];
                }

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Convert error terms from cartesian to polar form for datalogging and ploting
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                ConvertToPolarForm( digitizerOption, msrRange, numFreqs);

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Datalog Error Terms
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                DatalogError(msrPin, msrPairedPin, digitizerOption, msrRange, msrFreqs);

            }// for( int msrRange

        }// for( UnsignedS digitizerOption

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        if( PortPairInSet(msrPin, msrPairedPin) == EnablePlotOppositeOrientation || SelectedPort!=0) // if EnablePlotOppositeOrientation is false then forward orientation will be plotted when all ports are selected.
            PlotFrequencyResponse( msrPin, msrPairedPin, numFreqs);

        //START DownConvert_Disconnect *********************************************** DDC
        //DownConvert_Disconnect();
        //END DownConvert_Disconnect *********************************************** DDC

        if( TaskTrace ) cout << "Next Ports " << endl;
        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait( InitializeDelay );

    }// for( RFCalPortFreqList

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write data file for offline analysis calFileDir
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //WriteErrorTermsToFiles( msrRange, IF_atten);

    gettimeofday(&t1,NULL);
    t = ((t1.tv_sec+(t1.tv_usec/1e6)) - (t0.tv_sec+(t0.tv_usec/1e6)));   // Sec
    cout << "Two Port Vector Verify time = " << t << endl << endl;

    // mark task end time
    EndTaskTimeTrace();

}// RF32VerifyVector2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyVector2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // restore cal mode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode );

    MagS11DataArray2DS1D.clear();
    PhaseS11DataArray2DS1D.clear();
    MagS21DataArray2DS1D.clear();
    PhaseS21DataArray2DS1D.clear();
    MagS12DataArray2DS1D.clear();
    PhaseS12DataArray2DS1D.clear();
    MagS22DataArray2DS1D.clear();
    PhaseS22DataArray2DS1D.clear();

    MagS11ErrorArray2DS1D.clear();
    MagS21ErrorArray2DS1D.clear();
    MagS12ErrorArray2DS1D.clear();
    MagS22ErrorArray2DS1D.clear();

    TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay );
    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void RF32VerifyVector2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32VerifyVector2Port::GetCharParameters()
{
    //DoSerialMeasure = true;
    calFileDir = "/tmp";

    // SelectedPort
    SelectedPort = 0;
    if( !GetCharParameter ("SelectedPort", SelectedPort) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_SELECTED_PORT"; SelectedPort = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    UnsignedS numBricks = RFDIAG.GetNumBricks();
    if( SelectedPort<0 || SelectedPort>32 ) SelectedPort = 0;
    if( numBricks==1 )
    {
        if( (SelectedPort>0) && (SelectedPort%2==0) ) SelectedPort -= 0; // if selected port is even then set to odd
    }
    if( TaskTrace || SelectedPort!=0) cout << "SelectedPort = " << SelectedPort <<  endl;

    // SelectedMsrRange
    SelectedMsrRange = 0;
    if( !GetCharParameter ("SelectedMsrRange", SelectedMsrRange) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_SELECTED_MSR_RANGE"; SelectedMsrRange = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedMsrRange<0 || SelectedMsrRange>3 ) SelectedMsrRange = 0;

    if( TaskTrace || SelectedMsrRange!=0) cout << "SelectedMsrRange = " << SelectedMsrRange <<  endl;

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if( !GetCharParameter ("SelectedNumUTPs", SelectedNumUTPs) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_SELECTED_NUM_UTPS"; SelectedNumUTPs = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedNumUTPs<1 || SelectedNumUTPs>512 ) SelectedNumUTPs = 100;

    if( TaskTrace || SelectedNumUTPs!=512) cout << "SelectedNumUTPs = " << SelectedNumUTPs <<  endl;

    // EnablePlot
    EnablePlot = false;
    if( !GetCharParameter ("EnablePlot", EnablePlot) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_DIG"; EnablePlot = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnablePlot!=false) cout << "EnablePlot = " << EnablePlot <<  endl;

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if( !GetCharParameter ("EnableUnWrapPhase", EnableUnWrapPhase) )
    {
        cout<<"Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_UNWRAP_PHASE"; EnableUnWrapPhase = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnableUnWrapPhase!=false) cout << "EnableUnWrapPhase = " << EnableUnWrapPhase <<  endl;

    // EnablePlotSave
    EnablePlotSave = false;
    if( !GetCharParameter ("EnablePlotSave", EnablePlotSave) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_SAVE"; EnablePlotSave = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnablePlotSave!=false) cout << "EnablePlotSave = " << EnablePlotSave <<  endl;

    // EnablePlotOppositeOrientation
    EnablePlotOppositeOrientation = false;
    if( !GetCharParameter ("EnablePlotOppositeOrientation", EnablePlotOppositeOrientation) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotOppositeOrientation not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_OPPOSITE_ORIENTATION"; EnablePlotOppositeOrientation = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotOppositeOrientation!=false) cout << "EnablePlotOppositeOrientation = " << EnablePlotOppositeOrientation <<  endl;

    // EnablePlotFileCounter
    EnablePlotFileCounter = true;
    if( !GetCharParameter ("EnablePlotFileCounter", EnablePlotFileCounter) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_FILE_COUNTER"; EnablePlotFileCounter = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotFileCounter!=false) cout << "EnablePlotFileCounter = " << EnablePlotFileCounter <<  endl;

} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resize and initialize static structured varables
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS numFreqs, UnsignedS complexData, UnsignedS capturesPerFreq)    
{
    if( TaskTrace ) cout << "---------------------------ResizeAndInitializeStructuredVarables( "<< numPorts << ", " << numFreqs << ", " << complexData << ", " << capturesPerFreq << ")----------------------- " << endl;

    deltaSstd.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S11std.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S21std.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S12std.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S22std.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);

    S11meas.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S21meas.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S12meas.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S22meas.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);

    S11act.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S21act.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S12act.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S22act.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);

    S11error.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S21error.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S12error.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);
    S22error.Resize(complexData*numFreqs, 0.0, SV_CONTENT_LOSE);

    magS11act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS11act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS21act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS21act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS12act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS12act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS22act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS22act.Resize(numFreqs,0.0, SV_CONTENT_LOSE);

    magS11std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS11std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS21std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS21std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS12std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS12std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS22std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    phaseS22std.Resize(numFreqs,0.0, SV_CONTENT_LOSE);

    magS11Error.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS21Error.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS12Error.Resize(numFreqs,0.0, SV_CONTENT_LOSE);
    magS22Error.Resize(numFreqs,0.0, SV_CONTENT_LOSE);

    // plot variables
    xData.Resize(numFreqs,SV_CONTENT_LOSE);
    yData.Resize(numFreqs,SV_CONTENT_LOSE);

    currentXYdata.Resize(2,numFreqs,SV_CONTENT_LOSE);  // XY plot series    
    XYheader.Resize(2,"");

    // x-axis indices
    for(UnsignedS i = 0; i < numFreqs; ++i)
        xData[i] = msrFreqs[i]/1e6;

    compareXYdata.Resize(3,numFreqs,SV_CONTENT_LOSE);  // XY plot series per port 
    compareXYheader.Resize(3,"");

    // Set up sizes for 2D Arrays of S1D and S2D. (MAX_NUM_DIG_OPTIONS x MAX_NUM_MSR_RANGES)
    MagS11DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS11DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS21DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS21DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS12DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS12DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);

    MagS11ErrorArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS21ErrorArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS12ErrorArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS22ErrorArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);

    for( UnsignedS digIdx = 0; digIdx < MAX_NUM_DIG_OPTIONS; ++digIdx )
    {
        MagS11DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        PhaseS11DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS21DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        PhaseS21DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS12DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        PhaseS12DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        PhaseS22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);

        MagS11ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS21ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS12ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
        MagS22ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11act, SV_CONTENT_LOSE);
    } // for( digIdx

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::Set_Brick_PortModule_PortPath_Variables(PinML mpins)
{
    if( TaskTrace ) cout << "---------------------------Set_Brick_PortModule_PortPath_Variables( "<< mpins <<")----------------------- " << endl;

    utl_IPinML ipins;
    utl_IPinMLIter ipinsIter;

    // determine the Brick, Port Module, and Port Path for internal pin 
    ipins = UTL_GetInternalPinML( mpins );
    for (ipinsIter = ipins.Begin() ; !ipinsIter.End() ; ipinsIter++)
    {
        RF_PORT portNum = (RF_PORT)((*ipinsIter).GetBoardChannel());

        // determine the Brick, Port Module, and Port Path for internal pin
        if(ipinsIter==ipins.Begin())
        {
            PinIndex = (*ipinsIter).GetPinIndex(); // keys off of first pin
            BrickNum = RF32_BRICK_PORT(portNum);
            PortModuleNum = RF32_PORT_MOD_PORT(portNum);
            PortModulePortNum = RF32_PORT_MOD_PORT_PORT(portNum);
            PortNum = portNum;

            if( TaskTrace ) cout << "BrickNum "<< BrickNum << ", PortModuleNum "<< PortModuleNum << ", PortModulePortNum "<< PortModulePortNum << ", PortNum "<< PortNum << endl;
        }
        else // determine the PairedBrick, PairedPort Module, and PairedPort Path for internal pin
        {
            PairedBrickNum = RF32_BRICK_PORT(portNum);
            PairedPortModuleNum = RF32_PORT_MOD_PORT(portNum);
            PairedPortModulePortNum = RF32_PORT_MOD_PORT_PORT(portNum);
            PairedPortNum = portNum;

            if( TaskTrace ) cout << "PairedBrickNum "<< PairedBrickNum << ", PairedPortModuleNum "<< PairedPortModuleNum << ", PairedPortModulePortNum "<< PairedPortModulePortNum << ", PairedPortNum "<< PairedPortNum << endl;
        }
    } // for (ipinsIter
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::TerminateOutputsOfAllMuxes()
{
    if( TaskTrace ) cout << "---------------------------TerminateOutputsOfAllMuxes Brick" << BrickNum << " ----------------------- " << endl;

    BoolS1D termMux(4,true);
    RFDIAG.SetMuxOutputTerminated(BrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

    // sets up all port modules to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
    RFDIAG.ResetPort( BrickNum, 1);
    RFDIAG.ResetPort( BrickNum, 2);
    RFDIAG.ResetPort( BrickNum, 3);
    RFDIAG.ResetPort( BrickNum, 4);

    if( PairedBrickNum != BrickNum)
    {
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

        RFDIAG.ResetPort( PairedBrickNum, 1);
        RFDIAG.ResetPort( PairedBrickNum, 2);
        RFDIAG.ResetPort( PairedBrickNum, 3);
        RFDIAG.ResetPort( PairedBrickNum, 4);
    }
    if(!using_sim) TIME.Wait(2e-3);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if( TaskTrace ) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( "<< mpins << ")----------------------- " << endl;

    for (int i = 0; i < numFreqs; i++)
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        if( TaskTrace ) cout << "  testFreq "<< testFreq << endl;
        RF.ReadAutoCalLoadBoardFactors (mpins[0], mpins[1], RF_AUTOCAL_THRU_10DB, testFreq, twoPortCalFactor, UTL_VOID);
        S11std[2*i] = twoPortCalFactor[SITE_1][0];
        S11std[2*i+1] = twoPortCalFactor[SITE_1][1];
        S21std[2*i] = twoPortCalFactor[SITE_1][2];
        S21std[2*i+1] = twoPortCalFactor[SITE_1][3];
        S12std[2*i] = twoPortCalFactor[SITE_1][4];      // Check where S21 and S12 are
        S12std[2*i+1] = twoPortCalFactor[SITE_1][5];
        S22std[2*i] = twoPortCalFactor[SITE_1][6];
        S22std[2*i+1] = twoPortCalFactor[SITE_1][7];
        if( TaskTrace ) cout << "  S11std ( "<< S11std[2*i]  << ", "<< S11std[2*i+1] << " ) " << endl;
        if( TaskTrace ) cout << "  S21std ( "<< S21std[2*i]  << ", "<< S21std[2*i+1] << " ) " << endl;
        if( TaskTrace ) cout << "  S12std ( "<< S12std[2*i]  << ", "<< S12std[2*i+1] << " ) " << endl;
        if( TaskTrace ) cout << "  S22std ( "<< S22std[2*i]  << ", "<< S22std[2*i+1] << " ) " << endl;
    }// for (int i = 0; i < numFreqs
} // ReadAutoCalLoadBoardCalFactors


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::ConvertToPolarForm( UnsignedS digOption, int msrRange, UnsignedS numFreqs)
{
    if( TaskTrace ) cout << "---------------------------ConvertToPolarForm( " << numFreqs << ")----------------------- " << endl;

    FloatS1D complexArrayOfOne(2*numFreqs,0.0);  // initializes to zeros
    ArraySet (0, 2*numFreqs-2, 2, complexArrayOfOne, 1.0 );  // creates complex array of (1,0) 

    FloatS1D OnePlusGammaA(2*numFreqs,0.0);
    FloatS1D OneMinusGammaA(2*numFreqs,0.0);
    FloatS1D OnePlusGammaS(2*numFreqs,0.0);
    FloatS1D OneMinusGammaS(2*numFreqs,0.0);
    FloatS1D ZactS11(numFreqs,0.0);
    FloatS1D ZstdS11(numFreqs,0.0);
    FloatS1D ZactS22(numFreqs,0.0);
    FloatS1D ZstdS22(numFreqs,0.0);
    FloatS1D complexRatio(2*numFreqs,0.0);

    //magS11Error = 0.0;
    magS21Error = 0.0;
    magS12Error = 0.0;
    //magS22Error = 0.0;

    // Calculate error
    //ComplexSubtract(2*numFreqs,S11act,S11std,S11error);  
    ComplexDivide(2*numFreqs,S21act,S21std,S21error);  
    ComplexDivide(2*numFreqs,S12act,S12std,S12error);  
    //ComplexSubtract(2*numFreqs,S22act,S22std,S22error);

    for (int m=0; m<numFreqs; m++)
    {
        magS11act[m] = (S11act[2*m]*S11act[2*m]+S11act[2*m+1]*S11act[2*m+1])+1e-21;
        phaseS11act[m] = atan2(S11act[2*m+1],S11act[2*m]);
        magS21act[m] = (S21act[2*m]*S21act[2*m]+S21act[2*m+1]*S21act[2*m+1])+1e-21;
        phaseS21act[m] = atan2(S21act[2*m+1],S21act[2*m]);
        magS12act[m] = (S12act[2*m]*S12act[2*m]+S12act[2*m+1]*S12act[2*m+1])+1e-21;
        phaseS12act[m] = atan2(S12act[2*m+1],S12act[2*m]);
        magS22act[m] = (S22act[2*m]*S22act[2*m]+S22act[2*m+1]*S22act[2*m+1])+1e-21;
        phaseS22act[m] = atan2(S22act[2*m+1],S22act[2*m]);

        magS11std[m] = (S11std[2*m]*S11std[2*m]+S11std[2*m+1]*S11std[2*m+1])+1e-21;
        phaseS11std[m] = atan2(S11std[2*m+1],S11std[2*m]);
        magS21std[m] = (S21std[2*m]*S21std[2*m]+S21std[2*m+1]*S21std[2*m+1])+1e-21;
        phaseS21std[m] = atan2(S21std[2*m+1],S21std[2*m]);
        magS12std[m] = (S12std[2*m]*S12std[2*m]+S12std[2*m+1]*S12std[2*m+1])+1e-21;
        phaseS12std[m] = atan2(S12std[2*m+1],S12std[2*m]);
        magS22std[m] = (S22std[2*m]*S22std[2*m]+S22std[2*m+1]*S22std[2*m+1])+1e-21;
        phaseS22std[m] = atan2(S22std[2*m+1],S22std[2*m]);

        // Calculate figure of merit FOM = 10*log(Zact/Zstd)
        // Where Z = (1+Gamma)/(1-Gamma)*Z0 ; Z0 = 50ohms  // All measurements are in a 50ohm system
        ZactS11[m] = ((1+sqrt(magS11act[m]))/(1-sqrt(magS11act[m])))*50.0;
        ZstdS11[m] = ((1+sqrt(magS11std[m]))/(1-sqrt(magS11std[m])))*50.0;
        magS11Error[m] = 10.0*log10(ZactS11[m]/ZstdS11[m]);  //Figure of Merit

        ZactS22[m] = ((1+sqrt(magS22act[m]))/(1-sqrt(magS22act[m])))*50.0;
        ZstdS22[m] = ((1+sqrt(magS22std[m]))/(1-sqrt(magS22std[m])))*50.0;
        magS22Error[m] = 10.0*log10(ZactS22[m]/ZstdS22[m]);  //Figure of Merit

        //magS11Error[m] = (S11error[2*m]*S11error[2*m]+S11error[2*m+1]*S11error[2*m+1])+1e-21;
        magS21Error[m] = (S21error[2*m]*S21error[2*m]+S21error[2*m+1]*S21error[2*m+1])+1e-21;
        magS12Error[m] = (S12error[2*m]*S12error[2*m]+S12error[2*m+1]*S12error[2*m+1])+1e-21;
        //magS22Error[m] = (S22error[2*m]*S22error[2*m]+S22error[2*m+1]*S22error[2*m+1])+1e-21;

        //magS11Error[m] = 1.0-magS11Error[m]/magS11std[m];
        //magS21Error[m] = 1.0-magS21Error[m]/magS21std[m];
        //magS12Error[m] = 1.0-magS12Error[m]/magS12std[m];
        //magS22Error[m] = 1.0-magS22Error[m]/magS22std[m];
    }

    ArrayLog10(numFreqs,magS11act,magS11act);
    ArrayLog10(numFreqs,magS21act,magS21act);
    ArrayLog10(numFreqs,magS12act,magS12act);
    ArrayLog10(numFreqs,magS22act,magS22act);

    ArrayScalarMultiply(numFreqs,magS11act,10.0,magS11act);
    ArrayScalarMultiply(numFreqs,magS21act,10.0,magS21act);
    ArrayScalarMultiply(numFreqs,magS12act,10.0,magS12act);
    ArrayScalarMultiply(numFreqs,magS22act,10.0,magS22act);

    ArrayLog10(numFreqs,magS11std,magS11std);
    ArrayLog10(numFreqs,magS21std,magS21std);
    ArrayLog10(numFreqs,magS12std,magS12std);
    ArrayLog10(numFreqs,magS22std,magS22std);

    ArrayScalarMultiply(numFreqs,magS11std,10.0,magS11std);
    ArrayScalarMultiply(numFreqs,magS21std,10.0,magS21std);
    ArrayScalarMultiply(numFreqs,magS12std,10.0,magS12std);
    ArrayScalarMultiply(numFreqs,magS22std,10.0,magS22std);

    //ArrayLog10(numFreqs,magS11Error,magS11Error);
    ArrayLog10(numFreqs,magS21Error,magS21Error);
    ArrayLog10(numFreqs,magS12Error,magS12Error);
    //ArrayLog10(numFreqs,magS22Error,magS22Error);

    //ArrayScalarMultiply(numFreqs,magS11Error,10.0,magS11Error);
    ArrayScalarMultiply(numFreqs,magS21Error,10.0,magS21Error);
    ArrayScalarMultiply(numFreqs,magS12Error,10.0,magS12Error);
    //ArrayScalarMultiply(numFreqs,magS22Error,10.0,magS22Error);

    MagS11DataArray2DS1D[digOption-1][msrRange-1]   = magS11act;
    PhaseS11DataArray2DS1D[digOption-1][msrRange-1] = phaseS11act;
    MagS21DataArray2DS1D[digOption-1][msrRange-1]   = magS21act;
    PhaseS21DataArray2DS1D[digOption-1][msrRange-1] = phaseS21act;
    MagS12DataArray2DS1D[digOption-1][msrRange-1]   = magS12act;
    PhaseS12DataArray2DS1D[digOption-1][msrRange-1] = phaseS12act;
    MagS22DataArray2DS1D[digOption-1][msrRange-1]   = magS22act;
    PhaseS22DataArray2DS1D[digOption-1][msrRange-1] = phaseS22act;

    MagS11ErrorArray2DS1D[digOption-1][msrRange-1]   = magS11Error;
    MagS21ErrorArray2DS1D[digOption-1][msrRange-1]   = magS21Error;
    MagS12ErrorArray2DS1D[digOption-1][msrRange-1]   = magS12Error;
    MagS22ErrorArray2DS1D[digOption-1][msrRange-1]   = magS22Error;

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs)
{

    if( TaskTrace ) cout << "---------------------------PlotFrequencyResponse( "<< msrPin << ", " << msrPairedPin << ", " << numFreqs << ")----------------------- " << endl;

    if( EnableUnWrapPhase )
    {
        for( UnsignedS digOption = 1; digOption <= MAX_NUM_DIG_OPTIONS; ++digOption )
        {
            if(IsDigOptionSelected[digOption-1] == false) continue;

            for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
            {
                if(IsMsrRangeSelected[msrRange-1] == false) continue;

                PhaseUnwrap(numFreqs,PhaseS11DataArray2DS1D[digOption-1][msrRange-1],PhaseS11DataArray2DS1D[digOption-1][msrRange-1]);
                PhaseUnwrap(numFreqs,PhaseS21DataArray2DS1D[digOption-1][msrRange-1],PhaseS21DataArray2DS1D[digOption-1][msrRange-1]);
                PhaseUnwrap(numFreqs,PhaseS12DataArray2DS1D[digOption-1][msrRange-1],PhaseS12DataArray2DS1D[digOption-1][msrRange-1]);
                PhaseUnwrap(numFreqs,PhaseS22DataArray2DS1D[digOption-1][msrRange-1],PhaseS22DataArray2DS1D[digOption-1][msrRange-1]);
            }// for( msrRange
        }// for( UnsignedS digOption
        PhaseUnwrap(numFreqs,phaseS11std,phaseS11std);
        PhaseUnwrap(numFreqs,phaseS21std,phaseS21std);
        PhaseUnwrap(numFreqs,phaseS12std,phaseS12std);
        PhaseUnwrap(numFreqs,phaseS22std,phaseS22std);
    }// if( EnableUnWrapPhase )

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S11 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArrayOfFloatS1D(
                                  MagS11DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  magS11std,                   // FloatS1D compareArray
                                  "S11MagCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Mag Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "dB",                          // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S11 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S11 Mag Meas",                // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    PlotXYCompare2DArrayOfFloatS1D(
                                  PhaseS11DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  phaseS11std,                   // FloatS1D compareArray
                                  "S11PhaseCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Phase Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "Rad",                         // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S11 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S11 Phase Meas",              // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S11 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
                           MagS11ErrorArray2DS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                           "S11MagError2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                           "Mag Error vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                    // XLabel,
                           "dB",                          // YLabel,
                           SystemIdentificationString,    // Series 0 description
                           "S11 Mag Error",               // SeriesPrefix,
                           "DigOption",                   // SeriesPrefix,
                           "MsrRng",                      // SeriesPrefix,
                           IsDigOptionSelected,           // Dimension Selection BoolS1D,
                           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                           EnablePlotSave,                // save png file
                           true,                          // Show Grid
                           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                           );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S21 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArrayOfFloatS1D(
                                  MagS21DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  magS21std,                   // FloatS1D compareArray
                                  "S21MagCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Mag Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "dB",                          // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S21 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S21 Mag Meas",                // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    PlotXYCompare2DArrayOfFloatS1D(
                                  PhaseS21DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  phaseS21std,                   // FloatS1D compareArray
                                  "S21PhaseCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Phase Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "Rad",                         // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S21 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S21 Phase Meas",              // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S21 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
                           MagS21ErrorArray2DS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                           "S21MagError2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                           "Mag Error vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                    // XLabel,
                           "dB",                          // YLabel,
                           SystemIdentificationString,    // Series 0 description
                           "S21 Mag Error",               // SeriesPrefix,
                           "DigOption",                   // SeriesPrefix,
                           "MsrRng",                      // SeriesPrefix,
                           IsDigOptionSelected,           // Dimension Selection BoolS1D,
                           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                           EnablePlotSave,                // save png file
                           true,                          // Show Grid
                           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                           );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S12 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArrayOfFloatS1D(
                                  MagS12DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  magS12std,                   // FloatS1D compareArray
                                  "S12MagCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Mag Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "dB",                          // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S12 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S12 Mag Meas",                // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    PlotXYCompare2DArrayOfFloatS1D(
                                  PhaseS12DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  phaseS12std,                   // FloatS1D compareArray
                                  "S12PhaseCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Phase Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "Rad",                         // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S12 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S12 Phase Meas",              // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S12 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
                           MagS12ErrorArray2DS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                           "S12MagError2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                           "Mag Error vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                    // XLabel,
                           "dB",                          // YLabel,
                           SystemIdentificationString,    // Series 0 description
                           "S12 Mag Error",               // SeriesPrefix,
                           "DigOption",                   // SeriesPrefix,
                           "MsrRng",                      // SeriesPrefix,
                           IsDigOptionSelected,           // Dimension Selection BoolS1D,
                           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                           EnablePlotSave,                // save png file
                           true,                          // Show Grid
                           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                           );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S22 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArrayOfFloatS1D(
                                  MagS22DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  magS22std,                   // FloatS1D compareArray
                                  "S22MagCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Mag Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "dB",                          // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S22 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S22 Mag Meas",                // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    PlotXYCompare2DArrayOfFloatS1D(
                                  PhaseS22DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                  phaseS22std,                   // FloatS1D compareArray
                                  "S22PhaseCompare2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                  "Phase Response vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                                  "Freq MHz",                    // XLabel,
                                  "Rad",                         // YLabel,
                                  SystemIdentificationString,    // Series 0 description
                                  "S22 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                  "S22 Phase Meas",              // SeriesPrefix,
                                  "DigOption",                   // SeriesPrefix,
                                  "MsrRng",                      // SeriesPrefix,
                                  IsDigOptionSelected,           // Dimension Selection BoolS1D,
                                  IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                  EnablePlotSave,                // save png file
                                  true,                          // Show Grid
                                  0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                  );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S22 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
                           MagS22ErrorArray2DS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                           "S22MagError2PortVerifyPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                           "Mag Error vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                    // XLabel,
                           "dB",                          // YLabel,
                           SystemIdentificationString,    // Series 0 description
                           "S22 Mag Error",               // SeriesPrefix,
                           "DigOption",                   // SeriesPrefix,
                           "MsrRng",                      // SeriesPrefix,
                           IsDigOptionSelected,           // Dimension Selection BoolS1D,
                           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                           EnablePlotSave,                // save png file
                           true,                          // Show Grid
                           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                           );


}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector2Port::DatalogError( PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, FloatS1D msrFreqs)
{

    if( TaskTrace ) cout << "---------------------------DatalogError( "<< msrPin << ", msrRange=" << msrRange << ", " << msrFreqs << ")----------------------- " << endl;

    FloatS          expected;        
    FloatS          loTol;         
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    mHzindex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE; 
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;

    GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);
    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    for( int m=0; m<msrFreqs.GetSize(); m++ )
    {
        mHzindex = static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/1.0e6 )); if( mHzindex>7999 ) mHzindex=7999;
        // MagS11Error
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex );
        GetTaskLimits ("MagS11S22FigureOfMerit", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS11FigureOfMerit, %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
		FloatS magS11Error = MagS11ErrorArray2DS1D[digOption-1][msrRange-1][m];
		TaskPass &= pDatalogger->DLog( dlogTestID, 
									   msrPin, 
									   magS11Error, 
									   expected, 
									   expected+loTol, 
									   expected+hiTol, 
									   displayScaling, 
									   DLOG_UNIT_DB, 
									   commentString, 
									   numDigits, 
									   STDF_RATIO_LINEAR );
        if( ExpandedDatalog==true )
        {
            FloatS magData = MagS11DataArray2DS1D[digOption-1][msrRange-1][m];
            FloatS magStd  = magS11std[m];
            StringS dlogMessage =         StringS("                                      MagS11Data = ") + magData.GetText() + StringS(" dB\n")
                                        + StringS("                                      MagS11Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage( 0, dlogMessage );
        }
        // MagS22Error
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex );
        GetTaskLimits ("MagS11S22FigureOfMerit", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS22FigureOfMerit, %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
		FloatS magS22Error = MagS22ErrorArray2DS1D[digOption-1][msrRange-1][m]; 
		TaskPass &= pDatalogger->DLog( dlogTestID, 
									   msrPin, 
									   magS22Error, 
									   expected, 
									   expected+loTol, 
									   expected+hiTol, 
									   displayScaling, 
									   DLOG_UNIT_DB, 
									   commentString, 
									   numDigits, 
									   STDF_RATIO_LINEAR );
        if( ExpandedDatalog==true )
        {
            FloatS magData = MagS22DataArray2DS1D[digOption-1][msrRange-1][m];
            FloatS magStd  = magS22std[m];
            StringS dlogMessage =         StringS("                                      MagS22Data = ") + magData.GetText() + StringS(" dB\n")
                                        + StringS("                                      MagS22Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage( 0, dlogMessage );
        }
        // MagS21Error
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex );
        GetTaskLimits ("MagS21S12Error", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS21Error,         %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
		FloatS magS21Error = MagS21ErrorArray2DS1D[digOption-1][msrRange-1][m];
		TaskPass &= pDatalogger->DLog( dlogTestID, 
									   msrPin, 
									   magS21Error, 
									   expected, 
									   expected+loTol, 
									   expected+hiTol, 
									   displayScaling, 
									   DLOG_UNIT_DB, 
									   commentString, 
									   numDigits, 
									   STDF_RATIO_LINEAR );
        if( ExpandedDatalog==true )
        {
            FloatS magData = MagS21DataArray2DS1D[digOption-1][msrRange-1][m];
            FloatS magStd  = magS21std[m];
            StringS dlogMessage =         StringS("                                      MagS21Data = ") + magData.GetText() + StringS(" dB\n")
                                        + StringS("                                      MagS21Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage( 0, dlogMessage );
        }
        // MagS12Error
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex );
        GetTaskLimits ("MagS21S12Error", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS12Error,         %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
		FloatS magS12Error = MagS12ErrorArray2DS1D[digOption-1][msrRange-1][m];
		TaskPass &= pDatalogger->DLog( dlogTestID, 
									   msrPin, 
									   magS12Error, 
									   expected, 
									   expected+loTol, 
									   expected+hiTol, 
									   displayScaling, 
									   DLOG_UNIT_DB, 
									   commentString, 
									   numDigits, 
									   STDF_RATIO_LINEAR );
        if( ExpandedDatalog==true )
        {
            FloatS magData = MagS12DataArray2DS1D[digOption-1][msrRange-1][m];
            FloatS magStd  = magS12std[m];
            StringS dlogMessage =         StringS("                                      MagS12Data = ") + magData.GetText() + StringS(" dB\n")
                                        + StringS("                                      MagS12Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage( 0, dlogMessage );
        }
    }

}

void RF32VerifyVector2Port::PlotXYCompare2DArrayOfFloatS1D(
                                                          Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                                          FloatS1D& compareToArray,           // FloatS1D compareArray
                                                          const StringS& plotFileName,        // plotFileName,
                                                          const StringS& title,               // plotTitle,
                                                          const StringS& xLabel,              // XLabel,
                                                          const StringS& yLabel,              // YLabel,
                                                          const StringS& seriesDescription,   // Series 0 description
                                                          const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                                          const StringS& seriesPrefix,        // SeriesPrefix,
                                                          const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                                          const StringS& seriesDim3Prefix,    // SeriesPrefix,
                                                          const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                                          const BoolS1D& IsDim3Selected,      // Dimension Selection Bool,
                                                          const BoolS& savePngBool,           // save a plot in png file format
                                                          const BoolS& showGridBool,          // Show Grid
                                                          const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                          )
{

    IntS xyDataIdx;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS dim4Size = inArray[0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim3Option = 1; dim3Option <= inArray[dim1Option-1].GetSize() ; ++dim3Option )
        {
            if( IsDim3Selected[dim3Option-1] == false ) continue;

            ++ySize;    // keeps track of the number of series to plot
        }// for( dim3Option
    }// for( UnsignedS dim1Option

    FloatS2D    compareXYdata(ySize,dim4Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    compareXYdata[0]=xData;
    compareXYdata[1]=compareToArray;
    xyDataIdx = 1;
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim3Option = 1; dim3Option <= inArray[dim1Option-1].GetSize() ; ++dim3Option )
        {
            if( IsDim3Selected[dim3Option-1] == false ) continue;
            XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText()+" "+seriesDim3Prefix+dim3Option.GetText();
            compareXYdata[xyDataIdx]=inArray[dim1Option-1][dim3Option-1];
        }// for( dim3Option
    }// for( UnsignedS dim1Option

    if( EnablePlot )
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if( savePngBool )
            plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else
            plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid( showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(compareXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
            plotSV.DoPlot("/tmp/VrfVector2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/VrfVector2Port_")+plotFileName+PlotFileCountString+"_"+SystemIdentificationStringNS+".txt");

} // PlotXYCompare2DArrayOfFloatS1D()

void RF32VerifyVector2Port::PlotXY2DArrayOfFloatS1D(
                                                Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
                                                const StringS& plotFileName,        // plotFileName,
                                                const StringS& title,               // plotTitle,
                                                const StringS& xLabel,              // XLabel,
                                                const StringS& yLabel,              // YLabel,
                                                const StringS& seriesDescription,   // Series 0 description
                                                const StringS& seriesPrefix,        // SeriesPrefix,
                                                const StringS& seriesDim1Prefix,    // SeriesPrefix1,               
                                                const StringS& seriesDim3Prefix,    // SeriesPrefix3,               
                                                const BoolS1D& IsDim1Selected,      // Dimension1 Selection BoolS1D,
                                                const BoolS1D& IsDim3Selected,      // Dimension3 Selection BoolS1D,
                                                const BoolS& savePngBool,           // save a plot in png file format
                                                const BoolS& showGridBool,          // Show Grid
                                                const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim4Size = inArray[0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim3Option = 1; dim3Option <= inArray[dim1Option-1].GetSize() ; ++dim3Option )
        {
            if( IsDim3Selected[dim3Option-1] == false ) continue;

            ++ySize;    // keeps track of the number of series to plot
        }// for( dim3Option
    }// for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize,dim4Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[xyDataIdx] = seriesDescription;
    currentXYdata[xyDataIdx]=xData;
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim3Option = 1; dim3Option <= inArray[dim1Option-1].GetSize() ; ++dim3Option )
        {
            if( IsDim3Selected[dim3Option-1] == false ) continue;
            XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText()+" "+seriesDim3Prefix+dim3Option.GetText();
            currentXYdata[xyDataIdx]=inArray[dim1Option-1][dim3Option-1];
        }// for( dim3Option
    }// for( UnsignedS dim1Option

    if( EnablePlot )
    {
        GNUPlotSV   plotSV(plotFileName, title);
        if( savePngBool )
            plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else
            plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid( showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
            plotSV.DoPlot("/tmp/VrfVector2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/VrfVector2Port_")+plotFileName+"_"+SystemIdentificationStringNS+".txt");

} // PlotXY2DArrayOfFloatS1D()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RF32VerifyVector2Port::PortPairInSet( PinM msrPin, PinM msrPairedPin)
{
    PortPair p1((const char *)msrPin.GetName(), (const char *)msrPairedPin.GetName());

    if(TestedPortPairSet.count(p1)>0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortPairSet.insert(p1);   // insert pair to be tested
        TestedPortPairSet.insert(make_pair(p1.second,p1.first));    // insert reverse orientatio of pair to be tested
        return false;    // return false so that pair is tested
        //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }
}// PortPairInSet


bool RF32VerifyVector2Port::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
{
    bool rtnBool = true;
    UnsignedS       slot;
    UnsignedS       channel;
    BoolM1D         IsSysCoaxM1D;
    StringS         coaxS;
    StringS         digInfoString1;
    StringS         digInfoString2;

    if( RFDIAG.GetSetupResolved() )
    {
        PinML mpins = msrPin.GetText()+"+"+msrPairedPin.GetText();  // pins for measuring with digitizer
        PinML digPins = RFDIAG.GetDIGPins(mpins);
        utl_IPinML      ipins = UTL_GetInternalPinML(digPins);
        for (utl_IPinMLIter  ipinsIter = ipins.Begin() ; !ipinsIter.End() ; ipinsIter++)
        {
            // pin
            if(ipinsIter==ipins.Begin())
            {
                slot = (*ipinsIter).GetBoardSlot();
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                IO.Print(digInfoString1, "DigSlot%iCh%i%s", slot, channel, coaxS );
            }
            else // paired pin
            {
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPairedPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                if( slot == (*ipinsIter).GetBoardSlot() )
                    IO.Print(digInfoString2, "Ch%i%s", channel, coaxS );
                else // digitizer channel not on same board
                    IO.Print(digInfoString2, "Slot%iCh%i%s", slot, channel, coaxS );
            }
        } // for (ipinsIter

        digInfoString = digInfoString1+"-"+digInfoString2;
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool);
} // GetDigitizerInfoString()

UDSTASK_CLASS(RF32VerifyVector2Port)


