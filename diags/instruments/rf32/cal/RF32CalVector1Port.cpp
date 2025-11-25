// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CalVector1Port.cpp
// Description: RF32 DCV source file
// 
#include <RunTimeData.hxx>

#include "RF32CalVector1Port.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/arrayManipulationSV.h"
#include "common/support/arrayMetricsSV.h"


//extern void DisableUTPSync(unsigned int slot, unsigned int chan);
//extern void CLKperUTPSync (unsigned int slot, unsigned int chan, unsigned long delayCount, bool delayTrig, bool delayCountEnable, bool slaveMode);
//extern void SynchronizeDDC_LO (unsigned int slot);

using namespace DCV;
using namespace std;


void RF32CalVector1Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter( "SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter( "SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter( "EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
}

void RF32CalVector1Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay );
}

void RF32CalVector1Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32CalVector1Port" );

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32 One-Port Vector Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );

    // TODO UseNominalCalFactor RF_NOMINAL_CAL_FACTOR_ALL for now
    RFDIAG.UseNominalCalFactor( RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    double t,t_total = 0.0;   
    timeval t0, t1;
    gettimeofday(&t0,NULL);

    // Determine the CalList of ports and frequencies from the CalObject
    // Note: Since RF_AUTOCAL_OPEN, RF_AUTOCAL_SHORT, RF_AUTOCAL_50OHM, and RF_AUTOCAL_75OHM are of the same type autocal connection mode.
    //       GetPortList will return a pointer to the same CalList object for each of these enums. So we only need to call GetPortList once using one of these enums.
    if( TaskTrace ) cout << "GetPortList" << endl;
    if( getenv("RF32_DCV_VEC_DISABLE_FFF_FILTER") )
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_50OHM, RF_FREQUENCY_LIST_PER_PORT_GROUP); 
        cout << "\tFocus Frequency File filter is disabled.\n\tFrequencies below 100MHz and above 6GHz will not be filtered out.\n" << endl;
    }
    else
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_50OHM, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz); 
    }
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "Cal Port List Has No Ports" );

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    FloatS sampleFreq = 3.5232e6;
    FloatS IFfreq = 1.101e6;
    UnsignedS CaptureSize = 16;
    UnsignedS complexData = 2;
    UnsignedS capturesPerFreq = 2;
    UnsignedS numUtps = SelectedNumUTPs;
    FloatS captureTime = ((double)(CaptureSize*numUtps)/sampleFreq);
    FloatS utpTime = ((double)(CaptureSize)/sampleFreq);
    if( TaskTrace ) cout << "captureTime = " << captureTime << endl;
    if( TaskTrace ) cout << "utpTime = " << utpTime << endl;

    int digM = (int)(CaptureSize*IFfreq/sampleFreq); 
    int digN    = CaptureSize * complexData;
    if( TaskTrace ) cout << "digM(num cycles/UTP) = " << digM << endl;
    if( TaskTrace ) cout << "digN(num samples/UTP) = " << digN << endl;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS IsDigitizerSettled = false;
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin(); 
       calListIter != pCalList->end();
       calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        FloatM1D freqList = calStruct.FrequencyList;
        MsrFreqs = freqList[SITE_1];
        NumFreqs = MsrFreqs.GetSize(); 
        UnsignedS numPins = msrPins.GetNumPins();

        // Declare arrays and initialize
        FloatS1D dataS1D(NumFreqs, 0.0);
        FloatS1D complexS1D(NumFreqs * 2, 0.0);
        ArrayOfFloatS1D dataArrayS1D(numPins, dataS1D);
        ArrayOfFloatS1D complexArrayS1D(numPins, complexS1D);
        Array2DOfFloatS1D complexArray2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);

        ArrayOfFloatS1D incidentArrayS1D(numPins, complexS1D);
        ArrayOfFloatS1D reflectedArrayS1D(numPins, complexS1D);
        ArrayOfFloatS1D GammaMeasArrayS1D(numPins, complexS1D);
        Array2DOfFloatS1D GammaStdArray2DS1D(MAX_NUM_CAL_STDS, complexArrayS1D);
        Array3DOfFloatS1D GammaDataArray3DS1D(MAX_NUM_CAL_STDS, complexArray2DS1D);
        Array2DOfFloatS1D E00Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
        Array2DOfFloatS1D E11Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
        Array2DOfFloatS1D E10E01Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
        Array2DOfFloatS1D E00MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D E00PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D E11MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D E11PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D E10E01MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D E10E01PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);

        if( TaskTrace ) cout << "--------------------------- CalVector1  msrPorts " << msrPins << ",  numberOfPorts " << numPins << ", freqList " << freqList << "----------------------- " << endl;

        // allow for selecting an individual path (skip non-selected paths)
        if (SelectedPort != 0  && !msrPins.HasIntersection(GetGabPin(SelectedPort)) ) continue; 

        // Get port pin under cal
        if( TaskTrace ) cout << "\n--------------------------- CalVector1  msrPins " << msrPins << ", freqList " << freqList << "----------------------- \n" << endl;

        if ( getenv("RF32_DCV_VEC_DEBUG_FFFMAPS") )	continue;

        // Check validity of measure pin
        if( !msrPins.ValidGroup() )
            throw TaskIncompleteException( msrPins.GetName()+" not valid" );

        // Define Setups for source pins
        if( TaskTrace ) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;

        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
        RF.DefineSetup("VectorSetup", msrPins, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.DefineSetup("VectorSetup", msrPins, RF_MEASURE);
        RF.ResolveSetup("VectorSetup");
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

        if( RFDIAG.GetSetupResolved() == false )
            throw TaskIncompleteException( " Setup did not resolve" );

        PinML digitizerPins =  RFDIAG.GetDIGPins(msrPins);	// "DIGHSB1AP+DIGHSB1BP+DIGHSB2AP+DIGHSB2BP+DIGHSB3AP+DIGHSB3BP+DIGHSB4AP+DIGHSB4BP"
        if( TaskTrace )	cout << "Setup Resolved, msrPins=" << msrPins << ", digitizerPins="<< digitizerPins << endl;

        ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArray2DS1D);

        UnsignedS numLoops = capturesPerFreq*NumFreqs; 
        if( TaskTrace ) cout << "NumFreqs = " << NumFreqs << endl;
        if( TaskTrace ) cout << "numLoops = " << numLoops << endl;


        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
        if( TaskTrace ) cout << "GeneratorID = " << GeneratorID << endl;
        if( TaskTrace ) cout << "Generator " << UnsignedS(GeneratorID[SITE_1][0]) << endl;

        TerminateOutputsOfAllMuxes();

        // For each Standard  (OPEN, SHORT, or 50 OHM)
        for( RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd<=RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd+1) )
        {
            RF.ConnectAutoCalLoadBoard (msrPins, calStd);
            if( TaskTrace ) cout << "Connected ports "<< msrPins <<" to " << calStd << " standard via autocalibration fixture" << endl << endl;
            if(!using_sim) TIME.Wait( ALBConnectDelay );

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
                // setup digitizer for down conversion and for UTP coherent triggering via the tester sequencer with the number of loops equal to the number of frequencies*2 (one incident path and one reflect path)
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                //FloatS ifFreq = 1.101e6;
                //FloatS sampleFreq = 3.5232e6;
                //UnsignedS numUtps = 512;
                //UnsignedS capturesPerFreq = 2;
                DownConvert_Connect( msrPins );
                DownConvert_SetupForLooping( rfMeasurePath, msrPins, NumFreqs, capturesPerFreq, IFfreq, sampleFreq, numUtps ); 
                if(IsDigitizerSettled==false)
                {
                     if(!using_sim) TIME.Wait( DigitizerDelay );
                     IsDigitizerSettled = true;
                }
                //END DownConvert Setup Digitizer for frequency loop ******************************** DDC

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // For each frequency capture incident and reflected measurements into digitizer memory
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                for( int i = 0; i < NumFreqs; i++ )
                {
                    FloatS testFreq = MsrFreqs[i]; 

                    // setup source level using path 19
                    FloatS srcLevel = + 6.0 -16.0*(msrRange-1); // use this for a calibrated source
                    if( RFDumpTrace && i==0 ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    RFDIAG.SetSource (msrPins, RF_SRC_PATH_19, srcLevel, testFreq);              
                    if( RFDumpTrace && i==0 ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Setup measure
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    if( TaskTrace ) cout << "---------------------------RFDIAG.SetMeasureUser( " << msrPins << ", " << RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)) << " RF_INCIDENT, 0.0, " << testFreq << ", " << testFreq << ", " << -IFfreq << ", " << RF_FILTER_BAND_PASS << ", 1e6, 1e6)----------------------- " << endl;

                    if( RFDumpTrace && i==0 ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    double maxMeasLevel = RFDIAG.GetMeasureMaxLevel( RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), testFreq);
                    RFDIAG.SetMeasureUser (msrPins, RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_BAND_PASS, 1e6, 1e6);
                    if( RFDumpTrace && i==0 ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                    if(!using_sim) TIME.Wait( SourceDelay );
                    if( RFDumpTrace && i==0 ) 
                        for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
                            RFDIAG.Dump( brickNum);

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Generate internal trigger
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    RFDIAG.GenerateTrigger(msrPins);
                    ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                    if( RFDumpTrace && i==0 ) cout << "---------------------------Generate 1st trigger " << msrPins << "----------------------- " << endl;

                    if(!using_sim) TIME.Wait(captureTime + 2*utpTime);  // trigger resolution is 1utp

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // switch to reflected receive path measure range
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    SwitchToReflectedReceivePath( msrPins);
                    if(!using_sim) TIME.Wait( ReflectDelay );
                    if( RFDumpTrace && i==0 )
                        for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
                            RFDIAG.Dump( brickNum);

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Generate internal trigger
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    if( RFDumpTrace && i==0 ) cout << "---------------------------Generate 2nd trigger " << msrPins << "----------------------- " << endl;

                    RFDIAG.GenerateTrigger(msrPins);
                    ForceTrigger(msrPins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                    if(!using_sim) TIME.Wait(captureTime+2*utpTime);

                    // Check for reset until generic datalogger or system throws an exception
                    if( tr_sp->reset_flag != EVs_RUN_MODE )	throw std::exception();

                }// For each frequency

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Read back data from digitizer memory
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                ReadDataFromDigitizer( msrPins, calStd, msrRange, capturesPerFreq, digN, incidentArrayS1D, reflectedArrayS1D);

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Calculate reflection coefficient gamma for standard 
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                CalculateReflectionCoefficient( calStd, msrPins, incidentArrayS1D, reflectedArrayS1D, GammaMeasArrayS1D);
                GammaDataArray3DS1D[calStd-1][msrRange-1] = GammaMeasArrayS1D;

            }// for( int msrRange

        }// For each Standard

        // Set source to a low level
        if( !using_sim)
			RFDIAG.SetSource (msrPins, RF_SRC_PATH_19, -100.0, 100e6);              

        //START DownConvert_Disconnect *********************************************** DDC
        //DownConvert_Disconnect();
        //END DownConvert_Disconnect *********************************************** DDC

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Calculate the error term matrix
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        CalculateErrorTerms( msrPins, GammaDataArray3DS1D, GammaStdArray2DS1D, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D);

        //--------------------------------------------------------------------------------------------------
        // Set Vector Calibration factors
        //-------------------------------------------------------------------------------------------------
        SetCalFactors( msrPins, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D);

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Convert error terms from cartesian to polar form for datalogging and ploting
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        ConvertErrorTermsToPolarForm( msrPins, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D, E00MagArray2DS1D, E00PhaseArray2DS1D, E11MagArray2DS1D, E11PhaseArray2DS1D, E10E01MagArray2DS1D, E10E01PhaseArray2DS1D);

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Datalog Error Terms
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        DatalogErrorTerms( msrPins, E00MagArray2DS1D, E00PhaseArray2DS1D, E11MagArray2DS1D, E11PhaseArray2DS1D, E10E01MagArray2DS1D, E10E01PhaseArray2DS1D);

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotErrorTermsFrequencyResponse( msrPins, E00MagArray2DS1D, E00PhaseArray2DS1D, E11MagArray2DS1D, E11PhaseArray2DS1D, E10E01MagArray2DS1D, E10E01PhaseArray2DS1D);

        if( TaskTrace ) cout << "Next Ports " << endl;

        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait( 3e-3 );

    }// for( RFCalPortFreqList

    gettimeofday(&t1,NULL);
    t = ((t1.tv_sec+(t1.tv_usec/1e6)) - (t0.tv_sec+(t0.tv_usec/1e6)));   // Sec
    cout << "One Port Vector Calibration time = " << t << endl << endl;

    // Save Cal Factors
    pRF32CalObj->Save(); 

}// RF32CalVector1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalVector1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // DownConvert_Disconnect(); causes Critical Error: Pins not found in current setup

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( InitializeDelay );
    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

}

