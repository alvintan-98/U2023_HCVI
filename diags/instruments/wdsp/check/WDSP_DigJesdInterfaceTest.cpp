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
// Module: WDSP_DigJesdInterfaceTest.cpp
//
// Purpose: Uses the PRBS23 sequence pattern to test the JESD interface.
//
// History:
//          06/13/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigJesdInterfaceTest.h"
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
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

LTXC::DCVAPI::DiagStatus WDSP_DigJesdInterfaceTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;
    char    message[128];
    char    messageSync[128];
    char    messageSysref[128];
    char    messageLinkError[128];
    unsigned int numSamples = 0x7fffff;
    unsigned int numSamplesPerCycle = 0x7fffff;
    unsigned int maxSamples = 0xffffffff;
    int prbs23Cycles = 1;
    int errCnt = 0;

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    DiagSupportLib::GetCharParameter("PRBS23Cycles", prbs23Cycles);
    numSamples = (numSamplesPerCycle*prbs23Cycles)+(prbs23Cycles-1);
    if (prbs23Cycles > 512) // If cycles is greater than allowed number, use max number of samples.
    {
        GenericDlog::DLogTestMessage(1, "PRBS23Cycles exceeds maximum possible. Using maximum number allowed, 4,294,967,295.");
        numSamples = maxSamples;
    }

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    const WDSPJESDSupport &jesdRef(WDSPJESDSupport::reference());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    const Core::Resource digARsrc (digAiPins.GetFilteredTesterBusResource());
    sprintf(message, "PRBS23 number of errors found ");
    sprintf(messageSync, "JESD Link sync achieved (ADC Reg 0x38) ");
    sprintf(messageSysref, "JESD Link sysref captured (ADC Reg 0x38) ");
    sprintf(messageLinkError, "JESD Link error status (ADC Reg 0x1C)");
    double waitTime = prbs23Cycles*100; // time in ms. Should take well under allocated time.

    for(Core::SlotRsrcIter slotItr(digARsrc);!slotItr.atEnd();++slotItr)
    {
        for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            Core::Instrument &instr(segItr.getInstrument());
            int slot = segItr.getSlotId();
            std::string adcRsrcName, adcRegbusName;
            WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
            reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
            reg.write(JESD_LINK_CONTROL_3, PRBS23_TEST_SEQUENCE); // ADC register JESD204B Link Control 3 register should be written with the value 0x24 (PRBS23 test sequence selection, injected at the scrambler input point in the ADC)

            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) // iterate per channel
            {
                reg.setResource(*rItr);

                Core::Resource rsrc = *(rItr);
                Core::HWContext::ResourcePusher push(hwc, rsrc);
                WDSPDcvUtil::sailStatusPoller(hwc, rsrc);

                reg.write(DIG_PRBS23_LEN, numSamples);
                reg.write(DIG_PRBS23_CSR, DIG_PRBS23_CSR_MODE_WE | DIG_PRBS23_CSR_START | DIG_PRBS23_CSR_ERR);
                WDSPDcvUtil::sailStatusPoller(hwc, rsrc);
            }
        }

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) // iterate per channel
        {
            reg.setResource(*rItr);
            int slot = rItr.getSlotId();
            int chan = WDSPConfigSupport::getDspRelChannelId(rItr.getInstrRelativeId());
            int prbs23Read = reg.read(DIG_PRBS23_CSR);
            int waitCount = 0;
            bool syncAchieved = true;
            bool sysrefCaptured = true;
            uint32_t linkErrorStatus = 0;
            uint32_t debugStatus = 0;

            // Poll up to allowed wait time for PRBS23 to complete
            while (((prbs23Read & DIG_PRBS23_CSR_BUSY) >> DIG_PRBS23_CSR_BUSY_OFFSET) && (waitCount < waitTime))
            {
                hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 1 ms
                prbs23Read = reg.read(DIG_PRBS23_CSR);
                waitCount += 1;
            }

            // waited maximum time of 2 sec for the PRBS23 BUSY bit to clear
            // test failed
            if (waitCount >= waitTime) 
            {
                std::stringstream errMessage;
                errMessage << "DIG_PRBS23_CSR_BUSY Failed to Clear";
                GenericDlog::DLogFailMessage(slot, chan, testID, "", errMessage.str().c_str());
                testPassed = false;
            }
            else
            {
            // test passed
                int err = (isSim() ? 0 : ((prbs23Read & DIG_PRBS23_CSR_ERR) >> DIG_PRBS23_CSR_ERR_OFFSET));

                if (err)
                { // Test failed, found error
                    errCnt = reg.read(DIG_PRBS23_ERR_CNT);
                }
                else 
                { // Test passed
                    errCnt = 0;
                }

                testPassed &= GenericDlog::DLog(testID, slot, chan, errCnt, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
            }

            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            jesdRef.GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefCaptured, linkErrorStatus, debugStatus);

            testPassed &= GenericDlog::DLog(testID+10, slot, chan, syncAchieved, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, messageSync );
            testPassed &= GenericDlog::DLog(testID+20, slot, chan, sysrefCaptured, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, messageSysref );
            testPassed &= GenericDlog::DLog(testID+30, slot, chan, linkErrorStatus, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, messageLinkError );
            
        } // for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr)

        for (SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            Core::Instrument &instr(segItr.getInstrument());
            int slot = segItr.getSlotId();
            std::string adcRsrcName, adcRegbusName;
            WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
            reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
            reg.write(JESD_LINK_CONTROL_3, PRBS23_NORMAL_OPERATION); // ADC register JESD204B Link Control 3 register set back to normal operation
        }
    } // for(Core::SlotRsrcIter slotItr(digARsrc);!slotItr.atEnd();++slotItr)

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigJesdInterfaceTest::TaskCleanup(const utl_IPinML& iPins)
{
    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
    {
        Core::Instrument &instr(segItr.getInstrument());
        int slot = segItr.getSlotId();
        std::string adcRsrcName, adcRegbusName;
        WDSPConfigSupport::getAdcRsrcStrFromRelId(segItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
        reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
        reg.write(JESD_LINK_CONTROL_3, PRBS23_NORMAL_OPERATION); // ADC register JESD204B Link Control 3 register set back to normal operation
    }
}

