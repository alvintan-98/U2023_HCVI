
/*************************************************************************
* (c) Copyright 2021-, LTX-Credence Corporation                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_EventBus.cpp
//
// Purpose: Check CPIN FPGA and VI100 FPGA event bus communication
//
// History:
//          05/20/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "EventBusTest.h"
#include "VI100_EventBus.h"
#include "VI100_Check_TestID_Registry.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"  // VI100 register defs
#include "config/phx_vi100/VI100Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"  // DiagSupportLib::GetTaskParameter
#include "UnisonDlog.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace DCV;
using namespace Core;

// ---------------------------------------------------------------------------

bool VI100_EventBus::runtest(const utl_IPinML& iPins)
{
    bool status(true);
    int  testId(0);

    int clkRefBitExpt(0);
    int clkRateBitExpt(0);
    int dummy(0);
    DiagSupportLib::GetTaskLimits("SBUS_STAT_REF", clkRefBitExpt, dummy, dummy, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("SBUS_STAT_RATE", clkRateBitExpt, dummy, dummy, 0, 0, 0);

    DCV::TriggerReg_t trigReg;

    // Get pin resource
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    //loop on all resources (regFmt=0).
    int seg(0);
    int slot=0;  
    for(SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        {
            slot = segItr.getSlotId();

            int relId((*segItr).getFirstResourceItem().getInstrRelativeId());

            int const MAX_RSRC_PER_SEG = MAX_RESOURCES_PER_SEGMENT;

            seg = relId / MAX_RSRC_PER_SEG;
            ++seg;  // segment number is one-based

             // push resource into the context.
            HWContext::ResourcePusher pushit(hwc,*segItr );
            reg.setResource(hwc.getResource());

            int regReadVal(0);
            int clkRefStatus(0);
            int clkRateStatus(0);
            switch (seg) {
                case 1: // Segment 1
                    //------------------------------
                    // from CPIN to VI100 segment 1 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_VI100::SEG0::CPIN::EV1DBG;
                    trigReg.srcXdatOffset = PHX_VI100::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_VI100::SEG0::CPIN::EV1DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_VI100::SEG0::CPIN::EV1DBG_FRC;

                    trigReg.desName       = "Segment-1-FPGA";
                    trigReg.desSegNum     = 1;
                    trigReg.desAddr       = PHX_VI100::SEG1::VIC::EVRDBG;
                    trigReg.desXdatOffset = PHX_VI100::SEG1::VIC::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from VI100 segment 1 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-1-FPGA";
                    trigReg.srcSegNum     = 1;

                    trigReg.srcAddr       = PHX_VI100::SEG1::VIC::EVRDBG;
                    trigReg.srcXdatOffset = PHX_VI100::SEG1::VIC::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_VI100::SEG1::VIC::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_VI100::SEG1::VIC::EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_VI100::SEG0::CPIN::EV1DBG;
                    trigReg.desXdatOffset = PHX_VI100::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    // Check the clk100 reference clk and 50MHz clock is tied down on the CPIN
                    regReadVal = reg.read(PHX_VI100::SEG1::CPIN::SBUS_STAT);
                    clkRefStatus = (regReadVal & PHX_VI100::SEG1::CPIN::SBUS_STAT_REF) >> PHX_VI100::SEG1::CPIN::SBUS_STAT_REF_OFFSET;
                    clkRateStatus = (regReadVal & PHX_VI100::SEG1::CPIN::SBUS_STAT_RATE) >> PHX_VI100::SEG1::CPIN::SBUS_STAT_RATE_OFFSET;

                    testId = 1000;
                    status &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ 1,
                        /* value    */ clkRefStatus,
                        /* expected */ clkRefBitExpt,
                        /* loLim    */ clkRefBitExpt,
                        /* hiLim    */ clkRefBitExpt,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ "Clock reference status (0:100MHz 1:50MHz)"  );
                    testId = 2000;
                    status &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ 1,
                        /* value    */ clkRateStatus,
                        /* expected */ clkRateBitExpt,
                        /* loLim    */ clkRateBitExpt,
                        /* hiLim    */ clkRateBitExpt,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ "Clock rate status (0:50MHz 1:100MHz)"  );
                    break;              
                case 2: // Segment 2

                    //------------------------------
                    // from CPIN to VI100 segment 2 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = PHX_VI100::SEG0::CPIN::EV2DBG;
                    trigReg.srcXdatOffset = PHX_VI100::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_VI100::SEG0::CPIN::EV2DBG_FRC_WE;
                    trigReg.srcFrc        = PHX_VI100::SEG0::CPIN::EV2DBG_FRC;

                    trigReg.desName       = "Segment-2-FPGA";
                    trigReg.desSegNum     = 2;
                    trigReg.desAddr       = PHX_VI100::SEG2::VIC::EVRDBG;
                    trigReg.desXdatOffset = PHX_VI100::SEG2::VIC::EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from VI100 segment 2 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-2-FPGA";
                    trigReg.srcSegNum     = 2;
                    trigReg.srcAddr       = PHX_VI100::SEG2::VIC::EVRDBG;
                    trigReg.srcXdatOffset = PHX_VI100::SEG2::VIC::EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = PHX_VI100::SEG2::VIC::EVRDBG_FRC_WE;
                    trigReg.srcFrc        = PHX_VI100::SEG2::VIC::EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = PHX_VI100::SEG0::CPIN::EV2DBG;
                    trigReg.desXdatOffset = PHX_VI100::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    // Check the clk100 reference clk and 50MHz clock is tied down on the CPIN
                    regReadVal = reg.read(PHX_VI100::SEG2::CPIN::SBUS_STAT);
                    clkRefStatus = (regReadVal & PHX_VI100::SEG2::CPIN::SBUS_STAT_REF) >> PHX_VI100::SEG2::CPIN::SBUS_STAT_REF_OFFSET;
                    clkRateStatus = (regReadVal & PHX_VI100::SEG2::CPIN::SBUS_STAT_RATE) >> PHX_VI100::SEG2::CPIN::SBUS_STAT_RATE_OFFSET;

                    testId = 3000;
                    status &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ 17,
                        /* value    */ clkRefStatus,
                        /* expected */ clkRefBitExpt,
                        /* loLim    */ clkRefBitExpt,
                        /* hiLim    */ clkRefBitExpt,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ "Clock reference status (0:100MHz 1:50MHz)"  );
                    testId = 4000;
                    status &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ 17,
                        /* value    */ clkRateStatus,
                        /* expected */ clkRateBitExpt,
                        /* loLim    */ clkRateBitExpt,
                        /* hiLim    */ clkRateBitExpt,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ "Clock rate status (0:50MHz 1:100MHz)"  );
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
Check CPIN FPGA and VI100 FPGA event bus communication.
1. To send data from CPIN to VI100 segment 1 FPGA, write to CPIN register EV1DBG.
   Set FRC bit to force data, and write to XDAT bits to set the content.
2. Read VI100 segment 1 FPGA register EVRDBG XDAT bits to check if the data reached
   the VI100 FPGA.
3. Undo force at CPIN FPGA EV1DBG register.
4. To send data from VI100 segment 1 FPGA to the CPIN FPGA, write to VI100
   segment 1 FPGA register EVRDBG.  Set FRC bit to force data, and write to XDAT
   bits to set the content.
5. Read CPIN FPGA register EV1DBG XDAT bits to check if the data reached the CPIN FPGA.
6. Undo force at segment 1 VI100 FPGA EVRDBG register.
7. Repeat steps 1 to 6 for segment 2 FPGAs. For segment 2, use register
   EV2DBG in CPIO and EVRDBG in segment 2 VI100 FPGA.
*******************************************************************************/

LTXC::DCVAPI::DiagStatus VI100_EventBus::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);

    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    
    bool status(true);
    status = runtest(iPins);   // pass the full pin list

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------