void RF32CalVector1Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32CalVector1Port::GetCharParameters()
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
    if( SelectedMsrRange<0 || SelectedMsrRange>MAX_NUM_MSR_RANGES ) SelectedMsrRange = 0;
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
// switch to reflected receive path measure range
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::SwitchToReflectedReceivePath(PinML msrPins)
{
    if( TaskTrace ) cout << "---------------------------SwitchToReflectedReceivePath( "<< msrPins << ")----------------------- " << endl;
    UnsignedS               brickNum; 
    UnsignedS               portModuleNum; 
    UnsignedS               portNum;

    // determine the Brick, Port Module, and Port Path for internal pin 
    utl_IPinML pins =UTL_GetInternalPinML( msrPins );

    utl_IPinMLIter i_pin = pins.Begin();
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        RF_PORT portInst = (RF_PORT)((*i_pin).GetBoardChannel());
        brickNum = RF32_BRICK_PORT(portInst);
        portModuleNum = RF32_PORT_MOD_PORT(portInst);
        portNum = RF32_PORT_MOD_PORT_PORT(portInst);
        if( TaskTrace ) cout << "RFDIAG.SetPortRcvInput(brickNum" << brickNum << ", " << "portModuleNum" << portModuleNum << ", " << "portNum" << portNum << ", " << "RF_PORT_RCV_MODE_REFLECTED, 4.0, false)" << endl;

        RFDIAG.SetPortRcvInput(brickNum, portModuleNum, portNum, RF_PORT_RCV_MODE_REFLECTED, 4.0, false);
    }
} // SwitchToReflectedReceivePath()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::TerminateOutputsOfAllMuxes()
{
    if( TaskTrace ) cout << "---------------------------TerminateOutputsOfAllMuxes()----------------------- " << endl;
    BoolS1D termMux(4,true);

    for( UnsignedS brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
    {
        RFDIAG.SetMuxOutputTerminated(brickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(brickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(brickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems        
        RFDIAG.ResetPort( brickNum,1);
        RFDIAG.ResetPort( brickNum,2);
        RFDIAG.ResetPort( brickNum,3);
        RFDIAG.ResetPort( brickNum,4);
    }
    if(!using_sim) TIME.Wait(2e-3);
} // TerminateOutputsOfAllMuxes()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D)
{
    if( TaskTrace ) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( "<< msrPins << ")----------------------- " << endl;

    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex)
    {
        for(  RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd<=RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd+1) )
        {
            for( int i = 0; i < MsrFreqs.GetSize(); i++ )
            {
                FloatM testFreq = MsrFreqs[i];
                FloatM1D gammaCalFactor;
                RF.ReadAutoCalLoadBoardFactors (msrPins[pinIndex], calStd, testFreq, gammaCalFactor, UTL_VOID);
                GammaStdArray2DS1D[calStd-1][pinIndex][2*i] = gammaCalFactor[SITE_1][0];
                GammaStdArray2DS1D[calStd-1][pinIndex][2*i+1] = gammaCalFactor[SITE_1][1];
            } // for each freq
        } // for( IntS stdIndex
    } // for( IntS pinIndex 

} // ReadAutoCalLoadBoardCalFactors()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::ReadDataFromDigitizer(PinML msrPins, RFAutoCalConnectModeS calStd, IntS msrRange, UnsignedS capturesPerFreq, int digN, ArrayOfFloatS1D& incidentArrayS1D, ArrayOfFloatS1D& reflectedArrayS1D)
{
    if( TaskTrace ) cout << "---------------------------ReadDataFromDigitizer( "<< msrPins << ", capturesPerFreq " << capturesPerFreq << ", digN=" << digN << ")----------------------- " << endl;

    int numPins = msrPins.GetNumPins();
    FloatS2D fArrayS2D(numPins, digN*capturesPerFreq*NumFreqs,0.0);
    FloatM2D dArrayM2D(numPins, digN*capturesPerFreq*NumFreqs,0.0);
    FloatM2D simDataM2D(numPins, digN*capturesPerFreq*NumFreqs,0.1);
    BoolM1D notTimedOut(numPins, false);
    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM1D waitStatus;
    waitStatus = RF.Wait(msrPins);
    StringS calStdString = calStd.GetText();
    calStdString.Erase(0, 25); // Remove the text "RF_AUTOCAL_CONNECT_MODE::"

    if( waitStatus == notTimedOut )
    {
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
        RF.ReadTimeDomain(msrPins, RF_DATA_RAW, dArrayM2D, simDataM2D);
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
        if( TaskTrace )cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", RF_DATA_RAW " << RF_DATA_RAW << ", dArrayM2D " << dArrayM2D << ");" << endl;
   }
    //fArrayS2D = dArrayM2D[SITE_1];

    for(int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        FloatS1D incident(NumFreqs*2, 0.0);
        FloatS1D reflected(NumFreqs*2, 0.0);
        FloatS1D magIncident(NumFreqs, 0.0);
        FloatS1D phaseIncident(NumFreqs, 0.0);
        FloatS1D magReflected(NumFreqs, 0.0);
        FloatS1D phaseReflected(NumFreqs, 0.0);
        FloatS1D fArrayS1D = dArrayM2D[SITE_1][pinIndex];

        IntS startDex,stopDex,stepDex;
        for( int j = 0; j<NumFreqs; j++ )
        {
            startDex = digN*2*j;
            stopDex =  startDex+digN-2;
            incident[j*2] = Mean(startDex,stopDex,2,fArrayS1D);
            incident[j*2+1] = Mean(startDex+1,stopDex+1,2,fArrayS1D);

            reflected[j*2] = Mean(startDex+digN,stopDex+digN,2,fArrayS1D);
            reflected[j*2+1] = Mean(startDex+digN+1,stopDex+digN+1,2,fArrayS1D);

            //if( TaskTrace ) cout << "  incident( " << incident[j*2] << ", " << incident[j*2+1] << " )\t" << "reflected( " << reflected[j*2] << ", " << reflected[j*2+1] << " )" << endl;

            magIncident[j] = (incident[2*j]*incident[2*j]+incident[2*j+1]*incident[2*j+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseIncident[j] = atan2(incident[2*j+1],incident[2*j]);
            magReflected[j] = (reflected[2*j]*reflected[2*j]+reflected[2*j+1]*reflected[2*j+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseReflected[j] = atan2(reflected[2*j+1],reflected[2*j]);
        }
        incidentArrayS1D[pinIndex] = incident;
        reflectedArrayS1D[pinIndex] = reflected;

        ArrayScalarMultiply(NumFreqs,magIncident,10.0,magIncident); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
        ArrayLog10(NumFreqs,magIncident,magIncident);
        ArrayScalarMultiply(NumFreqs,magIncident,10.0,magIncident);
        ArrayScalarMultiply(NumFreqs,magReflected,10.0,magReflected); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
        ArrayLog10(NumFreqs,magReflected,magReflected);
        ArrayScalarMultiply(NumFreqs,magReflected,10.0,magReflected);

        if( EnablePlotIncident )
        {
            PlotXYArrayFloatS1D(
                               magIncident,                 // the FloatS1D inArray
                               "IncidentMagResponse"+msrPins[pinIndex].GetText()+"_"+calStdString+"_Rng"+msrRange.GetText(),       // plotFileName,
                               "Mag Response vs Frequency "+msrPins[pinIndex].GetText()+", "+calStdString+", msrRange"+msrRange.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                  // XLabel,
                               "dBm",                       // YLabel,
                               SystemIdentificationString,  // Series 0 description
                               "Incident Mag",              // SeriesPrefix,
							   EnablePlotSave               // save png file
                               );
            PlotXYArrayFloatS1D(
                               magReflected,                 // the FloatS1D inArray
                               "ReflectedMagResponse"+msrPins[pinIndex].GetText()+"_"+calStdString+"_Rng"+msrRange.GetText(),       // plotFileName,
                               "Mag Response vs Frequency "+msrPins[pinIndex].GetText()+", "+calStdString+", msrRange"+msrRange.GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                  // XLabel,
                               "dBm",                       // YLabel,
                               SystemIdentificationString,  // Series 0 description
                               "Reflected Mag",             // SeriesPrefix,
							   EnablePlotSave               // save png file
                               );
        }
    }
} // ReadDataFromDigitizer()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate reflection coefficient gamma for standard 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::CalculateReflectionCoefficient(
                                                         RFAutoCalConnectModeS calStd, 
                                                         PinML msrPins, 
                                                         ArrayOfFloatS1D incidentArrayS1D, 
                                                         ArrayOfFloatS1D reflectedArrayS1D, 
                                                         ArrayOfFloatS1D& GammaMeasArrayS1D
                                                         )
{
    if( TaskTrace ) cout << "---------------------------CalculateReflectionCoefficient( "<< calStd << ", " << msrPins << ")----------------------- " << endl;

    for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        switch( calStd )
        {
            case RF_AUTOCAL_OPEN:
                GammaMeasArrayS1D[pinIndex] = MATH.ComplexDivide(reflectedArrayS1D[pinIndex], incidentArrayS1D[pinIndex]);
                if( TaskTrace ) cout << "---------------------------gammaMeasOpen "<< GammaMeasArrayS1D[pinIndex]  << "----------------------- " << endl;
                if( RFDumpTrace ) WriteSVArray(GammaMeasArrayS1D[pinIndex], StringS("/tmp/GammaMeasOpen_")+msrPins[pinIndex].GetText()+"_"+SystemIdentificationStringNS+".txt");
                break;
            case RF_AUTOCAL_SHORT:
                GammaMeasArrayS1D[pinIndex] = MATH.ComplexDivide(reflectedArrayS1D[pinIndex], incidentArrayS1D[pinIndex]);
                if( TaskTrace ) cout << "---------------------------gammaMeasShort "<< GammaMeasArrayS1D[pinIndex] << "----------------------- " << endl;
                if( RFDumpTrace ) WriteSVArray(GammaMeasArrayS1D[pinIndex], StringS("/tmp/GammaMeasShort_")+msrPins[pinIndex].GetText()+"_"+SystemIdentificationStringNS+".txt");
                break;
            case RF_AUTOCAL_50OHM:
                GammaMeasArrayS1D[pinIndex] = MATH.ComplexDivide(reflectedArrayS1D[pinIndex], incidentArrayS1D[pinIndex]);
                if( TaskTrace ) cout << "---------------------------gammaMeasTerm "<< GammaMeasArrayS1D[pinIndex] << "----------------------- " << endl;
                if( RFDumpTrace ) WriteSVArray(GammaMeasArrayS1D[pinIndex], StringS("/tmp/GammaMeas50ohm_")+msrPins[pinIndex].GetText()+"_"+SystemIdentificationStringNS+".txt");
                break;
        }
    } // for(int pinIndex
} // CalculateReflectionCoefficient()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::CalculateErrorTerms( 
                                              PinML msrPins, 
                                              Array3DOfFloatS1D GammaDataArray3DS1D, 
                                              Array2DOfFloatS1D GammaStdArray2DS1D, 
                                              Array2DOfFloatS1D& E00Array2DS1D, 
                                              Array2DOfFloatS1D& E11Array2DS1D, 
                                              Array2DOfFloatS1D& E10E01Array2DS1D
                                              )
{
    if( TaskTrace ) cout << "---------------------------CalculateErrorTerms()----------------------- " << endl;

    if(using_sim) return;

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange-1] == false) continue;

        for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D deltaM;
            FloatS1D complexArray1;
            FloatS1D complexArray2;
            FloatS1D complexArray3;
            FloatS1D complexArray4;
            FloatS1D complexArray5;
            FloatS1D complexArray6;
            FloatS1D complexArray7;
            FloatS1D e00;
            FloatS1D e11;
            FloatS1D deltaE;
            FloatS1D e10e01;
            FloatS1D gammaMeasOpen = GammaDataArray3DS1D[RF_AUTOCAL_OPEN-1][msrRange-1][pinIndex];
            FloatS1D gammaMeasShort = GammaDataArray3DS1D[RF_AUTOCAL_SHORT-1][msrRange-1][pinIndex];
            FloatS1D gammaMeasTerm = GammaDataArray3DS1D[RF_AUTOCAL_50OHM-1][msrRange-1][pinIndex];
            FloatS1D gammaStdOpen = GammaStdArray2DS1D[RF_AUTOCAL_OPEN-1][pinIndex];
            FloatS1D gammaStdShort = GammaStdArray2DS1D[RF_AUTOCAL_SHORT-1][pinIndex];
            FloatS1D gammaStdTerm = GammaStdArray2DS1D[RF_AUTOCAL_50OHM-1][pinIndex];
            FloatS1D NgammaStdOpen  = gammaStdOpen*(-1.0);
            FloatS1D NgammaStdShort = gammaStdShort*(-1.0);
            FloatS1D NgammaStdTerm  = gammaStdTerm*(-1.0);


            complexArray1 = MATH.ComplexMultiply(gammaStdOpen,gammaMeasOpen);
            complexArray2 = MATH.ComplexMultiply(gammaStdShort,gammaMeasShort);
            complexArray3 = MATH.ComplexMultiply(gammaStdTerm,gammaMeasTerm);

            complexArray5 = MATH.ComplexMultiply(complexArray2,NgammaStdTerm);
            complexArray4 = MATH.ComplexMultiply(NgammaStdShort,complexArray3);
            complexArray7 = complexArray5 - complexArray4;                      // 1st partial term 

            complexArray4 = NgammaStdTerm - NgammaStdShort;
            complexArray5 = MATH.ComplexMultiply(complexArray1,complexArray4);
            deltaM = complexArray7 - complexArray5;                             //2nd partial term

            complexArray4 = complexArray3 - complexArray2;
            complexArray5 = MATH.ComplexMultiply(NgammaStdOpen,complexArray4);  // determinant calculated
            deltaM = complexArray5 + deltaM;                    

            // e00 
            complexArray4 = MATH.ComplexMultiply(gammaMeasOpen,complexArray7);  // 1st partial term
            complexArray5 = MATH.ComplexMultiply(gammaMeasShort,NgammaStdTerm);
            complexArray6 = MATH.ComplexMultiply(NgammaStdShort,gammaMeasTerm);
            complexArray7 = complexArray5 - complexArray6;  
            complexArray5 = MATH.ComplexMultiply(complexArray1,complexArray7);  // 2nd partial term 
            e00 = complexArray4 - complexArray5;            
            complexArray4 = MATH.ComplexMultiply(gammaMeasShort,complexArray3);
            complexArray5 = MATH.ComplexMultiply(complexArray2,gammaMeasTerm);
            complexArray7 = complexArray4 - complexArray5;            
            complexArray6 = MATH.ComplexMultiply(NgammaStdOpen,complexArray7);
            e00 = e00 + complexArray6;                                          // determinant calculated
            e00 = MATH.ComplexDivide(e00,deltaM);                               // solve for e00 using Cramer's Rule

            // e11 
            complexArray4 = MATH.ComplexMultiply(gammaMeasShort, NgammaStdTerm);
            complexArray5 = MATH.ComplexMultiply(NgammaStdShort, gammaMeasTerm);
            complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

            complexArray4 = NgammaStdTerm - NgammaStdShort;
            complexArray5 = MATH.ComplexMultiply(gammaMeasOpen, complexArray4); // 2nd partial term
            complexArray7 = complexArray6 - complexArray5;  
            complexArray4 = gammaMeasTerm - gammaMeasShort;  
            complexArray5 = MATH.ComplexMultiply(NgammaStdOpen, complexArray4); // 3rd partial term
            e11 = complexArray7 + complexArray5;                                // determinant calculated
            e11 = MATH.ComplexDivide(e11,deltaM);                               // solve for e11 using Cramer's Rule

            // deltaE 
            complexArray4 = MATH.ComplexMultiply(complexArray2,gammaMeasTerm);
            complexArray5 = MATH.ComplexMultiply(gammaMeasShort,complexArray3);
            complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

            complexArray4 = gammaMeasTerm - gammaMeasShort;
            complexArray5 = MATH.ComplexMultiply(complexArray1,complexArray4);  // 2nd partial term
            complexArray7 = complexArray6 - complexArray5;  

            complexArray4 = complexArray3 - complexArray2;
            complexArray5 = MATH.ComplexMultiply(gammaMeasOpen,complexArray4);  // 3rd partial term
            deltaE = complexArray7 + complexArray5;                             // determinant calculated
            deltaE = MATH.ComplexDivide(deltaE,deltaM);                         // solve for deltaE using Cramer's Rule

            // e10e01 = e00*e11 - deltaE
            complexArray6= MATH.ComplexMultiply(e00,e11);
            e10e01 = complexArray6 - deltaE;

            E00Array2DS1D[msrRange-1][pinIndex] = e00;
            E11Array2DS1D[msrRange-1][pinIndex] = e11;
            E10E01Array2DS1D[msrRange-1][pinIndex] = e10e01;
        } // for(int pinIndex
    } // for( int msrRange


} // CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::ConvertErrorTermsToPolarForm( 
                                                       PinML msrPins, 
                                                       Array2DOfFloatS1D E00Array2DS1D, 
                                                       Array2DOfFloatS1D E11Array2DS1D, 
                                                       Array2DOfFloatS1D E10E01Array2DS1D, 
                                                       Array2DOfFloatS1D& E00MagArray2DS1D, 
                                                       Array2DOfFloatS1D& E00PhaseArray2DS1D, 
                                                       Array2DOfFloatS1D& E11MagArray2DS1D, 
                                                       Array2DOfFloatS1D& E11PhaseArray2DS1D, 
                                                       Array2DOfFloatS1D& E10E01MagArray2DS1D, 
                                                       Array2DOfFloatS1D& E10E01PhaseArray2DS1D
                                                       )
{
    if( TaskTrace ) cout << "---------------------------ConvertErrorTermsToPolarForm()----------------------- " << endl;

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange-1] == false) continue;

        for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D magDataOpen(NumFreqs,0.0);
            FloatS1D phaseDataOpen(NumFreqs,0.0);
            FloatS1D magDataShort(NumFreqs,0.0);
            FloatS1D phaseDataShort(NumFreqs,0.0);
            FloatS1D magDataTerm(NumFreqs,0.0);
            FloatS1D phaseDataTerm(NumFreqs,0.0);

            FloatS1D magDataE00(NumFreqs,0.0);
            FloatS1D phaseDataE00(NumFreqs,0.0);
            FloatS1D magDataE11(NumFreqs,0.0);
            FloatS1D phaseDataE11(NumFreqs,0.0);
            FloatS1D magDataE10E01(NumFreqs,0.0);
            FloatS1D phaseDataE10E01(NumFreqs,0.0);

            FloatS1D e00 = E00Array2DS1D[msrRange-1][pinIndex];  
            FloatS1D e11 = E11Array2DS1D[msrRange-1][pinIndex];  
            FloatS1D e10e01 = E10E01Array2DS1D[msrRange-1][pinIndex];

            for( int m=0; m<NumFreqs; m++ )
            {
                magDataE00[m] = (e00[2*m]*e00[2*m]+e00[2*m+1]*e00[2*m+1])+1e-21;
                phaseDataE00[m] = atan2(e00[2*m+1],e00[2*m]);
                magDataE11[m] = (e11[2*m]*e11[2*m]+e11[2*m+1]*e11[2*m+1])+1e-21;
                phaseDataE11[m] = atan2(e11[2*m+1],e11[2*m]);
                magDataE10E01[m] = (e10e01[2*m]*e10e01[2*m]+e10e01[2*m+1]*e10e01[2*m+1])+1e-21;
                phaseDataE10E01[m] = atan2(e10e01[2*m+1],e10e01[2*m]);

            }
            ArrayLog10(NumFreqs,magDataE00,magDataE00);
            ArrayScalarMultiply(NumFreqs,magDataE00,10.0,magDataE00);

            ArrayLog10(NumFreqs,magDataE11,magDataE11);
            ArrayScalarMultiply(NumFreqs,magDataE11,10.0,magDataE11);

            ArrayLog10(NumFreqs,magDataE10E01,magDataE10E01);
            ArrayScalarMultiply(NumFreqs,magDataE10E01,10.0,magDataE10E01);

            E00MagArray2DS1D[msrRange-1][pinIndex] =  magDataE00;
            E00PhaseArray2DS1D[msrRange-1][pinIndex] = phaseDataE00;
            E11MagArray2DS1D[msrRange-1][pinIndex] =  magDataE11;
            E11PhaseArray2DS1D[msrRange-1][pinIndex] = phaseDataE11;
            E10E01MagArray2DS1D[msrRange-1][pinIndex] = magDataE10E01;
            E10E01PhaseArray2DS1D[msrRange-1][pinIndex] = phaseDataE10E01;
        } // for(int pinIndex
    } // for( int msrRange

} // ConvertErrorTermsToPolarForm()

