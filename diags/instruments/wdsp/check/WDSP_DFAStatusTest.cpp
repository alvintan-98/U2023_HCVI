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
// Module: WDSP_DFAStatusTest.cpp
//
// Purpose: Tests the link status of the Data Fast Access. 
//          The PCIe speed & width will also be reported.
//
// History:
//          11/01/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DFAStatusTest.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/DFA_ONLY.h"               // WDSP DFA registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace DFA_ONLY::DFABUS::DFA;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }

    int getChannelToLog(int instrumentRelativeId)
    {
        return (WDSPConfigSupport::getDspRelChannelId(instrumentRelativeId));
    }

}

LTXC::DCVAPI::DiagStatus WDSP_DFAStatusTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;
    int expectedDfaLinkStat0 = 0xAC; // TBD
    int expectedDfaLinkStat1 = 0x0; // TBD

    DCV::GenericDlog::useRegistry(WDSP_ck_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    for (SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
    {
        std::stringstream stat0Message;
        std::stringstream stat1Message;

        int slot = segItr.getSlotId();
        int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
        //HWContext::ResourcePusher pushit(hwc,*segItr );
        //reg.setResource(hwc.getResource());

        RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus( regBus  );
        stat0Message << "DFA Link 0";
        int dfaLinkStat0BitWidth = (((0x2 << DFA_LINK_STAT0_SPEED_OFFSET) & DFA_LINK_STAT0_SPEED) | ((0x2 << DFA_LINK_STAT0_WIDTH_OFFSET) & DFA_LINK_STAT0_WIDTH) | ((0x3 << DFA_LINK_STAT0_STAT_OFFSET) & DFA_LINK_STAT0_STAT) | ((0x0 << DFA_LINK_STAT0_DWN_OFFSET) & DFA_LINK_STAT0_DWN));
        int dfaLinkStat0Read = reg.read(DFA_LINK_STAT0); 
        int dfaLinkStat0Act = (isSim() ? expectedDfaLinkStat0 : (dfaLinkStat0Read & dfaLinkStat0BitWidth)); 
        int dfaLinkStat0Speed = (dfaLinkStat0Act & DFA_LINK_STAT0_SPEED) >> DFA_LINK_STAT0_SPEED_OFFSET;
        int dfaLinkStat0Width = (dfaLinkStat0Act & DFA_LINK_STAT0_WIDTH) >> DFA_LINK_STAT0_WIDTH_OFFSET;
        switch (dfaLinkStat0Speed)
        {
            case 0: // speed is 2.5 GT/s
            {
                stat0Message << " - Speed:2.5 GT/s";
                break;
            }
            case 1: // speed is 5.0 GT/s
            {
                stat0Message << " - Speed:5.0 GT/s";
                break;
            }
            case 2: // speed is 8.0 GT/s; this is the expected value
            {
                stat0Message << " - Speed:8.0 GT/s";
                break;
            }
            default: // speed is unknown; should never get here
            {
                stat0Message << " - Speed:Unknown";
                break;
            }
        }
        switch (dfaLinkStat0Width)
        {
            case 0: // width is x1
            {
                stat0Message << " | Width:x1";
                break;
            }
            case 1: // width is x2
            {
                stat0Message << " | Width:x2";
                break;
            }
            case 2: // width is x4; this is the expected value
            {
                stat0Message << " | Width:x4";
                break;
            }
            case 3: // width is x8
            {
                stat0Message << " | Width:x8";
                break;
            }
            default: // width is x16; should never get here
            {
                stat0Message << " | Width:x16";
                break;
            }
        }
        stat0Message << "; DFA_LINK_STAT0 read: 0x" << std::hex << dfaLinkStat0Read;
        testPassed &= GenericDlog::DLog(testID, slot, getChannelToLog(chan), dfaLinkStat0Act, expectedDfaLinkStat0, expectedDfaLinkStat0, expectedDfaLinkStat0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, stat0Message.str().c_str() );

        int dfaLinkStat1BitWidth = (((0x0 << DFA_LINK_STAT1_TXSTATE_OFFSET) & DFA_LINK_STAT1_TXSTATE) | ((0x0 << DFA_LINK_STAT1_RXSTATE_OFFSET) & DFA_LINK_STAT1_RXSTATE));
        int dfaLinkStat1Read = reg.read(DFA_LINK_STAT1);
        int dfaLinkStat1Act = (isSim() ? expectedDfaLinkStat1 : (dfaLinkStat1Read & dfaLinkStat1BitWidth));
        stat1Message << "DFA Link 1; DFA_LINK_STAT1 read: 0x" << std::hex << dfaLinkStat1Read << std::dec;
        testPassed &= GenericDlog::DLog(testID+10, slot, getChannelToLog(chan), dfaLinkStat1Act, expectedDfaLinkStat1, expectedDfaLinkStat1, expectedDfaLinkStat1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, stat1Message.str().c_str() );
    }

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_DFAStatusTest::TaskCleanup(const utl_IPinML& iPins)
{
}

