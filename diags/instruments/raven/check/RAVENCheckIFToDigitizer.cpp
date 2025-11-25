// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckIFToDigitizer.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckIFToDigitizer.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]
#include "DcvDlogControl.h"

using namespace DCV;



void RAVENCheckIFToDigitizer::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENCheckIFToDigitizer::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENCheckIFToDigitizer::DCVTaskExecute() // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(!(TaskSetupPassed == true || ContinueOnCheckSetupFail == true)) return;

    // Basic task attributes
    if(DCVTrace)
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

    double          power;
    double          refPower;
    double          refPowerGali;
    double          regValue;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    FloatS          level = -26.0;      // source level in dBm MSB mux input
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString = "";
    int             numDigits = 3;
    PinM            rfPin;
    double          timeDataArray[100000];
    UnsignedS       ifMatrixOutput;
    BoolS           ifMatrixOutputGainBool;
    PinML           rfPinML;
    RFGeneratorM1D  GeneratorID;
    int numBricks = RFDIAG.GetNumBricks();
    StringS rfTestTitleStringArray[4] = {
        "RAVENCheckIFToDigitizer_PortModule1",
        "RAVENCheckIFToDigitizer_PortModule2",
        "RAVENCheckIFToDigitizer_PortModule3",
        "RAVENCheckIFToDigitizer_PortModule4"
    };

    for( BrickNum = 1; BrickNum <= numBricks; BrickNum++ )
    {
        if(BrickNum == 1) rfPinML = "RAVEN_1+RAVEN_3+RAVEN_5+RAVEN_7";
        else // BrickNum == 2
            rfPinML = "RAVEN_2+RAVEN_4+RAVEN_6+RAVEN_8";

        // Check validity pin group
        if(rfPinML.ValidGroup() == false) throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

        for( UnsignedS digitizerOption = 1; digitizerOption <= 6; ++digitizerOption )
        {
            IsDigitizerSettled = false;
            RAVEN_TRACE("digitizerOption = ",  digitizerOption)
            IntS numPins = rfPinML.GetNumPins();
            RAVEN_TRACE( "rfPinML" , rfPinML)
            RAVEN_TRACE( "numPins" , numPins)

            for( PortModuleNum = 1; PortModuleNum <= 4; PortModuleNum++ )
            {
                testID = BrickNum * 10000 + PortModuleNum * 1000 + digitizerOption * 100;

                rfPin = rfPinML[PortModuleNum - 1];
                StringS rfPinS = rfPin.GetName();
                //cout << "\t\trfPinML name = " << rfPinS << endl;

                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW, RF_DEFAULT_MODE);
                RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digitizerOption);
                RFDIAG.ResolveSetup("MySetup");
                //RFDIAG.SetDebug(RF_DEBUG_OFF);

                if(RFDIAG.GetSetupResolved())
                {
                    pDatalogger->DLogTestTitle(rfTestTitleStringArray[PortModuleNum - 1]);

                    GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                    RAVEN_TRACE("GeneratorID = ",  GeneratorID)

                    if(GetDigitizerInfoString(rfPin, digInfoString))
                    {
                        DSP.Initialize(RFDIAG.GetDIGPins(rfPin));
                        TIME.Wait(DigitizerDelay);
                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                        // Module Controller, IF to Digitizer, Port Module Connection Checks
                        //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                        RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, level, frequency);
                        RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_16, RF_INCIDENT, level, frequency, 1.101e6, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                        TIME.Wait(SourceDelay);
                        DigitizeAndMeasurePower(rfPin, digitizerOption, -100.0, frequency, false, refPower);

                        if(RFDumpTrace) RFDIAG.Dump(BrickNum);

                        // plot time
                        //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                        //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                        //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                        //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                        // Datalog
                        GetTaskLimits("PortModuleConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                        IO.Print(commentString, "PortModuleConnection, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                        bool continuityPassed = pDatalogger->DLog(testID++, rfPin, refPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);
                        TaskPass &= continuityPassed;

                        if(continuityPassed)
                        {
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Input Switch Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            FlipIFMatrixInputSwitch(ifMatrixOutput);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, false, power);

                            // SetIFMatrixInput switch back to original position
                            RFDIAG.SetIFMatrixInput(BrickNum, PortModuleNum, ifMatrixOutput);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("InputSwitchIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "InputSwitchIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            DcvDlogControl::SetStdfEnable(false);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                            DcvDlogControl::SetStdfEnable(true);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Switch Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            FlipIFMatrixOutputSwitch(ifMatrixOutput);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, false, power);

                            // SetIFMatrixOutput - Setups the IF matrix input section based on input mux # (1-4), output mux # (1-4)
                            RFDIAG.SetIFMatrixOutput(BrickNum, PortModuleNum, ifMatrixOutput);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("OutputSwitchIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "OutputSwitchIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Gain Switch Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            FlipIFMatrixOutputGainSwitch(ifMatrixOutput);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, false, power);

                            FlipIFMatrixOutputGainSwitch(ifMatrixOutput);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("X4GainPathSwitchIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "X4GainPathSwitchIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Gain Relay Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            // GetIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
                            ifMatrixOutputGainBool = RFDIAG.GetIFMatrixOutputGain(BrickNum, PortModuleNum);

                            FlipIFMatrixOutputGainRelay(ifMatrixOutput, ifMatrixOutputGainBool);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, false, power);

                            FlipIFMatrixOutputGainRelay(ifMatrixOutput, ifMatrixOutputGainBool);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("X4GainPathRelayIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "X4GainPathRelayIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Relay Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            // get output port to digitizer
                            UnsignedS outputPort = IsSysCoax ? 1 : 2;

                            // ConnectIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
                            RFDIAG.DisconnectIFMatrixOutput(BrickNum, ifMatrixOutput);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, false, power);

                            // ConnectIFMatrixOutput - Connects the output ports of the IF matrix by mux output # (1-4) and port # (1-2)
                            RFDIAG.ConnectIFMatrixOutput(BrickNum, ifMatrixOutput, outputPort);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("OutputRelayIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "OutputRelayIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer Gali-74, Port Module ConnectionChecks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            //RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
                            if(RFDIAG.IsHummingbird())
                            {
                                RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, level + 8.0, frequency);
                            }
                            RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_16, RF_INCIDENT, level, frequency, 71e6, RF_FILTER_LOW_PASS, 100.0e6, 200.0e6);
                            TIME.Wait(SourceDelay);
                            //RFDIAG.DumpPort(BrickNum, PortModuleNum);
                            //RFDIAG.SetDebug(RF_DEBUG_OFF);
                            DigitizeAndMeasurePower(rfPin, digitizerOption, -100.0, frequency, true, refPowerGali);
                            //RFDIAG.SetDebug(RF_DEBUG_OFF);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("GALI74GainPathConnection", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "GALI74GainPathConnection, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, refPowerGali, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Gali-74 Gain Switch Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            FlipIFMatrixOutputGainSwitch(ifMatrixOutput);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, true, power);

                            FlipIFMatrixOutputGainSwitch(ifMatrixOutput);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("Gali74GainPathSelectSwitchIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "Gali74GainPathSelectSwitchIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPowerGali, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                            // Module Controller, IF to Digitizer, Output Gali-74 Gain Relay Isolation Checks
                            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                            // GetIFMatrixOutput
                            ifMatrixOutput = RFDIAG.GetIFMatrixOutput(BrickNum, PortModuleNum);

                            // GetIFMatrixOutput - Disconnects all the output ports of the IF matrix by mux output # (1-4)
                            ifMatrixOutputGainBool = RFDIAG.GetIFMatrixOutputGain(BrickNum, PortModuleNum);

                            FlipIFMatrixOutputGainRelay(ifMatrixOutput, ifMatrixOutputGainBool);

                            DigitizeAndMeasurePower(rfPin, digitizerOption, -50.0, frequency, true, power);

                            FlipIFMatrixOutputGainRelay(ifMatrixOutput, ifMatrixOutputGainBool);

                            // plot time
                            //for (int n = 0; n < TimeDataM1D.GetSize(); n++)
                            //    timeDataArray[n] = TimeDataM1D[SITE_1][n];
                            //GNUplot_time( timeDataArray, TimeDataM1D.GetSize() );
                            //GNUplot_dBm( timeDataArray, TimeDataM1D.GetSize() );

                            // Datalog
                            GetTaskLimits("GALI74GainPathRelayIsolation", expected, loTol, hiTol, expected, loTol, hiTol);
                            IO.Print(commentString, "GALI74GainPathRelayIsolation, %s, Brick%i, %s, Gen%u, %.1f dBm, %.1f GHz", digInfoString, (UnsignedS)BrickNum, rfPinS, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                            TaskPass &= pDatalogger->DLog(testID++, rfPin, power - refPowerGali, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                            //CloseGNUplot();
                        }
                        else
                        {
                            IO.Print(commentString, "\t\t\t*** Please Check Digitizer %s cable connection to Brick%u\n", digInfoString, (UnsignedS)BrickNum);
                            pDatalogger->DLogTestMessage(0, commentString);
                        } // if(continuityPassed)

                        // Set source to a low level
                        RF.SetSource(rfPin, -100.0, frequency);
                        TIME.Wait(SourceDelay);
                    }
                    else
                    {
                        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)BrickNum);
                        pDatalogger->DLogFailMessage((int)slotNum, 0, 0, digInfoString, "");
                        pDatalogger->DLogTestMessage(0, "\t\t\t*** Please check configuration file.\n");
                    } // if( GetDigitizerInfoString(rfPin, digInfoString)
                } // if RFDIAG.GetSetupResolved()

                // sets up the port to a known state (port terminated, bypass amplifiers, discriminators, diplexers and filters)
                RFDIAG.ResetPort(BrickNum, PortModuleNum);
                TIME.Wait(DigitizerDelay);
            } // for PortModule
        } // for digitizerOption

        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait(3e-3);
    } // for BrickNum

} // RAVENCheckIFToDigitizer::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCheckIFToDigitizer::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void RAVENCheckIFToDigitizer::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

bool RAVENCheckIFToDigitizer::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    bool rtnBool = true;

    if(RFDIAG.GetSetupResolved())
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if(!ipinsIter.End())
        {
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
            StringS coaxS;
            if(RFDIAG.IsHummingbird())
            {
                coaxS = IsSysCoax ? "A" : "B";
            }
            else
            {
                coaxS = IsSysCoax ? "Sys" : "Usr";
            }
            if(slot > 128 || channel > 4)
            {
                IO.Print(digInfoString, "*** CONFIGURATION ERROR - Invalid Digitizer Slot %u Channel %u", slot, channel);
                rtnBool = false;
            }
            else
            {
                IO.Print(digInfoString, "DigSlot%uCh%u%s", slot, channel, coaxS);
                rtnBool = true;
            }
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

    return( rtnBool );
}

bool RAVENCheckIFToDigitizer::DigitizeAndMeasurePower(PinM rfPin, UnsignedS digitizerOption, FloatS level, FloatS frequency, bool useHighLOOffset, double& power)
{
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::DigitizeAndMeasurePower" , "ENTER")
    RAVEN_TRACE( "rfPin" , rfPin)
    RAVEN_TRACE( "frequency" , frequency)

    bool        rtnBool = true;
    int         bin;
    double      LOOffset;
    FloatM1D    logdbm;
    int         numSamples;
    double      sampleRate;
    double      filterFreq;

    if(useHighLOOffset == false)
    {
        LOOffset = 1.101e6;
        numSamples = 1024;
        sampleRate = 3.072e6;
        filterFreq = 50e6;
        //TIME.Wait(0.01);
        //RF.SetDigitizer(rfPin, 3.072e6, 1024, 50e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);
        bin = 367;
    }
    else
    {
        LOOffset = 71e6;
        numSamples = 16384;
        sampleRate = (RFDIAG.IsHummingbird() ? 163.84e6 : 16.384e6);
        filterFreq = 100e6;
        bin = CalculateBin(numSamples, sampleRate, &LOOffset);
    }

    if(IsTesterSimulated == false)
    {
        if(RFDIAG.GetSetupResolved())
        {
            /*
                    // rate     samples bin     offset
                    { 3.2768e6, 32768,  11011,  1.1011e6 },  
                    { 2.4576e6, 8192,   3671,   1.1013e6 },
                    { 4.096e6,  4096,   1101,   1.101e6  },
                    { 3.072e6,  1024,   367,    1.101e6  },
                    { 2.56e6,   256,    111,    1.11e6   },
                    { 3.84e6,   128,    37,     1.11e6   },
                    { 3.2e6,    32,     11,     1.1e6    },
                    { 2.4e6,    8,      3,      0.9e6    }
            */
            RF.SetDigitizer(rfPin, sampleRate, numSamples, filterFreq, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);
            //RFDIAG.SetDebug(RF_DEBUG_OFF);
            RF.Prepare();
            if(IsDigitizerSettled == false)
            {
                TIME.Wait(DigitizerDelay);
                IsDigitizerSettled = true;
            }
            else TIME.Wait(SourceDelay);
            RF.StartMeasure(rfPin);
            TIME.Wait(SourceDelay);
            FloatM1D TimeDataM1D;
            RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, UTL_VOID);
            FloatM1D FreqDataM1D;
            RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, UTL_VOID);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
            power = (double)FreqDataM1D[SITE_1][bin];
            RAVEN_TRACE( "bin" , bin)
            RAVEN_TRACE( "FreqDataM1D[SITE_1][bin - 1]" , FreqDataM1D[SITE_1][bin - 1])
            RAVEN_TRACE( "FreqDataM1D[SITE_1][bin]" ,     FreqDataM1D[SITE_1][bin])
            RAVEN_TRACE( "FreqDataM1D[SITE_1][bin + 1]" , FreqDataM1D[SITE_1][bin + 1])

            bool is_nan = (power != power);
            RAVEN_TRACE("is_nan ",  is_nan)
            if(is_nan)
            {
                power = -999999.0;
            }

            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } // if( RFDIAG.GetSetupResolved())
    } // if(IsTesterSimulated == false)
    else // Tester is simulated
    {
        TimeDataM1D = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);

        FreqDataM1D = MATH.PowerFFT(TimeDataM1D);
        logdbm = FreqDataM1D;

        for( unsigned long n = 0; n < FreqDataM1D.GetSize(); n++ ) logdbm.SetValue(n, 10.0 * (MATH.Log(10.0 * FreqDataM1D[n] + 1e-21))); // wattsPerMilliwattScale = 1000.0/(impedance*2.0) = (Vrms^2/impedance)/1mW = 10.0 for impedance = 50 Ohms
        FreqDataM1D = logdbm;
        power = (double)FreqDataM1D[SITE_1][bin];
        //power = (double)level;
    }

    RAVEN_TRACE( "RAVENCheckIFToDigitizer::DigitizeAndMeasurePower" , "EXIT")
    return( rtnBool );
}

void RAVENCheckIFToDigitizer::FlipIFMatrixInputSwitch(unsigned int outputSwitchNum)
{
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixInputSwitch" , "ENTER")
    RAVEN_TRACE( "outputSwitchNum", outputSwitchNum)

    unsigned int toOutputSwitch;
    unsigned int inputSwitchArray[4][4] = { { 1, 2, 0, 0 }, { 1, 2, 3, 0 }, { 1, 2, 3, 4 }, { 1, 0, 3, 4 } };

    for( unsigned int outputIndex = 0; outputIndex < 4; outputIndex++ )
    {
        toOutputSwitch = inputSwitchArray[PortModuleNum - 1][outputIndex];
        if(toOutputSwitch > 0 && toOutputSwitch != outputSwitchNum) break; // found valid position to flip the switch to
    }

    // SetIFMatrixInput - Setups the IF matrix input section based on input mux # (1-4), output mux # (1-4)
    RAVEN_TRACE( "BrickNum", BrickNum)
    RAVEN_TRACE( "PortModuleNum", PortModuleNum)
    RAVEN_TRACE( "toOutputSwitch", toOutputSwitch)
    RAVEN_TRACE( "RFDIAG.SetIFMatrixInput(BrickNum, PortModuleNum, toOutputSwitch);", "CALL")

    RFDIAG.SetIFMatrixInput(BrickNum, PortModuleNum, toOutputSwitch);
    TIME.Wait(SourceDelay);
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixInputSwitch" , "EXIT")
}

