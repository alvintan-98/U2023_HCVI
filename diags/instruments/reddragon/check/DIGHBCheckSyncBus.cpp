/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckSyncBus.cpp
//
// Purpose: Checks the ADCs sample rates on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include <RunTimeData.hxx>                // for sync support
#include <EVO_SyncReference.hxx>          // for sync support

using namespace DCV;

static bool PrepSyncTable(const char *Name);

void REDDRAGONDIGHBCheckSyncBus::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckSyncBus::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckSyncBus::TaskSetup", "EXIT");
        return;
    }
}

void REDDRAGONDIGHBCheckSyncBus::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckSyncBus::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("DIGHBCheckSyncBus");

    if(!REDDRAGONBase::IsDIGHB)
    {
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
            UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            if (slot != -1)
            {
                if(!isBrickSelected(brickNum))
                    continue;

                StringS dlogMessage;
                dlogMessage = "DSP is not DIGHB. Skipping.";
                TaskPass &= DCV::GenericDlog::DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, dlogMessage, "");
            }
        }
        return;
    }

    double          power;
    double          refPower;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    FloatS          level = -26.0;      // source level in dBm MSB mux input
    StringS         commentString = "";
    int             numDigits = 3;
    PinM            rfPin;
    PinML           rfPinML;
    RFGeneratorM1D  GeneratorID;
    StringS 		syncTableName;
    double 			LOOffset = 1.101e6;
    double 			sampleRate = 125e6;

    TestedDigChanSet.clear();

    int numBricks = RFDIAG.GetNumBricks();

    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        if(brickNum == 1) rfPinML = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7";
        else // brickNum == 2
            rfPinML = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8";

        // Check validity pin group
        if(rfPinML.ValidGroup() == false) throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

        // Loop through the digitizer options
        for( UnsignedS digitizerOption = 1; digitizerOption <= 6; ++digitizerOption )
        {
            if(ReddragonTrace) cout << "digitizerOption = " << digitizerOption << endl;
            IntS numPins = rfPinML.GetNumPins();
            if(ReddragonTrace) cout << "rfPinML = " << rfPinML << ", Number of Pins = " << numPins << endl;

            for( int portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
            {
                testID = brickNum * 10000 + portModuleNum * 1000 + digitizerOption * 100;

                rfPin = rfPinML[portModuleNum - 1]; 
                StringS rfPinS = rfPin.GetName();
                //cout << "\t\trfPinML name = " << rfPinS << endl;

                //RFDIAG.SetDebug(RF_DEBUG_INFO);
                RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW, RF_DEFAULT_MODE);
                RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digitizerOption);
                RFDIAG.ResolveSetup("MySetup");
                //RFDIAG.SetDebug(RF_DEBUG_OFF);

                if(RFDIAG.GetSetupResolved())
                {
                    GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                    if(ReddragonTrace) cout << "GeneratorID = " << GeneratorID << endl;

                    if(GetDigitizerInfoString(rfPin, digInfoString))
                    {
                        if(!IsDigChanTested(digInfoString))
                        {
                            PinML digpins = RFDIAG.GetDIGPins(rfPin);
                            if(ReddragonTrace) cout << "\tdigpins = " << digpins << endl;

                            DSP.Initialize(digpins);
                            TIME.Wait(DigitizerDelay);

                            // setup the RF source and measure
                            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                            RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, level, frequency);
                            RFDIAG.SetMeasureUser(rfPin, RF_RCV_PATH_INC_6DB_GAIN_THRU, RF_INCIDENT, level, frequency, 1.101e6, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
                            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                            if(!using_sim) TIME.Wait(SourceDelay);

                            // loop on all system trigger pins
                            PinML sysTrigOutPins("ALL_SYSTRIGOUT"); // All 8 trigger pins from adapter board.

                            //-----------------------------------------------------------------------------------------------------------
                            // loop on system trigger pins 1-4
                            //-----------------------------------------------------------------------------------------------------------
                            syncTableName = (numBricks == 2) ? "TwoBrickSyncTable14" :
                                            (RFDIAG.GetBrickSlot(RF_BRICK_1) != -1) ? "FirstBrickSyncTable14" : "SecondBrickSyncTable14";

                            if(PrepSyncTable(syncTableName) == false)
                            {
                                throw TaskIncompleteException(syncTableName + " not valid");
                            }

                            for( int pinIndex = 0; pinIndex < 4; ++pinIndex )
                            {
                                // digitize and measure
                                DigitizeAndMeasurePower(rfPin, sysTrigOutPins[pinIndex], digitizerOption, sampleRate, LOOffset, refPower);

                                if(RFDumpTrace) RFDIAG.Dump(brickNum);

                                // Datalog
                                GetTaskLimits("PortPower", expected, loTol, hiTol, expected, loTol, hiTol);
                                IO.Print(commentString, "%s, %s, sampleRate = %.0f MHz, Brick%i", sysTrigOutPins[pinIndex].GetName(), digInfoString, (FloatS)sampleRate / 1e6, (UnsignedS)brickNum);
                                TaskPass &= pDatalogger->DLog(testID++, digpins[0], refPower, expected, expected + loTol, expected + hiTol, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                            }

                            //-----------------------------------------------------------------------------------------------------------
                            // loop on system trigger pins 5-8
                            //-----------------------------------------------------------------------------------------------------------
                            syncTableName = (numBricks == 2) ? "TwoBrickSyncTable58" :
                                            (RFDIAG.GetBrickSlot(RF_BRICK_1) != -1) ? "FirstBrickSyncTable58" : "SecondBrickSyncTable58";

                            if(PrepSyncTable(syncTableName) == false)
                            {
                                throw TaskIncompleteException(syncTableName + " not valid");
                            }

                            for( int pinIndex = 4; pinIndex < sysTrigOutPins.GetNumPins(); ++pinIndex )
                            {
                                // digitize and measure
                                DigitizeAndMeasurePower(rfPin, sysTrigOutPins[pinIndex], digitizerOption, sampleRate, LOOffset, refPower);

                                if(RFDumpTrace) RFDIAG.Dump(brickNum);

                                // Datalog
                                GetTaskLimits("PortPower", expected, loTol, hiTol, expected, loTol, hiTol);
                                IO.Print(commentString, "%s, %s, sampleRate = %.0f MHz, Brick%i", sysTrigOutPins[pinIndex].GetName(), digInfoString, (FloatS)sampleRate / 1e6, (UnsignedS)brickNum);
                                TaskPass &= pDatalogger->DLog(testID++, digpins[0], refPower, expected, expected + loTol, expected + hiTol, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                            }

                            // Set source to a low level
                            RF.SetSource(rfPin, -100.0, frequency);
                            if(!using_sim) TIME.Wait(SourceDelay);
                        } // if (!IsDigChanTested
                    }
                    else
                    {
                        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
                        pDatalogger->DLogFailMessage((int)slotNum, 0, 0, digInfoString, "");
                        pDatalogger->DLogTestMessage(0, "\t\t\t*** Please check configuration file.\n");
                    } // if( GetDigitizerInfoString(rfPin, digInfoString)
                } // if RFDIAG.GetSetupResolved()

                // sets up the port to a known state (port terminated, bypass amplifiers, and filters)
                RFDIAG.ResetPort(brickNum, portModuleNum);
                if(!using_sim) TIME.Wait(DigitizerDelay);
            } // for PortModule
        } // for digitizerOption

        RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait(3e-3);
    } // for brickNum

}