//--------------------------------------------------------------------------------------------------
// Set Vector Calibration factors
//-------------------------------------------------------------------------------------------------
void RF32CalVector1Port::SetCalFactors( PinML msrPins, Array2DOfFloatS1D E00Array2DS1D, Array2DOfFloatS1D E11Array2DS1D, Array2DOfFloatS1D E10E01Array2DS1D)
{
    if( TaskTrace ) cout << "---------------------------SetCalFactors()----------------------- " << endl;

    // Set functions for Vector cal:
    // one port error terms
    // 1) CalValues[0] = Directivity, Real (e00)
    // 2) CalValues[1] = Directivity, Img (e00)
    // 3) CalValues[2] = Port Match, Real (e11)
    // 4) CalValues[3] = Port Match, Img (e11)
    // 5) CalValues[4] = Reflection Tracking, Real (e10e01)
    // 6) CalValues[5] = Reflection Tracking, Img (e10e01)
    // Keys: Port, RF Measure Range (1/2/3), Frequency
    for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange-1] == false) continue;

            FloatS1D e00 = E00Array2DS1D[msrRange-1][pinIndex];  
            FloatS1D e11 = E11Array2DS1D[msrRange-1][pinIndex];  
            FloatS1D e10e01 = E10E01Array2DS1D[msrRange-1][pinIndex];

            FloatM2D CalValues(1,6);
            FloatM1D calFreq(1);
            for( int m=0; m<MsrFreqs.GetSize(); m++ )
            {
                calFreq[SITE_1][0] = MsrFreqs[m];
                CalValues[SITE_1][0][0] = e00[m*2];      //real
                CalValues[SITE_1][0][1] = e00[m*2+1];    //imaginary
                CalValues[SITE_1][0][2] = e11[m*2];      //real
                CalValues[SITE_1][0][3] = e11[m*2+1];    //imaginary
                CalValues[SITE_1][0][4] = e10e01[m*2];   //real
                CalValues[SITE_1][0][5] = e10e01[m*2+1]; //imaginary 
                pRF32CalObj->Set(RF32_VECTOR_ONE_PORT_ERROR_TERM, PinML(msrPins[pinIndex]), RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), calFreq, CalValues);
            } // for each freq
        } // for( int msrRange
    } // for(int pinIndex
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::PlotErrorTermsFrequencyResponse(
                                                          PinML msrPins,
                                                          Array2DOfFloatS1D E00MagArray2DS1D, 
                                                          Array2DOfFloatS1D E00PhaseArray2DS1D, 
                                                          Array2DOfFloatS1D E11MagArray2DS1D, 
                                                          Array2DOfFloatS1D E11PhaseArray2DS1D, 
                                                          Array2DOfFloatS1D E10E01MagArray2DS1D, 
                                                          Array2DOfFloatS1D E10E01PhaseArray2DS1D
                                                        )
{
    // Arrays used for plotting
    ArrayOfFloatS1D MagDataE00ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataE00ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagDataE11ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataE11ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagDataDeltaEArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataDeltaEArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagDataE10E01ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataE10E01ArrayOfS1D(MAX_NUM_MSR_RANGES);
    //IntS msrRange, xyDataIdx;
    //IntS ySize = 1; // keeps track of the number of series to plot  // = (SelectedMsrRange==0 ? MAX_NUM_MSR_RANGES+1 : IntS(2));

    if( TaskTrace ) cout << "---------------------------PlotErrorTermsFrequencyResponse()----------------------- " << endl;

    for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
        {
            MagDataE00ArrayOfS1D[msrRange-1]      = E00MagArray2DS1D[msrRange-1][pinIndex];    
            PhaseDataE00ArrayOfS1D[msrRange-1]    = E00PhaseArray2DS1D[msrRange-1][pinIndex];  
            MagDataE11ArrayOfS1D[msrRange-1]      = E11MagArray2DS1D[msrRange-1][pinIndex];    
            PhaseDataE11ArrayOfS1D[msrRange-1]    = E11PhaseArray2DS1D[msrRange-1][pinIndex];  
            MagDataE10E01ArrayOfS1D[msrRange-1]   = E10E01MagArray2DS1D[msrRange-1][pinIndex]; 
            PhaseDataE10E01ArrayOfS1D[msrRange-1] = E10E01PhaseArray2DS1D[msrRange-1][pinIndex];
        }

        // Unwrap phase arrays
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
        {
            if(IsMsrRangeSelected[msrRange-1] == false) continue;

            if( EnableUnWrapPhase )
            {
                PhaseUnwrap(NumFreqs,PhaseDataE00ArrayOfS1D[msrRange-1],PhaseDataE00ArrayOfS1D[msrRange-1]);
                PhaseUnwrap(NumFreqs,PhaseDataE11ArrayOfS1D[msrRange-1],PhaseDataE11ArrayOfS1D[msrRange-1]);
                PhaseUnwrap(NumFreqs,PhaseDataE10E01ArrayOfS1D[msrRange-1],PhaseDataE10E01ArrayOfS1D[msrRange-1]);
            }
        }// for( msrRange

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Directivity Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
                               MagDataE00ArrayOfS1D,          // the ArrayOfFloatS1D
                               "E00MagPort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Mag Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Directivity Mag",             // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXYArrayOfFloatS1D(
                               PhaseDataE00ArrayOfS1D,        // the ArrayOfFloatS1D
                               "E00PhasePort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Phase Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Directivity Phase",           // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Port Match Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
                               MagDataE11ArrayOfS1D,          // the ArrayOfFloatS1D
                               "E11MagPort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Mag Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Port Match Mag",              // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXYArrayOfFloatS1D(
                               PhaseDataE11ArrayOfS1D,        // the ArrayOfFloatS1D
                               "E11PhasePort"+msrPins[pinIndex].GetText(),      // plotFileName,
                               "Phase Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Port Match Phase",            // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Reflection Tracking Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
                               MagDataE10E01ArrayOfS1D,          // the ArrayOfFloatS1D
                               "E10E01MagPort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Mag Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Reflection Tracking Mag",     // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXYArrayOfFloatS1D(
                               PhaseDataE10E01ArrayOfS1D,        // the ArrayOfFloatS1D
                               "E10E01PhasePort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Phase Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "Rad",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "Reflection Tracking Phase",   // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension3 Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

    }// for(int pinIndex
} // PlotErrorTermsFrequencyResponse() 


