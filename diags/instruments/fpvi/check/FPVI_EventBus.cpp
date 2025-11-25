
/*************************************************************************
* (c) Copyright 2023-2023, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: FPVI_EventBus.cpp
//
// Purpose: Check CPINX and FPVI event bus communication
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "EventBusTest.h"
#include "FPVI_EventBus.h"
#include "FPVI_Check_TestID_Registry.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace LTXC::PHX_FPVI;
using namespace DCV;
using namespace Core;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus FPVI_EventBus::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(FPVI_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool status(true);

    DCV::TriggerReg_t trigReg;

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    int slot(0);
    for(SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
        slot = slotItr.getSlotId();
        HWContext::ResourcePusher pushit(hwc,*slotItr );
        reg.setResource(hwc.getResource());

        //------------------------------
        // from CPINX to FPVI
        //------------------------------
        trigReg.srcName       = "CPINX";
        trigReg.srcSegNum     = 0;
        trigReg.srcAddr       = SEG0::CPIN::EV1DBG;
        trigReg.srcXdatOffset = SEG0::CPIN::EV1DBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = SEG0::CPIN::EV1DBG_FRC_WE;
        trigReg.srcFrc        = SEG0::CPIN::EV1DBG_FRC;

        trigReg.desName       = "FPVI";
        trigReg.desSegNum     = 1;
        trigReg.desAddr       = SEG1::FPVI::EVRDBG;
        trigReg.desXdatOffset = SEG1::FPVI::EVRDBG_XDAT_OFFSET;

        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

        //------------------------------
        // from FPVI to the CPINX
        //------------------------------
        trigReg.srcName       = "FPVI";
        trigReg.srcSegNum     = 1;
        trigReg.srcAddr       = SEG1::FPVI::EVRDBG;
        trigReg.srcXdatOffset = SEG1::FPVI::EVRDBG_XDAT_OFFSET;
        trigReg.srcFrcWe      = SEG1::FPVI::EVRDBG_FRC_WE;
        trigReg.srcFrc        = SEG1::FPVI::EVRDBG_FRC;

        trigReg.desName       = "CPINX";
        trigReg.desSegNum     = 0;
        trigReg.desAddr       = SEG0::CPIN::EV1DBG;
        trigReg.desXdatOffset = SEG0::CPIN::EV1DBG_XDAT_OFFSET;

        status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

    }
    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------
