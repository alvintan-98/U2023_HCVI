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
// Module: HCVI_BusAccess.cpp
//
// Purpose: Check the communication from the segment FPGA to all instrument peripheral components.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_BusAccess.h"
#include "../common/HCVI_DiagUtil.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CheckTestIdRegistry.h"    // for HCVI_ck_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;       // for DLOG
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus HCVI_BusAccess::Execute(const utl_IPinML& iPins)
{
    DCV::GenericDlog::useRegistry(HCVI_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    bool testPassed(true);
    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    int regRlyTest(0);
    int regRlyTestExp(2);
    int rdTestNum(15); // include RD_IO_TEST 1~11 and RD_CAL_TEST 1~4
    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        int  slot = (*segItr).getSlotId();
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            int chan = rsrcItem2RelativeChannel(rItr.getResourceItem()) + 1;
            if (chan % 2 == 0)
                continue;
            Core::HWContext::ResourcePusher push(hwc, *rItr);
            reg.setResource(hwc.getResource());
            reg.write(RLY_CSR, RLY_CSR_TEST_SDO);
            int regReadRlyTest = reg.read(DBG_RLY_TEST);

            for (int i = 0; i < rdTestNum; i++) {
                if (i > 10 && chan != 1) // RD_CAL_TEST only test on chan 1
                    continue;
                regRlyTest = (regReadRlyTest >> (i * 2)) & 0x3;
                if (HCVI_DcvUtil::isSim())
                    regRlyTest = regRlyTestExp;
                std::stringstream failDlogMsg;
                std::stringstream hwNameDlogMsg;
                if (regRlyTest == 0)
                    failDlogMsg << ", stuck at 0";
                else if (regRlyTest == 1)
                    failDlogMsg << ", stuck at 1";
                else if (regRlyTest == 3)
                    failDlogMsg << ", wrong pattern";
                if (chan == 1)
                    hwNameDlogMsg << " (S1_" << i + 1 << " channel " << chan << "/" << chan + 1 << ")";
                else
                    hwNameDlogMsg << " (S2_" << i + 1 << " channel " << chan << "/" << chan + 1 << ")";
                std::stringstream dlogMsg;
                int testId(0);
                if (i < 11) { // RD_IO_TEST 1~11
                    dlogMsg << "RD_IO_TEST_" << i + 1 << hwNameDlogMsg.str() << failDlogMsg.str();
                    testId = 10;
                }
                else { // RD_CAL_TEST 1~4
                    dlogMsg << "RD_CAL_TEST_" << i - 10 << " (DIN_" << i - 10 << ")" << failDlogMsg.str();
                    testId = 20;
                }
                testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ regRlyTest,
                        /* expected */ regRlyTestExp,
                        /* loLim    */ regRlyTestExp,
                        /* hiLim    */ regRlyTestExp,
                        /* scaling  */ DCV::DLOG_SCALE_NONE,
                        /* units    */ DCV::DLOG_UNIT_INT,
                        /* comment  */ dlogMsg.str().c_str());
            }
        }
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
};

// ---------------------------------------------------------------------------