void RF32CalVector1Port::PlotXYArrayOfFloatS1D(
                                                ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
                                                const StringS& plotFileName,        // plotFileName,
                                                const StringS& title,               // plotTitle,
                                                const StringS& xLabel,              // XLabel,
                                                const StringS& yLabel,              // YLabel,
                                                const StringS& seriesDescription,   // Series 0 description
                                                const StringS& seriesPrefix,        // SeriesPrefix,
                                                const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                                const BoolS1D& IsDim1Selected,      // Dimension1 Selection Bool,
                                                const BoolS& savePngBool,           // save a plot in png file format
                                                const BoolS& showGridBool,          // Show Grid
                                                const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                )
{

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim1Size = inArray[0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize() ; ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    }// for( dim1Option

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for(UnsignedS i = 0; i < NumFreqs; ++i)
        xData[i] = MsrFreqs[i]/1e6;

    FloatS2D    currentXYdata(ySize,dim1Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData,currentXYdata,0);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize() ; ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;
        XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText();
        svRow2Column(inArray[dim1Option-1],currentXYdata,xyDataIdx);
    }// for( dim1Option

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
        plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
            plotSV.DoPlot("/tmp/CalVector1Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalVector1Port_")+plotFileName+PlotFileCountString+"_"+SystemIdentificationStringNS+".txt");

} // PlotXYArrayOfFloatS1D()


