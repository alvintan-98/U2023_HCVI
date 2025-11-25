/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_EventBus.cpp
//
// Purpose: Check CPIN FPGA and HCVI FPGA event bus communication.
//
//////////////////////////////////////////////////////////////////////////


#include "EventBusTest.h"
#include "HCVI_EventBus.h"
#include "HCVI_CheckTestIdRegistry.h"
#include "../common/HCVI_DiagUtil.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h" 
#include "config/phx_hcvi/HCVIGlobals.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h"  // DiagSupportLib::GetTaskParameter
#include "UnisonDlog.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI;
using namespace DCV;
using namespace Core;

// ---------------------------------------------------------------------------
/* *************************************************************************
Event Bus checker:
Check CPIN FPGA and HCVI FPGA event bus communication.
1. To send data from CPIN to HCVI segment 1 FPGA, write to CPIN register EV1DBG.
   Set FRC bit to force data, and write to XDAT bits to set the content.
2. Read HCVI segment 1 FPGA register EVRDBG XDAT bits to check if the data reached
   the HCVI FPGA.
3. Undo force at CPIN FPGA EV1DBG register.
4. To send data from HCVI segment 1 FPGA to the CPIN FPGA, write to HCVI
   segment 1 FPGA register EVRDBG.  Set FRC bit to force data, and write to XDAT
   bits to set the content.
5. Read CPIN FPGA register EV1DBG XDAT bits to check if the data reached the CPIN FPGA.
6. Undo force at segment 1 HCVI FPGA EVRDBG register.
7. Repeat steps 1 to 6 for segment 2 FPGAs. For segment 2, use register
   EV2DBG in CPIO and EVRDBG in segment 2 HCVI FPGA.
*******************************************************************************/

LTXC::DCVAPI::DiagStatus HCVI_EventBus::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(HCVI_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    bool status(true);
    int  testId(0);

    int clkRefBitExpt(1);
    int clkRateBitExpt(1);
    int dummy(0);
    DiagSupportLib::GetTaskLimits("SBUS_STAT_REF", clkRefBitExpt, dummy, dummy, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("SBUS_STAT_RATE", clkRateBitExpt, dummy, dummy, 0, 0, 0);

    DCV::TriggerReg_t trigReg;
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    // loop on all segments
    for(SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        int slot = segItr.getSlotId();
        int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
        int seg = relId / RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI;
        ++seg;  // segment number is one-based
        reg.setResource(*segItr);

        int regReadVal(0);
        int clkRefStatus(0);
        int clkRateStatus(0);
        switch (seg) {
            case 1: // Segment 1
                //------------------------------
                // from CPIN to HCVI segment 1 FPGA
                //------------------------------
                trigReg.srcName       = "CPIN";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_HCVI::SEG0::CPIN::EV1DBG;
                trigReg.srcXdatOffset = PHX_HCVI::SEG0::CPIN::EV1DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_HCVI::SEG0::CPIN::EV1DBG_FRC_WE;
                trigReg.srcFrc        = PHX_HCVI::SEG0::CPIN::EV1DBG_FRC;

                trigReg.desName       = "Segment-1-FPGA";
                trigReg.desSegNum     = 1;
                trigReg.desAddr       = PHX_HCVI::SEG1::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_HCVI::SEG1::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from HCVI segment 1 FPGA to the CPIN
                //------------------------------
                trigReg.srcName       = "Segment-1-FPGA";
                trigReg.srcSegNum     = 1;

                trigReg.srcAddr       = PHX_HCVI::SEG1::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_HCVI::SEG1::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_HCVI::SEG1::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_HCVI::SEG1::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIN";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_HCVI::SEG0::CPIN::EV1DBG;
                trigReg.desXdatOffset = PHX_HCVI::SEG0::CPIN::EV1DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                // Check the clk100 reference clk and 50MHz clock is tied down on the CPIN
                regReadVal = reg.read(PHX_HCVI::SEG1::CPIN::SBUS_STAT);
                clkRefStatus = (regReadVal & PHX_HCVI::SEG1::CPIN::SBUS_STAT_REF) >> PHX_HCVI::SEG1::CPIN::SBUS_STAT_REF_OFFSET;
                clkRateStatus = (regReadVal & PHX_HCVI::SEG1::CPIN::SBUS_STAT_RATE) >> PHX_HCVI::SEG1::CPIN::SBUS_STAT_RATE_OFFSET;

                if (HCVI_DcvUtil::isSim()) {
                    clkRefStatus = clkRefBitExpt;
                    clkRateStatus = clkRateBitExpt;
                }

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
                // from CPIN to HCVI segment 2 FPGA
                //------------------------------
                trigReg.srcName       = "CPIN";
                trigReg.srcSegNum     = 0;
                trigReg.srcAddr       = PHX_HCVI::SEG0::CPIN::EV2DBG;
                trigReg.srcXdatOffset = PHX_HCVI::SEG0::CPIN::EV2DBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_HCVI::SEG0::CPIN::EV2DBG_FRC_WE;
                trigReg.srcFrc        = PHX_HCVI::SEG0::CPIN::EV2DBG_FRC;

                trigReg.desName       = "Segment-2-FPGA";
                trigReg.desSegNum     = 2;
                trigReg.desAddr       = PHX_HCVI::SEG2::CPIN::EVRDBG;
                trigReg.desXdatOffset = PHX_HCVI::SEG2::CPIN::EVRDBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                //------------------------------
                // from HCVI segment 2 FPGA to the CPIN
                //------------------------------
                trigReg.srcName       = "Segment-2-FPGA";
                trigReg.srcSegNum     = 2;
                trigReg.srcAddr       = PHX_HCVI::SEG2::CPIN::EVRDBG;
                trigReg.srcXdatOffset = PHX_HCVI::SEG2::CPIN::EVRDBG_XDAT_OFFSET;
                trigReg.srcFrcWe      = PHX_HCVI::SEG2::CPIN::EVRDBG_FRC_WE;
                trigReg.srcFrc        = PHX_HCVI::SEG2::CPIN::EVRDBG_FRC;

                trigReg.desName       = "CPIN";
                trigReg.desSegNum     = 0;
                trigReg.desAddr       = PHX_HCVI::SEG0::CPIN::EV2DBG;
                trigReg.desXdatOffset = PHX_HCVI::SEG0::CPIN::EV2DBG_XDAT_OFFSET;

                status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                // Check the clk100 reference clk and 50MHz clock is tied down on the CPIN
                regReadVal = reg.read(PHX_HCVI::SEG2::CPIN::SBUS_STAT);
                clkRefStatus = (regReadVal & PHX_HCVI::SEG2::CPIN::SBUS_STAT_REF) >> PHX_HCVI::SEG2::CPIN::SBUS_STAT_REF_OFFSET;
                clkRateStatus = (regReadVal & PHX_HCVI::SEG2::CPIN::SBUS_STAT_RATE) >> PHX_HCVI::SEG2::CPIN::SBUS_STAT_RATE_OFFSET;

                if (HCVI_DcvUtil::isSim()) {
                    clkRefStatus = clkRefBitExpt;
                    clkRateStatus = clkRateBitExpt;
                }

                testId = 3000;
                status &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ 3,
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
                        /* chan     */ 3,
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

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

