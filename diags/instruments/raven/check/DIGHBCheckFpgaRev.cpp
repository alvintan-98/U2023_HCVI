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
#include "RAVENCheckTestIDRegistry.h"					// for localRegistry[]
#include "dev/PinGroupFilter.h"                             // PinGroupFilter
#include "config/icpi_dighb/DIGHBGlobals.h"             // for CHANNELS_PER_BOARD
#include "dsp/diag/DSPDiag.h"

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;



void RAVENDIGHBCheckFpgaRev::InitParams() // Used to initialize Task data
{
    // if(!RFDIAG.IsHummingbird()) return; // RFDIAG.IsHummingbird() returns false at this point

    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENDIGHBCheckFpgaRev::TaskSetup() // Hardware setup
{
    if(!RFDIAG.IsHummingbird()) return;

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENDIGHBCheckFpgaRev::DCVTaskExecute() // Used to execute a Task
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

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    pDatalogger->DLogTestTitle("DIGHBCheckFpgaRev");

    if(!RFDIAG.IsHummingbird()) return;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
    if(RavenTrace) cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);   // Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());

    // loop pins
    for( utl_IPinMLIter i_pins = onePinPerSlot.Begin(); !i_pins.End(); ++i_pins )
    {
        PinM digpin = (*i_pins).GetPinName();
        digSlotNum = (*i_pins).GetBoardSlot();
        testID = digSlotNum * 1000;
        if(RavenTrace) cout << "\tdigpin = " << digpin << endl;

        //FPGA Revision
        revision = DSPDIAG.GetFPGARevision(digpin);
        GetTaskLimits("DIGHB_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
        if(using_sim) revision = expected;
        IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
        TaskPass &= pDatalogger->DLog(testID + 10, digpin, revision, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, commentString);
    }

	DatalogPassFailForRFBrick(TaskPass);
}


void RAVENDIGHBCheckFpgaRev::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!RFDIAG.IsHummingbird()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);

}

void RAVENDIGHBCheckFpgaRev::UpdateCharParams() // Used to update Char parameters
{
    if(!RFDIAG.IsHummingbird()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENDIGHBCheckFpgaRev)


