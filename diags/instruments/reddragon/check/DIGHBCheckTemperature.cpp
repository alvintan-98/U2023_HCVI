/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckTemperature.cpp
//
// Purpose: Checks the temperature semsors on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource
#include "genericDlog.h"                                        // DCV::GenericDlog::
#include "system/diag/SYSTEMDiag.h"                             // UTL::UTL_SYSTEMDIAG
#include "XDB/Phoenix/derived/registers/HBDIG.h"                // HB registers
#include "config/icpi_dighb/DIGHBGlobals.h"                     // for CHANNELS_PER_BOARD

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;



void REDDRAGONDIGHBCheckTemperature::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONDIGHBCheckTemperature::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckTemperature::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckTemperature::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckTemperature::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    GenericDlog::useRegistry(localRegistry);

    GenericDlog::DLogTestTitle("DIGHBCheckTemperature");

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

    // TODO: Use XML limits
    double  minTemp = 5.0;
    double  maxTemp = 70.0;
    double  expTemp = INFINITY;
    double  temp = 0;

    PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.
                                  //cout << dighbpins << endl;
    utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

    PinGroupFilter filterOnePinPerSlot(iPins, DIGHB::CHANNELS_PER_BOARD);   // Select any available channel on the slot
    utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
    SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

    int numDigits = 1;
    SlotIPinMLMap::iterator slotItr;
    for( slotItr = onePinPerSlotMap.begin(); slotItr != onePinPerSlotMap.end(); slotItr++ )
    {
        int slot = (*slotItr).first;

        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
        TaskPass &= GenericDlog::DLog(10, slot, TR_NO_INT, temp, expTemp, minTemp, maxTemp,
                                      DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Output Temperature (i2c 0)", numDigits);

        temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
        TaskPass &= GenericDlog::DLog(20, slot, TR_NO_INT, temp, expTemp, minTemp, maxTemp,
                                      DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Input Temperature (i2c 1)", numDigits);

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


void REDDRAGONDIGHBCheckTemperature::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);
}

void REDDRAGONDIGHBCheckTemperature::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONDIGHBCheckTemperature)


