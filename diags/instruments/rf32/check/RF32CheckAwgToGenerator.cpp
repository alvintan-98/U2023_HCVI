// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckAwgToGenerator.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckAwgToGenerator.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "vector"
#include "iomanip"
#include "fstream"
#include "mathConstants.h"
#include "DcvDlogControl.h"

using namespace DCV;
using namespace std;



void RF32CheckAwgToGenerator::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter( "EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter( "GeneratorLevel", "Generator Level, Min = -40.0dBm, Max = 0.0dBm.", FloatS(-30.0));
    AddCharParameter( "ModulationFreq", "Modulation Freq, Min = 10KHz, Max = 100KHz.", FloatS(50.0));
    AddCharParameter( "QuadraturePhaseAdj", "QuadraturePhaseAdj, Min = -0.1rad, Max = 0.1rad.", FloatS(0.0));
 }

void RF32CheckAwgToGenerator::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
}

void RF32CheckAwgToGenerator::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( !(TaskSetupPassed==true || ContinueOnCheckSetupFail==true) ) return;

    // Basic task attributes
    if( DCVTrace )
    { 
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    } 

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

    double          referenceFreqPower;          
    double          centerFreqPower;          
    double          lowerSideBandFreqPower;          
    double          upperSideBandFreqPower;          
    double          regValue;          
    FloatS          expected;        
    FloatS          loTol;         
    FloatS          hiTol;         
    unsigned int    dlogTestID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    FloatS          level;      // source level in dBm MSB mux input
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE; 
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE; 
    StringS         commentString = "";
    int             numDigits = 3;
    double          timeDataArray[100000];
    PinM            rfPin;
    PinML           awgPins;
    int             numBricks = RFDIAG.GetNumBricks();
    BoolS           SetupIsResolved = false;
    BoolS           Persist_Mode = true;
    BoolM           modState;
    FloatS          modPhase = 0.0; // modulation phase in radians

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    level = GeneratorLevel;

    for(int BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        IsDigitizerSettled = false;
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)BrickNum );
        if( TaskTrace ) cout << "Number of Bricks = " << numBricks << endl;
        if( TaskTrace ) cout << "Brick Slot Number = " << slotNum << endl;

        BrickNum == 1 ? rfPin = GetGabPin(1) : rfPin = GetGabPin(2);
        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            if( TaskTrace ) cout << "NumberofGeneratorOption = " << RFDIAG.GetNumGeneratorOptions() << endl;
            if( TaskTrace ) cout << "generatorOption = " << generatorOption << endl;

            // Define Setups
            if (rfPin.Valid())
            {
                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                RFDIAG.DefineSetup("SrcModSetup", rfPin, RF_SOURCE_MOD, RF_DEFAULT_MODE, generatorOption);
                RF.DefineSetup("SrcModSetup", rfPin, RF_MEASURE);
                RF.ResolveSetup("SrcModSetup");
                SetupIsResolved = RFDIAG.GetSetupResolved();
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
            }
            else
            {
                throw TaskIncompleteException( rfPin.GetName()+" is not valid" );        
            }
            //TIME.Wait(0.1);

            if( SetupIsResolved )
            {
                IsAwgSettled = false;
                GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                if( TaskTrace ) cout << "GeneratorID = " << GeneratorID << endl;
            }

            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // RF Reference Signal, RF32CheckAwgtoGenerator
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle( "RF32CheckAwgtoGenerator_RFReferenceSignal" );

            if( SetupIsResolved )
            {

                // setup source
                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                //RF.SetSource(rfPin, level, frequency);
                RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, level, frequency);
                TIME.Wait(SourceDelay);

                if( TaskTrace ) RFDIAG.Dump( BrickNum);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, referenceFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);

                PlotTimeAndFrequencyDomain("CW_Reference_Signal", rfPinS);

                // Datalog
                GetTaskLimits ("RFReferenceSignal_Power", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "RFReferenceSignalPower, Generator%u %.2f dBm, %.1f GHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 1, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DBM, commentString, numDigits );
            }
            else
            {
                if( TaskTrace ) cout << "\tNo AWG for generatorOption = " << generatorOption << endl;
                if( TaskTrace ) cout << "\tBrick Slot Number = " << slotNum << endl;
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }


            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // I Modulation, RF32CheckAwgtoGenerator
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle( "RF32CheckAwgtoGenerator_IModulation" );

            if( SetupIsResolved )
            {

                // setup awg
                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                modPhase = 0.0;
                StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                if( TaskTrace ) RFDIAG.Dump( BrickNum);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);

                //TODO: awgPins = RFDIAG.GetAWGPins( rfPin, RF_MODULATION_I); // currently returns an empty string

                PlotTimeAndFrequencyDomain("I_Modulation", rfPinS);

                // Datalog
                GetTaskLimits ("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 1, 0 );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "UpperSideBandRelativeToCarrier, Generator%u, %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 2, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, upperSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                IO.Print(commentString, "LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 3, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, lowerSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                RF.DeleteWaveform ("wave");

                RF.DisconnectAWG(rfPin);

                if(lowerSideBandFreqPower-referenceFreqPower < -30.0)
                {
                    IO.Print(commentString, "\t*** Please Check AWG I cable to Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
                    pDatalogger->DLogTestMessage( 0, commentString );
                }
            }
            else
            {
                if( TaskTrace ) cout << "\tNo AWG for generatorOption = " << generatorOption << endl;
                if( TaskTrace ) cout << "\tBrick Slot Number = " << slotNum << endl;
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }


            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Q Modulation, RF32CheckAwgtoGenerator
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle( "RF32CheckAwgtoGenerator_QModulation" );

            if( SetupIsResolved )
            {

                // setup awg
                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                modPhase = 0.0;
                StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_Q);
                //RFDIAG.SetDebug(RF_DEBUG_OFF);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                PlotTimeAndFrequencyDomain("Q_Modulation", rfPinS);

                // Datalog
                GetTaskLimits ("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 1, 0 );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 2, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, upperSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                IO.Print(commentString, "LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 3, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, lowerSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                RF.DeleteWaveform ("wave");

                RF.DisconnectAWG(rfPin);

                if(lowerSideBandFreqPower-referenceFreqPower < -30.0)
                {
                    IO.Print(commentString, "\t*** Please Check AWG Q cable to Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
                    pDatalogger->DLogTestMessage( 0, commentString );
                }
            }
            else
            {
                if( TaskTrace ) cout << "\tNo AWG for generatorOption = " << generatorOption << endl;
                if( TaskTrace ) cout << "\tBrick Slot Number = " << slotNum << endl;
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }


            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // IQ Modulation, RF32CheckAwgtoGenerator
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            pDatalogger->DLogTestTitle( "RF32CheckAwgtoGenerator_QuadratureModulation" );

            if( SetupIsResolved )
            {
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // IQ Modulation, I and Q at same phase
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // setup awg
                modPhase = 0.0;
                StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                PlotTimeAndFrequencyDomain("IQ_Modulation", rfPinS);

                // Datalog
                GetTaskLimits ("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "IQ_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 1, 0 );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("IQ_SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol); 
                IO.Print(commentString, "IQ_UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 2, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, upperSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("IQ_SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol); 
                IO.Print(commentString, "IQ_LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 3, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, lowerSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );


                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                RF.DeleteWaveform ("wave");

                RF.DisconnectAWG(rfPin);

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // IQ Modulation, I leads Q
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // setup awg
                modPhase = -MLIB_PI/2.0;
                StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                PlotTimeAndFrequencyDomain("Quadrature_Modulation_IleadsQ", rfPinS);

                // Datalog
                GetTaskLimits ("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "IleadsQ_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 4, 0 );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("IleadsQ_UpperSideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "IleadsQ_UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 5, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, upperSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                RF.DeleteWaveform ("wave");

                RF.DisconnectAWG(rfPin);

                if(lowerSideBandFreqPower > upperSideBandFreqPower -30.0)
                {
                    IO.Print(commentString, "\t*** Please Check AWG I and Q cables to Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
                    pDatalogger->DLogTestMessage( 0, commentString );
                }

                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // IQ Modulation, Q leads I
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                // setup awg
                modPhase = +MLIB_PI/2.0;
                StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                PlotTimeAndFrequencyDomain("Quadrature_Modulation_QleadsI", rfPinS);

                // Datalog
                GetTaskLimits ("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "QleadsI_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 6, 0 );
                DcvDlogControl::SetStdfEnable(false);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );
                DcvDlogControl::SetStdfEnable(true);
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, centerFreqPower-referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                GetTaskLimits ("QleadsI_LowerSideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "QleadsI_LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency/(FloatS)1e9, FloatS(ModulationFreq/1e3), modPhase*180.0/MLIB_PI, rfPinS );
                dlogTestID = GetDlogTestID( 0, 0, 0, 0, 0, BrickNum, generatorOption, 7, 0 );
                TaskPass &= pDatalogger->DLog( dlogTestID, rfPin, lowerSideBandFreqPower-referenceFreqPower, expected, expected+loTol, expected+hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits );

                if( RF.GetModulationState(rfPin)==true )
                    RF.DisableModulation(rfPin);

                RF.DeleteWaveform ("wave");

                RF.DisconnectAWG(rfPin);

                if(upperSideBandFreqPower > lowerSideBandFreqPower -30.0)
                {
                    IO.Print(commentString, "\t*** Please Check AWG I and Q cables to Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
                    pDatalogger->DLogTestMessage( 0, commentString );
                }
            }
            else
            {
                if( TaskTrace ) cout << "\tNo AWG for generatorOption = " << generatorOption << endl;
                if( TaskTrace ) cout << "\tBrick Slot Number = " << slotNum << endl;
                pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
            }


            // set generator source back to RF_SOURCE_CW, RF_DEFAULT_MOD
            if( SetupIsResolved ) RF.SetSource(rfPin, -100.0, frequency);
            TIME.Wait(SourceDelay);

            // Resets the mux and port to a known state
            RFDIAG.ResetMux( BrickNum, 1);
            RFDIAG.ResetPort( BrickNum, 1);
        } // for generatorOption

    } // for BrickNum

}// DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CheckAwgToGenerator::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait( 3e-3 );
}

void RF32CheckAwgToGenerator::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void RF32CheckAwgToGenerator::GetCharParameters()
{
    // EnablePlot
    EnablePlot = false;
    if( !GetCharParameter ("EnablePlot", EnablePlot))
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "AWG_TO_GENERATOR_RF_ENABLE_PLOT"; EnablePlot = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "EnablePlot = " << EnablePlot << endl;

    // EnablePlotSave
    EnablePlotSave = false;

    if( !GetCharParameter ("EnablePlotSave", EnablePlotSave))
    {
        cout<<"Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "AWG_TO_GENERATOR_RF_ENABLE_PLOT_SAVE"; EnablePlotSave = GetBoolOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.
    if( TaskTrace ) cout << "EnablePlotSave = " << EnablePlotSave << endl;

    // GeneratorLevel
    GeneratorLevel = -30.0;
    if( !GetCharParameter ("GeneratorLevel", GeneratorLevel))
    {
        cout<<"Internal Error: Characaterization Parameter GeneratorLevel not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "AWG_TO_GENERATOR_RF_GENERATOR_LEVEL"; GeneratorLevel = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    // Check frequency parameter boundaries
    if( GeneratorLevel<-40.0) GeneratorLevel = -40.0;
    if( GeneratorLevel>0.0) GeneratorLevel = 0.0;
    if( TaskTrace ) cout << "GeneratorLevel = " << GeneratorLevel <<  endl;

    // ModulationFreq
    ModulationFreq = 50.0;
    if( !GetCharParameter ("ModulationFreq", ModulationFreq))
    {
        cout<<"Internal Error: Characaterization Parameter ModulationFreq not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "AWG_TO_GENERATOR_RF_MODULATION_FREQ_KHZ"; ModulationFreq = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    // Check frequency parameter boundaries
    if( ModulationFreq<10) ModulationFreq = 10;
    if( ModulationFreq>100) ModulationFreq = 100;
    ModulationFreq *= 1e3; // Optool is in MHz
    if( TaskTrace ) cout << "ModulationFreq = " << ModulationFreq <<  endl;

    // QuadraturePhaseAdj
    QuadraturePhaseAdj = 0.0;
    if( !GetCharParameter ("QuadraturePhaseAdj", QuadraturePhaseAdj))
    {
        cout<<"Internal Error: Characaterization Parameter QuadraturePhaseAdj not found" << endl;
    }
    if( UseOpToolOpVars ) {OpVarName = "AWG_TO_GENERATOR_RF_QUADRATURE_PHASE_FINE_ADJ"; QuadraturePhaseAdj = GetFloatOpVar( OpVarName ); } // TODO: remove when characterization parameters are editable in the TestTool.

    // Check frequency parameter boundaries
    if( QuadraturePhaseAdj<-0.1) QuadraturePhaseAdj = -0.1;
    if( QuadraturePhaseAdj>0.1) QuadraturePhaseAdj = 0.1;
    if( TaskTrace ) cout << "QuadraturePhaseAdj = " << QuadraturePhaseAdj <<  endl;

} // GetCharParameters()

void RF32CheckAwgToGenerator::DigitizeAndMeasurePower(PinM rfPin, FloatS level, FloatS frequency, double ModulationFreq, double &centerFreqPower, double &lowerSideBandFreqPower, double &upperSideBandFreqPower)
{
    int  bin;
    int  numSamples;
    double LOOffset;
    double desiredTone;

    /*
        // rate     samples bin     offset      resBand
        { 3.2768e6, 32768,  11011,  1.1011e6 }, // 100 Hz
        { 2.4576e6, 8192,   3671,   1.1013e6 }, // 300 Hz
        { 4.096e6,  4096,   1101,   1.101e6  }, // 1 kHz
        { 3.072e6,  1024,   367,    1.101e6  }, // 3 kHz
        { 2.56e6,   256,    111,    1.11e6   }, // 10 kHz
        { 3.84e6,   128,    37,     1.11e6   }, // 30 kHz
        { 3.2e6,    32,     11,     1.1e6    }, // 100 kHz
        { 2.4e6,    8,      3,      0.9e6    }  // 300 kHz
    */

    // save current setup
    //StringS SavedSetup = RF.GetCurrentSetup();
    //RF.SelectSetup("MsrSetup");

    // 1 kHz resBand
    numSamples = 4096;
    DigSampleRate = 4.096e6;
    LOOffset = 1.101e6;
    // setup measure
    //RF.SetMeasureUser(rfPin, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_BAND_PASS, 1e6, 7e6);
    RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_INC_6DB_GAIN_THRU, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
    RF.SetDigitizer(rfPin, DigSampleRate, numSamples, 50e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);

    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    RF.Prepare();
    if(IsDigitizerSettled==false)
    {
         TIME.Wait(DigitizerDelay);
         IsDigitizerSettled = true;
    }
    else
        TIME.Wait(SourceDelay);
    RF.StartMeasure(rfPin);
    RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, UTL_VOID);
    RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW,FreqDataM1D, UTL_VOID);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
    TimeDataS1D = TimeDataM1D[SITE_1];
    FreqDataS1D = FreqDataM1D[SITE_1];

    // get center frequency power
    desiredTone = LOOffset;
    bin = CalculateBin( numSamples, DigSampleRate, &desiredTone);
    centerFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // get center frequency power
    desiredTone = LOOffset + ModulationFreq;
    bin = CalculateBin( numSamples, DigSampleRate, &desiredTone);
    lowerSideBandFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // get center frequency power
    desiredTone = LOOffset - ModulationFreq;
    bin = CalculateBin( numSamples, DigSampleRate, &desiredTone);
    upperSideBandFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // return to saved setup
    //RF.SelectSetup(SavedSetup);

}// RF32CheckAwgToGenerator::DigitizeAndMeasurePower()

void RF32CheckAwgToGenerator::StartSineWaveModulation(const StringS& Wave, const PinM rfPin, const FloatM rate, const FloatM filter_frequency, const FloatM frequency, const FloatM phase, const RFModulationModeS mode)
{
    RF.StopAWG(rfPin,mode);

    if(mode == RF_MODULATION_I_Q)
    {
        RF.DefineSineWaveform(Wave, rfPin, filter_frequency, frequency, 0.0, RF_MODULATION_I);
        RF.DefineSineWaveform(Wave, rfPin, filter_frequency, frequency, phase + QuadraturePhaseAdj, RF_MODULATION_Q);
    }
    else
    {
        RF.DefineSineWaveform(Wave, rfPin, filter_frequency, frequency, phase, mode);
    }
    RF.LoadWaveform(Wave, RF_TONE_1);
    RF.SelectWaveform(Wave, rfPin, mode);
    RF.DisconnectAWG(rfPin);
    RF.SetAWGCommonModeOffset(rfPin,0.0, mode);
    RF.SetAWGGain(rfPin, 0.5, DSP_ANALOG_GAIN, mode, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG(rfPin, mode);
    RF.EnableModulation(rfPin);
    if(IsAwgSettled==false)
    {
         TIME.Wait(DigitizerDelay);
         IsAwgSettled = true;
    }
    else
        TIME.Wait(SourceDelay);
    RF.StartAWG(rfPin, mode);
}// RF32CheckAwgToGenerator::StartSineWaveModulation()

//=================================Calculate Bin===================================================
int RF32CheckAwgToGenerator::CalculateBin(int    N,       // (in)    number of samples
                                          double Fs,      // (in)    sampling frequency
                                          double *Ftone)  // (inout) desired tone frequency
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (*Ftone *(double)(N))/Fs;         // calculate fractional M: 
    M  =  (int)(M_local + 0.5);                  // round to get an integer value for M:
    Mtemp = M;

    *Ftone = ((double) (M)) * Fs / ((double) N); // calculate actual bin tone 
    while( Mtemp > (N/2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if( Mtemp<0 )
        {
            Mtemp = (Mtemp * (-1));
        }
    }           
    M = (int)Mtemp;
    return M;
}// RF32CheckAwgToGenerator::CalculateBin()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot time and frequency domain
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32CheckAwgToGenerator::PlotTimeAndFrequencyDomain(StringS SeriesName, StringS pinNameS)
{
    if( EnablePlot)
    {
        BoolS Persist_Mode = true;
        IntS mySeries = 0;
        StringS generatorString = "";
        IO.Print(generatorString, "Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
/*
        GNUPlotSV  my1stPlot("timeDomaindata", SeriesName + " Time Domain");
        my1stPlot.SetPersist(Persist_Mode);
        my1stPlot.PlotTimeDomain(mySeries, TimeDataS1D, DigSampleRate, SeriesName);   
        my1stPlot.Close();
*/
        GNUPlotSV  my2ndPlot("logdBmdata", SeriesName+"_"+generatorString+"_"+pinNameS+"_"+TesterNameString+ " Freq Domain");
        my2ndPlot.SetPersist(Persist_Mode);    
        my2ndPlot.PlotdBm(mySeries, TimeDataS1D, DigSampleRate, SeriesName+"_"+generatorString+"_"+pinNameS);
        if( EnablePlotSave)
        {
            my2ndPlot.SetTitle("Frequency Domain, "+generatorString+", "+SystemIdentificationString);
            my2ndPlot.DoPlot("/tmp/AWGToGen_"+SeriesName+"_"+generatorString+"_"+pinNameS+"_"+TesterNameString+".png"); // saves plot
        }
        my2ndPlot.Close();
    }                            

}


UDSTASK_CLASS(RF32CheckAwgToGenerator)


