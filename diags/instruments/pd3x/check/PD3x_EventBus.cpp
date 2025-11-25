
/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_EventBus.cpp
//
// Purpose: Check CPIQ FPGA and PD3x FPGA event bus communication.
//
// History:
//          02/10/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "PD3x_EventBus.h"
#include "PD3x_Chk_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"  // PD3x register defs
#include "UnisonDlog.h"
#include "EventBusTest.h"
#include "config/phx_pd3x/PD3xGlobals.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PD3x;


PD3x_EventBus::PD3x_EventBus()
{
    // Intentionally left blank
}


bool PD3x_EventBus::runtest(const utl_IPinML& iPins)
{
    bool status(true);

    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    int  slot=0;
    DCV::TriggerReg_t trigReg;

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    //loop on all resources (regFmt=0).
    int seg(0);
    for(SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {

        slot = segItr.getSlotId();
        int relId((*segItr).getFirstResourceItem().getInstrRelativeId());

        seg = relId / MAX_RESOURCES_PER_SEGMENT + 1; // segment number is one-based

        // push resource into the context.
        HWContext::ResourcePusher pushit(hwc,*segItr );
        reg.setResource(hwc.getResource());
        switch (seg) {
            case 1: // Segment 1
                //------------------------------
                // from CPIQ to PD3x segment 1 FPGA
                //------------------------------
                trigReg.srcName       = "CPIQ";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_PD3x::SEG0::CPIN::EV1DBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG0::CPIN::EV1DBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG0::CPIN::EV1DBG_FRC;

                trigReg.desName       = "Segment-1-FPGA";
                trigReg.desSegNum     = 1;
                trigReg.desAddr       = PHX_PD3x::SEG1::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG1::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from PD3x segment 1 FPGA to the CPIQ
                //------------------------------
                trigReg.srcName       = "Segment-1-FPGA";
                trigReg.srcSegNum     = 1;
                trigReg.srcAddr       = PHX_PD3x::SEG1::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG1::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG1::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIQ";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_PD3x::SEG0::CPIN::EV1DBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                break;
            case 2: // Segment 2

                //------------------------------
                // from CPIQ to PD3x segment 2 FPGA
                //------------------------------
                trigReg.srcName       = "CPIQ";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_PD3x::SEG0::CPIN::EV2DBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG0::CPIN::EV2DBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG0::CPIN::EV2DBG_FRC;

                trigReg.desName       = "Segment-2-FPGA";
                trigReg.desSegNum     = 2;
                trigReg.desAddr       = PHX_PD3x::SEG2::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG2::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from PD3x segment 2 FPGA to the CPIQ
                //------------------------------
                trigReg.srcName       = "Segment-2-FPGA";
                trigReg.srcSegNum     = 2;
                trigReg.srcAddr       = PHX_PD3x::SEG2::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG2::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG2::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG2::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIQ";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_PD3x::SEG0::CPIN::EV2DBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                break;
            case 3: // Segment 3
                //------------------------------
                // from CPIQ to PD3x segment 3 FPGA
                //------------------------------
                trigReg.srcName       = "CPIQ";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_PD3x::SEG0::CPIN4::EV3DBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG0::CPIN4::EV3DBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG0::CPIN4::EV3DBG_FRC;

                trigReg.desName       = "Segment-3-FPGA";
                trigReg.desSegNum     = 3;
                trigReg.desAddr       = PHX_PD3x::SEG3::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG3::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from PD3x segment 3 FPGA to the CPIQ
                //------------------------------
                trigReg.srcName       = "Segment-3-FPGA";
                trigReg.srcSegNum     = 3;
                trigReg.srcAddr       = PHX_PD3x::SEG3::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG3::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG3::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG3::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIQ";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_PD3x::SEG0::CPIN4::EV3DBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                break;
            case 4: //Segment 4

                //------------------------------
                // from CPIQ to PD3x segment 4 FPGA
                //------------------------------
                trigReg.srcName       = "CPIQ";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_PD3x::SEG0::CPIN4::EV4DBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG0::CPIN4::EV4DBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG0::CPIN4::EV4DBG_FRC;

                trigReg.desName       = "Segment-4-FPGA";
                trigReg.desSegNum     = 4;
                trigReg.desAddr       = PHX_PD3x::SEG4::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG4::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from PD3x segment 4 FPGA to the CPIQ
                //------------------------------
                trigReg.srcName       = "Segment-4-FPGA";
                trigReg.srcSegNum     = 4;
                trigReg.srcAddr       = PHX_PD3x::SEG4::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_PD3x::SEG4::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_PD3x::SEG4::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_PD3x::SEG4::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIQ";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_PD3x::SEG0::CPIN4::EV4DBG;
                trigReg.desXdatOffset = PHX_PD3x::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                break;
            default: break;
        }

    }
    return status;
}


LTXC::DCVAPI::DiagStatus PD3x_EventBus::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}


void PD3x_EventBus::TaskCleanup(const utl_IPinML& iPins)
{
    // Intentionally left blank
}

