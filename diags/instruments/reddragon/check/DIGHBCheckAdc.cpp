/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckAdc.cpp
//
// Purpose: Checks the ADCs on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "XDB/Phoenix/derived/registers/HBDIG.h"                // HB registers

using namespace DCV;



void REDDRAGONDIGHBCheckAdc::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckAdc::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
                
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckAdc::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckAdc::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckAdc::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    pDatalogger->DLogTestTitle("DIGHBCheckAdc");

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

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
    StringS commentString = "";

    // Loop through the digitizer pins
    for (PinMLIter ipin = dighbpins.Begin(); !ipin.End(); ++ipin)
    {
        IntM slotNum = (*ipin).GetSlotNumber();
        IntM slotChan = (*ipin).GetSlotChannel();
        PinM pin = *ipin;
        if (ReddragonTrace) std::cout << "slotNum: " << slotNum << "\tslotChan: " << slotChan << "\tpin: " << pin << std::endl;

        // Walk a "1" across the data bus
        for (unsigned short pattern = 1; pattern != 0; pattern <<= 1)
        {
            UnsignedS testID = pattern * 10;
            // Set the internal test pattern of the ADCLS (ADC52LB69)
            //const unsigned char mode = 0x66; // single pattern for CHA & CHB of ADC52LB69
            //DSPDIAG.SetTestPatternADCLS(*ipin, mode, pattern);

            // This reads the internal memory for the test pattern that was set and triggered above
            //unsigned short read_pattern = DSPDIAG.ReadTestPatternFromMemory(*ipin)
            UnsignedM1D patternData = DigitizePattern(*ipin, 16, 150e6, pattern);
            //cout << "patternData: " << patternData << endl;
            if (ReddragonTrace) std::cout << "patternData: " << std::hex << std::uppercase << patternData << std::nouppercase << std::dec << "\tIsPatternValid: " << IsPatternValid(patternData[SITE_1][0]) << "\tIsPatternRepeatable: " << IsPatternRepeatable(patternData) << std::endl;

            //GetTaskLimits("ADCLS_Data_Bus", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
            //IO.Print(commentString, " ADCLS Data Bus Test, Pattern = %8x ", pattern);
            //TaskPass &= pDatalogger->DLog(testID, *ipin, read_pattern, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_INT, commentString);

            if (IsPatternValid(patternData[SITE_1][0]) && IsPatternRepeatable(patternData))
            {
                IO.Print(commentString, " ADCLS Data Bus Test, TestPattern = %8x ", (UnsignedS) pattern);
                TaskPass &= pDatalogger->DLogPassMessage(slotNum[SITE_1].GetScalarValue(), slotChan[SITE_1].GetScalarValue(), testID, commentString, "");
            }
            else
            {
                IO.Print(commentString, " ADCLS Data Bus Test, TestPattern = %8x, ReadPattern = %8x ", (UnsignedS) pattern, (UnsignedS) patternData[SITE_1][0]);
                TaskPass &= pDatalogger->DLogFailMessage(slotNum[SITE_1].GetScalarValue(), slotChan[SITE_1].GetScalarValue(), testID, commentString, "");
                //pDatalogger->DLogTestMessage( 0, "" );
            }
        } //for (unsigned int pattern

    } // for (PinMLIter

    // adding pass/fail report to the brick slot, otherwise the pass/fail count will not appear in summary
    for (int brickNum = 1; brickNum <= 2; ++brickNum)
    {
        UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK) brickNum);
        if (RFDIAG.GetBrickSlot((RF_BRICK) brickNum) != -1)
        {
            if(!isBrickSelected(brickNum))
                continue;

            if (TaskPass)
                pDatalogger->DLogPassMessage(slot, 0, 0, "", "");
            else
                pDatalogger->DLogFailMessage(slot, 0, 0, "", "");
        }
    }
}


void REDDRAGONDIGHBCheckAdc::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
    DSP.Initialize(dighbpins);
    TIME.Wait(DigitizerDelay);

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if (!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONDIGHBCheckAdc::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if (DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


//--------------------------------------------------------------------------------------------------------------------------
// Uses the DIGHSB to start digitizing signals on the input pin.
//--------------------------------------------------------------------------------------------------------------------------
UnsignedM1D REDDRAGONDIGHBCheckAdc::DigitizePattern(const PinM& InputPin, const UnsignedS& NumSamples, const FloatS& SampleRate, const unsigned short& pattern)
{
    if (ReddragonTrace) std::cout << "DigitizePattern( " << InputPin << ", NumSamples=" << NumSamples << ", SampleRate="<< SampleRate  << ", pattern=" << pattern  << " )" << std::endl;

    // Define a waveform to contain the digitized input signal
    DSP.DefineWaveform("Waveform", InputPin);
    DSP.DisableDownconversionMode(InputPin);
    DSP.SetSampleRate("Waveform", SampleRate);
    DSP.SetPoints("Waveform", NumSamples);
    DSP.SetFilter("Waveform", DSP_FILTER_BYPASS, 50e6);
    DSP.SetLoopCount("Waveform", 1);

    // Select and prepare waveform
    DSP.Select("Waveform", InputPin);
    DSP.Prepare();

    // Set the internal test pattern of the ADCLS (ADC52LB69)
    const unsigned char mode = 0x66; // single pattern for CHA & CHB of ADC52LB69
    DSPDIAG.SetTestPatternADCLS(InputPin, mode, pattern);

    // Start the digitizer and wait for capture to finish
    DSP.Start(InputPin);
    DSP.Wait(InputPin);

    // Read back data using sized SV array
    //FloatM1D waveData(NumSamples), simData(NumSamples, pattern);
    //DSP.ReadWaveform("Waveform", InputPin, waveData, simData);
    //if (ReddragonTrace) std::cout << "waveData: " << waveData << std::endl;

    unsigned long simData =  pattern << 7; 
    UnsignedM1D sampleData(NumSamples);
    DSPDIAG.Write(InputPin, MEMDAT_P, 0x00000000);
    for (int idx = 0 ; idx < NumSamples; ++idx)
    {
        unsigned long sample = (using_sim ? pattern << 7 : DSPDIAG.Read(InputPin, MEMDAT));
        sample >>=7;
        if (ReddragonTrace) std::cout << "\t sample: " <<  std::hex << std::uppercase << sample << std::nouppercase << std::dec << std::endl;
        sampleData[SITE_1][idx] = sample;
        //sampleData[SITE_1][idx] = (unsigned long)((waveData[SITE_1][idx] / 32767.5 - 0.5) * 128.0);
    }
    if (ReddragonTrace) std::cout << "sampleData: " <<  std::hex << std::uppercase << sampleData << std::nouppercase << std::dec << std::endl;

    return sampleData;
}

BoolS REDDRAGONDIGHBCheckAdc::IsPatternValid(const unsigned short& pattern)
{
    unsigned short patterns[] = {0x1,0x2,0x4,0x8,0x10,0x20,0x40,0x80,0x100,0x200,0x400,0x800,0x1000,0x2000,0x4000,0x8000};

    std::set<unsigned short> patternsSet (patterns, patterns+16);

    return (patternsSet.count(pattern)!=0);
}

BoolS REDDRAGONDIGHBCheckAdc::IsPatternRepeatable(UnsignedM1D patternData)
{
    return (patternData==patternData[SITE_1][0]);
}

UDSTASK_CLASS(REDDRAGONDIGHBCheckAdc)