void RAVENCheckIFToDigitizer::FlipIFMatrixOutputSwitch(unsigned int outputSwitchNum)
{
    if(RavenTrace) cout << "---------------------------FlipIFMatrixOutputSwitch( outputSwitchNum = " <<  outputSwitchNum << ")----------------------- " << endl;
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputSwitch", "ENTER")
    RAVEN_TRACE( "outputSwitchNum", outputSwitchNum)

    unsigned int toInputSwitch;
    unsigned int outputSwitchArray[4][4] = { { 1, 2, 3, 4 }, { 1, 2, 3, 0 }, { 0, 2, 3, 4 }, { 0, 0, 3, 4 } };

    for( unsigned int inputIndex = 0; inputIndex < 4; inputIndex++ )
    {
        toInputSwitch = outputSwitchArray[outputSwitchNum - 1][inputIndex];
        if(toInputSwitch > 0 && toInputSwitch != PortModuleNum) break; // found valid position to flip the switch to
    }

    // SetIFMatrixInput - Setups the IF matrix input section based on input mux # (1-4), output mux # (1-4)
    RAVEN_TRACE( "BrickNum", BrickNum)
    RAVEN_TRACE( "toInputSwitch", toInputSwitch)
    RAVEN_TRACE( "outputSwitchNum", outputSwitchNum)
    RAVEN_TRACE( "RFDIAG.SetIFMatrixOutput(BrickNum, toInputSwitch, outputSwitchNum);", "CALL")


    RFDIAG.SetIFMatrixOutput(BrickNum, toInputSwitch, outputSwitchNum);
    TIME.Wait(SourceDelay);
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputSwitch", "EXIT")
}

void RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainSwitch(unsigned short output)
{
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainSwitch", "ENTER")
    RAVEN_TRACE( "output", output)

    // read register
    unsigned short regValue = RFDIAG.ReadRegister(BrickNum, 0x34);

    // flip bit
    if(regValue & (MSB_BIT(2) << ((output - 1) << 2))) regValue &= (~MSB_BIT(2) << ((output - 1) << 2));
    else regValue |= (MSB_BIT(2) << ((output - 1) << 2));

    // program gain switch - write enable = MSB_BIT(3)
    RFDIAG.WriteRegister(BrickNum, 0x34, (MSB_BIT(3) << ((output - 1) << 2) | regValue));
    TIME.Wait(SourceDelay);
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainSwitch", "EXIT")

}

void RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainRelay(unsigned short output, bool gain)
{
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainRelay", "ENTER")
    RAVEN_TRACE( "output", output)
    RAVEN_TRACE( "gain", gain)

    // read register
    unsigned short regValue = RFDIAG.ReadRegister(BrickNum, 0x34);
    unsigned short relayBitValue = gain ? MSB_BIT(0) : MSB_BIT(1);

    // flip bit
    if(regValue & (relayBitValue << ((output - 1) << 2))) regValue &= (~relayBitValue << ((output - 1) << 2));
    else regValue |= (relayBitValue << ((output - 1) << 2));

    // program gain switch - write enable = MSB_BIT(3)
    RFDIAG.WriteRegister(BrickNum, 0x34, (MSB_BIT(3) << ((output - 1) << 2) | regValue));
    TIME.Wait(SourceDelay);
    RAVEN_TRACE( "RAVENCheckIFToDigitizer::FlipIFMatrixOutputGainRelay", "EXIT")
}
//=================================Calculate Bin===================================================
int RAVENCheckIFToDigitizer::CalculateBin(int    N,       // (in)    number of samples
                                          double Fs,      // (in)    sampling frequency (in kHz)
                                          double *Ftone)  // (inout) desired tone frequency (in kHz)
{
    double Mtemp     = 0.0;
    double M_local   = 0.0;
    int    M         = 0;   // (out)   bin number
    int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
                            // Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
                            //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs;
                            //3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (*Ftone * (double)(N)) / Fs;         // calculate fractional M:
    M  =  (int)(M_local + 0.5);                  // round to get an integer value for M:
    Mtemp = M;

    *Ftone = ((double)(M)) * Fs / ((double)N); // calculate actual bin tone
    while( Mtemp > (N / 2) )
    {
        Mtemp = N - Mtemp;
        NyqRegion = NyqRegion + 1;
        if(Mtemp < 0)
        {
            Mtemp = (Mtemp * (-1));
        }
    }
    M = (int)Mtemp;
    return M;
}
UDSTASK_CLASS(RAVENCheckIFToDigitizer)