void REDDRAGONDIGHBCheckSyncBus::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);

}

void REDDRAGONDIGHBCheckSyncBus::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}

void REDDRAGONDIGHBCheckSyncBus::DigitizeAndMeasurePower(PinM rfPin, PinM triggerPin, UnsignedS digitizerOption, double sampleRate, double LOOffset, double& power)
{
    if(ReddragonTrace) cout << "---------------------------DigitizeAndMeasurePower( " << rfPin << ", " << triggerPin << ", digitizerOption " <<  digitizerOption << ", sampleRate " <<  sampleRate << ", LOOffset " <<  LOOffset << ", power " <<  power << ")----------------------- " << endl;
    FloatM1D    logdbm;
    int         bin = 1101;
    int         numSamples = sampleRate / 1000;
    double      filterFreq = 50e6;
    FloatM1D 	TimeDataM1D;
    FloatM1D 	FreqDataM1D;
    FloatM1D 	simTimeData;
    FloatM1D 	simFreqData;
    //PinML		triggerPin("SYSTRIGOUT1");


    RF.SetDigitizer(rfPin, sampleRate, numSamples, filterFreq, RF_HIGH_PRECISION, 100, RF_AVERAGE_UTP, 1, false);
    //RFDIAG.SetDebug(RF_DEBUG_OFF);

    // trigger connection management
    StringS syncRefStr = StringS("SyncRef") + triggerPin.GetResourceInstance();
    if(ReddragonTrace) cout << "RF.ConnectTrigger syncRefStr: " << syncRefStr << endl;
    RF.ConnectTrigger(rfPin,      DSPTriggerTypeS(DSP_TRIGGER_START), syncRefStr);
    RF.Prepare();
    SYS.ConnectSyncRef(triggerPin, syncRefStr);
    if(!using_sim) TIME.Wait(SourceDelay);

    RF.StartMeasure(rfPin);
    if(!using_sim) TIME.Wait(SourceDelay);
    PinML digpins = RFDIAG.GetDIGPins(rfPin);
    //DSPDIAG.DumpRegisters(digpins[0]);
    SYS.GenerateTrigger(triggerPin);
    if(!using_sim) TIME.Wait(SourceDelay);


    // trigger connection management
    SYS.DisconnectSyncRef(triggerPin);
    RF.DisconnectTrigger(rfPin, DSP_TRIGGER_START);

    simTimeData = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
    RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, simTimeData);
    simFreqData = MATH.PowerFFT(TimeDataM1D);
    RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, simFreqData);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
    power = (double)FreqDataM1D[SITE_1][bin];
    if(ReddragonTrace)
    {
        cout << "FreqDataM1D[" << bin - 1 << "] = " << FreqDataM1D[SITE_1][bin - 1] << endl;
        cout << "FreqDataM1D[" << bin << "] = " << FreqDataM1D[SITE_1][bin] << endl;
        cout << "FreqDataM1D[" << bin + 1 << "] = " << FreqDataM1D[SITE_1][bin + 1] << endl;
    }

    bool is_nan = (power != power);
    if(ReddragonTrace) cout << "is_nan " << is_nan << endl;
    if(is_nan)
    {
        power = -999999.0;
    }

}