void RF32CalVector1Port::PlotXYArrayFloatS1D(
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

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for(UnsignedS i = 0; i < NumFreqs; ++i)
        xData[i] = MsrFreqs[i]/1e6;

    FloatS2D    currentXYdata(ySize,xSize);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    GNUPlotSV  plotSV(plotFileName, title);
    if( savePngBool )
        plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
    else
        plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

    plotSV.SetXLabel(xLabel);
    plotSV.SetYLabel(yLabel);
    plotSV.SetGrid( showGridBool);
    plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData,currentXYdata,0);
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(inArray,currentXYdata,xyDataIdx);
    plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
    if( savePngBool )
        plotSV.DoPlot("/tmp/CalVector1Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
    else
        plotSV.DoPlot();
    plotSV.Close();

}// PlotXYArrayFloatS1D()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalVector1Port::DatalogErrorTerms(
                                            PinML msrPins,
                                            Array2DOfFloatS1D E00MagArray2DS1D, 
                                            Array2DOfFloatS1D E00PhaseArray2DS1D, 
                                            Array2DOfFloatS1D E11MagArray2DS1D, 
                                            Array2DOfFloatS1D E11PhaseArray2DS1D, 
                                            Array2DOfFloatS1D E10E01MagArray2DS1D, 
                                            Array2DOfFloatS1D E10E01PhaseArray2DS1D
                                            )

