/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckFpgaRev.cpp
//
// Purpose: Checks the revision levels of all on-board FPGAs.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"               // for localRegistry[]
#include "dev/PinGroupFilter.h"                         // PinGroupFilter
#include "config/icpi_dighb/DIGHBGlobals.h"             // for CHANNELS_PER_BOARD

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

void REDDRAGONDIGHBCheckFpgaRev::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckFpgaRev::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckFpgaRev::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckFpgaRev::DCVTaskExecute() // Used to execute a Task
{
    int             testID;
    UnsignedS       digSlotNum;
    unsigned long   revision;
    UnsignedS       expected;
    UnsignedS       loLimit;
    UnsignedS       hiLimit;
    StringS         commentString;

    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckFpgaRev::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    pDatalogger->DLogTestTitle("DIGHBCheckFpgaRev");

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
    if(ReddragonTrace) cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);   // Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());

    // loop pins
    for( utl_IPinMLIter i_pins = onePinPerSlot.Begin(); !i_pins.End(); ++i_pins )
    {
        PinM digpin = (*i_pins).GetPinName();
        digSlotNum = (*i_pins).GetBoardSlot();
        testID = digSlotNum * 1000;
        if(ReddragonTrace) cout << "\tdigpin = " << digpin << endl;

        //FPGA Revision
        revision = DSPDIAG.GetFPGARevision(digpin);
        GetTaskLimits("DIGHB_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
        if(using_sim) revision = expected;
        IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
        TaskPass &= pDatalogger->DLog(testID + 10, digpin, revision, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, commentString);
    }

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


void REDDRAGONDIGHBCheckFpgaRev::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);

}

void REDDRAGONDIGHBCheckFpgaRev::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONDIGHBCheckFpgaRev)
