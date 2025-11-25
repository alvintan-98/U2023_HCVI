/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: ViperChkBoardID.cpp
// Description:
//   Displays the Board ID and module ID.
//   Does not test anything (can't fail).
//
// History:
//   2015/11/17  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "ViperChkBoardID.h"
#include "dev/TaskFactory.h"

#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"

#include "UnisonIncludeDiag.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"

#include "testerbus/manager/TesterBusIf.h"          // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"           // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"      // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"  // for LTXC::Core::Resource

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkBoardID::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkBoardID::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout<<"Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

DiagStatus ViperChkBoardID::Execute(const utl_IPinML &iPins)
{
    VIPER_TRACE("ViperChkBoardID::Execute", "Begin");

    if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
    TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

    // test Title
    DLOG::DLogTestTitle( "ViperChkBoardID", StartTestID, EndTestID);

    Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();

    set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = iPins.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }

    cout << endl;
    set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
        int slot = (*slot_iter++);
        // Set pass status (no Dataviewer output)
        DLOG::DLogPassMessage(slot, -1, 0, "Pass", "");
        cout << endl;

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        cout << *instr << endl << endl;

        size_t  mod_count = instr->listModules().size();
        for (int m = 0; m < mod_count; m++)
        {
            if (instr->listModules()[m]->getName() == "CPIn")
            {
                continue;
            }

            if (instr->listModules()[m]->isAlive(hwc) == true)
            {
                instr->listModules()[m]->displayConfig(hwc, cout);
                cout << endl;
            }
        }

    } // slot loop
   cout << endl;

    VIPER_TRACE("ViperChkBoardID::Execute", "End");

    return DCVAPI::DIAGSTATUS_DONE;
};

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperChkBoardID::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkBoardID::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}