bool REDDRAGONDIGHBCheckSyncBus::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    bool rtnBool = true;

    PinML digPin = RFDIAG.GetDIGPins(rfPin);
    utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
    utl_IPinMLIter ipinsIter = internal_pin.Begin();
    if(!ipinsIter.End())
    {
        StringS digpin = (*ipinsIter).GetPinName();
        if(ReddragonTrace) cout << "\tdigpin = " << digpin << endl;

        UnsignedS slot = (*ipinsIter).GetBoardSlot();
        UnsignedS channel = (*ipinsIter).GetBoardChannel();
        BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
        StringS coaxS = IsSysCoax ? "A" : "B";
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

    return( rtnBool );
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsDigChanTested - checks that the tested dig channels is in set, returns true if in set, otherwise adds the pair to the set of tested dig channels and returns false
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGONDIGHBCheckSyncBus::IsDigChanTested(const StringS& digInfoString)
{
    if(TestedDigChanSet.count(digInfoString) > 0)
    {
        return true; // tested pair is found in set
    }
    else
    {
        TestedDigChanSet.insert(digInfoString);   // insert dig channel to be tested
        return false;    // return false so that dig channel is tested
    }

} // IsDigChanTested

bool PrepSyncTable(const char *Name)
{
    bool ret = false;
    BaseSymbol *symb = TR_FindSymbol(Name);
    if(symb != NULL)
    {
        ret = ((EVO_SyncReference *)symb)->Execute();
    }
    return ret;
}

UDSTASK_CLASS(REDDRAGONDIGHBCheckSyncBus)