{
    if( TaskTrace ) cout << "---------------------------DatalogErrorTerms( "<< msrPins << ")----------------------- " << endl;

    PinM            msrPin;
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

    // Datalog

    for( UnsignedS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        msrPin = msrPins[pinIndex];
        GetDigitizerInfoString(msrPin, digInfoString);
        int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange-1] == false) continue;

            for( int m=0; m<MsrFreqs.GetSize(); m++ )
            {
                mHzindex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/1.0e6 )); if( mHzindex>7999 ) mHzindex=7999;
                // e00 magnitude
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex );
                GetTaskLimits ("E00_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E00_Magnitude,        rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E00MagArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                // e00 phase
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex );
                GetTaskLimits ("E00_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E00_Phase radians,    rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E00PhaseArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
                // e11 magnitude
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex );
                GetTaskLimits ("E11_Magnitude ", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E11_Magnitude,        rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E11MagArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                // e11 phase
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex );
                GetTaskLimits ("E11_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E11_Phase radians,    rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E11PhaseArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
                // e10e01 magnitude
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 5, 0, 0, 0, mHzindex );
                GetTaskLimits ("E10E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E10E01_Magnitude,     rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E10E01MagArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                // e10e01 phase
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 6, 0, 0, 0, mHzindex );
                GetTaskLimits ("E10E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "E10E01_Phase radians, rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
                TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, (FloatS)E10E01PhaseArray2DS1D[msrRange-1][pinIndex][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
            } // for each freq
        } // for( int msrRange
    } // for( UnsignedS pinIndex
} // DatalogErrorTerms()

bool RF32CalVector1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    bool rtnBool = true;

    if( RFDIAG.GetSetupResolved() )
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if( !ipinsIter.End() )
        {
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            StringS coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
            IO.Print(digInfoString, "DigSlot%iCh%i%s", slot, channel, coaxS );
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
} // GetDigitizerInfoString()

UDSTASK_CLASS(RF32CalVector1Port)


