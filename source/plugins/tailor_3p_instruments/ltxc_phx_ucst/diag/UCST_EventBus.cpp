
/*************************************************************************\
 * (c) Copyright 2024, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : UCST_EventBus.cpp
// Purpose: Test Event lines from CPIN to UCST_B
//
//////////////////////////////////////////////////////////////////////////

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "PHX_UCST.h"
#include "PHX_CLIPON.h"
#include "UnisonDlog.h"
#include "dev/DcvApiGenericDlog.h"
#include "EventBusTest.h"
#include "UCST_EventBus.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_CLIPON::SEG0::CPIN;
using namespace LTXC::PHX_UCST::SEG1::UCST_B;
using namespace LTXC::PHX_CLIPON::SEG1::CPIN;

LTXC::DCVAPI::DiagStatus UCST_EventBusTest::Execute(const utl_IPinML& iPins)
{
    bool status(true);
    DCV::TriggerReg_t trigReg;

    DLOG::DLogTestTitle("Event Bus Chk", 400000, 500000);

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    //loop on all resources (regFmt=0).
    for (Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
        int slot = sItr.getSlotId();

        // CPIN -> COBT 
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;        
        trigReg.srcAddr       = EV1DBG;
        trigReg.srcXdatOffset = EV1DBG_XDAT_OFFSET;        
        trigReg.srcFrcWe      = EV1DBG_FRC_WE;
        trigReg.srcFrc        = EV1DBG_FRC;        

        trigReg.desName       = "COBT";
        trigReg.desSegNum     = 1;        
        trigReg.desAddr       = EVRDBG;
        trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        // COBT -> CPIN
        trigReg.srcName       = "COBT";
        trigReg.srcSegNum     = 1;        
        trigReg.srcAddr       = EVRDBG;
        trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET; 
        trigReg.srcFrcWe      = EVRDBG_FRC_WE;
        trigReg.srcFrc        = EVRDBG_FRC;

        trigReg.desName       = "CPIN";
        trigReg.desSegNum     = 0;        
        trigReg.desAddr       = EV1DBG;
        trigReg.desXdatOffset = EV1DBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);


        // CPIN -> UCST_B 
        trigReg.srcName       = "CPIN";
        trigReg.srcSegNum     = 0;        
        trigReg.srcAddr       = EV1DBG;
        trigReg.srcXdatOffset = EV1DBG_XDAT_OFFSET;        
        trigReg.srcFrcWe      = EV1DBG_FRC_WE;
        trigReg.srcFrc        = EV1DBG_FRC;        

        trigReg.desName       = "UCST_B";
        trigReg.desSegNum     = 1;        
        trigReg.desAddr       = TH_EVRDBG;
        trigReg.desXdatOffset = TH_EVRDBG_XDAT_OFFSET;
        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        // UCST_B -> CPIN  events not supported by firmware (stated by Firmware Group)
    }

    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
