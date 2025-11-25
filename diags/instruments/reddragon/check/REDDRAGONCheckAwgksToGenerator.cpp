// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCheckAwgksToGenerator.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCheckAwgksToGenerator.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                    // for GNUPlotSV
#include "DiagCommonSupport.h"            // for mathConstants
#include "DcvDlogControl.h"
#include "dev/UTLRFSetupManager.h"

using namespace DCV;

namespace
{
    struct AwgksParams {
        StringS hwTypeName;
        double genLevel;
    };
    AwgksParams awgksParams[] {
      // hwType, genLevel
      { "WDSPDIG",    -30.0 },
      { "DIGHB"  ,    -34.0 },
    };

} // namespace

void REDDRAGONCheckAwgksToGenerator::GetAwgksValues(double& genLevel)
{
    bool isFound(false);
    for (auto const &awgksParam : awgksParams) {
      if (GetDigSlots(awgksParam.hwTypeName).any()) {
        if (isFound)
          throw TaskIncompleteException("Only one DSP DIG instrument type is allowed"); // multiple hwtypes found
        else {
          isFound = true;
          genLevel = awgksParam.genLevel;
        }
      }
    }
    if (!isFound)
      throw TaskIncompleteException("At least one DSP DIG instrument type is required"); // no hwtypes found
}

void REDDRAGONCheckAwgksToGenerator::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    double genLevel = -34.0;
    GetAwgksValues(genLevel);
    // characterization parameters added here.
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("GeneratorLevel", "Generator Level, Min = -60.0dBm, Max = 10.0dBm.", FloatS(genLevel));
    AddCharParameter("ModulationFreq", "Modulation Freq, Min = 10KHz, Max = 100KHz.", FloatS(50.0));
    AddCharParameter("QuadraturePhaseAdj", "QuadraturePhaseAdj, Min = -0.1rad, Max = 0.1rad.", FloatS(0.0));
}

