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
// Module: WDSP_DigClkConnectivityTest.cpp
//
// Purpose: Tests the connectivity of the Kayak to the DIG. 
//
// History:
//          04/08/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigClkConnectivityTest.h"
#include "config/icpi_wdsp/WDSPGlobals.h"                         // for MAX_CHANNELS_PER_SEGMENT
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"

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

LTXC::DCVAPI::DiagStatus WDSP_DigClkConnectivityTest::Execute(const utl_IPinML& iPins)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool testPassed = true;
    int testID = 0;
    char    message[128];

    struct expectedClkDigCtrlRd
    {
        UTL::StringS name;
        const int val;
    }
    expectedClkDigCtrlRd [] =
    {
        { "LOOP_GAIN",          0xf},
        { "SPEEDUP",            0x1},
        { "CAL_MUX",            0x1},
    };

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Pick one resource per segment
    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        int slot = slotItr.getSlotId();
        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBus(instr.getRegisterBusByName("Kayak"));
        reg.setRegisterBus( regBus  );
        
        reg.write(CLK_DDS_CSR_Kayak, (/*CLK_DDS_CSR_Kayak_DDS_SEL = 3*/0x3 | CLK_DDS_CSR_Kayak_DDS_SEL_WE)); // Select the DIG DDS. DDS_SEL = 3 is DIG;

        Core::Resource rsrc = *(slotItr);
        Core::HWContext::ResourcePusher push(hwc, rsrc);
        WDSPDcvUtil::kayakStatusPoller(hwc, rsrc);

        reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_DRIVE_EN_WE); // Turn off DRIVE_EN. CLK_DIG_CTRL_DRIVE_EN = 0;
        int clkDigCtrlRd = reg.read(CLK_DIG_CTRL_RD_Kayak); // Read contents of CLK_DIG_CTRL_RD (LOOP_GAIN, SPEEDUP, CAL_MUX)

        int loopgainRd = isSim() ? expectedClkDigCtrlRd[0].val : ((clkDigCtrlRd & CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN) >> CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN_OFFSET); // Get LOOP_GAIN from read value
        sprintf(message, expectedClkDigCtrlRd[0].name);
        testPassed &= GenericDlog::DLog(testID+10, slot, kayakChan, loopgainRd, expectedClkDigCtrlRd[0].val, expectedClkDigCtrlRd[0].val, expectedClkDigCtrlRd[0].val, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message);

        // Restore board
        reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_DRIVE_EN_WE | CLK_DIG_CTRL_Kayak_DRIVE_EN); // Turn on DRIVE_EN.
        // TODO: Reset the clock frequency to the default state
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DigClkConnectivityTest::TaskCleanup(const utl_IPinML& iPins)
{
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    bool testPassed = true;
    char    message[128];
    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
    utl_IPinML digAiPins;
    PinML digAPins;
    WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
    sprintf(message, "Memory init bit failed: Make sure Memory Init Check passes ");

    const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
    UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBus(instr.getRegisterBusByName("Kayak"));
        reg.setRegisterBus( regBus  );

        reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_DRIVE_EN_WE | CLK_DIG_CTRL_Kayak_DRIVE_EN);
    }

    for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
    {
        int slot = slotItr.getSlotId();

        for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
        {
            int memInitRead = 0;
            int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
            reg.setResource(*segItr);

            memInitRead = (isSim() ? 1 : ((reg.read(SAIL_STATUS) & SAIL_STATUS_DIG_DDR_INIT_DONE) >> SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET));

            if (memInitRead == 0) {
                testPassed &= GenericDlog::DLog(10000, slot, WDSPConfigSupport::getDspRelChannelId(chan), memInitRead, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
            }
        }
    }

    if (testPassed)
    {
        // call property UTL_WDSP_DIG_PR_INITIALIZE per slot
        PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
        utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
        for (utl_IPinMLIter pItr = iPinsPerSlot.Begin(); !pItr.End(); ++pItr)
        {
            PinML digPinML = UTL_GetPinMLFromPgid((*pItr).GetPgid());
            dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, digPinML, 1);
        }
    }
}
