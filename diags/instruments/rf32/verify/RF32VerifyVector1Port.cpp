// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32VerifyVector1Port.cpp
// Description: RF32 DCV source file
// 
#include <RunTimeData.hxx>

#include "RF32VerifyVector1Port.h"
#include "RF32VerifyTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/arrayManipulationSV.h"

using namespace DCV;
using namespace std;


void RF32VerifyVector1Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "SelectedPort", "0=All Ports, Num=Port.", IntS(0));
    AddCharParameter( "SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter( "SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    //AddCharParameter( "EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter( "EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
} 

void RF32VerifyVector1Port::TaskSetup()                // Hardware setup
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait( InitializeDelay );
    if(!using_sim) TIME.EnableSystemDelays();
}

void RF32VerifyVector1Port::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32VerifyVector1Port" );

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32 One-Port Vector Verify
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // open the AutoCalLoadBoard for use if it is not open
    if( AutoCalLbStatus!=RF_AUTOCAL_OK )
        throw TaskIncompleteException( "Auto Cal Loadboard Not Open" );

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
	RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    if(!using_sim) TIME.Wait( InitializeDelay );

    double t,t_total = 0.0;   
    timeval t0, t1;
    gettimeofday(&t0,NULL);

    char* rfVectorStdString = getenv("RF_VECTOR_STD");
    if( rfVectorStdString != NULL )
    {
        printf ("The RF_VECTOR_STD is: %s",rfVectorStdString);

        if (strcmp("OPEN", rfVectorStdString)==0)
        {
            AutoCalStd = RF_AUTOCAL_OPEN;
            AutoCalStdString = "Open";
        }
        else if (strcmp("SHORT", rfVectorStdString)==0)
        {
            AutoCalStd = RF_AUTOCAL_SHORT;
            AutoCalStdString = "Short";
        }
        else if (strcmp("50", rfVectorStdString)==0)
        {
            AutoCalStd = RF_AUTOCAL_50OHM;
            AutoCalStdString = "50ohm";
        }
        else // use 75 Ohm Std
        {
            AutoCalStd = RF_AUTOCAL_75OHM;
            AutoCalStdString = "75ohm";
        }

    }
    else
    {
        AutoCalStd = RF_AUTOCAL_75OHM;
        AutoCalStdString = "75ohm";
    }

    // determine the CalList of ports and frequencies from the CalObject
    if( TaskTrace ) cout << "GetPortList" << endl;
    if( getenv("RF32_DCV_VEC_DISABLE_FFF_FILTER") )
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, AutoCalStd, RF_FREQUENCY_LIST_PER_PORT_GROUP);
        cout << "\tFocus Frequency File filter is disabled.\n\tFrequencies below 300MHz and above 6GHz will not be filtered out.\n" << endl;
    }
    else
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_VECTOR, AutoCalStd, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow300MHzAbove6GHz);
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
    // loop through the ports
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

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

        ArrayOfFloatS1D GammaStdArrayS1D(numPins, complexS1D);
        ArrayOfFloatS1D MagStd75ohmArrayS1D(numPins, dataS1D);
        ArrayOfFloatS1D PhaseStd75ohmArrayS1D(numPins, dataS1D);
        Array2DOfFloatS1D GammaMeasArray2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
        Array2DOfFloatS1D MagData75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D PhaseData75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D MagError75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D MagError75ohmRawArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
        Array2DOfFloatS1D PhaseError75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);

        if( TaskTrace ) cout << "--------------------------- VrfVector1  msrPorts " << msrPins << ",  numberOfPorts " << numPins << ", freqList " << freqList << "----------------------- " << endl;

        // allow for selecting an individual path (skip non-selected paths)
        if (SelectedPort != 0  && !msrPins.HasIntersection(GetGabPin(SelectedPort)) ) continue;

        // Get port pin under cal
        if( TaskTrace ) cout << "\n--------------------------- VrfVector1  msrPins " << msrPins << ", freqList " << freqList << "----------------------- \n" << endl;

        if ( getenv("RF32_DCV_VEC_DEBUG_FFFMAPS") )	continue;

        // Check validity of measure pin
        if( !msrPins.ValidGroup() )
            throw TaskIncompleteException( msrPins.GetName()+" not valid" );

        // Define Setups
        if( TaskTrace ) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;

        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
        RF.DefineSetup("VectorSetup", msrPins, RF_MEASURE_VECTOR);
        RF.ResolveSetup("VectorSetup");
        if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

        if( RFDIAG.GetSetupResolved() == false )
            throw TaskIncompleteException( " Setup did not resolve" );

        PinML digitizerPins =  RFDIAG.GetDIGPins(msrPins);	// "DIGHSB1AP+DIGHSB1BP+DIGHSB2AP+DIGHSB2BP+DIGHSB3AP+DIGHSB3BP+DIGHSB4AP+DIGHSB4BP"
        if( TaskTrace )	cout << "Setup Resolved, msrPins=" << msrPins << ", digitizerPins="<< digitizerPins << endl;

        ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArrayS1D);

        // Connectect 75 OHM Standard once for each pin
        RF.ConnectAutoCalLoadBoard (msrPins, AutoCalStd);
        if( TaskTrace ) cout << "Connected ports "<< msrPins << " to 75 ohm standard via autocalibration fixture" << endl << endl;
        //TIME.Wait(100e-3);

        UnsignedS numLoops = capturesPerFreq*NumFreqs; 
        if( TaskTrace ) cout << "NumFreqs = " << NumFreqs << endl;
        if( TaskTrace ) cout << "numLoops = " << numLoops << endl;


        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
        if( TaskTrace ) cout << "GeneratorID = " << GeneratorID << endl;
        if( TaskTrace ) cout << "Generator " << UnsignedS(GeneratorID[SITE_1][0]) << endl;

        TerminateOutputsOfAllMuxes();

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

            if( TaskTrace ) cout << "SetMeasure1PortVector("<< msrPins << ", " << 6.0 -16.0*(msrRange-1) << ", " << MsrFreqs << ", 0.0, 512) " << endl;
            RF.SetMeasure1PortVector(msrPins, + 6.0 -16.0*(msrRange-1), MsrFreqs, 0.0, numUtps);
            if( TaskTrace ) cout << "RF.Prepare();"  << endl;
            RF.Prepare();
            if( TaskTrace ) cout << "RF.StartMeasure("<< msrPins << ");"  << endl;
            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
            TIME.Wait( SourceDelay );
            RF.StartMeasure(msrPins);
            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
            if( RFDumpTrace ) RFDIAG.Dump( BrickNum);
            FloatM2D data;
            //RF.ReadTimeDomain(msrPins, RF_DATA_RAW, data, UTL_VOID);
            //if( TaskTrace )
            //{
            //    for(int i = 0; i<data[SITE_1].GetSize() ; i++)
            //        cout << "data[SITE_1]["<<i<<"] " << data[SITE_1][i] << endl;
            //}
            FloatM2D s11;
            FloatM2D simDataM2D(msrPins.GetNumPins(),NumFreqs * 2, 0.1);
            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
            RF.Read1PortVector( msrPins, RF_VECTOR_CARTESIAN, s11, simDataM2D);
            if( TaskTrace ) cout << "RF.Read1PortVector("<< msrPins << ", RF_VECTOR_CARTESIAN, " << s11 << ", " <<  simDataM2D <<" );"  << endl;
            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
            for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex)
                GammaMeasArray2DS1D[msrRange-1][pinIndex] = s11[SITE_1][pinIndex];

        }// for( int msrRange

        // Set source to a low level
		if(  !using_sim )
			RFDIAG.SetSource (msrPins, RF_SRC_PATH_19, -100.0, 100e6);              

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Convert data from cartesian to polar form for datalogging and ploting
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        ConvertDataToPolarForm( 
                                msrPins, 
                                GammaStdArrayS1D,
                                GammaMeasArray2DS1D,
                                MagStd75ohmArrayS1D,
                                PhaseStd75ohmArrayS1D,
                                MagData75ohmArray2DS1D,
                                PhaseData75ohmArray2DS1D,
                                MagError75ohmArray2DS1D,
                                MagError75ohmRawArray2DS1D,
                                PhaseError75ohmArray2DS1D
                              );

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Datalog Error
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        DatalogError(
                     msrPins,
                     MagStd75ohmArrayS1D,
                     PhaseStd75ohmArrayS1D,
                     MagData75ohmArray2DS1D,
                     PhaseData75ohmArray2DS1D,
                     MagError75ohmArray2DS1D,
                     PhaseError75ohmArray2DS1D
                    );

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Plot mag and phase frequency response
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotFrequencyResponse(
                              msrPins,
                              MagStd75ohmArrayS1D,
                              PhaseStd75ohmArrayS1D,
                              MagData75ohmArray2DS1D,
                              PhaseData75ohmArray2DS1D,
                              MagError75ohmArray2DS1D,
                              PhaseError75ohmArray2DS1D
                             );

        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        // Save error term data for each port to arrays used for writing to file
        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

        if( TaskTrace ) cout << "Next Ports " << endl;
        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait( InitializeDelay );

    }// for( RFCalPortFreqList

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Write data file for offline analysis calFileDir
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //WriteErrorDataToFile( msrRange, IF_atten); TODO

    gettimeofday(&t1,NULL);
    t = ((t1.tv_sec+(t1.tv_usec/1e6)) - (t0.tv_sec+(t0.tv_usec/1e6)));   // Sec
    cout << "One Port Vector Verify time = " << t << endl << endl;

    // mark task end time
    EndTaskTimeTrace();


}// RF32VerifyVector1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32VerifyVector1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    //START DownConvert_Disconnect *********************************************** DDC
    //DownConvert_Disconnect();
    //END DownConvert_Disconnect *********************************************** DDC

    TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait( InitializeDelay);
    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void RF32VerifyVector1Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32VerifyVector1Port::GetCharParameters()
{
    DoSerialMeasure = true;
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

    // EnablePlotIncident
    //EnablePlotIncident =false;
    //if( !GetCharParameter ("EnablePlotIncident", EnablePlotIncident) )
    //{
    //    cout<<"Internal Error: Characaterization Parameter EnablePlotIncident not found" << endl;
    //}
    //if( UseOpToolOpVars ) { OpVarName = "VECTOR_RF_ENABLE_PLOT_INCIDENT"; EnablePlotIncident = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    //if( TaskTrace || EnablePlotIncident!=false) cout << "EnablePlotIncident = " << EnablePlotIncident <<  endl;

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
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector1Port::TerminateOutputsOfAllMuxes()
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
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each pin and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, ArrayOfFloatS1D& GammaStdArrayS1D)
{
    if( TaskTrace ) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( "<< msrPins << ")----------------------- " << endl;

    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex)
    {
        for( int i = 0; i < MsrFreqs.GetSize(); i++ )
        {
            FloatM testFreq = MsrFreqs[i];
            FloatM1D gammaCalFactor;
            RF.ReadAutoCalLoadBoardFactors (msrPins[pinIndex], AutoCalStd, testFreq, gammaCalFactor, UTL_VOID);
            GammaStdArrayS1D[pinIndex][2*i] = gammaCalFactor[SITE_1][0];
            GammaStdArrayS1D[pinIndex][2*i+1] = gammaCalFactor[SITE_1][1];
        } // for each freq
    } // for( IntS pinIndex 

} // ReadAutoCalLoadBoardCalFactors()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert S11 data from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector1Port::ConvertDataToPolarForm( 
                                                    PinML msrPins, 
                                                    ArrayOfFloatS1D GammaStdArrayS1D,
                                                    Array2DOfFloatS1D GammaMeasArray2DS1D,
                                                    ArrayOfFloatS1D& MagStd75ohmArrayS1D,
                                                    ArrayOfFloatS1D& PhaseStd75ohmArrayS1D,
                                                    Array2DOfFloatS1D& MagData75ohmArray2DS1D,
                                                    Array2DOfFloatS1D& PhaseData75ohmArray2DS1D,
                                                    Array2DOfFloatS1D& MagError75ohmArray2DS1D,
                                                    Array2DOfFloatS1D& MagError75ohmRawArray2DS1D,
                                                    Array2DOfFloatS1D& PhaseError75ohmArray2DS1D
                                                    )
{
    if( TaskTrace ) cout << "---------------------------ConvertDataToPolarForm()----------------------- " << endl;

    for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
    {
        if(IsMsrRangeSelected[msrRange-1] == false) continue;

        for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D Zact(NumFreqs,0.0);
            FloatS1D Zstd(NumFreqs,0.0);
            FloatS1D magStd75ohm(NumFreqs,0.0);
            FloatS1D phaseStd75ohm(NumFreqs,0.0);
            FloatS1D magData75ohm(NumFreqs,0.0);
            FloatS1D phaseData75ohm(NumFreqs,0.0);
            FloatS1D magError75ohm(NumFreqs,0.0);
            FloatS1D magError75ohmRaw(NumFreqs,0.0);
            FloatS1D phaseError75ohm(NumFreqs,0.0);
            FloatS1D gammaStd75ohm = GammaStdArrayS1D[pinIndex];
            FloatS1D gammaMeas75ohm = GammaMeasArray2DS1D[msrRange-1][pinIndex];

            for( int m=0; m<NumFreqs; m++ )
            {
                magData75ohm[m] = (gammaMeas75ohm[2*m]*gammaMeas75ohm[2*m]+gammaMeas75ohm[2*m+1]*gammaMeas75ohm[2*m+1])+1e-21;
                phaseData75ohm[m] = atan2(gammaMeas75ohm[2*m+1],gammaMeas75ohm[2*m]);

                magStd75ohm[m] = (gammaStd75ohm[2*m]*gammaStd75ohm[2*m]+gammaStd75ohm[2*m+1]*gammaStd75ohm[2*m+1]+1e-21);
                phaseStd75ohm[m] = atan2(gammaStd75ohm[2*m+1],gammaStd75ohm[2*m]);

                // Calculate figure of merit FOM = 10*log(Zact/Zstd)
                // Where Z = (1+Gamma)/(1-Gamma)*Z0 ; Z0 = 50ohms  // All measurements are in a 50ohm system
                Zact[m] = ((1+sqrt(magData75ohm[m]))/(1-sqrt(magData75ohm[m])))*50.0;
                Zstd[m] = ((1+sqrt(magStd75ohm[m]))/(1-sqrt(magStd75ohm[m])))*50.0;
                magError75ohm[m] = 10.0*log10(Zact[m]/Zstd[m]);  //Figure of Merit

            }

            // calculate magData75ohm in dB
            ArrayLog10(NumFreqs,magData75ohm,magData75ohm);
            ArrayScalarMultiply(NumFreqs,magData75ohm,10.0,magData75ohm);

            // calculate magStd75ohm in dB
            ArrayLog10(NumFreqs,magStd75ohm,magStd75ohm);
            ArrayScalarMultiply(NumFreqs,magStd75ohm,10.0,magStd75ohm);

            // calculate raw error
            ArraySubtraction(NumFreqs,magData75ohm,magStd75ohm,magError75ohmRaw);
            ArraySubtraction(NumFreqs,phaseData75ohm,phaseStd75ohm,phaseError75ohm);

            // Put data in arrays
            MagStd75ohmArrayS1D[pinIndex] = magStd75ohm;
            PhaseStd75ohmArrayS1D[pinIndex] = phaseStd75ohm;
            MagData75ohmArray2DS1D[msrRange-1][pinIndex] = magData75ohm;
            PhaseData75ohmArray2DS1D[msrRange-1][pinIndex] = phaseData75ohm;
            MagError75ohmArray2DS1D[msrRange-1][pinIndex] = magError75ohm;
            MagError75ohmRawArray2DS1D[msrRange-1][pinIndex] = magError75ohmRaw;
            PhaseError75ohmArray2DS1D[msrRange-1][pinIndex] = phaseError75ohm;

        }// for(int pinIndex
    }// for( IntS msrRange
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector1Port::PlotFrequencyResponse(
                                                  PinML msrPins,
                                                  ArrayOfFloatS1D MagStd75ohmArrayS1D,
                                                  ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
                                                  Array2DOfFloatS1D MagData75ohmArray2DS1D,
                                                  Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
                                                  Array2DOfFloatS1D MagError75ohmArray2DS1D,
                                                  Array2DOfFloatS1D PhaseError75ohmArray2DS1D
                                                  )
{
    // Arrays used for plotting
    ArrayOfFloatS1D MagData75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseData75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagError75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseError75ohmArrayS1D(MAX_NUM_MSR_RANGES);

    if( TaskTrace ) cout << "---------------------------PlotFrequencyResponse( "<< msrPins << ")----------------------- " << endl;

    for(int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        FloatS1D magStd75ohm = MagStd75ohmArrayS1D[pinIndex];
        FloatS1D phaseStd75ohm = PhaseStd75ohmArrayS1D[pinIndex];

        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
        {
            MagData75ohmArrayS1D[msrRange-1]    = MagData75ohmArray2DS1D[msrRange-1][pinIndex];    
            PhaseData75ohmArrayS1D[msrRange-1]  = PhaseData75ohmArray2DS1D[msrRange-1][pinIndex];  
            MagError75ohmArrayS1D[msrRange-1]   = MagError75ohmArray2DS1D[msrRange-1][pinIndex];    
            PhaseError75ohmArrayS1D[msrRange-1] = PhaseError75ohmArray2DS1D[msrRange-1][pinIndex];
        }// for( IntS msrRange

        if( EnableUnWrapPhase )
        {
            for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
            {
                if(IsMsrRangeSelected[msrRange-1] == false) continue;

                PhaseUnwrap(NumFreqs,PhaseData75ohmArrayS1D[msrRange-1],PhaseData75ohmArrayS1D[msrRange-1]);
                PhaseUnwrap(NumFreqs,PhaseError75ohmArrayS1D[msrRange-1],PhaseError75ohmArrayS1D[msrRange-1]);
                ArrayScalarMultiply(NumFreqs,PhaseError75ohmArrayS1D[msrRange-1],180.0/MLIB_PI,PhaseError75ohmArrayS1D[msrRange-1]);
            }// for( msrRange
            PhaseUnwrap(NumFreqs,phaseStd75ohm,phaseStd75ohm);
        }// if( EnableUnWrapPhase )

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  S11 75 Ohm Compare Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYCompareArrayOfFloatS1D(
                                      MagData75ohmArrayS1D,        // the  ArrayOfFloatS1D
                                      magStd75ohm,                   // FloatS1D compareArray
                                      "S11Mag"+AutoCalStdString+"ComparePort"+msrPins[pinIndex].GetText(), // plotFileName,
                                      "Mag Response vs Frequency, Port "+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                                      "Freq MHz",                    // XLabel,
                                      "dB",                          // YLabel,
                                      SystemIdentificationString,    // Series 0 description
                                      "S11 Mag "+AutoCalStdString+" Std",           // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                      "S11 Mag "+AutoCalStdString+" Meas",          // SeriesPrefix,
                                      "MsrRng",                      // SeriesPrefix,
                                      IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                      EnablePlotSave,                // save png file
                                      true,                          // Show Grid
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        PlotXYCompareArrayOfFloatS1D(
                                      PhaseData75ohmArrayS1D,           // the  ArrayOfFloatS1D
                                      phaseStd75ohm,                 // FloatS1D compareArray
                                      "S11Phase"+AutoCalStdString+"ComparePort"+msrPins[pinIndex].GetText(), // plotFileName,
                                      "Phase Response vs Frequency, Port "+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                                      "Freq MHz",                    // XLabel,
                                      "Rad",                         // YLabel,
                                      SystemIdentificationString,    // Series 0 description
                                      "S11 Phase "+AutoCalStdString+" Std",         // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                      "S11 Phase "+AutoCalStdString+" Meas",        // SeriesPrefix,
                                      "MsrRng",                      // SeriesPrefix,
                                      IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                                      EnablePlotSave,                // save png file
                                      true,                          // Show Grid
                                      0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                      );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  S11 Mag and Phase Error Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
                               MagError75ohmArrayS1D,    // the  ArrayOfFloatS1D
                               "S11MagErrorPort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Mag Error vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "dB",                          // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "S11 Mag Error",               // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

        PlotXYArrayOfFloatS1D(
                               PhaseError75ohmArrayS1D,     // the  ArrayOfFloatS1D
                               "S11PhaseErrorPort"+msrPins[pinIndex].GetText(), // plotFileName,
                               "Phase Response vs Frequency Port"+msrPins[pinIndex].GetText()+", "+SystemIdentificationString,    // plotTitle,
                               "Freq MHz",                    // XLabel,
                               "deg",                         // YLabel,
                               SystemIdentificationString,    // Series 0 description
                               "S11 Phase Error",             // SeriesPrefix,
                               "MsrRng",                      // SeriesPrefix,
                               IsMsrRangeSelected,            // Dimension Selection BoolS1D,
                               EnablePlotSave,                // save png file
                               true,                          // Show Grid
                               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                               );

    }// for(int pinIndex

}

void RF32VerifyVector1Port::PlotXYCompareArrayOfFloatS1D(
                                                          ArrayOfFloatS1D& inArray,         // the  ArrayOfFloatS1D
                                                          FloatS1D& compareToArray,           // FloatS1D compareArray
                                                          const StringS& plotFileName,        // plotFileName,
                                                          const StringS& title,               // plotTitle,
                                                          const StringS& xLabel,              // XLabel,
                                                          const StringS& yLabel,              // YLabel,
                                                          const StringS& seriesDescription,   // Series 0 description
                                                          const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
                                                          const StringS& seriesPrefix,        // SeriesPrefix,
                                                          const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                                          const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                                          const BoolS& savePngBool,           // save a plot in png file format
                                                          const BoolS& showGridBool,          // Show Grid
                                                          const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                          )
{

    IntS xyDataIdx;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS dim2Size = inArray[0].GetSize();

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for(UnsignedS i = 0; i < NumFreqs; ++i)
        xData[i] = MsrFreqs[i]/1e6;

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        ++ySize;    // keeps track of the number of series to plot
    }// for( UnsignedS dim1Option

    FloatS2D    compareXYdata(ySize,dim2Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    svRow2Column(xData,compareXYdata,0);
    svRow2Column(compareToArray,compareXYdata,1);
    xyDataIdx = 1;
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if( IsDim1Selected[dim1Option-1] == false ) continue;

        XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText();
        svRow2Column(inArray[dim1Option-1],compareXYdata,xyDataIdx);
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
            plotSV.DoPlot("/tmp/VrfVector1Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/VrfVector1Port_")+plotFileName+PlotFileCountString+"_"+SystemIdentificationStringNS+".txt");

} // PlotXYCompare3DArrayOfFloatS1D()

void RF32VerifyVector1Port::PlotXYArrayOfFloatS1D(
                                                ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
                                                const StringS& plotFileName,        // plotFileName,
                                                const StringS& title,               // plotTitle,
                                                const StringS& xLabel,              // XLabel,
                                                const StringS& yLabel,              // YLabel,
                                                const StringS& seriesDescription,   // Series 0 description
                                                const StringS& seriesPrefix,        // SeriesPrefix,
                                                const StringS& seriesDim1Prefix,    // SeriesPrefix,
                                                const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                                const BoolS& savePngBool,           // save a plot in png file format
                                                const BoolS& showGridBool,          // Show Grid
                                                const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                                )
{

    IntS xyDataIdx;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim2Size = inArray[0].GetSize();

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for(UnsignedS i = 0; i < NumFreqs; ++i)
        xData[i] = MsrFreqs[i]/1e6;

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    }// for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize,dim2Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    xyDataIdx = 0;
    XYheader[0] = title; // seriesDescription;
    svRow2Column(xData,currentXYdata,0);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix+" "+seriesDim1Prefix+dim1Option.GetText();
        svRow2Column(inArray[dim1Option-1],currentXYdata,xyDataIdx);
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
        plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
            plotSV.DoPlot("/tmp/VrfVector1Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/VrfVector1Port_")+plotFileName+"_"+SystemIdentificationStringNS+".txt");

} // PlotXY3DArrayOfFloatS1D()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32VerifyVector1Port::DatalogError(
                                         PinML msrPins,
                                         ArrayOfFloatS1D MagStd75ohmArrayS1D,
                                         ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
                                         Array2DOfFloatS1D MagData75ohmArray2DS1D,
                                         Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
                                         Array2DOfFloatS1D MagError75ohmArray2DS1D,
                                         Array2DOfFloatS1D PhaseError75ohmArray2DS1D
                                        )
{
    if( TaskTrace ) cout << "---------------------------DatalogError( "<< msrPins << " )----------------------- " << endl;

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
                // magError75ohmRaw = magData75ohm - magStd75ohm
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex );
                GetTaskLimits ("Mag75ohmFigureOfMerit", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Mag"+AutoCalStdString+"FigureOfMerit,   rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
				FloatS magError75ohm = MagError75ohmArray2DS1D[msrRange-1][pinIndex][m];
				TaskPass &= pDatalogger->DLog( dlogTestID, 
											   msrPin, 
											   magError75ohm, 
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
                    FloatS magData = MagData75ohmArray2DS1D[msrRange-1][pinIndex][m];
                    FloatS magStd  = MagStd75ohmArrayS1D[pinIndex][m];
                    StringS dlogMessage =         StringS("                                      MagData"+AutoCalStdString+" = ") + magData.GetText() + StringS(" dB\n")
                                                + StringS("                                      MagStd"+AutoCalStdString+"  = ") + magStd.GetText() + StringS(" dB\n");
                    pDatalogger->DLogTestMessage( 0, dlogMessage );
                }
                // phaseError75ohm = PhaseData75ohmArrayS1D[msrRange-1] - phaseStd75ohm
                dlogTestID = GetDlogTestID( 0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex );
                GetTaskLimits ("PhaseError"+AutoCalStdString+"", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "PhaseError"+AutoCalStdString+" radians, rng%i, %s, %iMHz", UnsignedS( msrRange), digInfoString, UnsignedS( static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/FloatS(1e6))) ) );
				FloatS phaseError75ohm = PhaseError75ohmArray2DS1D[msrRange-1][pinIndex][m];
				TaskPass &= pDatalogger->DLog( dlogTestID, 
											   msrPin, 
											   phaseError75ohm, 
											   expected, 
											   expected+loTol, 
											   expected+hiTol, 
											   displayScaling, 
											   DLOG_UNIT_NONE, 
											   commentString, 
											   numDigits, 
											   STDF_RATIO_LINEAR );
                if( ExpandedDatalog==true )
                {
                    FloatS phaseData = PhaseData75ohmArray2DS1D[msrRange-1][pinIndex][m];
                    FloatS phaseStd  = PhaseStd75ohmArrayS1D[pinIndex][m];
                    StringS dlogMessage =         StringS("                                      PhaseData"+AutoCalStdString+" = ") + phaseData.GetText() + StringS(" radians\n")
                                                + StringS("                                      PhaseStd"+AutoCalStdString+"  = ") + phaseStd.GetText() + StringS(" radians\n");
                    pDatalogger->DLogTestMessage( 0, dlogMessage );
                }
            }// for each freq
        }// for( int msrRange
    }// for( UnsignedS pinIndex

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortIsTested - checks that the port is tested, returns true if tested, otherwise returns false and adds the port to the set of tested ports
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RF32VerifyVector1Port::PortIsTested( PinM msrPin)
{
    PortNameString p1( (const char *)msrPin.GetName() );

    if(TestedPortSet.count(p1)>0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortSet.insert(p1);   // insert pair to be tested
        return false;    // return false so that pair is tested
        //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }
}// PortPairIsTested

bool RF32VerifyVector1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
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

UDSTASK_CLASS(RF32VerifyVector1Port)