void REDDRAGONCheckAwgksToGenerator::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckAwgksToGenerator::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONCheckAwgksToGenerator::DCVTaskExecute() // Used to execute a Task
{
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
        
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    { 
        REDDRAGON_TRACE("REDDRAGONCheckAwgksToGenerator::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    bool resourcesAreValid;
    LTXC::Core::Resource resources("AWGKS", &resourcesAreValid);
    if (!resourcesAreValid)
    {
        pDatalogger->DLogTestTitle("REDDRAGONCheckAwgkstoGenerator");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
            if(!isBrickSelected(brickNum))
                continue;

            UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            if (slot != -1)
            {
                StringS dlogMessage;
                dlogMessage = "AWGKS is not present. Skipping.";
                TaskPass &= DCV::GenericDlog::DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, dlogMessage, "");
            }
        }
        return;
    }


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
    FloatS1D        freqArray(2);

    freqArray[0] = 1e9;
    freqArray[1] = 2.5e9;


    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    level = GeneratorLevel;

    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if(!isBrickSelected(brickNum))
            continue;

        IsDigitizerSettled = false;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if (slotNum < 0)
            continue;
        REDDRAGON_TRACE("Number of Bricks = ",  numBricks)
        REDDRAGON_TRACE("Brick Slot Number = ",  slotNum)

        rfPin = GetFirstPinForBrick(brickNum);
        StringS rfPinS = rfPin.GetName();

        for( UnsignedS generatorOption = 1; generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++generatorOption )
        {
            REDDRAGON_TRACE("NumberofGeneratorOption = ",  RFDIAG.GetNumGeneratorOptions())
            REDDRAGON_TRACE("generatorOption = ",  generatorOption)

            // Define Setups
            if(rfPin.Valid())
            {
                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                RFDIAG.DefineSetup("KsSrcModSetup", rfPin, RF_SOURCE_MOD, (RF_RESOURCE_MODE)(RF_DEFAULT_MODE|RF_EXTERNAL), generatorOption);
                //RF.DefineSetup("KsSrcModSetup", rfPin, RF_SOURCE_MOD, RF_EXTERNAL);
                RF.DefineSetup("KsSrcModSetup", rfPin, RF_MEASURE, RF_EXTERNAL);
                RF.ResolveSetup("KsSrcModSetup");
                SetupIsResolved = RFDIAG.GetSetupResolved();               
                //RFDIAG.SetDebug(RF_DEBUG_OFF);
            }
            else
            {
                throw TaskIncompleteException(rfPin.GetName() + " is not valid");
            }
            //TIME.Wait(0.1);


            for(int freqIndex = 0;  freqIndex < freqArray.GetSize(); ++freqIndex)
            {
               frequency = freqArray[freqIndex];
               if(SetupIsResolved)
               {
                IsAwgSettled = false;
                GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
               }
            
               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
               // RF Reference Signal, REDDRAGONCheckAwgkstoGenerator
               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

               pDatalogger->DLogTestTitle("REDDRAGONCheckAwgkstoGenerator_RFReferenceSignal");
               if(SetupIsResolved)
               {
                   // setup source
                   //RFDIAG.SetDebug(RF_DEBUG_INFO);
                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   //RF.SetSource(rfPin, level, frequency);
                   RFDIAG.SetSource(rfPin, RF_SRC_PATH_1, level, frequency);
                   TIME.Wait(SourceDelay);

                       if(ReddragonTrace)
                           RFDIAG.Dump(brickNum);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, referenceFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);
                   //RFDIAG.SetDebug(RF_DEBUG_OFF);

                   PlotTimeAndFrequencyDomain("CW_Reference_Signal", level, frequency, 0.0, rfPinS);

                   // Datalog
                   StringS limitName;
                   int genID = (UnsignedS)GeneratorID[SITE_1][0];
                   StringS brkConfig = ((genID%2) ^ (brickNum%2)) ? "CrossBrk" : "SameBrk";
                   IO.Print(limitName, "RFReferenceSignal_Power_%s_%.1fGHz", brkConfig, frequency / (FloatS)1e9);
                   GetTaskLimits(limitName, expected, loTol, hiTol, expected, loTol, hiTol);

                   if(using_sim) referenceFreqPower = expected;
                   IO.Print(commentString, "RFReferenceSignalPower, Generator%u %.2f dBm, %.1f GHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 0, brickNum, genID, 1, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DBM, commentString, numDigits);
               }
               else
               {
                   REDDRAGON_TRACE("\tTask",  "RFReferenceSignal")
                   REDDRAGON_TRACE("\tNo AWGKS for generatorOption",  generatorOption)
                   REDDRAGON_TRACE("\tBrick Slot Number",  slotNum)
                   pDatalogger->DLogTestMessage(0, "");
               }


               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
               // I Modulation, REDDRAGONCheckAwgkstoGenerator
               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

               pDatalogger->DLogTestTitle("REDDRAGONCheckAwgkstoGenerator_IModulation");
               if(SetupIsResolved)
               {
                   // setup awg
                   //RFDIAG.SetDebug(RF_DEBUG_INFO);
                   modPhase = 0.0;
                   StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                       if(ReddragonTrace)
                           RFDIAG.Dump(brickNum);
                   //RFDIAG.SetDebug(RF_DEBUG_OFF);

                   //TODO: awgPins = RFDIAG.GetAWGPins( rfPin, RF_MODULATION_I); // currently returns an empty string

                   PlotTimeAndFrequencyDomain("I_Modulation", level, frequency, ModulationFreq, rfPinS);

                   // Datalog
                   GetTaskLimits("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) centerFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 1, 0, frequency / (FloatS)1e8);
                   DcvDlogControl::SetStdfEnable(false);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                   DcvDlogControl::SetStdfEnable(true);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) upperSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "UpperSideBandRelativeToCarrier, Generator%u, %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 2, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, upperSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   if(using_sim) lowerSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 3, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, lowerSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   RF.DeleteWaveform("wave");

                   RF.DisconnectAWG(rfPin);

                   if(lowerSideBandFreqPower - referenceFreqPower < -30.0)
                   {
                       IO.Print(commentString, "\t*** Please Check AWGKS I cable to Generator%u", (UnsignedS)GeneratorID[SITE_1][0]);
                       pDatalogger->DLogTestMessage(0, commentString);
                   }
               }
               else
               {
                   REDDRAGON_TRACE("\tTask",  "IModulation")
                   REDDRAGON_TRACE("\tNo AWGKS for generatorOption",  generatorOption)
                   REDDRAGON_TRACE("\tBrick Slot Number",  slotNum)
                   pDatalogger->DLogTestMessage(0, "");
               }


               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
               // Q Modulation, REDDRAGONCheckAwgkstoGenerator
               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

               pDatalogger->DLogTestTitle("REDDRAGONCheckAwgkstoGenerator_QModulation");
               if(SetupIsResolved)
               {
                   // setup awg
                   //RFDIAG.SetDebug(RF_DEBUG_INFO);
                   modPhase = 0.0;
                   StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_Q);
                   //RFDIAG.SetDebug(RF_DEBUG_OFF);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                   PlotTimeAndFrequencyDomain("Q_Modulation", level, frequency, ModulationFreq, rfPinS);

                   // Datalog
                   GetTaskLimits("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) centerFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 1, 0, frequency / (FloatS)1e8);
                   DcvDlogControl::SetStdfEnable(false);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                   DcvDlogControl::SetStdfEnable(true);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) upperSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 2, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, upperSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   if(using_sim) lowerSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 3, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, lowerSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   RF.DeleteWaveform("wave");

                   RF.DisconnectAWG(rfPin);

                   if(lowerSideBandFreqPower - referenceFreqPower < -30.0)
                   {
                       IO.Print(commentString, "\t*** Please Check AWGKS Q cable to Generator%u", (UnsignedS)GeneratorID[SITE_1][0]);
                       pDatalogger->DLogTestMessage(0, commentString);
                   }
               }
               else
               {
                   REDDRAGON_TRACE("\tTask",  "QModulation")
                   REDDRAGON_TRACE("\tNo AWGKS for generatorOption",  generatorOption)
                   REDDRAGON_TRACE("\tBrick Slot Number",  slotNum)
                   pDatalogger->DLogTestMessage(0, "");
               }


               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
               // IQ Modulation, REDDRAGONCheckAwgkstoGenerator
               //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

               pDatalogger->DLogTestTitle("REDDRAGONCheckAwgkstoGenerator_QuadratureModulation");
               if(SetupIsResolved)
               {
                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                   // IQ Modulation, I and Q at same phase
                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                   // setup awg
                   modPhase = 0.0;
                   StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                   PlotTimeAndFrequencyDomain("IQ_Modulation", level, frequency, ModulationFreq, rfPinS);

                   // Datalog
                   GetTaskLimits("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) centerFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "IQ_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 1, 0, frequency / (FloatS)1e8);
                   DcvDlogControl::SetStdfEnable(false);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                   DcvDlogControl::SetStdfEnable(true);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("IQ_SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) upperSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "IQ_UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 2, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, upperSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("IQ_SideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) lowerSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "IQ_LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 3, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, lowerSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);


                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   RF.DeleteWaveform("wave");

                   RF.DisconnectAWG(rfPin);

                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                   // IQ Modulation, I leads Q
                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                   // setup awg
                   modPhase = -MLIB_PI / 2.0;
                   StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                   PlotTimeAndFrequencyDomain("Quadrature_Modulation_IleadsQ", level, frequency, ModulationFreq, rfPinS);

                   // Datalog
                   GetTaskLimits("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) centerFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "IleadsQ_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 4, 0, frequency / (FloatS)1e8);
                   DcvDlogControl::SetStdfEnable(false);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                   DcvDlogControl::SetStdfEnable(true);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("IleadsQ_UpperSideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) upperSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "IleadsQ_UpperSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 5, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, upperSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   RF.DeleteWaveform("wave");

                   RF.DisconnectAWG(rfPin);

                   if(lowerSideBandFreqPower > upperSideBandFreqPower - 30.0)
                   {
                       IO.Print(commentString, "\t*** Please Check if AWGKS I and Q cables to Generator%u are swapped?", (UnsignedS)GeneratorID[SITE_1][0]);
                       pDatalogger->DLogTestMessage(0, commentString);
                   }

                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                   // IQ Modulation, Q leads I
                   //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

                   // setup awg
                   modPhase = +MLIB_PI / 2.0;
                   StartSineWaveModulation("wave", rfPin, 200e6, 50e3, ModulationFreq, modPhase, RF_MODULATION_I_Q);

                   DigitizeAndMeasurePower(rfPin, level, frequency, ModulationFreq, centerFreqPower, lowerSideBandFreqPower, upperSideBandFreqPower);

                   PlotTimeAndFrequencyDomain("Quadrature_Modulation_QleadsI", level, frequency, ModulationFreq, rfPinS);

                   // Datalog
                   GetTaskLimits("CarrierFrequencySuppresion_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) centerFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "QleadsI_CarrierFrequencySuppresion, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 6, 0, frequency / (FloatS)1e8);
                   DcvDlogControl::SetStdfEnable(false);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);
                   DcvDlogControl::SetStdfEnable(true);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, centerFreqPower - referenceFreqPower, expected, loTol, -loTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                   GetTaskLimits("QleadsI_LowerSideBandRelativeToCarrier_dB", expected, loTol, hiTol, expected, loTol, hiTol);
                   if(using_sim) lowerSideBandFreqPower = expected + referenceFreqPower;
                   IO.Print(commentString, "QleadsI_LowerSideBandRelativeToCarrier, Generator%u %.2f dBm, %.1f GHz, modulation %.1f kHz, %.1f deg, %s", (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), modPhase * 180.0 / MLIB_PI, rfPinS);
                   dlogTestID = GetDlogTestID(0, 0, 0, 1, brickNum, generatorOption, 7, 0, frequency / (FloatS)1e8);
                   TaskPass &= pDatalogger->DLog(dlogTestID, rfPin, lowerSideBandFreqPower - referenceFreqPower, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                       if(RF.GetModulationState(rfPin) == true)
                           RF.DisableModulation(rfPin);

                   RF.DeleteWaveform("wave");

                   RF.DisconnectAWG(rfPin);

                   if(upperSideBandFreqPower > lowerSideBandFreqPower - 30.0)
                   {
                       IO.Print(commentString, "\t*** Please Check if AWGKS I and Q cables to Generator%u are swapped?", (UnsignedS)GeneratorID[SITE_1][0]);
                       pDatalogger->DLogTestMessage(0, commentString);
                   }
               }
               else
               {
                   REDDRAGON_TRACE("\tTask",  "QuadratureModulation")
                   REDDRAGON_TRACE("\tNo AWGKS for generatorOption",  generatorOption)
                   REDDRAGON_TRACE("\tBrick Slot Number",  slotNum)
                   pDatalogger->DLogTestMessage(0, "");
               }

            } //for freqIndex

            // set generator source back to RF_SOURCE_CW, RF_DEFAULT_MOD
            if(SetupIsResolved)
            {
                RF.StopAWG(rfPin, RF_MODULATION_I_Q);
                RF.SetSource(rfPin, -100.0, frequency);
                RFDIAG.SetSourceMux(brickNum, 3, frequency, -20, RF_MUX_INPUT_A);
            }
            TIME.Wait(SourceDelay);

            // Resets the mux and port to a known state
            RFDIAG.ResetMux(brickNum, 1);
            RFDIAG.ResetPort(brickNum, 1);
        } // for generatorOption

    } // for brickNum

} // DCVTaskExecute


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckAwgksToGenerator::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONCheckAwgksToGenerator::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONCheckAwgksToGenerator::GetCharParameters()
{
    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlot = ",  EnablePlot)

    // EnablePlotSave
    EnablePlotSave = false;

    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotSave = ",  EnablePlotSave)

    // GeneratorLevel
    GeneratorLevel = -10.0;
    if(!GetCharParameter("GeneratorLevel", GeneratorLevel))
    {
        cout << "Internal Error: Characaterization Parameter GeneratorLevel not found" << endl;
    }

    // Check frequency parameter boundaries
    if(GeneratorLevel < -60.0) GeneratorLevel = -60.0;
    if(GeneratorLevel > 10.0) GeneratorLevel = 10.0;
    REDDRAGON_TRACE("GeneratorLevel = ",  GeneratorLevel)

    // ModulationFreq
    ModulationFreq = 50.0;
    if(!GetCharParameter("ModulationFreq", ModulationFreq))
    {
        cout << "Internal Error: Characaterization Parameter ModulationFreq not found" << endl;
    }

    // Check frequency parameter boundaries
    if(ModulationFreq < 10) ModulationFreq = 10;
    if(ModulationFreq > 100) ModulationFreq = 100;
    ModulationFreq *= 1e3; // Optool is in MHz
    REDDRAGON_TRACE("ModulationFreq = ",  ModulationFreq)

    // QuadraturePhaseAdj
    QuadraturePhaseAdj = 0.0;
    if(!GetCharParameter("QuadraturePhaseAdj", QuadraturePhaseAdj))
    {
        cout << "Internal Error: Characaterization Parameter QuadraturePhaseAdj not found" << endl;
    }

    // Check frequency parameter boundaries
    if(QuadraturePhaseAdj < -0.1) QuadraturePhaseAdj = -0.1;
    if(QuadraturePhaseAdj > 0.1) QuadraturePhaseAdj = 0.1;
    REDDRAGON_TRACE("QuadraturePhaseAdj = ",  QuadraturePhaseAdj)

} // GetCharParameters()

void REDDRAGONCheckAwgksToGenerator::DigitizeAndMeasurePower(PinM rfPin, FloatS level, FloatS frequency, double ModulationFreq, double& centerFreqPower, double& lowerSideBandFreqPower, double& upperSideBandFreqPower)
{
    int  bin;
    int  numSamples;
    FloatS LOOffset;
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
    //RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_INC_6DB_GAIN_THRU, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
    RFRcvPathS rfMeasurePath = RF_RCV_PATH_7;
    double maxMeasLevel = RFDIAG.GetMeasureMaxLevel(rfMeasurePath, frequency);
    RFDIAG.SetMeasureUser(rfPin, rfMeasurePath, RF_INCIDENT, maxMeasLevel, frequency, LOOffset, RF_FILTER_LOW_PASS, 1.0e6, UTL_VOID);
    RF.SetDigitizer(rfPin, DigSampleRate, numSamples, 50e6, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);

    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    RF.Prepare();
    if(IsDigitizerSettled == false)
    {
        TIME.Wait(DigitizerDelay);
        IsDigitizerSettled = true;
    }
    else TIME.Wait(SourceDelay);
    RF.StartMeasure(rfPin);
    RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, UTL_VOID);
    RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, UTL_VOID);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
    TimeDataS1D = TimeDataM1D[SITE_1];
    FreqDataS1D = FreqDataM1D[SITE_1];

    // get center frequency power
    desiredTone = LOOffset;
    bin = CalculateBin(numSamples, DigSampleRate, desiredTone);
    centerFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // get center frequency power
    desiredTone = LOOffset + ModulationFreq;
    bin = CalculateBin(numSamples, DigSampleRate, desiredTone);
    lowerSideBandFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // get center frequency power
    desiredTone = LOOffset - ModulationFreq;
    bin = CalculateBin(numSamples, DigSampleRate, desiredTone);
    upperSideBandFreqPower = (double)FreqDataM1D[SITE_1][bin];

    // return to saved setup
    //RF.SelectSetup(SavedSetup);

} // REDDRAGONCheckAwgksToGenerator::DigitizeAndMeasurePower()

