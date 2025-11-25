
/*************************************************************************
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_EventBus.cpp
//
// Purpose: Check CPIQ FPGA and PRISM FPGA event bus communication.
//
// History:
//          09/10/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "PRISM_EventBus.h"
#include "PRISM_Check_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"  // PRISM register defs
#include "UnisonDlog.h"
#include "EventBusTest.h"
#include "config/phx_prism/PRISMGlobals.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_PRISM;

// ---------------------------------------------------------------------------

PRISM_EventBus::PRISM_EventBus()
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------

bool PRISM_EventBus::runtest(const utl_IPinML& iPins)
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
        {
            slot = segItr.getSlotId();
            int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
            // MAX_RSRC_PER_SEG includes main channel resources only,
            // not ALT or VCOM.  It is currently == 16.
            int const MAX_RSRC_PER_SEG = PHX_PRISM::MAX_RESOURCES_PER_SEGMENT_AWGPRISM +
                PHX_PRISM::MAX_RESOURCES_PER_SEGMENT_DIGPRISM;
            seg = relId / MAX_RSRC_PER_SEG;
            ++seg;  // segment number is one-based

            // push resource into the context.
            HWContext::ResourcePusher pushit(hwc,*segItr );
            reg.setResource(hwc.getResource());
            switch (seg) {
                case 1: // Segment 1
                    //------------------------------
                    // from CPIQ to PRISM segment 1 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIQ";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_PRISM::SEG0::CPIN::EV1DBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG0::CPIN::EV1DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG0::CPIN::EV1DBG_FRC;

                    trigReg.desName       = "Segment-1-FPGA";
                    trigReg.desSegNum     = 1;
                    trigReg.desAddr       = PHX_PRISM::SEG1::CPIN::EVRDBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG1::CPIN::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from PRISM segment 1 FPGA to the CPIQ
                    //------------------------------
                    trigReg.srcName       = "Segment-1-FPGA";
                    trigReg.srcSegNum     = 1;
                    trigReg.srcAddr       = PHX_PRISM::SEG1::CPIN::EVRDBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG1::CPIN::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG1::CPIN::EVRDBG_FRC;

                    trigReg.desName       = "CPIQ";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_PRISM::SEG0::CPIN::EV1DBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 2: // Segment 2

                    //------------------------------
                    // from CPIQ to PRISM segment 2 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIQ";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_PRISM::SEG0::CPIN::EV2DBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG0::CPIN::EV2DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG0::CPIN::EV2DBG_FRC;

                    trigReg.desName       = "Segment-2-FPGA";
                    trigReg.desSegNum     = 2;
                    trigReg.desAddr       = PHX_PRISM::SEG2::CPIN::EVRDBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG2::CPIN::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from PRISM segment 2 FPGA to the CPIQ
                    //------------------------------
                    trigReg.srcName       = "Segment-2-FPGA";
                    trigReg.srcSegNum     = 2;
                    trigReg.srcAddr       = PHX_PRISM::SEG2::CPIN::EVRDBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG2::CPIN::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG2::CPIN::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG2::CPIN::EVRDBG_FRC;

                    trigReg.desName       = "CPIQ";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_PRISM::SEG0::CPIN::EV2DBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 3: // Segment 3
                    //------------------------------
                    // from CPIQ to PRISM segment 3 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIQ";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_PRISM::SEG0::CPIN4::EV3DBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG0::CPIN4::EV3DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG0::CPIN4::EV3DBG_FRC;

                    trigReg.desName       = "Segment-3-FPGA";
                    trigReg.desSegNum     = 3;
                    trigReg.desAddr       = PHX_PRISM::SEG3::CPIN::EVRDBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG3::CPIN::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from PRISM segment 3 FPGA to the CPIQ
                    //------------------------------
                    trigReg.srcName       = "Segment-3-FPGA";
                    trigReg.srcSegNum     = 3;
                    trigReg.srcAddr       = PHX_PRISM::SEG3::CPIN::EVRDBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG3::CPIN::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG3::CPIN::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG3::CPIN::EVRDBG_FRC;

                    trigReg.desName       = "CPIQ";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_PRISM::SEG0::CPIN4::EV3DBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 4: //Segment 4

                    //------------------------------
                    // from CPIQ to PRISM segment 4 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIQ";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_PRISM::SEG0::CPIN4::EV4DBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG0::CPIN4::EV4DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG0::CPIN4::EV4DBG_FRC;

                    trigReg.desName       = "Segment-4-FPGA";
                    trigReg.desSegNum     = 4;
                    trigReg.desAddr       = PHX_PRISM::SEG4::CPIN::EVRDBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG4::CPIN::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from PRISM segment 4 FPGA to the CPIQ
                    //------------------------------
                    trigReg.srcName       = "Segment-4-FPGA";
                    trigReg.srcSegNum     = 4;
                    trigReg.srcAddr       = PHX_PRISM::SEG4::CPIN::EVRDBG;
                    trigReg.srcXdatOffset = PHX_PRISM::SEG4::CPIN::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_PRISM::SEG4::CPIN::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_PRISM::SEG4::CPIN::EVRDBG_FRC;

                    trigReg.desName       = "CPIQ";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_PRISM::SEG0::CPIN4::EV4DBG;
                    trigReg.desXdatOffset = PHX_PRISM::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;

                default: break;
            }
        }
    }
    return status;
}

// ---------------------------------------------------------------------------

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Event Bus checker:
Check CPIQ FPGA and PRISM FPGA event bus communication.
1. To send data from CPIQ to PRISM segment 1 FPGA, write to CPIQ register EV1DBG.
   Set FRC bit to force data, and write to XDAT bits to set the content.
2. Read PRISM segment 1 FPGA register EVRDBG XDAT bits to check if the data reached
   the PRISM FPGA.
3. Undo force at CPIQ FPGA EV1DBG register.
4. To send data from PRISM segment 1 FPGA to the CPIQ FPGA, write to PRISM
   segment 1 FPGA register EVRDBG.  Set FRC bit to force data, and write to XDAT
   bits to set the content.
5. Read CPIQ FPGA register EV1DBG XDAT bits to check if the data reached the CPIQ FPGA.
6. Undo force at segment 1 PRISM FPGA EVRDBG register.
7. Repeat steps 1 to 6 for segment 2, 3, and 4 FPGAs. For segment 2, use register
   EV2DBG in CPIO and EVRDBG in segment 2 PRISM FPGA. For segment 3, use register
   EV3DBG in CPIO and EVRDBG in segment 3 PRISM FPGA.  Similarly for segment 4.

LTXC::DCVAPI::DiagStatus PRISM_EventBus::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus PRISM_EventBus::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PRISM_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}

// ---------------------------------------------------------------------------

void PRISM_EventBus::TaskCleanup(const utl_IPinML& iPins)
{
    // Intentionally left blank
}

// ---------------------------------------------------------------------------
