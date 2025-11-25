// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CalVector2Port.cpp
// Description: RF32 DCV source file
// 
#include <RunTimeData.hxx>

#include "RF32CalVector2Port.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"
#include "common/support/arrayMetricsSV.h"

using namespace DCV;
using namespace std;


void RF32CalVector2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter( "SelectedPairedPort", "0=All PairedPorts, Num=PairedPort.", IntS(0));
    AddCharParameter( "SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter( "SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter( "EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
}

void RF32CalVector2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay);
    //TIME.EnableSystemDelays();

}

void RF32CalVector2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32CalVector2Port" );

    // Get Characterization Parameters
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32 Two-Port Vector Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );

    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    PinM    msrPin;
    PinM    msrPairedPin;

    double t,t_total = 0.0;   
    timeval t0, t1;
    gettimeofday(&t0,NULL);

    // determine the CalList of ports and frequencies from the CalObject
    if( TaskTrace ) cout << "GetPortList" << endl;
    if( getenv("RF32_DCV_VEC_DISABLE_FFF_FILTER") )
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); 
        cout << "\tFocus Frequency File filter is disabled.\n\tFrequencies below 100MHz and above 6GHz will not be filtered out.\n" << endl;
    }
    else
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz); 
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

    FloatS IF_atten = 0.0;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS StructureVariablesAreInitialized = false;     // Set to true if class member structured variables are initialized
    BoolS1D LBCalFactorsAreReadForPin(numPorts, false); // Set to true if AutoCalLoadBoard Cal Factors of the 3 standards have been read for pin

    TestedPortPairSet.clear();
    UnsignedS columns = 0;  // sets indexing for output data files 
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
        columns += 1;  // sets indexing for output data files
        if (SelectedPort != 0  && msrPin != GetGabPin(SelectedPort) ) continue; 
        if( SelectedPairedPort!=0  && msrPairedPin != GetGabPin(SelectedPairedPort) ) continue;

        UnsignedS numberOfPorts = msrPorts.GetNumPins();
        if( TaskTrace ) cout << "--------------------------- CalVector2  msrPorts " << msrPorts << ", msrPairedPorts " << msrPairedPorts << ", numberOfPorts " << numberOfPorts << ", freqList " << freqList << " ----------------------- " << endl;

        if( PortPairInSet(msrPin, msrPairedPin) ) continue; 

        // allow for selecting an individual path (skip non-selected paths)
        PinML mpins = msrPin.GetText()+"+"+msrPairedPin.GetText();  // pins for measuring with digitizer

        // Define Setups for msrPin 
        if( TaskTrace ) cout << "\n--------------------------- CalVector2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;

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
        //for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; digitizerOption++ )
        IsDigOptionSelected.Resize(MAX_NUM_DIG_OPTIONS, false, SV_CONTENT_LOSE);  // Set to true if it is an option and it is selected
        //for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; digitizerOption++ )
        for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; ++digitizerOption )
        {
            BoolS IsDigitizerSettled = false;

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

                IsMsrRangeSelected[msrRange-1] = true;

                // Receive path variable
                RFRcvPathS rfMeasurePath = RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1));

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Define trigger pin and digitizer pin variables
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                if( TaskTrace ) cout << "---------------------------Define trigger pin and digitizer pin variables ----------------------- " << endl;

                //START DownConvert Setup for Triggering**************************** DDC
                PinML digitizerPins =  RFDIAG.GetDIGPins(msrPin);    // "DIGHSB1AP+DIGHSB1BP+DIGHSB2AP+DIGHSB2BP+DIGHSB3AP+DIGHSB3BP+DIGHSB4AP+DIGHSB4BP"
                //if( TaskTrace )	cout << "Setup Resolved, msrPorts=" << msrPorts << ", digitizerPins="<< digitizerPins << endl;
                //END DownConvert Setup for Triggering**************************** DDC

                // For isolation and thru measurements
                for( IntS k = 0; k<2; ++k )
                {
                    if( k==0 ) // Do Isolation Measurement
                    {
                        RF.ConnectAutoCalLoadBoard (msrPin, msrPairedPin, RF_AUTOCAL_50OHM);
                        if( TaskTrace ) cout << "Connected port "+msrPin.GetText()+" and port "+msrPairedPin.GetText()+" to autocalibration fixture 50ohm standard" << endl << endl;
                    }
                    else
                    {
                        RF.ConnectAutoCalLoadBoard (msrPin, msrPairedPin, RF_AUTOCAL_THRU);
                        if( TaskTrace ) cout << "Connected port "+msrPin.GetText()+" and port "+msrPairedPin.GetText()+" to autocalibration fixture through standard" << endl << endl;
                    }
                    if(!using_sim) TIME.Wait( ALBConnectDelay );

                    // for forward and reverse directions
                    for( int msrDirectionInt = RF_MEAS_DIRECTION_FORWARD; msrDirectionInt <= RF_MEAS_DIRECTION_REVERSE; ++msrDirectionInt )
                    {
                        RFMeasDirModeS msrDirection = static_cast<RF_MEAS_DIRECTION_MODE>(msrDirectionInt);
                        if( TaskTrace ) cout << "---------------------------Direction  " << msrDirection <<"----------------------- " << endl;

                        TerminateOutputsOfAllMuxes();

                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        // setup digitizer for down conversion and for UTP coherent triggering via the tester sequencer with the number of loops equal to the number of frequencies*2 (one incident path and one reflect path)
                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                        //FloatS ifFreq = 1.101e6;
                        //FloatS sampleFreq = 3.5232e6;
                        //UnsignedS numUtps = 512;
                        //UnsignedS capturesPerLoop = 2;
                        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                        PinML pin = msrPin;
                        PinML paired_pin = msrPairedPin;
                        DownConvert_Connect( mpins);
                        DownConvert_SetupForLooping( rfMeasurePath, mpins/*paired_pin*/, numFreqs, capturesPerFreq, IFfreq, sampleFreq, numUtps );
                        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
                        if(IsDigitizerSettled==false)
                        {
                             if(!using_sim) TIME.Wait( DigitizerDelay );
                             IsDigitizerSettled = true;
                        }
                        //END DownConvert Setup Digitizer for frequency loop ******************************** DDC

                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        // For each frequency capture incident and reflected measurements into digitizer memory
                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        for( int i = 0; i < numFreqs; i++ )
                        {
                            FloatS testFreq = msrFreqs[i]; 

                            // setup source level, path 19, and output dsa to 4dbm

                            if( RFDumpTrace && i==0  ) RFDIAG.SetDebug(RF_DEBUG_INFO);

                            // setup source level using path 19
                            FloatS srcLevel = + 6.0 -16.0*(msrRange-1); // use this for a calibrated source
                            if( msrDirection == RF_MEAS_DIRECTION_FORWARD )
                                RFDIAG.SetSource (msrPin, RF_SRC_PATH_19, srcLevel, testFreq);              
                            else
                                RFDIAG.SetSource (msrPairedPin, RF_SRC_PATH_19, srcLevel, testFreq);
                            if( RFDumpTrace && i==0  ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // setup measure
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            SetupForMeasure(mpins, msrRange, msrDirection, testFreq, IFfreq);
                            if(!using_sim) TIME.Wait( SourceDelay );

                            if( RFDumpTrace && i==0 ) RFDIAG.Dump( BrickNum);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Generate 1st trigger
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            RFDIAG.GenerateTrigger(mpins);
                            ForceTrigger(mpins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            if( TaskTrace && i==0 ) cout << "---------------------------Generate 1st trigger " << mpins << "----------------------- " << endl;

                            if(!using_sim) TIME.Wait(captureTime + 2*utpTime);  // trigger resolution is 1utp

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // switch to reflected receive path
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            SetupReflectionMeasure(msrRange, msrDirection, IF_atten);
                            if(!using_sim) TIME.Wait( ReflectDelay );

                            if( RFDumpTrace && i==0 ) RFDIAG.Dump( BrickNum);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Generate 2nd trigger
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            if( RFDumpTrace && i==0 ) cout << "---------------------------Generate 2nd trigger " << mpins << "----------------------- " << endl;

                            RFDIAG.GenerateTrigger(mpins);
                            ForceTrigger(mpins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                            if(!using_sim) TIME.Wait(captureTime+2*utpTime);
                        }// For each frequency

                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        // Read back data from digitizer memory
                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        ReadDataFromDigitizer(mpins, capturesPerFreq, complexData, numFreqs, digN, k, msrDirection);

                    } // for each msrDirection

                }// For each Standard

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Calculate the error term matrix
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                CalculateErrorTerms( mpins, digitizerOption, msrRange, numFreqs);

                //--------------------------------------------------------------------------------------------------
                // Set Vector Calibration factors
                //-------------------------------------------------------------------------------------------------
                // Set functions for Vector cal:
                // RF32_VECTOR_TWO_PORT_ERROR_TERM,
                //  1) CalValues[0]  = Port-1 Leakage, Real e30
                //  2) CalValues[1]  = Port-1 Leakage, Img  e30
                //  3) CalValues[2]  = Port-2 Leakage, Real e03
                //  4) CalValues[3]  = Port-2 Leakage, Img  e03
                //  5) CalValues[4]  = Port-2 Match w.r.t. Port-1, Real e22
                //  6) CalValues[5]  = Port-2 Match w.r.t. Port-1, Img  e22
                //  7) CalValues[6]  = Transmission Tracking w.r.t. Port-1, Real e10e32 
                //  8) CalValues[7]  = Transmission Tracking w.r.t. Port-1, Img  e10e32 
                //  9) CalValues[8]  = Port-1 Match w.r.t. Port-2, Real e11r
                // 10) CalValues[9]  = Port-1 Match w.r.t. Port-2, Img  e11r
                // 11) CalValues[10] = Transmission Tracking w.r.t. Port-2, Real e23e01
                // 12) CalValues[11] = Transmission Tracking w.r.t. Port-2, Img  e23e01
                // Keys: Port, RF Measure Range (1/2/3), Digitizer, Frequency

                FloatM2D CalValues(1,12);
                FloatM1D calFreq(1);
                for( int m=0; m<msrFreqs.GetSize(); m++ )
                {
                    calFreq[SITE_1][0] = msrFreqs[m];
                    CalValues[SITE_1][PinIndex][0] = e30[m*2];      //real
                    CalValues[SITE_1][PinIndex][1] = e30[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][2] = e03[m*2];      //real
                    CalValues[SITE_1][PinIndex][3] = e03[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][4] = e22[m*2];      //real
                    CalValues[SITE_1][PinIndex][5] = e22[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][6] = e10e32[m*2];   //real
                    CalValues[SITE_1][PinIndex][7] = e10e32[m*2+1]; //imaginary
                    CalValues[SITE_1][PinIndex][8] = e11r[m*2];     //real
                    CalValues[SITE_1][PinIndex][9] = e11r[m*2+1];   //imaginary
                    CalValues[SITE_1][PinIndex][10] = e23e01[m*2];  //real
                    CalValues[SITE_1][PinIndex][11] = e23e01[m*2+1];//imaginary


                    pRF32CalObj->Set(RF32_VECTOR_TWO_PORT_ERROR_TERM, msrPin, msrPairedPin, RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RFDIAG.GetDIGPins(msrPin), calFreq, CalValues); // TODO RFDIAG.GetDIGPins(msrPin)

                    // save error terms that are opposite to calibration orientation 
                    // calibration os performed in one orientation (ex. ports 1 to 3) but the opposite error terms (ex. e30 and e03) are swapped for the opposite orientation (ex. ports 3 to 1)
                    CalValues[SITE_1][PinIndex][0] = e03[m*2];      //real
                    CalValues[SITE_1][PinIndex][1] = e03[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][2] = e30[m*2];      //real
                    CalValues[SITE_1][PinIndex][3] = e30[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][4] = e11r[m*2];     //real
                    CalValues[SITE_1][PinIndex][5] = e11r[m*2+1];   //imaginary
                    CalValues[SITE_1][PinIndex][6] = e23e01[m*2];   //real
                    CalValues[SITE_1][PinIndex][7] = e23e01[m*2+1]; //imaginary
                    CalValues[SITE_1][PinIndex][8] = e22[m*2];      //real
                    CalValues[SITE_1][PinIndex][9] = e22[m*2+1];    //imaginary
                    CalValues[SITE_1][PinIndex][10] = e10e32[m*2];  //real
                    CalValues[SITE_1][PinIndex][11] = e10e32[m*2+1];//imaginary

                    pRF32CalObj->Set(RF32_VECTOR_TWO_PORT_ERROR_TERM, msrPairedPin, msrPin, RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RFDIAG.GetDIGPins(msrPairedPin), calFreq, CalValues); // TODO RFDIAG.GetDIGPins(msrPin)

                }

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Convert error terms from cartesian to polar form for datalogging and ploting
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                ConvertErrorTermsToPolarForm( digitizerOption, msrRange, numFreqs);

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Datalog Error Terms
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                DatalogErrorTerms(msrPin, msrPairedPin, digitizerOption, msrRange, msrFreqs);

            }// for( int msrRange

            //START DownConvert_Disconnect *********************************************** DDC
            DownConvert_Disconnect();
            //END DownConvert_Disconnect *********************************************** DDC

        }// for( UnsignedS digitizerOption

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotErrorTermsFrequencyResponse( msrPin, msrPairedPin, numFreqs);

        if( TaskTrace ) cout << "Next Ports " << endl;
        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait( 3e-3 );

    }// for( RFCalPortFreqList

    gettimeofday(&t1,NULL);
    t = ((t1.tv_sec+(t1.tv_usec/1e6)) - (t0.tv_sec+(t0.tv_usec/1e6)));   // Sec
    cout << "Two Port Vector Calibration time for "+columns.GetText()+" ports = " << t << endl << endl;

    // Save Cal Factors
    pRF32CalObj->Save(); 

    // mark task end time
    EndTaskTimeTrace();

}// RF32CalVector2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalVector2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // DownConvert_Disconnect(); causes Critical Error: Pins not found in current setup

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay );
    //TIME.DisableSystemDelays();
    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

    // restore calmode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode);

}

