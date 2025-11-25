// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: David Goddard
// Date: Feb 22, 2016
// File: RF32CalSwept2Port.cpp
// Description: RF32 DCV source file
// 
#include <RunTimeData.hxx>

#include "RF32CalSwept2Port.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"

using namespace DCV;


void RF32CalSwept2Port::InitParams()               // Used to initialize Task data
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

void RF32CalSwept2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-6);
    //TIME.EnableSystemDelays();

}

void RF32CalSwept2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if((!using_sim) && ( TaskSetupPassed==false )) return;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32CalSwept2Port" );

    // Exit if no DIGHB or AWGs installed
    if ( (!IsDIGHB || !SWGsAreInstalled) && !using_sim) 
    {
        for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); ++brickNum)
        {
            if( !IsDIGHB )
            {
                TaskPass &= pDatalogger->DLogPassMessage(RFDIAG.GetBrickSlot( (RF_BRICK)brickNum), brickNum, 0, "Exit: No DIGHBs Insalled for RF32 Brick", "");
            }
            else
            {
                TaskPass &= pDatalogger->DLogPassMessage(RFDIAG.GetBrickSlot( (RF_BRICK)brickNum), brickNum, 0, "Exit: No AWGs Insalled for RF32 Brick", "");
            }
        }
        return;
    }

    // Exit if no DIGHB installed
    if (!IsDIGHB  && !using_sim) 
    {
        TaskPass &= pDatalogger->DLogPassMessage( -1, 0, 0, "Exit: No DigHB Insalled.", "");
        return;
    }

    // Get Characterization Parameters
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRF32CalObj->LoadEngineeringCalMode( RF_ENG_CAL_SERIAL );  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // RF32 Two-Port Swept Cal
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
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_SWEPT, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); 
        cout << "\tFocus Frequency File filter is disabled.\n\tFrequencies below 100MHz and above 6GHz will not be filtered out.\n" << endl;
    }
    else
    {
        pCalList = pRF32CalObj->GetPortList(RF_MEASURE_SWEPT, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveBelow100MHzAbove6GHz); 
    }
    UnsignedS numPinSets = pCalList->size();
    if( TaskTrace ) cout << "numPinSets = " << numPinSets <<  endl;
    if( numPinSets<1 )
        throw TaskIncompleteException( "Cal Port List Has No Ports" );

    IntS numPorts = numPinSets;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    FloatS sampleFreq = 3.2e6;
    FloatS IFfreq = 300e3; //200.0e3;
    UnsignedS CaptureSize = 32;
    UnsignedS complexData = 2;
    UnsignedS capturesPerFreq = 2;
    UnsignedS numUtps = SelectedNumUTPs;
    FloatS captureTime = ((double)(CaptureSize*numUtps)/sampleFreq);
    FloatS utpTime = ((double)(CaptureSize)/sampleFreq);
    FloatS ddcStagesDelay = 30e-6; // delay for 6 stages of decimation in HBIRD
    FloatS captureWait = utpTime * (numUtps+1) + ddcStagesDelay;
    if( TaskTrace ) cout << "captureTime = " << captureTime << endl;
    if( TaskTrace ) cout << "utpTime = " << utpTime << endl;
    if( TaskTrace ) cout << "captureWait = " << captureWait << endl;

    int digM = (int)(CaptureSize*IFfreq/sampleFreq); 
    int digN    = CaptureSize*complexData;
    if( TaskTrace ) cout << "digM(num cycles/UTP) = " << digM << endl;
    if( TaskTrace ) cout << "digN(num samples/UTP) = " << digN << endl;

    FloatS srcLevel;
    FloatS IF_atten = 0.0;

    FloatS fddsMin = 300e3;                     // Minimum SWG frequency (not including 0.0 Hz)
    FloatS stepFreq = 500e3; //100e3;
    FloatS fddsMax = 100e6;                     // Maximum SWG frequency
    NumFreqSteps = static_cast<unsigned int>(static_cast<int>(fddsMax/stepFreq))+1; //2; // Number of frequency steps involved in programming SWG +1 for DC                 
    NumFreqs = NumFreqSteps*2-1;              // Number of frequencies in each band including center frequency
    MsrFreqs.Resize(NumFreqs,SV_CONTENT_LOSE);          
    if( TaskTrace ) cout << "NumFreqSteps = " << NumFreqSteps << endl;
    if( TaskTrace ) cout << "NumFreqs = " << NumFreqs << endl;
    if( TaskTrace ) cout << "fddsMax = " << fddsMax << endl;
    if( TaskTrace ) cout << "stepFreq = " << stepFreq << endl;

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
        FloatS1D CenterFreqs = freqList[SITE_1];
        NumCenterFreqs = CenterFreqs.GetSize();  // Number of center frequencies returned from GetPortList
        msrPin = msrPorts[0]; 
        msrPairedPin = msrPairedPorts[0]; 
        columns += 1;  // sets indexing for output data files
        if( SelectedPort!=0  && msrPin.GetName()!="RF32_"+SelectedPort.GetText() ) continue;

        UnsignedS numberOfPorts = msrPorts.GetNumPins();
        if( TaskTrace ) cout << "--------------------------- CalSwept2  msrPorts " << msrPorts << ", msrPairedPorts " << msrPairedPorts << ", numberOfPorts " << numberOfPorts << ", CenterFreqs " << CenterFreqs << " ----------------------- " << endl;

        if( PortPairInSet(msrPin, msrPairedPin) ) continue; 

        // allow for selecting an individual path (skip non-selected paths)
        PinML mpins = msrPin.GetText()+"+"+msrPairedPin.GetText();  // pins for measuring with digitizer

        // Define Setups for msrPin 
        if( TaskTrace ) cout << "\n--------------------------- CalSwept2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", CenterFreqs " << CenterFreqs << " ----------------------- \n" << endl;

        if ( getenv("RF32_DCV_VEC_DEBUG_FFFMAPS") )	continue;

        // Check validity of measure pin
        if( !mpins.ValidGroup() )
            throw TaskIncompleteException( mpins.GetName()+" are not valid" );

        Set_Brick_PortModule_PortPath_Variables(mpins);

        // Loop over center frequencies returned from GetPortList
        for( int i = 0; i < NumCenterFreqs; i++ )
        {
            FloatS centerFreq = CenterFreqs[i]; 

            // Populate MsrFreqs array for the band of frequencies around the center frequency
            int fIdx = 0;
            for(FloatS msrFreq = centerFreq-fddsMax; msrFreq <= centerFreq+fddsMax && fIdx < NumFreqs; msrFreq += stepFreq)
            {
                // remove holes for freq step < fddsMin
                //if (msrFreq > (centerFreq-fddsMin) &&  msrFreq < (centerFreq+fddsMin) && msrFreq != centerFreq)
//                    continue;

                MsrFreqs[fIdx++] = msrFreq;
            }

            ResizeAndInitializeStructuredVarables(numPorts, NumFreqs, complexData, capturesPerFreq);
            ReadAutoCalLoadBoardCalFactors( mpins);

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Digitizer Option
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            IsDigOptionSelected.Resize(MAX_NUM_DIG_OPTIONS, false, SV_CONTENT_LOSE);  // Set to true if it is an option and it is selected
            for( UnsignedS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; ++digitizerOption )
            {
                BoolS IsDigitizerSettled = false;

                if( TaskTrace ) cout << "NumberofDigitizers = " << RFDIAG.GetNumDIGs() << endl;
                if( TaskTrace ) cout << "digitizerOption = " << digitizerOption << endl;

                // Define Setups for source pins
                if( TaskTrace ) cout << "---------------------------Define Setup " << mpins << "----------------------- " << endl;

                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                RF.DefineSetup("SweptSetup", msrPin, RF_SOURCE_MOD, RF_GEN_SHARED);
                RFDIAG.DefineSetup("SweptSetup", msrPin, RF_MEASURE, RF_DIG_SAME_BOARD, digitizerOption);
                RF.DefineSetup("SweptSetup", msrPairedPin, RF_SOURCE_MOD, RF_GEN_SHARED);
                RF.DefineSetup("SweptSetup", msrPairedPin, RF_MEASURE, RF_DIG_SAME_BOARD);
                RF.ResolveSetup("SweptSetup");
                if( RFDIAG.GetSetupResolved() == false ) continue;
                if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                IsDigOptionSelected[digitizerOption-1] = true;

                PinML awgPins =  RFDIAG.GetAWGPins(mpins, RF_MODULATION_I, RF_TONE_1);	
                PinML digPins =  RFDIAG.GetDIGPins(mpins);	
                if( TaskTrace )	cout << "Setup Resolved, mpins= " << mpins << ", awgPins= "<< awgPins  << ", digPins= "<< digPins << endl;

                UnsignedS numLoops = capturesPerFreq*NumFreqs; 
                if( TaskTrace ) cout << "NumFreqs = " << NumFreqs << endl;
                if( TaskTrace ) cout << "numLoops = " << numLoops << endl;


                RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin); // TODO: 
                if( TaskTrace ) cout << "GeneratorID = " << GeneratorID << endl;
                if( TaskTrace ) cout << "Generator " << UnsignedS(GeneratorID[SITE_1][0]) << endl;

                SetupAndStartSWG(mpins, "Wave"); 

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

// ********** NOT NEEDED **********
// trying to remove spike from LO mux termination
//RF_BRICK brick; 
//RF_MODULE module;
//for (int pin_index = 0 ; pin_index < mpins.GetNumPins() ; pin_index++)
//{
//  GetBrickAndModule(mpins[pin_index], brick, module);
//  RFDIAG.SetPortRcvIF(brick, module, RF_PORT_DIPLEXER_200MHZ, 31.75, RF_PORT_FILTER_LP_200MHZ);
//}

                            TerminateOutputsOfAllMuxes();

                            // set source to low level before measure setup
                            if( msrDirection == RF_MEAS_DIRECTION_FORWARD )
                            {
                                RFDIAG.SetSource (msrPin, RF_SRC_PATH_19, -60.0, centerFreq);              
                            }
                            else
                            {
                                RFDIAG.SetSource (msrPairedPin, RF_SRC_PATH_19, -60.0, centerFreq);
                            }

                            // setup measure

                            SetupForMeasure(mpins, msrRange, msrDirection, centerFreq, IFfreq);

                            // setup source level using path 19
                            if( RFDumpTrace && i==0  ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                            FloatS srcLevel = 8.0 -16.0*(msrRange-1); // use this for a calibrated source
                            if( msrDirection == RF_MEAS_DIRECTION_FORWARD )
                            {
                                RFDIAG.SetSource (msrPin, RF_SRC_PATH_19, srcLevel, centerFreq);              
                            }
                            else
                            {
                                RFDIAG.SetSource (msrPairedPin, RF_SRC_PATH_19, srcLevel, centerFreq);
                            }
                            if( RFDumpTrace && i==0  ) RFDIAG.SetDebug(RF_DEBUG_OFF);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // setup digitizer for down conversion and for UTP coherent triggering via the tester sequencer with the number of loops equal to the number of frequencies*2 (one incident path and one reflect path)
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            //START DownConvert Setup Digitizer for frequency loop ******************************** DDC
                            //FloatS IFfreq = 200e6;
                            //FloatS sampleFreq = 3.2e6;
                            //UnsignedS numUtps = 512;
                            //UnsignedS capturesPerLoop = 2;
                            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_INFO);
                            PinML pin = msrPin;
                            PinML paired_pin = msrPairedPin;
                            DownConvert_Connect( mpins);
                            DownConvert_SetupForLooping( rfMeasurePath, mpins/*paired_pin*/, NumFreqSteps, capturesPerFreq, IFfreq, sampleFreq, numUtps, CaptureSize, true, true, true );
                            if( RFDumpTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);
                            //END DownConvert Setup Digitizer for frequency loop ******************************** DDC

                            // check overrange
                            BoolM1D overrange;
                            RF.ReadDigitizerOverrangeFlag(mpins, overrange, UTL_VOID);
                            if (overrange.AnyEqual(true))
                            {
                                int overRangeCount = 0;
                                for(int i=0; i < overrange.GetSize(); ++i)
                                {              
                                    if (overrange[i] == true )
                                        ++overRangeCount;
                                }
                                //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                                cout << "OVERRANGE Before Frequency loop : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << endl;

                                // clear the ovr flag
                                for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                {
                                    DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                }
                            }

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // For each frequency capture incident and reflected measurements into digitizer memory
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            for( int freqStep = NumFreqSteps-1; freqStep >= 0; freqStep-- )
                            {
                                // Each modulated frequency has half the energy of the carrier frequency so we need to 
                                // knock down the center frequency by 6dB by setting the digital gain of the AWG to 0.5
                                FloatM awgDspGain = RF.GetAWGGain (mpins[0], DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
                                if( freqStep == 0 && awgDspGain!=0.3 )
                                {
                                    RF.SetAWGGain(mpins, 0.2, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
                                }
                                else if( freqStep > 0 ) 
                                {
                                    double gain = 0.67 * (1.0 - 0.45 * ((double)((NumFreqSteps-1) - freqStep) / (double)(NumFreqSteps-1)) );
                                    RF.SetAWGGain(mpins, gain, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1);
                                }
                                if( TaskTrace ) cout <<" AwgGetDigitalGain I  : " << RF.GetAWGGain (mpins, DSP_DIGITAL_GAIN, RF_MODULATION_I, RF_TONE_1) << endl;

                                // Get and Set the DDC and SWG tuning words for a single frequency in the swept S-Parameter Freq Plan
                                SetTuningWords(freqStep, awgPins, digPins);

                                if( freqStep<5 && TaskTrace) 
                                {
                                    cout << "freqStep  \t" <<  freqStep << endl;
                                }

                                if( RFDumpTrace && i==0  ) RFDIAG.SetDebug(RF_DEBUG_INFO);

                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // setup measure
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                SetupReceivePaths( msrDirection );
                                if(!using_sim) TIME.Wait( ReflectDelay );

                                if( RFDumpTrace && i==0 ) RFDIAG.Dump( BrickNum);

                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // Generate 1st trigger
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                RFDIAG.GenerateTrigger(mpins);
//                                    ForceTrigger(mpins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                                if( TaskTrace && i==0 ) cout << "---------------------------Generate 1st trigger " << mpins << "----------------------- " << endl;

                                if(!using_sim) TIME.Wait(captureWait);  // trigger resolution is 1utp

                                // Check OVERRANGE flag
                                RF.ReadDigitizerOverrangeFlag(mpins, overrange, UTL_VOID);
                                if (overrange.AnyEqual(true))
                                {
                                    int overRangeCount = 0;
                                    for(int i=0; i < overrange.GetSize(); ++i)
                                    {              
                                        if (overrange[i] == true )
                                            ++overRangeCount;
                                    }
                                    //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                                    cout << "OVERRANGE After INCIDENT trigger in Frequency loop freqStep : " << freqStep << " , mpins : " << mpins << " , msrRange : " << msrRange << " , OverRangeCount : " << overRangeCount << ", " << overrange << endl;

                                    // clear the ovr flag
                                    for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                    {
                                        DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                    }
                                }

                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // switch to reflected receive path
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                SwitchToReflected( msrDirection );
                                if(!using_sim) TIME.Wait( ReflectDelay );

                                if( RFDumpTrace && i==0 ) RFDIAG.Dump( BrickNum);

                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                // Generate 2nd trigger
                                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                                if( RFDumpTrace && i==0 ) cout << "---------------------------Generate 2nd trigger " << mpins << "----------------------- " << endl;

                                RFDIAG.GenerateTrigger(mpins);
//                                ForceTrigger(mpins);   //Force the trigger to happen now by reading a test registerin the DigHsb
                                if(!using_sim) TIME.Wait(captureWait);

                                // Check OVERRANGE flag
                                RF.ReadDigitizerOverrangeFlag(mpins, overrange, UTL_VOID);
                                if (overrange.AnyEqual(true))
                                {
                                    int overRangeCount = 0;
                                    for(int i=0; i < overrange.GetSize(); ++i)
                                    {              
                                        if (overrange[i] == true )
                                            ++overRangeCount;
                                    }
                                    //throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
                                    cout << "OVERRANGE After REFLECTED trigger in Frequency loop freqStep : " << freqStep << " , mpins : " << mpins << " , msrRange : " << msrRange << " , OverRangeCount : " << overRangeCount << ", " << overrange << endl;

                                    // clear the ovr flag
                                    for(int pdex = 0; pdex < digPins.GetNumPins(); ++pdex)
                                    {
                                        DSPDIAG.Write(digPins[pdex], 0x500, 1);
                                    }
                                }

                            }// For each frequency

// trying to remove spike from LO mux termination
//RF_BRICK brick; 
//RF_MODULE module;
//for (int pin_index = 0 ; pin_index < mpins.GetNumPins() ; pin_index++)
//{
//  GetBrickAndModule(mpins[pin_index], brick, module);
//  RFDIAG.SetPortRcvIF(brick, module, RF_PORT_DIPLEXER_200MHZ, 31.75, RF_PORT_FILTER_LP_200MHZ);
//}

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Read back data from digitizer memory
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            ReadDataFromDigitizer(mpins, capturesPerFreq, complexData, NumFreqs, digN, k, msrDirection);

                        } // for each msrDirection

                    }// For each Standard

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Calculate the error term matrix
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    CalculateErrorTerms( mpins, digitizerOption, msrRange, NumFreqs);

                    //--------------------------------------------------------------------------------------------------
                    // Set Swept Calibration factors
                    //-------------------------------------------------------------------------------------------------
                    // Set functions for Swept cal:
                    // RF32_SWEPT_TWO_PORT_ERROR_TERM,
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
                    for( int m=0; m<MsrFreqs.GetSize(); m++ )
                    {
                        calFreq[SITE_1][0] = MsrFreqs[m];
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


                        pRF32CalObj->Set(RF32_SWEPT_TWO_PORT_ERROR_TERM, msrPin, msrPairedPin, RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RFDIAG.GetDIGPins(msrPin), calFreq, CalValues); // TODO RFDIAG.GetDIGPins(msrPin)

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

                        pRF32CalObj->Set(RF32_SWEPT_TWO_PORT_ERROR_TERM, msrPairedPin, msrPin, RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1)), RFDIAG.GetDIGPins(msrPairedPin), calFreq, CalValues); // TODO RFDIAG.GetDIGPins(msrPin)

                    }

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Convert error terms from cartesian to polar form for datalogging and ploting
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    ConvertErrorTermsToPolarForm( digitizerOption, msrRange, NumFreqs);

                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Datalog Error Terms
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    DatalogErrorTerms(msrPin, msrPairedPin, digitizerOption, msrRange, MsrFreqs);

                }// for( int msrRange

                //START DownConvert_Disconnect *********************************************** DDC
                DownConvert_Disconnect();
                //END DownConvert_Disconnect *********************************************** DDC

            }// for( UnsignedS digitizerOption

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Plot mag and phase frequency response
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            PlotErrorTermsFrequencyResponse( msrPin, msrPairedPin, NumFreqs);

            if( TaskTrace ) cout << "Next Ports " << endl;
            RF.Initialize(RF_INITIALIZE_PARTIAL);
            if(!using_sim) TIME.Wait( 3e-3 );

        } // for( int i = 0; i < NumCenterFreqs;

    }// for( RFCalPortFreqList

    gettimeofday(&t1,NULL);
    t = ((t1.tv_sec+(t1.tv_usec/1e6)) - (t0.tv_sec+(t0.tv_usec/1e6)));   // Sec
    cout << "Two Port Swept Calibration time for "+columns.GetText()+" ports = " << t << endl << endl;

    // Save Cal Factors
    pRF32CalObj->Save(); 

    // mark task end time
    EndTaskTimeTrace();

}// RF32CalSwept2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalSwept2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // DownConvert_Disconnect(); causes Critical Error: Pins not found in current setup

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-6 );
    //TIME.DisableSystemDelays();
    if( TaskTrace ) RFDIAG.SetDebug(RF_DEBUG_OFF);

    // restore calmode
    pRF32CalObj->LoadEngineeringCalMode( PreviousCalMode);

}

