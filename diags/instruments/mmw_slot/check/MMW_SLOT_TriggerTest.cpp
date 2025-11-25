
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MMW_SLOT_TriggerTest.cpp
//
// Purpose: MMW_SLOT Trigger test to test communications between the 
//          SSBA, syncbus, PXIe trigger ports.
//
// History:
//  11/04/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include "UnisonDlog.h"
#include "UDSDiagSupport.h"                             // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "MMW_SLOT_TriggerTest.h"
#include "dev/DcvApiGenericDlog.h"
#include "genericDlog.h"
#include "DcvApiDiagSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "MMW_SLOT_Check_TestID_Registry.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "DcvDlogControl.h"
#include "include/dev/PinGroupFilter.h"
#include "include/DcvSync.h"                        // for g_sync
#include "XDB/Xseries/derived/registers/MMWBRICK.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::XS_MMWBRICK::BIG::MMWSS;

namespace
{
    const int settleTime = 2000; // uSec
    const int numPorts = 4; // 4 ports on MMW_SLOT
    const int numLines = 8; // 8 trigger lines
    int verbose = 0;
}

void MMW_SLOT_TriggerTest::triggerConnectLocal(Register &reg, int portDrv)
{
    int bd_sb_en_drv = BD_SB_EN_D1 | BD_SB_EN_D2 | BD_SB_EN_D3 | BD_SB_EN_D4 | BD_SB_EN_D5 | BD_SB_EN_D6 | BD_SB_EN_D7 | BD_SB_EN_D8;
    int bd_sb_en_rcv = BD_SB_EN_R1 | BD_SB_EN_R2 | BD_SB_EN_R3 | BD_SB_EN_R4 | BD_SB_EN_R5 | BD_SB_EN_R6 | BD_SB_EN_R7 | BD_SB_EN_R8;

    int pxie_csr_reg = 0;
    int pxie_csr_line_write = 0x0;
    int pxie_csr_write = 0x0;

    switch (portDrv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P2_WE | PXIE12_CSR_P2_RCV_ENB |
                             PXIE12_CSR_P1_WE | PXIE12_CSR_P1_DRV_ENB;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P2_WE | PXIE12_CSR_P2_DRV_ENB | 
                             PXIE12_CSR_P1_WE | PXIE12_CSR_P1_RCV_ENB;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P4_WE | PXIE34_CSR_P4_RCV_ENB |
                             PXIE34_CSR_P3_WE | PXIE34_CSR_P3_DRV_ENB;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P4_WE | PXIE34_CSR_P4_DRV_ENB | 
                             PXIE34_CSR_P3_WE | PXIE34_CSR_P3_RCV_ENB;
            break;
        default:
            break;
    }

    if (portDrv%2 ==1)
    {
        pxie_csr_line_write = (2 << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                              (1 << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                              (2 << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                              (1 << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
    }
    else // portDrv%2 == 0
    {
        pxie_csr_line_write = (1 << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                              (2 << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                              (1 << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                              (2 << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
    }

    reg.write(BD_SB_EN, (bd_sb_en_drv | bd_sb_en_rcv));
    reg.write(pxie_csr_reg, (pxie_csr_write | pxie_csr_line_write));

    int pxie_csr_read = reg.read(pxie_csr_reg);
    if (verbose > 0)
    {
        std::cout << " reg.read(pxie_csr_reg):" << std::hex << "0x" << pxie_csr_read << std::endl;
    }
}
void MMW_SLOT_TriggerTest::triggerConnect(Register &reg, int portDrv, int lineDrv)
{
    int bd_sb_en_drv = 0;
    int bd_sb_en_rcv = 0;

    int pxie_csr_reg = 0;
    int pxie_csr_line_write = 0x0;
    int pxie_csr_write = 0x0;

    switch (lineDrv)
    {
        case 0:
            bd_sb_en_drv = BD_SB_EN_D2;
            bd_sb_en_rcv = BD_SB_EN_R1;
            break;
        case 1:
            bd_sb_en_drv = BD_SB_EN_D1;
            bd_sb_en_rcv = BD_SB_EN_R2;
            break;
        case 2:
            bd_sb_en_drv = BD_SB_EN_D4;
            bd_sb_en_rcv = BD_SB_EN_R3;
            break;
        case 3:
            bd_sb_en_drv = BD_SB_EN_D3;
            bd_sb_en_rcv = BD_SB_EN_R4;
            break;
        case 4:
            bd_sb_en_drv = BD_SB_EN_D6;
            bd_sb_en_rcv = BD_SB_EN_R5;
            break;
        case 5:
            bd_sb_en_drv = BD_SB_EN_D5;
            bd_sb_en_rcv = BD_SB_EN_R6;
            break;
        case 6:
            bd_sb_en_drv = BD_SB_EN_D8;
            bd_sb_en_rcv = BD_SB_EN_R7;
            break;
        case 7:
            bd_sb_en_drv = BD_SB_EN_D7;
            bd_sb_en_rcv = BD_SB_EN_R8;
            break;
        default:
            break;
    }

    switch (portDrv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P2_WE | PXIE12_CSR_P2_RCV_ENB |
                             PXIE12_CSR_P1_WE | PXIE12_CSR_P1_DRV_ENB;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P2_WE | PXIE12_CSR_P2_DRV_ENB | 
                             PXIE12_CSR_P1_WE | PXIE12_CSR_P1_RCV_ENB;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P4_WE | PXIE34_CSR_P4_RCV_ENB |
                             PXIE34_CSR_P3_WE | PXIE34_CSR_P3_DRV_ENB;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P4_WE | PXIE34_CSR_P4_DRV_ENB | 
                             PXIE34_CSR_P3_WE | PXIE34_CSR_P3_RCV_ENB;
            break;
        default:
            break;
    }

    if (portDrv%2 ==1)
    {
        if (lineDrv%2 == 0)
        {
            pxie_csr_line_write = ((lineDrv+1) << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                                  ((lineDrv)   << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                                  ((lineDrv+1) << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                                  ((lineDrv)   << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
        }
        else // lineDrv%2 == 1
        {
            pxie_csr_line_write = ((lineDrv-1) << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                                  ((lineDrv)   << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                                  ((lineDrv-1) << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                                  ((lineDrv)   << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
        }
    }
    else // portDrv%2 == 0
    {
        if (lineDrv%2 == 0)
        {
            pxie_csr_line_write = ((lineDrv)   << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                                  ((lineDrv+1) << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                                  ((lineDrv)   << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                                  ((lineDrv+1) << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
        }
        else // lineDrv%2 == 1
        {
            pxie_csr_line_write = ((lineDrv)   << PXIE12_CSR_P2_SEL_OFFSET & PXIE12_CSR_P2_SEL) |
                                  ((lineDrv-1) << PXIE12_CSR_P1_SEL_OFFSET & PXIE12_CSR_P1_SEL) |
                                  ((lineDrv)   << PXIE34_CSR_P4_SEL_OFFSET & PXIE34_CSR_P4_SEL) |
                                  ((lineDrv-1) << PXIE34_CSR_P3_SEL_OFFSET & PXIE34_CSR_P3_SEL);
        }
    }

    reg.write(BD_SB_EN, (bd_sb_en_drv | bd_sb_en_rcv));
    reg.write(pxie_csr_reg, (pxie_csr_write | pxie_csr_line_write));

    int pxie_csr_read = reg.read(pxie_csr_reg);
    if (verbose > 0)
    {
        std::cout << " reg.read(pxie_csr_reg):" << std::hex << "0x" << pxie_csr_read << std::endl;
    }
}

void MMW_SLOT_TriggerTest::triggerGenerate(Register &reg, int portDrv)
{
    int pxie_csr_reg = 0;
    int pxie_csr_write = 0x0;

    switch (portDrv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P1_GENTRIG;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P2_GENTRG;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P3_GENTRIG;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P4_GENTRG;
            break;
        default:
            break;
    }
    if (verbose > 0)
    {
        std::cout << " generate trigger " << std::endl;
        std::cout << " reg.write(pxie_csr_reg, " << std::hex << pxie_csr_write << ")" << std::endl;
    }
    reg.write(pxie_csr_reg, pxie_csr_write); // generate trigger for given port
    if (verbose > 0)
    {
        std::cout << " reg.read(pxie_csr_reg):" << reg.read(pxie_csr_reg) << std::endl;
    }
}

void MMW_SLOT_TriggerTest::triggerDisconnect(Register &reg, int portDrv)
{
    int pxie_csr_reg = 0;
    int pxie_csr_write = 0x0;

    switch (portDrv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P1_WE | PXIE12_CSR_P2_WE;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_write = PXIE12_CSR_P1_WE | PXIE12_CSR_P2_WE;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P3_WE | PXIE34_CSR_P4_WE;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_write = PXIE34_CSR_P3_WE | PXIE34_CSR_P4_WE;
            break;
        default:
            break;
    }
    reg.write(BD_SB_EN, 0x00000); // disconnect all syncbuss drive and receive lines
    reg.write(pxie_csr_reg, pxie_csr_write); // disconnect all pxie drive and receive lines
}

void MMW_SLOT_TriggerTest::triggerDetectClear(Register &reg, int portDrv)
{
    int pxie_csr_reg = 0;
    int pxie_csr_detect = 0;

    switch (portDrv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_detect = PXIE12_CSR_P2_DET;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_detect = PXIE12_CSR_P1_DET;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_detect = PXIE34_CSR_P4_DET;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_detect = PXIE34_CSR_P3_DET;
            break;
        default:
            break;
    }
    reg.write(pxie_csr_reg, pxie_csr_detect);
}

int MMW_SLOT_TriggerTest::triggerDetect(Register &reg, int portRcv)
{
    int pxie_csr_reg = 0;
    int pxie_csr_read = 0;
    int pxie_csr_detect = 0;
    int pxie_csr_detect_offset = 0;
    int detectData = 0;

    switch (portRcv)
    {
        case 1:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_detect = PXIE12_CSR_P1_DET;
            pxie_csr_detect_offset = PXIE12_CSR_P1_DET_OFFSET;
            break;
        case 2:
            pxie_csr_reg = PXIE12_CSR;
            pxie_csr_detect = PXIE12_CSR_P2_DET;
            pxie_csr_detect_offset = PXIE12_CSR_P2_DET_OFFSET;
            break;
        case 3:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_detect = PXIE34_CSR_P3_DET;
            pxie_csr_detect_offset = PXIE34_CSR_P3_DET_OFFSET;
            break;
        case 4:
            pxie_csr_reg = PXIE34_CSR;
            pxie_csr_detect = PXIE34_CSR_P4_DET;
            pxie_csr_detect_offset = PXIE34_CSR_P4_DET_OFFSET;
            break;
        default:
            break;
    }
    pxie_csr_read = reg.read(pxie_csr_reg);
    detectData = (pxie_csr_read & pxie_csr_detect) >> pxie_csr_detect_offset;

    return detectData;
}

LTXC::DCVAPI::DiagStatus MMW_SLOT_TriggerTest::Execute(const utl_IPinML& iPins)
{
    using namespace THCTL::SEG1::EVS;
    bool testPassed = true;
    int testID = 0;
    int dlogTestID = 0;
    std::map<int, std::map<int, std::map<int, char>>> portTrigStat; // <slot, port, testPort, status>
    std::map<int, std::map<int, std::map<int, char>>> lineTrigStat; // <slot, port, testLine, status>
    std::set<int> slotList;

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    DCV::GenericDlog::useRegistry(MMW_SLOT_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());

    const Core::Resource rsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, (rsrc));
    reg.setResource(hwc.getResource());

    // Subtest Local Trigger Detect
    GenericDlog::DLogSubtitle("Local PXIE Trigger Detect");

    for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
    {
        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
        int slot = slotItr.getSlotId();
        slotList.insert(slot);

        g_sync->syncBusInit(slot);   // initialize sync

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) // iterate per channel
        {
            utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
            int const pgid(pinRec.GetPgid());
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            int chan = rItr.getInstrRelativeId();

            // Test ports 1->2, 2->1, 3->4, 4->3
            for (int portDrv = 1; portDrv <= numPorts; ++portDrv)
            {

                if (verbose > 0)
                {
                    std::cout << "   portDrv:" << portDrv << std::endl;
                }

                int portRcv = (portDrv%2 == 1 ? portDrv+1 : portDrv-1); // Receive on adjacent port

                reg.setResource(*rItr);
                triggerConnectLocal(reg, portDrv); // select arbitrary line, in this case the same as port

                triggerDetectClear(reg, portDrv);
                triggerGenerate(reg, portDrv);

                hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 10 ms

                reg.setResource(*rItr);
                for (int portTest = 1; portTest <=numPorts; ++portTest)
                {
                    bool expectedPortStatus = (portTest == portRcv ? true : false);
                    bool dlogStatus = triggerDetect(reg, portTest);
                    portTrigStat[slot][portDrv-1][portTest-1] = (dlogStatus == expectedPortStatus ? '.' : 'F');
                    std::stringstream message;
                    message << "Trigger Port " << portDrv << " - Checking Port " << portTest;
                    int dlogTestID = testID+(10000*portDrv)+(1000*portTest);
                    testPassed &= GenericDlog::DLog(dlogTestID, slot, chan, dlogStatus, expectedPortStatus, expectedPortStatus, expectedPortStatus, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message.str().c_str() );
                }

                reg.setResource(*rItr);
                triggerDetectClear(reg, portDrv);
                triggerDisconnect(reg, portDrv); // disconnect all syncbus and pxie lines

            } // for portDrv

        }

      
    } // for SlotRsrcIter

    // Local Trigger Detect Summary printout for each slot
    std::cout << std::endl;
    std::cout << "Local Trigger Detect Summary" << std::endl;
    for (std::set<int>::iterator slotIter = slotList.begin(); slotIter != slotList.end(); ++slotIter)
    {
        int slot = (*slotIter);
        std::cout << "Slot " << std::setw(3) << slot << "           Receive Port" << std::endl;
        std::cout << "------------------  1  2  3  4" << std::endl;
        for (int portDrv = 1; portDrv <= numPorts; ++portDrv)
        {
            std::cout << "PXIE Port " << portDrv << " Drive:";
            for (int portRcv = 1; portRcv <= numPorts; ++portRcv)
            {
                std::cout << "  " << portTrigStat[slot][portDrv-1][portRcv-1];
            }
            std::cout << std::endl;
        }
    }
    // End Subtest Local PXIE Trigger Detect
    std::cout << std::endl;


    // Subtest Backplane Trigger Loopback Test
    GenericDlog::DLogSubtitle("Backplane Trigger Loopback Detect");

    bool expectedLineStatus = true;
    bool expectedResetStatus = false;

    std::string testerType = LTXC::Core::TesterBusIf().getSystemTypeName();

    for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
    {
        PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
        int slot = slotItr.getSlotId();

        for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr) // iterate per channel
        {
            utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
            int const pgid(pinRec.GetPgid());
            PinML pin = UTL_GetPinMLFromPgid(pgid);
            int chan = rItr.getInstrRelativeId();

            // Test ports 1->2, 2->1, 3->4, 4->3
            for (int portDrv = 1; portDrv <= numPorts; ++portDrv)
            {
                bool firstTime = true;
                if (verbose > 0)
                {
                    std::cout << "   portDrv:" << portDrv << std::endl;
                }
                int portRcv = (portDrv%2 == 1 ? portDrv+1 : portDrv-1); // Receive on adjacent port

                // Test lines 1->2, 2->1, 3->4, 4->3, 5->6, 6->5, 7->8, 8->7
                for (int lineDrv = 0; lineDrv < numLines; ++lineDrv) // line is 0 based
                {
                    g_sync->syncBusInit(slot);   // initialize sync

                    int lineRcv = (lineDrv%2 == 0 ? lineDrv+1 : lineDrv-1); // Receive on adjacent line
                    if (verbose > 0)
                    {
                        std::cout << "     lineDrv:" << lineDrv << "  lineRcv:" << lineRcv << std::endl;
                    }

                    g_sync->syncBusMasterEnable(slot, lineDrv); // causes the cpix to connect to lineDrv
                    g_sync->syncBusSlaveEnable(slot, lineRcv); // causes the cpix to connect to lineRcv

                    reg.setResource(*rItr);
                    triggerConnect(reg, portDrv, lineDrv);

                    triggerDetectClear(reg, portDrv);

                    unsigned int evlatch0Read = 0;

                    if (testerType == "Diamondx")
                    {
                        UTL_SYSTEMDIAG::WriteRegister(EVLATCH0, 30, 1, 0x3);
                        hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 2 ms
                        UTL_SYSTEMDIAG::WriteRegister(EVLATCH0, 30, 1, 0x3);
                        hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 2 ms

                        evlatch0Read = UTL_SYSTEMDIAG::ReadRegister(EVLATCH0, 30, 1, 0);
                    }

                    g_sync->syncBusTriggerReset(slot, lineDrv);
                    g_sync->syncBusTriggerReset(slot, lineRcv);

                    g_sync->syncBusCPUTrigger(slot, lineDrv);
                    //triggerGenerate(reg, portDrv);
                    hwc.usDelay().wait(reg.getTag(settleTime).get()); // wait 2 ms

                    if (firstTime)
                    {
                        reg.setResource(*rItr);
                        for (int portTest = 1; portTest <=numPorts; ++portTest)
                        {
                            bool expectedPortStatus = (portTest == portRcv ? true : false);
                            bool triggerStatus = triggerDetect(reg, portTest);
                            std::stringstream message;
                            message << "Trigger Port " << portDrv << " - Checking Port " << portTest;
                            dlogTestID = testID+(10000*portDrv)+(1000*portRcv);
                            testPassed &= GenericDlog::DLog(dlogTestID, slot, chan, triggerStatus, expectedPortStatus, expectedPortStatus, expectedPortStatus, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message.str().c_str() );
                        }
                        firstTime = false;
                    }

                    dlogTestID = testID+(10000*portDrv)+(1000*portRcv)+(100*(lineRcv+1));
                    if (evlatch0Read > 0) // Trigger should not be detected after reset. Either leftover value is read or something else is triggering.
                    {
                        std::stringstream message;
                        lineTrigStat[slot][portDrv-1][lineDrv] = 'F';
                        message << " ********** EVLATCH0 Register trigger detected after reset ******** ";
                        testPassed &= GenericDlog::DLog(dlogTestID, slot, chan, evlatch0Read, expectedResetStatus, expectedResetStatus, expectedResetStatus, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message.str().c_str() );
                    }
                    else
                    {
                        bool dlogStatus = g_sync->syncBusTriggerRead(slot, lineRcv);
                        lineTrigStat[slot][portDrv-1][lineDrv] = (dlogStatus == expectedLineStatus ? '.' : 'F');

                        std::stringstream message;
                        message << "Trigger ";
                        if (testerType == "Diamondx")
                            message << "THCTL ";
                        else
                            message << "SSBI ";
                        message << "line " << lineDrv+1 << " Port " << portDrv << " - Checking line " << lineRcv+1 << " Port " << portRcv;
                        testPassed &= GenericDlog::DLog(dlogTestID, slot, chan, dlogStatus, expectedLineStatus, expectedLineStatus, expectedLineStatus, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX16, message.str().c_str() );
                    }

                    reg.setResource(*rItr);
                    triggerDetectClear(reg, portDrv);
                    triggerDisconnect(reg, portDrv); // disconnect all syncbus and pxie lines

                    g_sync->syncBusTriggerReset(slot, lineDrv); // clear trigger line
                    g_sync->syncBusTriggerReset(slot, lineRcv); // clear trigger line
                }

            } // for portDrv
        } // for RsrcItemIter

    } // for SlotRsrcIter

    // Backplane Trigger Loopback Detect Summary printout for each slot
    std::cout << std::endl;
    std::cout << "Backplane Trigger Loopback Detect Summary" << std::endl;
    for (std::set<int>::iterator slotIter = slotList.begin(); slotIter != slotList.end(); ++slotIter)
    {
        int slot = (*slotIter);
        std::cout << "Slot " << std::setw(3) << slot << "                       Trigger Lines (Drive -> Receive)" << std::endl;
        std::cout << "----------------------  1->2  2->1  3->4  4->3  5->6  6->5  7->8  8->7" << std::endl;
        for (int portDrv = 1; portDrv <= numPorts; ++portDrv)
        {
            int portRcv = (portDrv%2 == 1 ? portDrv+1 : portDrv-1); // Receive on adjacent port
            if (testerType == "Diamondx")
                std::cout << "THCTL ";
            else
                std::cout << "SSBI ";
            std::cout << "Port " << portDrv << " -> Port " << portRcv;
            for (int lineDrv = 0; lineDrv < numLines; ++lineDrv)
            {
                std::cout  << "     " << lineTrigStat[slot][portDrv-1][lineDrv];
            }
            std::cout << std::endl;
        }
    }
    // End Subtest Backplane Trigger Loopback Detect
    std::cout << std::endl;
    

    // Return status does not really matter:  the DCV datalogger controls the
    // status displayed in the diag summary, and stored in the PDB.
    return DCVAPI::DIAGSTATUS_PASS;
}

void MMW_SLOT_TriggerTest::TaskCleanup(const utl_IPinML& iPins)
{

    PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
    utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());

    const Core::Resource rsrc(iPinsPerSlot.GetFilteredTesterBusResource());

    for(Core::SlotRsrcIter slotItr(rsrc);!slotItr.atEnd();++slotItr)
    {
        int slot = slotItr.getSlotId();
        g_sync->syncBusInit(slot);   // initialize sync

        for (int line=0; line<8; line++)
        {
            // To disable driving to all lines 
            // (reg SSBA_SYS_SYN_DIR & SSBA_SYS_SYN_CTRL)
            g_sync->syncBusMasterDisable(slot, line); // causes the cpix to connect
        }
    }
}