void RF32CalVector2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32CalVector2Port::GetCharParameters()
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

    // SelectedPairedPort
    SelectedPairedPort = 0;
    if( !GetCharParameter ("SelectedPairedPort", SelectedPairedPort) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedPairedPort not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_SELECTED_PAIRED_PORT"; SelectedPairedPort = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedPairedPort<0 || SelectedPairedPort>32 || SelectedPort==0) SelectedPairedPort = 0;
    if( TaskTrace || SelectedPairedPort!=0) cout << "SelectedPairedPort = " << SelectedPairedPort <<  endl;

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

    // EnablePlotIncident
    EnablePlotIncident = false;
    if( !GetCharParameter ("EnablePlotIncident", EnablePlotIncident) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotIncident not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_INCIDENT"; EnablePlotIncident = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotIncident!=false) cout << "EnablePlotIncident = " << EnablePlotIncident <<  endl;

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

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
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
void RF32CalVector2Port::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS numFreqs, UnsignedS complexData, UnsignedS capturesPerFreq)    
{
    if( TaskTrace ) cout << "---------------------------ResizeAndInitializeStructuredVarables( "<< numPorts << ", " << numFreqs << ", " << complexData << ", " << capturesPerFreq << ")----------------------- " << endl;
    e00.Resize(numFreqs*2);
    e11.Resize(numFreqs*2);
    e10e01.Resize(numFreqs*2);
    e10e32.Resize(numFreqs*2);
    e30.Resize(numFreqs*2);
    e22.Resize(numFreqs*2);

    e33.Resize(numFreqs*2);
    e11r.Resize(numFreqs*2);
    e22r.Resize(numFreqs*2);
    e23e32.Resize(numFreqs*2);
    e23e01.Resize(numFreqs*2);
    e03.Resize(numFreqs*2);
    deltaSstd.Resize(numFreqs*2);
    S11std.Resize(numFreqs*2);
    S21std.Resize(numFreqs*2);
    S12std.Resize(numFreqs*2);
    S22std.Resize(numFreqs*2);

    S11meas.Resize(numFreqs*2);
    S21meas.Resize(numFreqs*2);
    S12meas.Resize(numFreqs*2);
    S22meas.Resize(numFreqs*2);

    magS11meas.Resize(numFreqs,0.0);
    phaseS11meas.Resize(numFreqs,0.0);
    magS21meas.Resize(numFreqs,0.0);
    phaseS21meas.Resize(numFreqs,0.0);
    magS12meas.Resize(numFreqs,0.0);
    phaseS12meas.Resize(numFreqs,0.0);
    magS22meas.Resize(numFreqs,0.0);
    phaseS22meas.Resize(numFreqs,0.0);

    magS11std.Resize(numFreqs,0.0);
    phaseS11std.Resize(numFreqs,0.0);
    magS21std.Resize(numFreqs,0.0);
    phaseS21std.Resize(numFreqs,0.0);
    magS12std.Resize(numFreqs,0.0);
    phaseS12std.Resize(numFreqs,0.0);
    magS22std.Resize(numFreqs,0.0);
    phaseS22std.Resize(numFreqs,0.0);

    magE22.Resize(numFreqs,0.0);
    phaseE22.Resize(numFreqs,0.0);
    magE10E32.Resize(numFreqs,0.0);
    phaseE10E32.Resize(numFreqs,0.0);
    magE11r.Resize(numFreqs,0.0);
    phaseE11r.Resize(numFreqs,0.0);
    magE23E01.Resize(numFreqs,0.0);
    phaseE23E01.Resize(numFreqs,0.0);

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


    // Set up sizes for 3D Arrays of S1D and S2D. (MAX_NUM_DIG_OPTIONS x MAX_NUM_MSR_RANGES)
    MagS11DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS11DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS21DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS21DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS12DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS12DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagS22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseS22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);

    MagE22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseE22DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagE10E32DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseE10E32DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagE11rDataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseE11rDataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    MagE23E01DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);
    PhaseE23E01DataArray2DS1D.resize(MAX_NUM_DIG_OPTIONS);

    for( UnsignedS digIdx = 0; digIdx < MAX_NUM_DIG_OPTIONS; ++digIdx )
    {
        MagS11DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseS11DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagS21DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseS21DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagS12DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseS12DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagS22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseS22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);

        MagE22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseE22DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagE10E32DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseE10E32DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagE11rDataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseE11rDataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        MagE23E01DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
        PhaseE23E01DataArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES,magS11meas, SV_CONTENT_LOSE);
    } // for( digIdx

}// ResizeAndInitializeStructuredVarables()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::Set_Brick_PortModule_PortPath_Variables(PinML mpins)
{
    if( TaskTrace ) cout << "---------------------------Set_Brick_PortModule_PortPath_Variables( "<< mpins <<")----------------------- " << endl;

    utl_IPinML ipins;
    utl_IPinMLIter ipinsIter;

    // determine the Brick, Port Module, and Port Path for internal pin 
    ipins = UTL_GetInternalPinML( mpins );
    for (ipinsIter = ipins.Begin() ; !ipinsIter.End() ; ipinsIter++)
    {
        RF_PORT portInst = (RF_PORT)((*ipinsIter).GetBoardChannel());

        // determine the Brick, Port Module, and Port Path for internal pin
        if(ipinsIter==ipins.Begin())
        {
            PinIndex = (*ipinsIter).GetPinIndex(); // keys off of first pin
            BrickNum = RF32_BRICK_PORT(portInst);
            PortModuleNum = RF32_PORT_MOD_PORT(portInst);
            PortModulePortNum = RF32_PORT_MOD_PORT_PORT(portInst);
            PortNum = portInst;

            if( TaskTrace ) cout << "BrickNum "<< BrickNum << ", PortModuleNum "<< PortModuleNum << ", PortModulePortNum "<< PortModulePortNum << ", PortNum "<< PortNum << endl;
        }
        else // determine the PairedBrick, PairedPort Module, and PairedPort Path for internal pin
        {
            PairedBrickNum = RF32_BRICK_PORT(portInst);
            PairedPortModuleNum = RF32_PORT_MOD_PORT(portInst);
            PairedPortModulePortNum = RF32_PORT_MOD_PORT_PORT(portInst);
            PairedPortNum = portInst;

            if( TaskTrace ) cout << "PairedBrickNum "<< PairedBrickNum << ", PairedPortModuleNum "<< PairedPortModuleNum << ", PairedPortModulePortNum "<< PairedPortModulePortNum << ", PairedPortNum "<< PairedPortNum << endl;
        }
    } // for (ipinsIter
}// Set_Brick_PortModule_PortPath_Variables()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::TerminateOutputsOfAllMuxes()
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
}// TerminateOutputsOfAllMuxes

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if( TaskTrace ) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( "<< mpins << ")----------------------- " << endl;

    for (int i = 0; i < numFreqs; i++)
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        RF.ReadAutoCalLoadBoardFactors (mpins[0], mpins[1], RF_AUTOCAL_THRU, testFreq, twoPortCalFactor, UTL_VOID);
        S11std[2*i] = twoPortCalFactor[SITE_1][0];
        S11std[2*i+1] = twoPortCalFactor[SITE_1][1];
        S21std[2*i] = twoPortCalFactor[SITE_1][2];
        S21std[2*i+1] = twoPortCalFactor[SITE_1][3];
        S12std[2*i] = twoPortCalFactor[SITE_1][4];      // Check where S21 and S12 are
        S12std[2*i+1] = twoPortCalFactor[SITE_1][5];
        S22std[2*i] = twoPortCalFactor[SITE_1][6];
        S22std[2*i+1] = twoPortCalFactor[SITE_1][7];

    }
} // ReadAutoCalLoadBoardCalFactors


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::SetupForMeasure(PinML mpins, int msrRange, RFMeasDirModeS msrDirection, FloatS testFreq, FloatS IFfreq)
{
    if( TaskTrace ) cout << "---------------------------SetupForMeasure( "<< mpins << ", " << testFreq << ", " << IFfreq << ")----------------------- " << endl;

    double maxMeasLevel = RFDIAG.GetMeasureMaxLevel( RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), testFreq);

    RFDIAG.SetMeasureUser (mpins[0], RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_BAND_PASS, 1e6, 1e6);
    RFDIAG.SetMeasureUser (mpins[1], RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_BAND_PASS, 1e6, 1e6);

    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 31.75, false);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 31.75, false);
    }

}// SetupForMeasure()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup port and paired-port measure range, mearure direction (forward/reverse), reflected output DSA set to 4 dB
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::SetupReflectionMeasure(int msrRange, RFMeasDirModeS msrDirection, FloatS IF_atten)
{

    BoolS LOTerminatedBool = false;
    BoolS Gain1Bool, Gain2Bool, Gain3Bool;

    if( TaskTrace ) cout << "---------------------------SetupReflectionMeasure( msrRng="<< msrRange << ", " << msrDirection << ", " << IF_atten << ")----------------------- " << endl;

    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 4.0, false);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 4.0, false);
    }
} // SetupReflectionMeasure()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::ReadDataFromDigitizer(PinML msrPins, UnsignedS capturesPerFreq, UnsignedS complexData, UnsignedS numFreqs, int digN, IntS stdIndex, RFMeasDirModeS msrDirection)
{
    if( TaskTrace ) cout << "---------------------------ReadDataFromDigitizer( "<< msrPins << ", capturesPerFreq " << capturesPerFreq << ", numFreqs " << numFreqs << ", digN=" << digN << ")----------------------- " << endl;

    PinM pin = msrPins[0];
    PinM pin_paired = msrPins[1];
    FloatS1D incident(complexData*numFreqs,0.0);
    FloatS1D reflected(complexData*numFreqs,0.0);
    FloatS1D transmission(complexData*numFreqs,0.0);
    FloatS1D magIncident(numFreqs, 0.0);
    FloatS1D phaseIncident(numFreqs, 0.0);
    FloatS1D magTransmission(numFreqs, 0.0);
    FloatS1D phaseTransmission(numFreqs, 0.0);
    FloatS1D magReflected(numFreqs, 0.0);
    FloatS1D phaseReflected(numFreqs, 0.0);
    FloatS1D fArraySV(digN*capturesPerFreq*numFreqs,0.0); 
    FloatS1D fArray2SV(digN*capturesPerFreq*numFreqs,0.0);
    FloatM1D d1ArraySV(digN*capturesPerFreq*numFreqs,0.0);
    FloatM1D d2ArraySV(digN*capturesPerFreq*numFreqs,0.0);
    FloatM1D simDataM1D(digN*capturesPerFreq*numFreqs,0.1);
    StringS calStdString = (stdIndex==0 ? "Isolation" : "Thru");
    StringS directionString = (msrDirection==RF_MEAS_DIRECTION_FORWARD ? "Forward" : "Reverse");


    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM waitStatus1 = RF.Wait(pin);
    BoolM waitStatus2 = RF.Wait(pin_paired);
    if( waitStatus1 == false && waitStatus2 == false )
    {
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
        RF.ReadTimeDomain( pin, RF_DATA_RAW, d1ArraySV, simDataM1D);
        if( TaskTrace )cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", d1ArraySV " << d1ArraySV << ");" << endl;
        RF.ReadTimeDomain( pin_paired, RF_DATA_RAW, d2ArraySV, simDataM1D);
        if( TaskTrace )cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", d2ArraySV " << d2ArraySV << ");" << endl;
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
    }

    // Check to see if we have valid data from digitizer
    if(d1ArraySV == 0.0 || d2ArraySV == 0.0)
        DigitizerDataIsValid = false;
    else
        DigitizerDataIsValid = true;


    fArraySV = ( msrDirection == RF_MEAS_DIRECTION_FORWARD ? d1ArraySV[SITE_1] : d2ArraySV[SITE_1] );
    fArray2SV = ( msrDirection == RF_MEAS_DIRECTION_FORWARD ? d2ArraySV[SITE_1] : d1ArraySV[SITE_1] );
    IntS startDex,stopDex,stepDex;
    for (int j = 0; j<numFreqs; j++)
    {
        startDex = digN*2*j;
        stopDex =  startDex+digN-2;
        incident[j*2] = Mean(startDex,stopDex,2,fArraySV);
        incident[j*2+1] = Mean(startDex+1,stopDex+1,2,fArraySV);

        transmission[j*2] = Mean(startDex,stopDex,2,fArray2SV);
        transmission[j*2+1] = Mean(startDex+1,stopDex+1,2,fArray2SV);

        magIncident[j] = (incident[2*j]*incident[2*j]+incident[2*j+1]*incident[2*j+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
        phaseIncident[j] = atan2(incident[2*j+1],incident[2*j]);
        magTransmission[j] = (transmission[2*j]*transmission[2*j]+transmission[2*j+1]*transmission[2*j+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
        phaseTransmission[j] = atan2(transmission[2*j+1],transmission[2*j]);

        if (stdIndex>0)
        {                
            reflected[j*2] = Mean(startDex+digN,stopDex+digN,2,fArraySV);
            reflected[j*2+1] = Mean(startDex+digN+1,stopDex+digN+1,2,fArraySV);
            magReflected[j] = (reflected[2*j]*reflected[2*j]+reflected[2*j+1]*reflected[2*j+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseReflected[j] = atan2(reflected[2*j+1],reflected[2*j]);
        }
    }

    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        // forward model measurements
        if (stdIndex==0) // Do Isolation Measurement
            ComplexDivide(2*numFreqs,transmission,incident,e30);  //direct Measure
        else
        {
            ComplexDivide(2*numFreqs,reflected,incident,S11meas);
            ComplexDivide(2*numFreqs,transmission,incident,S21meas);
        }
    }
    else
    {
        // reverse model measurements
        if (stdIndex==0) // Do Isolation Measurement
            ComplexDivide(2*numFreqs,transmission,incident,e03);  //direct Measure
        else
        {
            ComplexDivide(2*numFreqs,reflected,incident,S22meas);
            ComplexDivide(2*numFreqs,transmission,incident,S12meas);
        }
    }

    ArrayScalarMultiply(numFreqs,magIncident,10.0,magIncident); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(numFreqs,magIncident,magIncident);
    ArrayScalarMultiply(numFreqs,magIncident,10.0,magIncident);
    ArrayScalarMultiply(numFreqs,magReflected,10.0,magReflected); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(numFreqs,magReflected,magReflected);
    ArrayScalarMultiply(numFreqs,magReflected,10.0,magReflected);
    ArrayScalarMultiply(numFreqs,magTransmission,10.0,magTransmission); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(numFreqs,magTransmission,magTransmission);
    ArrayScalarMultiply(numFreqs,magTransmission,10.0,magTransmission);

    if( EnablePlotIncident && (stdIndex>0))
    {
        PlotXYArrayFloatS1D(
                           magIncident,                 // the FloatS1D inArray
                           "IncidentMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText(),       // plotFileName,
                           "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                  // XLabel,
                           "dBm",                       // YLabel,
                           SystemIdentificationString,  // Series 0 description
                           "Incident Mag",              // SeriesPrefix,
                           EnablePlotSave               // save png file
                           );
        PlotXYArrayFloatS1D(
                           magTransmission,                 // the FloatS1D inArray
                           "TransmissionMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText(),       // plotFileName,
                           "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                  // XLabel,
                           "dBm",                       // YLabel,
                           SystemIdentificationString,  // Series 0 description
                           "Transmission Mag",          // SeriesPrefix,
                           EnablePlotSave               // save png file
                           );
        PlotXYArrayFloatS1D(
                           magReflected,                 // the FloatS1D inArray
                           "ReflectedMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText(),       // plotFileName,
                           "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+SystemIdentificationString,    // plotTitle,
                           "Freq MHz",                  // XLabel,
                           "dBm",                       // YLabel,
                           SystemIdentificationString,  // Series 0 description
                           "Reflected Mag",             // SeriesPrefix,
                           EnablePlotSave               // save png file
                           );
    }
} // ReadDataFromDigitizer()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::CalculateErrorTerms( PinML mpins, UnsignedS digOption, UnsignedS msrRange, UnsignedS numFreqs)
{
    if( TaskTrace ) cout << "---------------------------CalculateErrorTerms( " << numFreqs << ")----------------------- " << endl;

    FloatS1D complexArray1(numFreqs*2,0.0);
    FloatS1D complexArray2(numFreqs*2,0.0);
    FloatS1D complexArray3(numFreqs*2,0.0);
    FloatS1D complexArray4(numFreqs*2,0.0);
    FloatS1D complexArray5(numFreqs*2,0.0);  // initializes to zeros
    ArraySet (0, numFreqs*2-2, 2, complexArray5, 1.0 );  // creates complex array of (1,0) 

    // get msr pins
    utl_IPinML pins =UTL_GetInternalPinML( mpins );

    // loop pins
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get port #

        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        //int pin_index = (*i_pin).GetPinIndex();

        // get receive path
        RF_RCV_PATH path =  RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1));

        // Read 1-port error terms
        for( int i = 0; i < numFreqs; i++ )
        {
            // read cal factors
            double* terms;
			double sim_term[6] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
			
			if( using_sim)
			{
				terms = sim_term;
			}
			else
			{
				terms = pRF32CalObj->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, msrFreqs[i]);
			}

            if(i_pin==pins.Begin())
            {
                // check if valid
                if (terms[0] != TR_NO_FLOAT)
                {
                  // save error terms
                  e00[2*i] =        terms[0];
                  e00[2*i+1] =      terms[1];
                  e11[2*i] =        terms[2];
                  e11[2*i+1] =      terms[3];
                  e10e01[2*i] =     terms[4];
                  e10e01[2*i+1] =   terms[5];
                }
            }
            else // paired port
            {
                // check if valid
                if (terms[0] != TR_NO_FLOAT)
                {
                  // save error terms
                  e33[2*i] =        terms[0];
                  e33[2*i+1] =      terms[1];
                  e22r[2*i] =       terms[2];
                  e22r[2*i+1] =     terms[3];
                  e23e32[2*i] =     terms[4];
                  e23e32[2*i+1] =   terms[5];
                }
            }
        }// for( int i

    }// for (i_pin = pins.Begin()

    // Calculate deltaS
    ComplexMultiply(numFreqs*2,S11std,S22std,complexArray1);
    ComplexMultiply(numFreqs*2,S12std,S21std,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray1,complexArray2,deltaSstd);  // Through Standard S matrix Determinant

    // Calculate e22
    ComplexSubtract(numFreqs*2,S11meas,e00,complexArray1);  //(S11m-e00)
    ComplexMultiply(numFreqs*2,e11,S11std,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray5,complexArray2,complexArray2);  //(1-e11*S11)
    ComplexMultiply(numFreqs*2,complexArray1,complexArray2,complexArray4);  //(S11m-e00)*(1-e11*S11)
    ComplexMultiply(numFreqs*2,S11std,e10e01,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray4,complexArray2,complexArray3);  //(S11m-e00)*(1-e11*S11)-S11*e10e01
    ComplexMultiply(numFreqs*2,e11,deltaSstd,complexArray2);
    ComplexSubtract(numFreqs*2,S22std,complexArray2,complexArray4); //(S22-e11*deltaS) the negative of this term will be used in e10e32 calc
    ComplexMultiply(numFreqs*2,complexArray1,complexArray4,complexArray2); //(S11m-e00)*(S22-e11*deltaS)
    ComplexMultiply(numFreqs*2,deltaSstd,e10e01,complexArray1);
    ComplexSubtract(numFreqs*2,complexArray2,complexArray1,complexArray2);//(S11m-e00)*(S22-e11*deltaS)-deltaS*e10e01 
    ComplexDivide(numFreqs*2,complexArray3,complexArray2,e22);

    // Calculate e10e32
    ComplexSubtract(numFreqs*2,S21meas,e30,complexArray1);  //(S21m-e00)
    ComplexMultiply(numFreqs*2,e11,S11std,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray5,complexArray2,complexArray2);//(1-e11*S11)
    ComplexMultiply(numFreqs*2,e22,complexArray4,complexArray3); //e22*(S22-e11*deltaS)
    ComplexSubtract(numFreqs*2,complexArray2,complexArray3,complexArray4); //(1-e11*S11)-e22*(S22-e11*deltaS)       
    ComplexMultiply(numFreqs*2,complexArray1,complexArray4,e10e32);   
    ComplexDivide(numFreqs*2,e10e32,S21std,e10e32); 

    // Calculate e11r
    ComplexSubtract(numFreqs*2,S22meas,e33,complexArray1);  //(S22m-e33)
    ComplexMultiply(numFreqs*2,e22r,S22std,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray5,complexArray2,complexArray2);  //(1-e22r*S22)
    ComplexMultiply(numFreqs*2,complexArray1,complexArray2,complexArray4);  //(S22m-e33)*(1-e22r*S22)
    ComplexMultiply(numFreqs*2,S22std,e23e32,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray4,complexArray2,complexArray3);  //(S22m-e33)*(1-e22r*S22)-S22*e23e32
    ComplexMultiply(numFreqs*2,e22r,deltaSstd,complexArray2);
    ComplexSubtract(numFreqs*2,S11std,complexArray2,complexArray4); //(S11-e22r*deltaS) the negative of this term will be used in e23e01 calc
    ComplexMultiply(numFreqs*2,complexArray1,complexArray4,complexArray2); //(S22m-e33)*(S11-e22r*deltaS)
    ComplexMultiply(numFreqs*2,deltaSstd,e23e32,complexArray1);
    ComplexSubtract(numFreqs*2,complexArray2,complexArray1,complexArray2);//(S22m-e33)*(S11-e22r*deltaS)-deltaS*e23e32 
    ComplexDivide(numFreqs*2,complexArray3,complexArray2,e11r);

    // Calculate e23e01
    ComplexSubtract(numFreqs*2,S12meas,e03,complexArray1);  //(S12m-e03)
    ComplexMultiply(numFreqs*2,e22r,S22std,complexArray2);
    ComplexSubtract(numFreqs*2,complexArray5,complexArray2,complexArray2); //(1-e22r*S22)
    ComplexMultiply(numFreqs*2,e11r,complexArray4,complexArray3); //e11r*(S11-e22r*deltaS) 
    ComplexSubtract(numFreqs*2,complexArray2,complexArray3,complexArray4); //(1-e22r*S22)-e11r*(S11-e22r*deltaS)       
    ComplexMultiply(numFreqs*2,complexArray1,complexArray4,e23e01);   
    ComplexDivide(numFreqs*2,e23e01,S12std,e23e01); 

}// CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::ConvertErrorTermsToPolarForm( UnsignedS digOption, int msrRange, UnsignedS numFreqs)
{
    if( TaskTrace ) cout << "---------------------------ConvertErrorTermsToPolarForm( " << numFreqs << ")----------------------- " << endl;

    // Check to see if we have valid data from digitizer
    if( DigitizerDataIsValid )
    {
        for (int m=0; m<numFreqs; m++)
        {
            magS11meas[m] = (S11meas[2*m]*S11meas[2*m]+S11meas[2*m+1]*S11meas[2*m+1])+1e-21;
            phaseS11meas[m] = atan2(S11meas[2*m+1],S11meas[2*m]);
            magS21meas[m] = (S21meas[2*m]*S21meas[2*m]+S21meas[2*m+1]*S21meas[2*m+1])+1e-21;
            phaseS21meas[m] = atan2(S21meas[2*m+1],S21meas[2*m]);
            magS12meas[m] = (S12meas[2*m]*S12meas[2*m]+S12meas[2*m+1]*S12meas[2*m+1])+1e-21;
            phaseS12meas[m] = atan2(S12meas[2*m+1],S12meas[2*m]);
            magS22meas[m] = (S22meas[2*m]*S22meas[2*m]+S22meas[2*m+1]*S22meas[2*m+1])+1e-21;
            phaseS22meas[m] = atan2(S22meas[2*m+1],S22meas[2*m]);

            magS11std[m] = (S11std[2*m]*S11std[2*m]+S11std[2*m+1]*S11std[2*m+1])+1e-21;
            phaseS11std[m] = atan2(S11std[2*m+1],S11std[2*m]);
            magS21std[m] = (S21std[2*m]*S21std[2*m]+S21std[2*m+1]*S21std[2*m+1])+1e-21;
            phaseS21std[m] = atan2(S21std[2*m+1],S21std[2*m]);
            magS12std[m] = (S12std[2*m]*S12std[2*m]+S12std[2*m+1]*S12std[2*m+1])+1e-21;
            phaseS12std[m] = atan2(S12std[2*m+1],S12std[2*m]);
            magS22std[m] = (S22std[2*m]*S22std[2*m]+S22std[2*m+1]*S22std[2*m+1])+1e-21;
            phaseS22std[m] = atan2(S22std[2*m+1],S22std[2*m]);

            magE22[m] = (e22[2*m]*e22[2*m]+e22[2*m+1]*e22[2*m+1])+1e-21;
            phaseE22[m] = atan2(e22[2*m+1],e22[2*m]);
            magE10E32[m] = (e10e32[2*m]*e10e32[2*m]+e10e32[2*m+1]*e10e32[2*m+1])+1e-21;
            phaseE10E32[m] = atan2(e10e32[2*m+1],e10e32[2*m]);
            magE11r[m] = (e11r[2*m]*e11r[2*m]+e11r[2*m+1]*e11r[2*m+1])+1e-21;
            phaseE11r[m] = atan2(e11r[2*m+1],e11r[2*m]);
            magE23E01[m] = (e23e01[2*m]*e23e01[2*m]+e23e01[2*m+1]*e23e01[2*m+1])+1e-21;
            phaseE23E01[m] = atan2(e23e01[2*m+1],e23e01[2*m]);
        }

        ArrayLog10(numFreqs,magS11meas,magS11meas);
        ArrayLog10(numFreqs,magS21meas,magS21meas);
        ArrayLog10(numFreqs,magS12meas,magS12meas);
        ArrayLog10(numFreqs,magS22meas,magS22meas);

        ArrayScalarMultiply(numFreqs,magS11meas,10.0,magS11meas);
        ArrayScalarMultiply(numFreqs,magS21meas,10.0,magS21meas);
        ArrayScalarMultiply(numFreqs,magS12meas,10.0,magS12meas);
        ArrayScalarMultiply(numFreqs,magS22meas,10.0,magS22meas);

        ArrayLog10(numFreqs,magS11std,magS11std);
        ArrayLog10(numFreqs,magS21std,magS21std);
        ArrayLog10(numFreqs,magS12std,magS12std);
        ArrayLog10(numFreqs,magS22std,magS22std);

        ArrayScalarMultiply(numFreqs,magS11std,10.0,magS11std);
        ArrayScalarMultiply(numFreqs,magS21std,10.0,magS21std);
        ArrayScalarMultiply(numFreqs,magS12std,10.0,magS12std);
        ArrayScalarMultiply(numFreqs,magS22std,10.0,magS22std);

        ArrayLog10(numFreqs,magE22,magE22);
        ArrayLog10(numFreqs,magE10E32,magE10E32);
        ArrayLog10(numFreqs,magE11r,magE11r);
        ArrayLog10(numFreqs,magE23E01,magE23E01);

        ArrayScalarMultiply(numFreqs,magE22,10.0,magE22);
        ArrayScalarMultiply(numFreqs,magE10E32,10.0,magE10E32);
        ArrayScalarMultiply(numFreqs,magE11r,10.0,magE11r);
        ArrayScalarMultiply(numFreqs,magE23E01,10.0,magE23E01);

        MagS11DataArray2DS1D[digOption-1][msrRange-1]   = magS11meas;
        PhaseS11DataArray2DS1D[digOption-1][msrRange-1] = phaseS11meas;
        MagS21DataArray2DS1D[digOption-1][msrRange-1]   = magS21meas;
        PhaseS21DataArray2DS1D[digOption-1][msrRange-1] = phaseS21meas;
        MagS12DataArray2DS1D[digOption-1][msrRange-1]   = magS12meas;
        PhaseS12DataArray2DS1D[digOption-1][msrRange-1] = phaseS12meas;
        MagS22DataArray2DS1D[digOption-1][msrRange-1]   = magS22meas;
        PhaseS22DataArray2DS1D[digOption-1][msrRange-1] = phaseS22meas;

        MagE22DataArray2DS1D[digOption-1][msrRange-1]      = magE22;
        PhaseE22DataArray2DS1D[digOption-1][msrRange-1]    = phaseE22;
        MagE10E32DataArray2DS1D[digOption-1][msrRange-1]   = magE10E32;
        PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1] = phaseE10E32;
        MagE11rDataArray2DS1D[digOption-1][msrRange-1]     = magE11r;
        PhaseE11rDataArray2DS1D[digOption-1][msrRange-1]   = phaseE11r;
        MagE23E01DataArray2DS1D[digOption-1][msrRange-1]   = magE23E01;
        PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1] = phaseE23E01;
    }
    else // Invalid data
    {
        // should cause a failure if ReadTimeDomain returns 0.0
        MagS11DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseS11DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;
        MagS21DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseS21DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;
        MagS12DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseS12DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;
        MagS22DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseS22DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;

        MagE22DataArray2DS1D[digOption-1][msrRange-1]      = -1000.0;
        PhaseE22DataArray2DS1D[digOption-1][msrRange-1]    = -1000.0;
        MagE10E32DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;
        MagE11rDataArray2DS1D[digOption-1][msrRange-1]     = -1000.0;
        PhaseE11rDataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        MagE23E01DataArray2DS1D[digOption-1][msrRange-1]   = -1000.0;
        PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1] = -1000.0;
    }



}// ConvertErrorTermsToPolarForm()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::PlotErrorTermsFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs)
{

        if( TaskTrace ) cout << "---------------------------PlotErrorTermsFrequencyResponse( "<< msrPin << ", " << msrPairedPin << ", " << numFreqs << ")----------------------- " << endl;

        if( EnableUnWrapPhase )
        {
            PhaseUnwrap(numFreqs,phaseS11std,phaseS11std);
            PhaseUnwrap(numFreqs,phaseS21std,phaseS21std);
            PhaseUnwrap(numFreqs,phaseS12std,phaseS12std);
            PhaseUnwrap(numFreqs,phaseS22std,phaseS22std);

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

                    PhaseUnwrap(numFreqs,PhaseE22DataArray2DS1D[digOption-1][msrRange-1],PhaseE22DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(numFreqs,PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1],PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(numFreqs,PhaseE11rDataArray2DS1D[digOption-1][msrRange-1],PhaseE11rDataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(numFreqs,PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1],PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1]);

               }// for( msrRange
            }// for( UnsignedS digOption
        }

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Raw S21 vs S12 Through Measure Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYCompare2DArraysOfFloatS1D(
                                      MagS21DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      MagS12DataArray2DS1D,          // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      "S21S12ThoughMeasMagComparePort"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                      "S21 vs S12 Through, Mag vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+SystemIdentificationString, // plotTitle,
                                      "Freq MHz",                    // XLabel,
                                      "dB",                          // YLabel,
                                      SystemIdentificationString,    // Series 0 description
                                      "Raw S21",                     // SeriesPrefix description of inArray data,
                                      "Raw S12",                     // SeriesPrefix description of compareArray data,
                                      "DigOption",                   // SeriesPrefix1,
                                      "MsrRng",                      // SeriesPrefix2,
                                      IsDigOptionSelected,           // Dimension1 Selection BoolS1D,
                                      IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
                                      EnablePlotSave,                // save png file
                                      true,                          // Show Grid
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        PlotXYCompare2DArraysOfFloatS1D(
                                      PhaseS21DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      PhaseS12DataArray2DS1D,        // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      "S21S12ThoughMeasPhaseComparePort"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                      "S21 vs S12 Through, Phase vs Frequency, Port "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+SystemIdentificationString,    // plotTitle,
                                      "Freq MHz",                    // XLabel,                                       
                                      "Rad",                         // YLabel,                                       
                                      SystemIdentificationString,    // Series 0 description                          
                                      "Raw S21",                     // SeriesPrefix description of inArray data,
                                      "Raw S12",                     // SeriesPrefix description of compareArray data,
                                      "DigOption",                   // SeriesPrefix1,                                
                                      "MsrRng",                      // SeriesPrefix2,                                
                                      IsDigOptionSelected,           // Dimension1 Selection BoolS1D,                 
                                      IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,                 
                                      EnablePlotSave,                // save png file                                 
                                      true,                          // Show Grid                                     
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Raw S11 vs S22 Through Measure Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYCompare2DArraysOfFloatS1D(
                                      MagS11DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      MagS22DataArray2DS1D,          // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      "S11S22ThoughMeasMagComparePort"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                      "S11 vs S22 Through, Mag vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+SystemIdentificationString, // plotTitle,
                                      "Freq MHz",                    // XLabel,
                                      "dB",                          // YLabel,
                                      SystemIdentificationString,    // Series 0 description
                                      "Raw S11",                     // SeriesPrefix description of inArray data,
                                      "Raw S22",                     // SeriesPrefix description of compareArray data,
                                      "DigOption",                   // SeriesPrefix1,
                                      "MsrRng",                      // SeriesPrefix2,
                                      IsDigOptionSelected,           // Dimension1 Selection BoolS1D,
                                      IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
                                      EnablePlotSave,                // save png file
                                      true,                          // Show Grid
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        PlotXYCompare2DArraysOfFloatS1D(
                                      PhaseS11DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      PhaseS22DataArray2DS1D,        // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                      "S11S22ThoughMeasPhaseComparePort"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                                      "S11 vs S22 Through, Phase vs Frequency, Port "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+SystemIdentificationString,    // plotTitle,
                                      "Freq MHz",                    // XLabel,                                       
                                      "Rad",                         // YLabel,                                       
                                      SystemIdentificationString,    // Series 0 description                          
                                      "Raw S11",                     // SeriesPrefix description of inArray data,
                                      "Raw S22",                     // SeriesPrefix description of compareArray data,
                                      "DigOption",                   // SeriesPrefix1,                                
                                      "MsrRng",                      // SeriesPrefix2,                                
                                      IsDigOptionSelected,           // Dimension1 Selection BoolS1D,                 
                                      IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,                 
                                      EnablePlotSave,                // save png file                                 
                                      true,                          // Show Grid                                     
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  E22 Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
                               MagE22DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E22MagPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E22 Mag",                     // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXY2DArrayOfFloatS1D(
                               PhaseE22DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E22PhasePorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E22 Phase",                   // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  E10E32 Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
                               MagE10E32DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E10E32MagPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E10E32 Mag",                  // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXY2DArrayOfFloatS1D(
                               PhaseE10E32DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E10E32PhasePorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E10E32 Phase",                // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  E11r Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
                               MagE11rDataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E11rMagPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E11r Mag",                    // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXY2DArrayOfFloatS1D(
                               PhaseE11rDataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E11rPhasePorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E11r Phase",                  // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  E23E01 Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXY2DArrayOfFloatS1D(
                               MagE23E01DataArray2DS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E23E01MagPorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E23E01 Mag",                  // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXY2DArrayOfFloatS1D(
                               PhaseE23E01DataArray2DS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                               "E23E01PhasePorts"+msrPin.GetText()+"-"+msrPairedPin.GetText(), // plotFileName,
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "E23E01 Phase",                // SeriesPrefix,
                               "DigOption",                   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsDigOptionSelected,           // Dimension Selection BoolS1D,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );


}// PlotErrorTermsFrequencyResponse()

void RF32CalVector2Port::PlotXYCompare2DArraysOfFloatS1D(
                                                       Array2DOfFloatS1D& inArray,                // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                                       Array2DOfFloatS1D& compareArray,         // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                                       const StringS& plotFileName,               // plotFileName,
                                                       const StringS& title,                      // plotTitle,
                                                       const StringS& xLabel,                     // XLabel,                                       
                                                       const StringS& yLabel,                     // YLabel,                                       
                                                       const StringS& seriesDescription,          // Series 0 description                          
                                                       const StringS& seriesInArrayPrefix,        // SeriesPrefix description of inArray data,     
                                                       const StringS& seriesCompareArrayPrefix,   // SeriesPrefix description of compareArray data,
                                                       const StringS& seriesDim1Prefix,           // SeriesPrefix1,                                
                                                       const StringS& seriesDim2Prefix,           // SeriesPrefix2,                                
                                                       const BoolS1D& IsDim1Selected,             // Dimension1 Selection BoolS1D,                 
                                                       const BoolS1D& IsDim2Selected,             // Dimension2 Selection BoolS1D,                 
                                                       const BoolS& savePngBool,                  // save png file                                 
                                                       const BoolS& showGridBool,                 // Show Grid                                     
                                                       const IntS& plotLinesPointsStyle           // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                       )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot - ySize = 1: Series 0 header description and xData
    IntS dim3Size = inArray[0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[dim1Option-1].GetSize() ; ++dim2Option )
        {
            if( IsDim2Selected[dim2Option-1] == false ) continue;

            ySize += 2;    // add 2 to the size for the 2 arrays each time through the loop
        }// for( dim2Option
    }// for( UnsignedS dim1Option

    FloatS2D    compareXYdata(ySize,dim3Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[xyDataIdx] = title; //seriesDescription;
    svRow2Column(xData,compareXYdata,xyDataIdx);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[dim1Option-1].GetSize() ; ++dim2Option )
        {
            if( IsDim2Selected[dim2Option-1] == false ) continue;
            XYheader[++xyDataIdx] = seriesInArrayPrefix+" "+seriesDim1Prefix+dim1Option.GetText()+" "+seriesDim2Prefix+dim2Option.GetText();
            svRow2Column(inArray[dim1Option-1][dim2Option-1],compareXYdata,xyDataIdx);
            XYheader[++xyDataIdx] = seriesCompareArrayPrefix+" "+seriesDim1Prefix+dim1Option.GetText()+" "+seriesDim2Prefix+dim2Option.GetText();
            svRow2Column(compareArray[dim1Option-1][dim2Option-1],compareXYdata,xyDataIdx);
        }// for( dim2Option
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
        plotSV.PlotXY(compareXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
                plotSV.DoPlot("/tmp/CalVector2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/CalVector2Port_")+plotFileName+"_"+SystemIdentificationStringNS+".txt");

} // PlotXYCompare2DArraysOfFloatS1D()

void RF32CalVector2Port::PlotXY2DArrayOfFloatS1D(
                                                Array2DOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
                                                const StringS& plotFileName,        // plotFileName,
                                                const StringS& title,               // plotTitle,
                                                const StringS& xLabel,              // XLabel,
                                                const StringS& yLabel,              // YLabel,
                                                const StringS& seriesDescription,   // Series 0 description
                                                const StringS& seriesPrefix,        // SeriesPrefix,
                                                const StringS& seriesDim1Prefix,    // SeriesPrefix1,               
                                                const StringS& seriesDim2Prefix,    // SeriesPrefix2,               
                                                const BoolS1D& IsDim1Selected,      // Dimension1 Selection BoolS1D,
                                                const BoolS1D& IsDim2Selected,      // Dimension2 Selection BoolS1D,
                                                const BoolS& savePngBool,           // save a plot in png file format
                                                const BoolS& showGridBool,          // Show Grid
                                                const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim3Size = inArray[0][0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[dim1Option-1].GetSize() ; ++dim2Option )
        {
            if( IsDim2Selected[dim2Option-1] == false ) continue;

            ++ySize;    // keeps track of the number of series to plot
        }// for( dim2Option
    }// for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize,dim3Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[xyDataIdx] = seriesDescription;
    svRow2Column(xData,currentXYdata,xyDataIdx);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.size(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        for( UnsignedS dim2Option = 1; dim2Option <= inArray[dim1Option-1].GetSize() ; ++dim2Option )
        {
            if( IsDim2Selected[dim2Option-1] == false ) continue;
            XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText()+" "+seriesDim2Prefix+dim2Option.GetText();
            svRow2Column(inArray[dim1Option-1][dim2Option-1],currentXYdata,xyDataIdx);
        }// for( dim2Option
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
            plotSV.DoPlot("/tmp/CalVector2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalVector2Port_")+plotFileName+PlotFileCountString+"_"+SystemIdentificationStringNS+".txt");

} // PlotXY2DArrayOfFloatS1D()

void RF32CalVector2Port::PlotXYArrayFloatS1D(
                                            FloatS1D& inArray,                  // the FloatS1D inArray
                                            const StringS& plotFileName,        // plotFileName,
                                            const StringS& title,               // plotTitle,
                                            const StringS& xLabel,              // XLabel,
                                            const StringS& yLabel,              // YLabel,
                                            const StringS& seriesDescription,   // Series 0 description
                                            const StringS& seriesPrefix,        // SeriesPrefix,
                                            const BoolS& savePngBool,           // save a plot in png file format
                                            const BoolS& showGridBool,          // Show Grid
                                            const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                            )
{

    IntS xyDataIdx = 0;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS xSize = inArray.GetSize();

    FloatS2D    currentXYdata(ySize,xSize);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    GNUPlotSV   plotSV(plotFileName, title);
    if( savePngBool )
        plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
    else
        plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

    plotSV.SetXLabel(xLabel);
    plotSV.SetYLabel(yLabel);
    plotSV.SetGrid( showGridBool);
    plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
    XYheader[0] = seriesDescription;
    svRow2Column(xData,currentXYdata,0);
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(inArray,currentXYdata,xyDataIdx);
    plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
    if( savePngBool )
        plotSV.DoPlot("/tmp/CalVector2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
    else
        plotSV.DoPlot();
    plotSV.Close();

}// PlotXYArrayFloatS1D() 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector2Port::DatalogErrorTerms( PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, FloatS1D msrFreqs)
{
    if( TaskTrace ) cout << "---------------------------DatalogErrorTerms( "<< msrPin << ", " << msrPairedPin << ", digOption=" << digOption << ", msrRange=" << msrRange << ", " << msrFreqs << ")----------------------- " << endl;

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

    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    if(MagE22DataArray2DS1D[digOption-1][msrRange-1] == -1000.0)
    {
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 0, 0, 0, 1, 0 );
        GetTaskLimits ("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "Invalid Digitizer Data: %s, %s, rng%i", digInfoString, msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE22DataArray2DS1D[digOption-1][msrRange-1][0], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        return;
    }

    GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);

    // Datalog
    for( int m=0; m<msrFreqs.GetSize(); m++ )
    {
        mHzindex = static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/1.0e6 )); if( mHzindex>7999 ) mHzindex=7999;
        // E22 magnitude
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex );
        GetTaskLimits ("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Magnitude,        %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE22DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E22 phase
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex );
        GetTaskLimits ("E22_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Phase radians,    %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE22DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E10E32 magnitude
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex );
        GetTaskLimits ("E10E32_Magnitude ", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Magnitude,     %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE10E32DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E10E32 phase
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex );
        GetTaskLimits ("E10E32_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Phase radians, %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E11r magnitude
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 5, 0, 0, 0, mHzindex );
        GetTaskLimits ("E11r_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Magnitude,       %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE11rDataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E11r phase
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 6, 0, 0, 0, mHzindex );
        GetTaskLimits ("E11r_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Phase radians,   %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE11rDataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E23E01 magnitude
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 7, 0, 0, 0, mHzindex );
        GetTaskLimits ("E23E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Magnitude,     %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE23E01DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E23E01 phase
        dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 8, 0, 0, 0, mHzindex );
        GetTaskLimits ("E23E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Phase radians, %s, rng%i, %s, %iMHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(msrFreqs[m]/FloatS(1e6))) ) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
    }
}// DatalogErrorTerms()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RF32CalVector2Port::PortPairInSet( PinM msrPin, PinM msrPairedPin)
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

bool RF32CalVector2Port::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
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

UDSTASK_CLASS(RF32CalVector2Port)