void RF32CalSwept2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32CalSwept2Port::GetCharParameters()
{
    //DoSerialMeasure = true;
    calFileDir = "/tmp";

    // SelectedPort
    SelectedPort = 0;
    if( !GetCharParameter ("SelectedPort", SelectedPort) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedPort not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_SELECTED_PORT"; SelectedPort = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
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
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_SELECTED_MSR_RANGE"; SelectedMsrRange = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedMsrRange<0 || SelectedMsrRange>3 ) SelectedMsrRange = 0;

    if( TaskTrace || SelectedMsrRange!=0) cout << "SelectedMsrRange = " << SelectedMsrRange <<  endl;

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if( !GetCharParameter ("SelectedNumUTPs", SelectedNumUTPs) )
    {
        cout<<"Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_SELECTED_NUM_UTPS"; SelectedNumUTPs = GetInt_OpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( SelectedNumUTPs<1 || SelectedNumUTPs>512 ) SelectedNumUTPs = 100;

    if( TaskTrace || SelectedNumUTPs!=512) cout << "SelectedNumUTPs = " << SelectedNumUTPs <<  endl;

    // EnablePlotIncident
    EnablePlotIncident = false;
    if( !GetCharParameter ("EnablePlotIncident", EnablePlotIncident) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotIncident not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_ENABLE_PLOT_INCIDENT"; EnablePlotIncident = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotIncident!=false) cout << "EnablePlotIncident = " << EnablePlotIncident <<  endl;

    // EnablePlot
    EnablePlot = false;
    if( !GetCharParameter ("EnablePlot", EnablePlot) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_ENABLE_PLOT_DIG"; EnablePlot = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnablePlot!=false) cout << "EnablePlot = " << EnablePlot <<  endl;

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if( !GetCharParameter ("EnableUnWrapPhase", EnableUnWrapPhase) )
    {
        cout<<"Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_ENABLE_UNWRAP_PHASE"; EnableUnWrapPhase = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnableUnWrapPhase!=false) cout << "EnableUnWrapPhase = " << EnableUnWrapPhase <<  endl;

    // EnablePlotSave
    EnablePlotSave = false;
    if( !GetCharParameter ("EnablePlotSave", EnablePlotSave) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_ENABLE_PLOT_SAVE"; EnablePlotSave = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    if( TaskTrace || EnablePlotSave!=false) cout << "EnablePlotSave = " << EnablePlotSave <<  endl;

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if( !GetCharParameter ("EnablePlotFileCounter", EnablePlotFileCounter) )
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    if( UseOpToolOpVars ) { OpVarName = "SWEPT_RF_ENABLE_PLOT_FILE_COUNTER"; EnablePlotFileCounter = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace || EnablePlotFileCounter!=false) cout << "EnablePlotFileCounter = " << EnablePlotFileCounter <<  endl;

} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resize and initialize static structured varables
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS NumFreqs, UnsignedS complexData, UnsignedS capturesPerFreq)    
{
    if( TaskTrace ) cout << "---------------------------ResizeAndInitializeStructuredVarables( "<< numPorts << ", " << NumFreqs << ", " << complexData << ", " << capturesPerFreq << ")----------------------- " << endl;
    e00.Resize(NumFreqs*2);
    e11.Resize(NumFreqs*2);
    e10e01.Resize(NumFreqs*2);
    e10e32.Resize(NumFreqs*2);
    e30.Resize(NumFreqs*2);
    e22.Resize(NumFreqs*2);

    e33.Resize(NumFreqs*2);
    e11r.Resize(NumFreqs*2);
    e22r.Resize(NumFreqs*2);
    e23e32.Resize(NumFreqs*2);
    e23e01.Resize(NumFreqs*2);
    e03.Resize(NumFreqs*2);
    deltaSstd.Resize(NumFreqs*2);
    S11std.Resize(NumFreqs*2);
    S21std.Resize(NumFreqs*2);
    S12std.Resize(NumFreqs*2);
    S22std.Resize(NumFreqs*2);

    S11meas.Resize(NumFreqs*2);
    S21meas.Resize(NumFreqs*2);
    S12meas.Resize(NumFreqs*2);
    S22meas.Resize(NumFreqs*2);

    magS11meas.Resize(NumFreqs,0.0);
    phaseS11meas.Resize(NumFreqs,0.0);
    magS21meas.Resize(NumFreqs,0.0);
    phaseS21meas.Resize(NumFreqs,0.0);
    magS12meas.Resize(NumFreqs,0.0);
    phaseS12meas.Resize(NumFreqs,0.0);
    magS22meas.Resize(NumFreqs,0.0);
    phaseS22meas.Resize(NumFreqs,0.0);

    magS11std.Resize(NumFreqs,0.0);
    phaseS11std.Resize(NumFreqs,0.0);
    magS21std.Resize(NumFreqs,0.0);
    phaseS21std.Resize(NumFreqs,0.0);
    magS12std.Resize(NumFreqs,0.0);
    phaseS12std.Resize(NumFreqs,0.0);
    magS22std.Resize(NumFreqs,0.0);
    phaseS22std.Resize(NumFreqs,0.0);

    magE22.Resize(NumFreqs,0.0);
    phaseE22.Resize(NumFreqs,0.0);
    magE10E32.Resize(NumFreqs,0.0);
    phaseE10E32.Resize(NumFreqs,0.0);
    magE11r.Resize(NumFreqs,0.0);
    phaseE11r.Resize(NumFreqs,0.0);
    magE23E01.Resize(NumFreqs,0.0);
    phaseE23E01.Resize(NumFreqs,0.0);

    // plot variables
    xData.Resize(NumFreqs,SV_CONTENT_LOSE);
    yData.Resize(NumFreqs,SV_CONTENT_LOSE);

    currentXYdata.Resize(2,NumFreqs,SV_CONTENT_LOSE);  // XY plot series    
    XYheader.Resize(2,"");

    // x-axis indices
    for(UnsignedS i = 0; i < NumFreqs; ++i)
        xData[i] = MsrFreqs[i]/1e6;

    compareXYdata.Resize(3,NumFreqs,SV_CONTENT_LOSE);  // XY plot series per port 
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
void RF32CalSwept2Port::Set_Brick_PortModule_PortPath_Variables(PinML mpins)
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
void RF32CalSwept2Port::TerminateOutputsOfAllMuxes()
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
void RF32CalSwept2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if( TaskTrace ) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( "<< mpins << ")----------------------- " << endl;

    for (int i = 0; i < NumFreqs; i++)
    {
        FloatM testFreq = MsrFreqs[i];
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
        if( TaskTrace ) cout << testFreq[SITE_1] << "\t" << S21std[2*i] << "\t" << S21std[2*i+1] << endl;

    }
} // ReadAutoCalLoadBoardCalFactors


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup measure
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::SetupForMeasure(PinML mpins, int msrRange, RFMeasDirModeS msrDirection, FloatS testFreq, FloatS IFfreq)
{
    if( TaskTrace ) cout << "---------------------------SetupForMeasure( "<< mpins << ", " << testFreq << ", " << IFfreq << ")----------------------- " << endl;

    // setup measure level
    RFRcvPathS rfMeasurePath = RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1));

    //double maxMeasLevel = 2.0 -16.0*(msrRange-1);
    double maxMeasLevel = RFDIAG.GetMeasureMaxLevel( rfMeasurePath, testFreq);

    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        RFDIAG.SetMeasureUser (mpins[0], rfMeasurePath, RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 100e6, 200e6, RF_IF_PATH_THRU);
        RFDIAG.SetMeasureUser (mpins[1], rfMeasurePath, RF_REFLECTED, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 100e6, 200e6, RF_IF_PATH_THRU);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        RFDIAG.SetMeasureUser (mpins[0], rfMeasurePath, RF_REFLECTED, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 100e6, 200e6, RF_IF_PATH_THRU);
        RFDIAG.SetMeasureUser (mpins[1], rfMeasurePath, RF_INCIDENT, maxMeasLevel, testFreq, -IFfreq, RF_FILTER_LOW_PASS, 100e6, 200e6, RF_IF_PATH_THRU);
    }

}// SetupForMeasure()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup port and paired-port recieve path couplers, mearure direction (forward/reverse), reflected output DSA set to 4 dB
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::SetupReceivePaths( RFMeasDirModeS msrDirection )
{
    if( TaskTrace ) cout << "---------------------------SetupReceivePaths( " << msrDirection << ")----------------------- " << endl;

    
    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_INCIDENT, 4.0, false);
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 31.75, false);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_INCIDENT, 4.0, false);
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 31.75, false);
    }
} // SwitchReceivePaths()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup port and paired-port recieve path couplers, mearure direction (forward/reverse), reflected output DSA set to 4 dB
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::SwitchToReflected( RFMeasDirModeS msrDirection )
{
    if( TaskTrace ) cout << "---------------------------SwitchToReflected( " << msrDirection << ")----------------------- " << endl;

    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        RFDIAG.SetPortRcvInput(BrickNum, PortModuleNum, PortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 4.0, false);
    }
    else // msrDirection == RF_MEAS_DIRECTION_REVERSE
    {
        RFDIAG.SetPortRcvInput(PairedBrickNum, PairedPortModuleNum, PairedPortModulePortNum, RF_PORT_RCV_MODE_REFLECTED, 4.0, false);
    }
} // SwitchReceivePaths()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::ReadDataFromDigitizer(PinML msrPins, UnsignedS capturesPerFreq, UnsignedS complexData, UnsignedS NumFreqs, int digN, IntS stdIndex, RFMeasDirModeS msrDirection)
{
    if( TaskTrace ) cout << "---------------------------ReadDataFromDigitizer( "<< msrPins << ", capturesPerFreq " << capturesPerFreq << ", NumFreqs " << NumFreqs << ", digN=" << digN << ", stdIndex=" << stdIndex << ", msrDirection=" << msrDirection << ")----------------------- " << endl;

    int centerFreqIdx = NumFreqs-1;
    int bin0Idx = 0;
    int bin1Idx = 2;
    int binM3Idx = 54; //22; //58;
    PinM pin = msrPins[0];
    PinM pin_paired = msrPins[1];
    FloatS1D incident(complexData*NumFreqs,0.0);
    FloatS1D reflected(complexData*NumFreqs,0.0);
    FloatS1D transmission(complexData*NumFreqs,0.0);
    FloatS1D magIncident(NumFreqs, 0.0);
    FloatS1D phaseIncident(NumFreqs, 0.0);
    FloatS1D magTransmission(NumFreqs, 0.0);
    FloatS1D phaseTransmission(NumFreqs, 0.0);
    FloatS1D magReflected(NumFreqs, 0.0);
    FloatS1D phaseReflected(NumFreqs, 0.0);
    FloatS1D fArraySV(digN*capturesPerFreq*NumFreqSteps,0.0); 
    FloatS1D fArray2SV(digN*capturesPerFreq*NumFreqSteps,0.0);
    FloatM1D d1ArraySV(digN*capturesPerFreq*NumFreqSteps,0.0);
    FloatM1D d2ArraySV(digN*capturesPerFreq*NumFreqSteps,0.0);
    FloatM1D simDataM1D(digN*capturesPerFreq*NumFreqSteps,0.1);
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
    for (int j = 0; j<NumFreqSteps; j++)
    {
        startDex = digN*2*j;
        stopDex =  startDex+digN - 1;
        FloatS1D incidentData = fArraySV.Slice(startDex, stopDex);
        FloatS1D transmissionData = fArray2SV.Slice(startDex, stopDex);

        FloatS1D complexFFTIncident = MATH.ComplexFFT(incidentData);
        FloatS1D complexFFTTransmission = MATH.ComplexFFT(transmissionData);
        if( (j>=(NumFreqSteps-5)) && (stdIndex>0) && TaskTrace) // center frequency +-1 MHz frequency
        {
            cout << "centerFreqIdx-1MHz_offs_I  \t" <<  j*2 << endl;
            cout << "centerFreqIdx-1MHz_offs_Q  \t" <<  j*2+1 << endl;
            cout << "centerFreqIdx+1MHz_offs_I  \t" <<  centerFreqIdx + NumFreqs-1 - j*2 << endl;
            cout << "centerFreqIdx+1MHz_offs_Q  \t" <<  centerFreqIdx + NumFreqs-1 - j*2+1 << endl;
        }
//        if( j==0 ) // center frequency is DC bin 0
        if( j==(NumFreqSteps-1) ) // center frequency is DC bin 0
        {
            incident[centerFreqIdx]       = complexFFTIncident[bin0Idx];
            incident[centerFreqIdx+1]     = complexFFTIncident[bin0Idx+1];
            transmission[centerFreqIdx]   = complexFFTTransmission[bin0Idx];
            transmission[centerFreqIdx+1] = complexFFTTransmission[bin0Idx+1];
            if( TaskTrace ) cout << "centerFreqIdx0  \t" <<  centerFreqIdx << endl;
            if( TaskTrace ) cout << "centerFreqIdx1  \t" <<  centerFreqIdx+1 << endl;
        }
        else
        {
            incident[j*2] = complexFFTIncident[binM3Idx+1];
            incident[j*2+1]   = complexFFTIncident[binM3Idx];
            incident[centerFreqIdx + NumFreqs-1 - j*2]   = complexFFTIncident[bin1Idx];
            incident[centerFreqIdx + NumFreqs-1 - j*2+1] = complexFFTIncident[bin1Idx+1];
            transmission[j*2] = complexFFTTransmission[binM3Idx+1];
            transmission[j*2+1]   = complexFFTTransmission[binM3Idx];
            transmission[centerFreqIdx + NumFreqs-1 - j*2]   = complexFFTTransmission[bin1Idx];
            transmission[centerFreqIdx + NumFreqs-1 - j*2+1] = complexFFTTransmission[bin1Idx+1];
            if( TaskTrace ) cout << "centerFreqIdx-offs0  \t" <<  j*2 << endl;
            if( TaskTrace ) cout << "centerFreqIdx-offs1  \t" <<  j*2+1 << endl;
            if( TaskTrace ) cout << "centerFreqIdx+offs0  \t" <<  centerFreqIdx + NumFreqs-1 - j*2 << endl;
            if( TaskTrace ) cout << "centerFreqIdx+offs1  \t" <<  centerFreqIdx + NumFreqs-1 - j*2+1 << endl;
        }

        if (stdIndex>0) // Thru
        {                
            FloatS1D reflectedData = fArraySV.Slice(startDex+digN, stopDex+digN);
            FloatS1D complexFFTReflected = MATH.ComplexFFT(reflectedData);
//            if( j==0 ) // center frequency is DC bin 0
            if( j==(NumFreqSteps-1) ) // center frequency is DC bin 0
            {
                reflected[centerFreqIdx] = complexFFTReflected[bin0Idx];
                reflected[centerFreqIdx+1] = complexFFTReflected[bin0Idx+1];
            }
            else
            {
                reflected[j*2] = complexFFTReflected[binM3Idx+1];
                reflected[j*2+1]   = complexFFTReflected[binM3Idx];
                reflected[centerFreqIdx + NumFreqs-1 - j*2]   = complexFFTReflected[bin1Idx];
                reflected[centerFreqIdx + NumFreqs-1 - j*2+1] = complexFFTReflected[bin1Idx+1];
            }
        }
    } // for (int j = 0; j<NumFreqSteps; j++)

    for(int i=0; i < NumFreqs; ++i)
    {
        magIncident[i] = (incident[2*i]*incident[2*i]+incident[2*i+1]*incident[2*i+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
        phaseIncident[i] = atan2(incident[2*i+1],incident[2*i]);
        magTransmission[i] = (transmission[2*i]*transmission[2*i]+transmission[2*i+1]*transmission[2*i+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
        phaseTransmission[i] = atan2(transmission[2*i+1],transmission[2*i]);

        if (stdIndex>0) // isolation
        {
            magReflected[i] = (reflected[2*i]*reflected[2*i]+reflected[2*i+1]*reflected[2*i+1])+1e-21; // (Vrms^2/impedance)/1mW for dBm
            phaseReflected[i] = atan2(reflected[2*i+1],reflected[2*i]);
        }
    }


    if( msrDirection == RF_MEAS_DIRECTION_FORWARD)
    {
        // forward model measurements
        if (stdIndex==0) // Do Isolation Measurement
            ComplexDivide(2*NumFreqs,transmission,incident,e30);  //direct Measure
        else
        {
            ComplexDivide(2*NumFreqs,reflected,incident,S11meas);
            ComplexDivide(2*NumFreqs,transmission,incident,S21meas);
        }
    }
    else
    {
        // reverse model measurements
        if (stdIndex==0) // Do Isolation Measurement
            ComplexDivide(2*NumFreqs,transmission,incident,e03);  //direct Measure
        else
        {
            ComplexDivide(2*NumFreqs,reflected,incident,S22meas);
            ComplexDivide(2*NumFreqs,transmission,incident,S12meas);
        }
    }

    ArrayScalarMultiply(NumFreqs,magIncident,10.0,magIncident); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(NumFreqs,magIncident,magIncident);
    ArrayScalarMultiply(NumFreqs,magIncident,10.0,magIncident);
    ArrayScalarMultiply(NumFreqs,magReflected,10.0,magReflected); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(NumFreqs,magReflected,magReflected);
    ArrayScalarMultiply(NumFreqs,magReflected,10.0,magReflected);
    ArrayScalarMultiply(NumFreqs,magTransmission,10.0,magTransmission); // (Vrms^2/impedance)/1mW, need to multiply by 10 for for 50 Ohm system dBm
    ArrayLog10(NumFreqs,magTransmission,magTransmission);
    ArrayScalarMultiply(NumFreqs,magTransmission,10.0,magTransmission);

    if( EnablePlotIncident && (stdIndex>0))
    {
        PlotXYArrayFloatS1D(
                           magIncident,                 // the FloatS1D inArray
                           "CalSwept2Port_IncidentMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText()+"_"+TesterNameString,       // plotFileName,
                           "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+TesterNameString,    // plotTitle,
                           "Freq MHz",                  // XLabel,
                           "dBm",                       // YLabel,
                           SystemIdentificationString,  // Series 0 description
                           "Incident Mag",              // SeriesPrefix,
                           EnablePlotSave               // save png file
                           );
        PlotXYArrayFloatS1D(
                           magTransmission,                 // the FloatS1D inArray
                           "CalSwept2Port_TransmissionMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText()+"_"+TesterNameString,       // plotFileName,
                           "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+TesterNameString,    // plotTitle,
                           "Freq MHz",                  // XLabel,
                           "dBm",                       // YLabel,
                           SystemIdentificationString,  // Series 0 description
                           "Transmission Mag",          // SeriesPrefix,
                           EnablePlotSave               // save png file
                           );
        if (stdIndex>0)
        {
            PlotXYArrayFloatS1D(
                               magReflected,                 // the FloatS1D inArray
                               "CalSwept2Port_ReflectedMagResponse"+directionString+calStdString+msrPins[0].GetText()+"-"+msrPins[1].GetText()+"_"+TesterNameString,       // plotFileName,
                               "Mag Response vs Frequency "+msrPins[0].GetText()+"-"+msrPins[1].GetText()+", "+directionString+" "+calStdString+", "+TesterNameString,    // plotTitle,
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
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::CalculateErrorTerms( PinML mpins, UnsignedS digOption, UnsignedS msrRange, UnsignedS NumFreqs)
{
    if( TaskTrace ) cout << "---------------------------CalculateErrorTerms( " << NumFreqs << ")----------------------- " << endl;

    FloatS1D complexArray1(NumFreqs*2,0.0);
    FloatS1D complexArray2(NumFreqs*2,0.0);
    FloatS1D complexArray3(NumFreqs*2,0.0);
    FloatS1D complexArray4(NumFreqs*2,0.0);
    FloatS1D complexArray5(NumFreqs*2,0.0);  // initializes to zeros
    ArraySet (0, NumFreqs*2-2, 2, complexArray5, 1.0 );  // creates complex array of (1,0) 

    // get msr pins
    utl_IPinML pins =UTL_GetInternalPinML( mpins );

    // loop pins
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get port #
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int pin_index = (*i_pin).GetPinIndex();

        // get receive path
        RF_RCV_PATH path =  RFRcvPathS(RF_RCV_PATH_INC_6DB_THRU_THRU-(msrRange-1));

        // Read 1-port error terms
        for( int i = 0; i < NumFreqs; i++ )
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
				terms = pRF32CalObj->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, MsrFreqs[i]);
			}
            // debug
            if (TaskTrace) printf( "one_port_terms(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, 0, 0, MsrFreqs[i], 
                                 terms[0], terms[1], terms[2], terms[3], terms[4], terms[5]);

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
    ComplexMultiply(NumFreqs*2,S11std,S22std,complexArray1);
    ComplexMultiply(NumFreqs*2,S12std,S21std,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray1,complexArray2,deltaSstd);  // Through Standard S matrix Determinant

    // Calculate e22
    ComplexSubtract(NumFreqs*2,S11meas,e00,complexArray1);  //(S11m-e00)
    ComplexMultiply(NumFreqs*2,e11,S11std,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray5,complexArray2,complexArray2);  //(1-e11*S11)
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray2,complexArray4);  //(S11m-e00)*(1-e11*S11)
    ComplexMultiply(NumFreqs*2,S11std,e10e01,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray4,complexArray2,complexArray3);  //(S11m-e00)*(1-e11*S11)-S11*e10e01
    ComplexMultiply(NumFreqs*2,e11,deltaSstd,complexArray2);
    ComplexSubtract(NumFreqs*2,S22std,complexArray2,complexArray4); //(S22-e11*deltaS) the negative of this term will be used in e10e32 calc
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray4,complexArray2); //(S11m-e00)*(S22-e11*deltaS)
    ComplexMultiply(NumFreqs*2,deltaSstd,e10e01,complexArray1);
    ComplexSubtract(NumFreqs*2,complexArray2,complexArray1,complexArray2);//(S11m-e00)*(S22-e11*deltaS)-deltaS*e10e01 
    ComplexDivide(NumFreqs*2,complexArray3,complexArray2,e22);

    // Calculate e10e32
    ComplexSubtract(NumFreqs*2,S21meas,e30,complexArray1);  //(S21m-e00)
    ComplexMultiply(NumFreqs*2,e11,S11std,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray5,complexArray2,complexArray2);//(1-e11*S11)
    ComplexMultiply(NumFreqs*2,e22,complexArray4,complexArray3); //e22*(S22-e11*deltaS)
    ComplexSubtract(NumFreqs*2,complexArray2,complexArray3,complexArray4); //(1-e11*S11)-e22*(S22-e11*deltaS)       
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray4,e10e32);   
    ComplexDivide(NumFreqs*2,e10e32,S21std,e10e32); 

    // Calculate e11r
    ComplexSubtract(NumFreqs*2,S22meas,e33,complexArray1);  //(S22m-e33)
    ComplexMultiply(NumFreqs*2,e22r,S22std,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray5,complexArray2,complexArray2);  //(1-e22r*S22)
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray2,complexArray4);  //(S22m-e33)*(1-e22r*S22)
    ComplexMultiply(NumFreqs*2,S22std,e23e32,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray4,complexArray2,complexArray3);  //(S22m-e33)*(1-e22r*S22)-S22*e23e32
    ComplexMultiply(NumFreqs*2,e22r,deltaSstd,complexArray2);
    ComplexSubtract(NumFreqs*2,S11std,complexArray2,complexArray4); //(S11-e22r*deltaS) the negative of this term will be used in e23e01 calc
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray4,complexArray2); //(S22m-e33)*(S11-e22r*deltaS)
    ComplexMultiply(NumFreqs*2,deltaSstd,e23e32,complexArray1);
    ComplexSubtract(NumFreqs*2,complexArray2,complexArray1,complexArray2);//(S22m-e33)*(S11-e22r*deltaS)-deltaS*e23e32 
    ComplexDivide(NumFreqs*2,complexArray3,complexArray2,e11r);

    // Calculate e23e01
    ComplexSubtract(NumFreqs*2,S12meas,e03,complexArray1);  //(S12m-e03)
    ComplexMultiply(NumFreqs*2,e22r,S22std,complexArray2);
    ComplexSubtract(NumFreqs*2,complexArray5,complexArray2,complexArray2); //(1-e22r*S22)
    ComplexMultiply(NumFreqs*2,e11r,complexArray4,complexArray3); //e11r*(S11-e22r*deltaS) 
    ComplexSubtract(NumFreqs*2,complexArray2,complexArray3,complexArray4); //(1-e22r*S22)-e11r*(S11-e22r*deltaS)       
    ComplexMultiply(NumFreqs*2,complexArray1,complexArray4,e23e01);   
    ComplexDivide(NumFreqs*2,e23e01,S12std,e23e01); 

}// CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::ConvertErrorTermsToPolarForm( UnsignedS digOption, int msrRange, UnsignedS NumFreqs)
{
    if( TaskTrace ) cout << "---------------------------ConvertErrorTermsToPolarForm( " << NumFreqs << ")----------------------- " << endl;

    // Check to see if we have valid data from digitizer
    if( DigitizerDataIsValid )
    {
        for (int m=0; m<NumFreqs; m++)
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

        ArrayLog10(NumFreqs,magS11meas,magS11meas);
        ArrayLog10(NumFreqs,magS21meas,magS21meas);
        ArrayLog10(NumFreqs,magS12meas,magS12meas);
        ArrayLog10(NumFreqs,magS22meas,magS22meas);

        ArrayScalarMultiply(NumFreqs,magS11meas,10.0,magS11meas);
        ArrayScalarMultiply(NumFreqs,magS21meas,10.0,magS21meas);
        ArrayScalarMultiply(NumFreqs,magS12meas,10.0,magS12meas);
        ArrayScalarMultiply(NumFreqs,magS22meas,10.0,magS22meas);

        ArrayLog10(NumFreqs,magS11std,magS11std);
        ArrayLog10(NumFreqs,magS21std,magS21std);
        ArrayLog10(NumFreqs,magS12std,magS12std);
        ArrayLog10(NumFreqs,magS22std,magS22std);

        ArrayScalarMultiply(NumFreqs,magS11std,10.0,magS11std);
        ArrayScalarMultiply(NumFreqs,magS21std,10.0,magS21std);
        ArrayScalarMultiply(NumFreqs,magS12std,10.0,magS12std);
        ArrayScalarMultiply(NumFreqs,magS22std,10.0,magS22std);

        ArrayLog10(NumFreqs,magE22,magE22);
        ArrayLog10(NumFreqs,magE10E32,magE10E32);
        ArrayLog10(NumFreqs,magE11r,magE11r);
        ArrayLog10(NumFreqs,magE23E01,magE23E01);

        ArrayScalarMultiply(NumFreqs,magE22,10.0,magE22);
        ArrayScalarMultiply(NumFreqs,magE10E32,10.0,magE10E32);
        ArrayScalarMultiply(NumFreqs,magE11r,10.0,magE11r);
        ArrayScalarMultiply(NumFreqs,magE23E01,10.0,magE23E01);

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
void RF32CalSwept2Port::PlotErrorTermsFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS NumFreqs)
{

        if( TaskTrace ) cout << "---------------------------PlotErrorTermsFrequencyResponse( "<< msrPin << ", " << msrPairedPin << ", " << NumFreqs << ")----------------------- " << endl;

        if( EnableUnWrapPhase )
        {
            PhaseUnwrap(NumFreqs,phaseS11std,phaseS11std);
            PhaseUnwrap(NumFreqs,phaseS21std,phaseS21std);
            PhaseUnwrap(NumFreqs,phaseS12std,phaseS12std);
            PhaseUnwrap(NumFreqs,phaseS22std,phaseS22std);

            for( UnsignedS digOption = 1; digOption <= MAX_NUM_DIG_OPTIONS; ++digOption )
            {
                if(IsDigOptionSelected[digOption-1] == false) continue;

                for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES ; ++msrRange )
                {
                    if(IsMsrRangeSelected[msrRange-1] == false) continue;

                    PhaseUnwrap(NumFreqs,PhaseS11DataArray2DS1D[digOption-1][msrRange-1],PhaseS11DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseS21DataArray2DS1D[digOption-1][msrRange-1],PhaseS21DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseS12DataArray2DS1D[digOption-1][msrRange-1],PhaseS12DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseS22DataArray2DS1D[digOption-1][msrRange-1],PhaseS22DataArray2DS1D[digOption-1][msrRange-1]);

                    PhaseUnwrap(NumFreqs,PhaseE22DataArray2DS1D[digOption-1][msrRange-1],PhaseE22DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1],PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseE11rDataArray2DS1D[digOption-1][msrRange-1],PhaseE11rDataArray2DS1D[digOption-1][msrRange-1]);
                    PhaseUnwrap(NumFreqs,PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1],PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1]);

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
                                      "S21 vs S12 Through, Mag vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+TesterNameString, // plotTitle,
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
                                      "S21 vs S12 Through, Phase vs Frequency, Port "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+TesterNameString,    // plotTitle,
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
                                      "S11 vs S22 Through, Mag vs Frequency, Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+TesterNameString, // plotTitle,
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
                                      "S11 vs S22 Through, Phase vs Frequency, Port "+msrPin.GetText()+"-"+msrPairedPin.GetText()+" ,"+TesterNameString,    // plotTitle,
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
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Mag vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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
                               "Phase vs Frequency Ports "+msrPin.GetText()+"-"+msrPairedPin.GetText()+", "+TesterNameString,    // plotTitle,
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

void RF32CalSwept2Port::PlotXYCompare2DArraysOfFloatS1D(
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
                plotSV.DoPlot("/tmp/CalSwept2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/CalSwept2Port_")+plotFileName+"_"+TesterNameString+".txt");

} // PlotXYCompare2DArraysOfFloatS1D()

void RF32CalSwept2Port::PlotXY2DArrayOfFloatS1D(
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
            plotSV.DoPlot("/tmp/CalSwept2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/CalSwept2Port_")+plotFileName+PlotFileCountString+"_"+TesterNameString+".txt");

} // PlotXY2DArrayOfFloatS1D()