void REDDRAGONCheckAwgksToGenerator::StartSineWaveModulation(const StringS& Wave, const PinM rfPin, const FloatM rate, const FloatM filter_frequency, const FloatM frequency, const FloatM phase, const RFModulationModeS mode)
{
    RF.StopAWG(rfPin, mode);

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
    RF.SetAWGCommonModeOffset(rfPin, 0.0, mode);
    RF.SetAWGGain(rfPin, 0.5, DSP_ANALOG_GAIN, mode, RF_TONE_1);
    RF.Prepare();
    RF.ConnectAWG(rfPin, mode);
    //RF.SetAWGGain(rfPin, 0.884, DSP_ANALOG_GAIN, mode, RF_TONE_1);
    RF.EnableModulation(rfPin);
    if(IsAwgSettled == false)
    {
        TIME.Wait(DigitizerDelay);
        IsAwgSettled = true;
    }
    else TIME.Wait(SourceDelay);

    RF.StartAWG(rfPin, mode);
} // REDDRAGONCheckAwgksToGenerator::StartSineWaveModulation()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot time and frequency domain
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCheckAwgksToGenerator::PlotTimeAndFrequencyDomain(StringS SeriesName, FloatS level, FloatS frequency, FloatS ModulationFreq, StringS pinNameS)
{
    if(EnablePlot)
    {
        BoolS Persist_Mode = true;
        IntS mySeries = 0;
        StringS genStr, titleStr, title_Str;
        IO.Print(genStr, "Gen%u", (UnsignedS)GeneratorID[SITE_1][0]);
        IO.Print(titleStr, "%s, %s %.2f dBm %.1f GHz, modFreq %.1f kHz, %s, %s", SeriesName, genStr, level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), pinNameS, TesterNameString);
        IO.Print(title_Str, "%s_%s_%.2fdBm_%.1fGHz_modFreq_%.1fkHz_%s_%s", SeriesName, genStr, level, frequency / (FloatS)1e9, FloatS(ModulationFreq / 1e3), pinNameS, TesterNameString);

        //GNUPlotSV  my1stPlot("Timedata", SeriesName + "_" + genStr + "_" + pinNameS + "_" + TesterNameString + " Time Domain");
        //my1stPlot.SetPersist(Persist_Mode);
        //my1stPlot.PlotTimeDomain(mySeries, TimeDataS1D, DigSampleRate, SeriesName + "_" + genStr + "_" + pinNameS); 
        //my1stPlot.Close();

        GNUPlotSV  my2ndPlot("LogdBmdata", title_Str);
        my2ndPlot.SetPersist(Persist_Mode);
        my2ndPlot.PlotdBm(mySeries, TimeDataS1D, DigSampleRate, title_Str); 
        if(EnablePlotSave)
        {
            my2ndPlot.SetTitle(titleStr);
            my2ndPlot.DoPlot("/tmp/AWGksToGen_" + title_Str + ".png"); // saves plot
        }
        else
        {
            my2ndPlot.SetTitle(titleStr);
            my2ndPlot.DoPlot(); // saves plot
        }
        my2ndPlot.Close();
    }

}


UDSTASK_CLASS(REDDRAGONCheckAwgksToGenerator)


