/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DigOverrangeCommunicationTest.cpp
//
// Purpose: Tests the output on the fast detect pin from the ADC to the Sailboat FPGA.
//
// History:
//          08/26/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigOverrangeCommunicationTest.h"
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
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

LTXC::DCVAPI::DiagStatus WDSP_DigOverrangeCommunicationTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int  testID = 0;
    char messageLow[128];
    char messageHigh[128];
    int  fastDetectRead = 0;
    int  fastDetectWrite = 0;
    int  overrangeStatus = 0;

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    sprintf(messageLow, "ADC Overrange Link Low ");
    sprintf(messageHigh, "ADC Overrange Link High ");

    const Core::Resource digARsrc (digAiPins.GetFilteredTesterBusResource());
    for (Core::RsrcItemIter rItr(digARsrc); !rItr.atEnd(); ++rItr) // iterate per channel
    {
        int slot = rItr.getSlotId();
        int chan = WDSPConfigSupport::getDspRelChannelId(rItr.getInstrRelativeId());
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(rItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        Core::Resource adcRsrc(adcRsrcName);

        // Test low status for overrange indicator
        reg.setResource(adcRsrc);
        fastDetectRead = reg.read(FAST_DETECT_CONTROL_LOCAL); // read/modify-write
        fastDetectWrite = (0x8 | (fastDetectRead & 0xf3)); // set bit 3 = 1 and bit 2 = 0 to force low
        reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);

        Core::Resource rsrc = *(rItr);
        Core::HWContext::ResourcePusher push(hwc, rsrc);
        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        reg.setResource(*rItr);
        reg.write(DIG_CAPTURE_SZ, (128 & DIG_CAPTURE_SZ_VAL) << DIG_CAPTURE_SZ_VAL_OFFSET); // Set the capture size to smallest size
        reg.write(DIG_NUM_LOOPS_REQ, (DIG_NUM_LOOPS_REQ_VAL_WE | ((1 & DIG_NUM_LOOPS_REQ_VAL) << DIG_NUM_LOOPS_REQ_VAL_OFFSET))); // Set the capture size to smallest size
        reg.write(DIG_NUM_AVG_REQ, (DIG_NUM_AVG_REQ_VAL_WE | ((1 & DIG_NUM_AVG_REQ_VAL) << DIG_NUM_AVG_REQ_VAL_OFFSET))); // Set the capture size to smallest size
        reg.write(DIG_CAPTURE_ADR, (0 & DIG_CAPTURE_ADR_VAL) << DIG_CAPTURE_ADR_VAL_OFFSET); // Set the starting capture address to 0
        reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM | DIG_CONTROL_CAPTURE_START | DIG_CONTROL_ADC_OVERRANGE_CLR); // clear the Overrange and start capture

        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        reg.setResource(*rItr);
        overrangeStatus = (isSim() ? 0 : ((reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE) >> DIG_STATUS_ADC_OVERRANGE_OFFSET));
        testPassed &= GenericDlog::DLog(testID, slot, chan, overrangeStatus, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, messageLow );

        // Test high status for overrange
        reg.setResource(adcRsrc);
        fastDetectWrite = (0xc | (fastDetectRead & 0xf3)); // set bit 2 & 3 each to 1 to force high
        reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);

        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        reg.setResource(*rItr);
        reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM | DIG_CONTROL_CAPTURE_START | DIG_CONTROL_ADC_OVERRANGE_CLR); // clear the Overrange and start capture

        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        overrangeStatus = (isSim() ? 1 : ((reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE) >> DIG_STATUS_ADC_OVERRANGE_OFFSET));
        testPassed &= GenericDlog::DLog(testID+10, slot, chan, overrangeStatus, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, messageHigh );

        // cleanup
        reg.setResource(adcRsrc);
        fastDetectWrite = (fastDetectRead & 0xf3); // disable fast detect and restore to initial value
        reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);

        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        reg.setResource(*rItr);
        reg.write(DIG_CONTROL, DIG_CONTROL_ADC_OVERRANGE_CLR); // clear ADC_OVERRANGE bit 
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigOverrangeCommunicationTest::TaskCleanup(const utl_IPinML& iPins)
{
    int fastDetectRead = 0;
    int fastDetectWrite = 0;
    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    const WDSPSupport &suppRef(WDSPSupport::reference());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);

    const Core::Resource digARsrc (digAiPins.GetFilteredTesterBusResource());
    for (Core::RsrcItemIter rItr(digARsrc); !rItr.atEnd(); ++rItr) // iterate per channel
    {
        reg.setResource(*rItr);
        int slot = rItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(rItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        Core::Resource adcRsrc(adcRsrcName);
        // cleanup ADC Fast Detect register
        reg.setResource(adcRsrc);
        fastDetectRead = reg.read(FAST_DETECT_CONTROL_LOCAL);
        fastDetectWrite = (fastDetectRead & 0xf3);
        reg.write(FAST_DETECT_CONTROL_LOCAL, fastDetectWrite);

        Core::Resource rsrc = *(rItr);
        Core::HWContext::ResourcePusher push(hwc, rsrc);
        WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

        // cleanup DIG_CONTROL register
        suppRef.StopCapture(hwc, true); // true clears overrange bit using ADC_OVERRANGE_CLR bit in DIG_CONTROL register
    }
}
