/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_CrossSegmentConnectivityTest.h
//
// Purpose: Checks if the lines from segment 1 are connected to segment 2 
//          and vice versa by driving logic 0 and logic 1. 
//
// History:
//          01/24/2020 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_CrossSegmentConnectivityTest.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

}

LTXC::DCVAPI::DiagStatus WDSP_CrossSegmentConnectivityTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    std::stringstream force0OnSeg1Pin0Message;
    std::stringstream force0OnSeg1Pin1Message;
    std::stringstream force1OnSeg1Pin0Message;
    std::stringstream force1OnSeg1Pin1Message;
    std::stringstream force0OnSeg2Pin0Message;
    std::stringstream force0OnSeg2Pin1Message;
    std::stringstream force1OnSeg2Pin0Message;
    std::stringstream force1OnSeg2Pin1Message;
    force0OnSeg1Pin0Message << "Force Logic 0 on trgout[0] Seg1; Read trgin[0] Seg2";
    force0OnSeg1Pin1Message << "Force Logic 0 on trgout[1] Seg1; Read trgin[1] Seg2";
    force1OnSeg1Pin0Message << "Force Logic 1 on trgout[0] Seg1; Read trgin[0] Seg2";
    force1OnSeg1Pin1Message << "Force Logic 1 on trgout[1] Seg1; Read trgin[1] Seg2";
    force0OnSeg2Pin0Message << "Force Logic 0 on trgout[0] Seg2; Read trgin[0] Seg1";
    force0OnSeg2Pin1Message << "Force Logic 0 on trgout[1] Seg2; Read trgin[1] Seg1";
    force1OnSeg2Pin0Message << "Force Logic 1 on trgout[0] Seg2; Read trgin[0] Seg1";
    force1OnSeg2Pin1Message << "Force Logic 1 on trgout[1] Seg2; Read trgin[1] Seg1";

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        Core::Resource seg1Rsrc("nullResource");
        Core::Resource seg2Rsrc("nullResource");
        int slot = slotItr.getSlotId();
        int chanSeg1 = 0;
        int chanSeg2 = 0;

        int xsegCtlRead = 0;
        int xsegSl2sl0Val = 0;
        int xsegSl2sl1Val = 0;

        for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            int relId((*segItr).getFirstResourceItem().getInstrRelativeId());
            int seg = (relId / MAX_RESOURCES_PER_SEGMENT) + 1; // segment number is one-based
            if (seg == 1)
            {
                seg1Rsrc = *(segItr);
                chanSeg1 = WDSPConfigSupport::getDspRelChannelId((*segItr).getFirstResourceItem().getInstrRelativeId());
            }
            else // seg == 2
            {
                seg2Rsrc = *(segItr);
                chanSeg2 = WDSPConfigSupport::getDspRelChannelId((*segItr).getFirstResourceItem().getInstrRelativeId());
            }
        }

        // SL2SL_#_DRV Legend: 
        // 0x0 = Normal operation
        // 0x1 = Fixed logic 0
        // 0x2 = Fixed logic 1


  //////// Force Logic 0 on Seg2 trgout; read from Seg1 trgin ////////


        // Force Logic 0 on Seg2 trgout pin[0] and pin[1]
        reg.setResource(seg2Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x1 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x1 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        Core::HWContext::ResourcePusher push(hwc, seg2Rsrc);
        WDSPDcvUtil::sailStatusPoller(hwc, seg2Rsrc);

        // Read on Seg1 pin[0] and pin[1], verify if logic 0
        reg.setResource(seg1Rsrc);
        xsegCtlRead = reg.read(DIG_XSEG_CTL);
        xsegSl2sl0Val = (isSim() ? 0 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_0_VAL) >> DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET));
        xsegSl2sl1Val = (isSim() ? 0 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_1_VAL) >> DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET));
        testPassed &= GenericDlog::DLog(testID, slot, chanSeg1, /*actual*/xsegSl2sl0Val, /*expect*/0, /*low limit*/0, /*high limit*/0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force0OnSeg2Pin0Message.str().c_str() );
        testPassed &= GenericDlog::DLog(testID+10, slot, chanSeg1, /*actual*/xsegSl2sl1Val, /*expect*/0, /*low limit*/0, /*high limit*/0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force0OnSeg2Pin1Message.str().c_str() );


  //////// Force Logic 1 on Seg2 trgout; read from Seg1 trgin ////////


        // Force Logic 1 on Seg2 trgout pin[0] and pin[1]
        reg.setResource(seg2Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x2 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x2 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        WDSPDcvUtil::sailStatusPoller(hwc, seg2Rsrc);

        // Read on Seg1 pin[0] and pin[1], verify if logic 1
        reg.setResource(seg1Rsrc);
        xsegCtlRead = reg.read(DIG_XSEG_CTL);
        xsegSl2sl0Val = (isSim() ? 1 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_0_VAL) >> DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET));
        xsegSl2sl1Val = (isSim() ? 1 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_1_VAL) >> DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET));
        testPassed &= GenericDlog::DLog(testID+20, slot, chanSeg1, /*actual*/xsegSl2sl0Val, /*expect*/1, /*low limit*/1, /*high limit*/1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force1OnSeg2Pin0Message.str().c_str() );
        testPassed &= GenericDlog::DLog(testID+30, slot, chanSeg1, /*actual*/xsegSl2sl1Val, /*expect*/1, /*low limit*/1, /*high limit*/1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force1OnSeg2Pin1Message.str().c_str() );

        // Restore Seg2 DRV back to normal operation for pin[0] and pin[1]
        reg.setResource(seg2Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x0 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x0 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        WDSPDcvUtil::sailStatusPoller(hwc, seg2Rsrc);


  //////// Force Logic 0 on Seg1 trgout; read from Seg2 trgin ////////


        // Force Logic 0 on Seg1 trgout pin[0] and pin[1]
        reg.setResource(seg1Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x1 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x1 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        Core::HWContext::ResourcePusher pushit(hwc, seg1Rsrc);
        WDSPDcvUtil::sailStatusPoller(hwc, seg1Rsrc);

        // Read on Seg2 pin[0] and pin[1], verify if logic 0
        reg.setResource(seg2Rsrc);
        xsegCtlRead = reg.read(DIG_XSEG_CTL);
        xsegSl2sl0Val = (isSim() ? 0 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_0_VAL) >> DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET));
        xsegSl2sl1Val = (isSim() ? 0 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_1_VAL) >> DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET));
        testPassed &= GenericDlog::DLog(testID, slot, chanSeg2, /*actual*/xsegSl2sl0Val, /*expect*/0, /*low limit*/0, /*high limit*/0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force0OnSeg1Pin0Message.str().c_str() );
        testPassed &= GenericDlog::DLog(testID+10, slot, chanSeg2, /*actual*/xsegSl2sl1Val, /*expect*/0, /*low limit*/0, /*high limit*/0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force0OnSeg1Pin1Message.str().c_str() );


  //////// Force Logic 1 on Seg1 trgout; read from Seg2 trgin ////////


        // Force Logic 1 on Seg1 trgout pin[0] and pin[1]
        reg.setResource(seg1Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x2 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x2 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        WDSPDcvUtil::sailStatusPoller(hwc, seg1Rsrc);

        // Read on Seg2 pin[0] and pin[1], verify if logic 1
        reg.setResource(seg2Rsrc);
        xsegCtlRead = reg.read(DIG_XSEG_CTL);
        xsegSl2sl0Val = (isSim() ? 1 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_0_VAL) >> DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET));
        xsegSl2sl1Val = (isSim() ? 1 : ((xsegCtlRead & DIG_XSEG_CTL_SL2SL_1_VAL) >> DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET));
        testPassed &= GenericDlog::DLog(testID+20, slot, chanSeg2, /*actual*/xsegSl2sl0Val, /*expect*/1, /*low limit*/1, /*high limit*/1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force1OnSeg1Pin0Message.str().c_str() );
        testPassed &= GenericDlog::DLog(testID+30, slot, chanSeg2, /*actual*/xsegSl2sl1Val, /*expect*/1, /*low limit*/1, /*high limit*/1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, force1OnSeg1Pin1Message.str().c_str() );

        // Restore Seg1 DRV back to normal operation for pin[0] and pin[1]
        reg.setResource(seg1Rsrc);
        reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | ((0x0 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_0_DRV) | (DIG_XSEG_CTL_SL2SL_1_DRV_WE | ((0x0 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET) & DIG_XSEG_CTL_SL2SL_1_DRV))));

        WDSPDcvUtil::sailStatusPoller(hwc, seg1Rsrc);
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_CrossSegmentConnectivityTest::TaskCleanup(const utl_IPinML& iPins)
{
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
        {
            // Restore drv back to normal operations for pin[0] and pin [1]
            reg.setResource(*segItr);
            reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_SL2SL_0_DRV_WE | (0x0 << DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET) | DIG_XSEG_CTL_SL2SL_1_DRV_WE | (0x0 << DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET)));
            Core::Resource rsrc = *(segItr);
            Core::HWContext::ResourcePusher push(hwc, rsrc);
            WDSPDcvUtil::sailStatusPoller(hwc, rsrc);
        }
    }
}

