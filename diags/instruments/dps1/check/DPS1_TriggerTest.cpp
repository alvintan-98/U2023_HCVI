/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_TriggerTest.cpp
//
// Purpose: Do trigger connectivity check
//
// History:
//  01/18/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"										// Class definition (must be first #include)
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"				// DPS1 registers
#include "config/phx_dps1/DPS1Globals.h"
#include "dev/PinGroupFilter.h"									// PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"					// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"										// for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "EventBusTest.h"


using namespace LTXC;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace LTXC::PHX_DPS1::SEG1::CPIN;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_TriggerTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Trigger Bus Chk");

    bool status=true;
    int  slot=0;
    DCV::TriggerReg_t trigReg;

    // Filter pins by group
    PinGroupFilter filtGrp(iPins, MAX_RESOURCES_PER_BOARD_DPS1); // Select any available one channel on the board
    utl_IPinML pinGrp(filtGrp.PinMLGroup());

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Resource rsrc(pinGrp.GetFilteredTesterBusResource());

    //loop on all resources (regFmt=0).
    for(RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        slot =rItr.getSlotId();

        // push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*rItr );
        reg.setResource(hwc.getResource());

		//---------------------------------------------
		// Regarding to the register EVRDBG, there are 
		// six bits data in the XDAT field to allow us
		// to detect the trigger signal. This test will 
		// test six out of eight trigger lines only.
		//---------------------------------------------
        //------------------------------
        // CPIN -> MPAT
        //------------------------------
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;
        trigReg.srcAddr       = PHX_DPS1::SEG0::CPIN::EV1DBG;
        trigReg.srcXdatOffset = PHX_DPS1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = PHX_DPS1::SEG0::CPIN::EV1DBG_FRC_WE;
        trigReg.srcFrc        = PHX_DPS1::SEG0::CPIN::EV1DBG_FRC;

        trigReg.desName       = "DPS1x";
        trigReg.desSegNum     = 1;
        trigReg.desAddr       = PHX_DPS1::SEG1::CPIN::EVRDBG;
        trigReg.desXdatOffset = PHX_DPS1::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        //------------------------------
        // MPAT -> CPIN
        //------------------------------
        trigReg.srcName       = "DPS1x";
        trigReg.srcSegNum     = 1;
        trigReg.srcAddr       = PHX_DPS1::SEG1::CPIN::EVRDBG;
        trigReg.srcXdatOffset = PHX_DPS1::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = PHX_DPS1::SEG1::CPIN::EVRDBG_FRC_WE;
        trigReg.srcFrc        = PHX_DPS1::SEG1::CPIN::EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;
        trigReg.desAddr       = PHX_DPS1::SEG0::CPIN::EV1DBG;
        trigReg.desXdatOffset = PHX_DPS1::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
    }

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_TriggerTest::Execute()