void RF32CalSwept2Port::PlotXYArrayFloatS1D(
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
        plotSV.DoPlot("/tmp/CalSwept2Port_"+plotFileName+"_"+SystemIdentificationStringNS+".png");
    else
        plotSV.DoPlot();
    plotSV.Close();

}// PlotXYArrayFloatS1D() 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CalSwept2Port::DatalogErrorTerms( PinM msrPin, PinM msrPairedPin, UnsignedS digOption, int msrRange, FloatS1D MsrFreqs)
{
    if( TaskTrace ) cout << "---------------------------DatalogErrorTerms( "<< msrPin << ", " << msrPairedPin << ", digOption=" << digOption << ", msrRange=" << msrRange << ", " << MsrFreqs << ")----------------------- " << endl;

    FloatS          expected;        
    FloatS          loTol;         
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    index100KHz;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE; 
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;

    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    if(MagE22DataArray2DS1D[digOption-1][msrRange-1] == -1000.0)
    {
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 0, 0, 0, 0, 1, 0 );
        GetTaskLimits ("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "Invalid Digitizer Data: %s, %s, rng%i", digInfoString, msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE22DataArray2DS1D[digOption-1][msrRange-1][0], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        return;
    }

    GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);

    // Datalog
    for( int m=0; m<MsrFreqs.GetSize(); m++ )
    {
        index100KHz = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m]/100e3 )); if( index100KHz>60000 ) index100KHz=60000;
        // E22 magnitude
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 1, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E22_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Magnitude,        %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE22DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E22 phase
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 2, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E22_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E22_Phase radians,    %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE22DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E10E32 magnitude
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 3, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E10E32_Magnitude ", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Magnitude,     %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE10E32DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E10E32 phase
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 4, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E10E32_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E10E32_Phase radians, %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE10E32DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E11r magnitude
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 5, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E11r_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Magnitude,       %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE11rDataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E11r phase
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 6, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E11r_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E11r_Phase radians,   %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE11rDataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
        // E23E01 magnitude
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 7, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E23E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Magnitude,     %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, MagE23E01DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
        // E23E01 phase
        dlogTestID = GetDlogTestID( 0, dlogPortNum, msrRange, 8, 0, 0, 0, 0, index100KHz );
        GetTaskLimits ("E23E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "E23E01_Phase radians, %s, rng%i, %s, %4.1f MHz, ", msrPin.GetText()+"-"+msrPairedPin.GetText(), UnsignedS( msrRange), digInfoString, MsrFreqs[m]/FloatS(1e6) );
        TaskPass &= pDatalogger->DLog( dlogTestID, msrPin, PhaseE23E01DataArray2DS1D[digOption-1][msrRange-1][m], expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_NONE, commentString, numDigits );
    }
}// DatalogErrorTerms()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS RF32CalSwept2Port::PortPairInSet( PinM msrPin, PinM msrPairedPin)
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

bool RF32CalSwept2Port::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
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

UDSTASK_CLASS(RF32CalSwept2Port)


