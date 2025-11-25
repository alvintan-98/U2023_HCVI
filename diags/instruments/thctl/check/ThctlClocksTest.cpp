//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.                 
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.                                 
//*                                                                              
//*    LTXC reserves all rights, title and interest with respect to copying,      
//*    modification or the distribution of such software programs and associated 
//*    documentation.                                                            
//*                                                                              
//*************************************************************************************
//*
//* Module:  ThctlClocksTest.cxx
//*
//* Purpose: Test the clock signals to all the slots.
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************

#include "ThctlClocksTest.h"
#include<Unison.h>
#include "SYSTEMDiag.h"
#include "XDB/Phoenix/derived/registers/SDU.h"                  //for SDU XDB info
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "TestIDRegistry.h"         // for localRegistry[]
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/Instrument.h"
#include "dev/PinGroupFilter.h"
#include "dev/DcvApiDiagSupport.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::SDU::SEG1::SDU;

namespace {
    bool waitFor(Core::HWContext &hwc, int slot, unsigned int &rdata, int func, unsigned int mdat, bool isZero) {
        Core::Register &reg(hwc.getRegister());
        bool tout(false);
        int trys(2);
        while(trys > 0) {
            rdata = UTL_SYSTEMDIAG::ReadRegister(func, slot, 2);
            unsigned int ldat(mdat & ((isZero) ? rdata : ~rdata));
            if (ldat == 0) return true; // Wait condition met.
            if (!tout) {
                tout = hwc.usDelay().isDone(); // Assure we do 1 extra try after timeout.
                if (!tout) hwc.usDelay().wait(250); // Do a hard wait between polls.
            }
            else --trys;
        }
        return false;           // Timeout.
    }

    void progClkRef50(int slot, int reqFreq)
    {
        using namespace THCTL::SEG2::THC; // Set to THC FPGA reg-space.

        const int segNum = 2;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        unsigned long long reqFreqData = (reqFreq * (1ULL << 19));

        UTL_SYSTEMDIAG::WriteRegister(DDSDAT0, slot, segNum, (reqFreqData & 0xFFFFFFFF)); // Write the value to the DDS.
        UTL_SYSTEMDIAG::WriteRegister(DDSDAT1, slot, segNum, ((reqFreqData >> 32) & 0xFFFFFFFF));
        UTL_SYSTEMDIAG::WriteRegister(DDSINST, slot, segNum, (DDSINST_INST_WE | (DDSINST_SEL_WE | DDSINST_SEL) | (0x14 << DDSINST_INST_OFFSET)));
        hwc.usDelay().wait(reg.getTag(250).get()); // Use a 250us time-out delay
        unsigned int rdata(0);

        if (!waitFor(hwc, slot, rdata, DDSCSR, (DDSCSR_BSYI | 
                        DDSCSR_BSYM |
                        DDSCSR_BSYR), true)) {
            std::cout<<"**-SetMasterClk timeout: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (";
            if (rdata & DDSCSR_BSYI) std::cout<<" BSYI";
            if (rdata & DDSCSR_BSYM) std::cout<<" BSYM";
            if (rdata & DDSCSR_BSYR) std::cout<<" BSYR";
            std::cout<<" )"<<std::endl;

        }
        hwc.usDelay() = 0; // Clear remaining timeout delay.
        hwc.usDelay().wait(reg.getTag(10000).get()); // Wait for the proper wait dly.
    }

    void progClkRef1074(int slot, int reqFreq)
    {
        using namespace THCTL::SEG2::THC; // Set to THC FPGA reg-space.

        const int segNum = 2;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        unsigned long long reqFreqData = 1ULL << 50;
        reqFreqData /= reqFreq;
        reqFreqData *= 10000000;

        UTL_SYSTEMDIAG::WriteRegister(DDSDAT0, slot, segNum, (reqFreqData & 0xFFFFFFFF)); // Write the value to the DDS.
        UTL_SYSTEMDIAG::WriteRegister(DDSDAT1, slot, segNum, ((reqFreqData >> 32) & 0xFFFFFFFF));
        UTL_SYSTEMDIAG::WriteRegister(DDSINST, slot, segNum, (DDSINST_INST_WE | DDSINST_SEL_WE | (0x6 << DDSINST_INST_OFFSET)));
        hwc.usDelay() |= reg.getTag(250).get(); // Use a 250us time-out delay
        unsigned int rdata(0);

        if (!waitFor(hwc, slot, rdata, DDSCSR, (DDSCSR_BSYI | 
                        DDSCSR_BSYM |
                        DDSCSR_BSYR), true)) {
            std::cout<<"**-SetMasterClk timeout: DDSCSR=0x"<<std::hex<<rdata<<std::dec<<" (";
            if (rdata & DDSCSR_BSYI) std::cout<<" BSYI";
            if (rdata & DDSCSR_BSYM) std::cout<<" BSYM";
            if (rdata & DDSCSR_BSYR) std::cout<<" BSYR";
            std::cout<<" )"<<std::endl;

        }
        hwc.usDelay() = 0; // Clear remaining timeout delay.
        hwc.usDelay().wait(reg.getTag(10000).get()); // Wait for the proper wait dly.
    }

}

void ThClocksTask::InitParams()
{
    if( DCVTrace )
        std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;

    AddCharParameter("ClkRef50TestPoint1", "ClkRef50TestPoint1",  static_cast<IntS>(32000000));
    AddCharParameter("ClkRef50TestPoint2", "ClkRef50TestPoint2",  static_cast<IntS>(62000000));
    AddCharParameter("Clk1074TestPoint1", "Clk1074TestPoint1",  static_cast<IntS>(1069000000));
    AddCharParameter("Clk1074TestPoint2", "Clk1074TestPoint2",  static_cast<IntS>(1073000000));
}

void ThClocksTask:: DCVTaskExecute()        // Used to execute a Task
{

    executeCleanUp = true;
    int testID(0);
    const int DLOG_INCREMENT = 10;

    int clkRef50TestPoint1(0);
    int clkRef50TestPoint2(0);
    int clk1074TestPoint1(0);
    int clk1074TestPoint2(0);

    m_dlog->useRegistry(localRegistry);
    m_dlog->DLogTestTitle("Clock Signal Chk");

    DCVAPI::DiagSupportAPI::GetCharParameter("ClkRef50TestPoint1", clkRef50TestPoint1);
    DCVAPI::DiagSupportAPI::GetCharParameter("ClkRef50TestPoint2", clkRef50TestPoint2);
    DCVAPI::DiagSupportAPI::GetCharParameter("Clk1074TestPoint1", clk1074TestPoint1);
    DCVAPI::DiagSupportAPI::GetCharParameter("Clk1074TestPoint2", clk1074TestPoint2);

    bool isSim(Core::TesterBusIf().isSimMode());

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    const utl_IPinML iPins = GetTaskConfiguredPins();
    PinGroupFilter filtGrpBy1(iPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
        int const cageNum((*cageItr).first);
        int slot(-1);

        int thcSlotNum = FIRST_THCTL_SLOT;
        int startSlot = IMA_BASE_SLOT[cageNum];
        int endSlot = startSlot+MAX_SLOT_PER_BUCKET;

        if (cageNum == 1)
            continue;

        for (int slotIdx = startSlot; slotIdx <= endSlot; ++slotIdx)
        {
            Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotIdx);
            if (!instr)
                continue;
            std::string name = instr->getInstrName();
            if (name.find("SDU") != std::string::npos)
            {
                slot = slotIdx;
                break;
            }
        }

        if (slot == -1) { //if test is run with SDU present in second cage but not on the first.
            m_dlog->DLogFailMessage(thcSlotNum, TR_NO_INT, 0, "No SDU instrument found in cage.", "");
            executeCleanUp = false;
            return;
        }

        //Test ClkRef50
        testID = 10000;  //Reset test ID per slot
        const int CLK50_WINDOW_VAL = 1000;
        std::vector<int> CLK_REF50_FREQ = {clkRef50TestPoint1, clkRef50TestPoint2, 50000000};

        int wrDat = (CLK50_WINDOW_VAL << CLK50_CSR_WINDOW_OFFSET) | CLK50_CSR_WINDOW_WE;
        UTL_SYSTEMDIAG::WriteRegister(CLK50_CSR, slot, 1, wrDat);

        int tstPoint = 1;
        for (std::vector<int>::iterator freq = CLK_REF50_FREQ.begin(); freq != CLK_REF50_FREQ.end(); ++freq, ++tstPoint) {

            progClkRef50(thcSlotNum, *freq);

            //Start counting clocks in specified window.
            UTL_SYSTEMDIAG::WriteRegister(CLK50_CSR, slot, 1, CLK50_CSR_CNT_EN);
            TIME.QueueDelay("WINDOW DELAY", 1e-3);
            TIME.Wait("WINDOW DELAY");

            int expDat = *freq/100e3;
            int rdDat = (UTL_SYSTEMDIAG::ReadRegister(CLK50_CSR, slot, 1) & CLK50_CSR_CNT_RB) >> CLK50_CSR_CNT_RB_OFFSET;

            if (isSim)
                rdDat = expDat;

            std::stringstream ref50DlogMsg("");
            ref50DlogMsg << "Clock Ref50 test point " << tstPoint << std::endl;

            testID += DLOG_INCREMENT;
            m_dlog->DLog(testID, thcSlotNum, 0, rdDat, expDat, expDat - 10, expDat + 10,
                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, 
                    ref50DlogMsg.str().c_str(), 0);

        }

        //Test ref1074
        testID = 20000;
        const int CLK1074_WINDOW_VAL = 8000;
        const int nomClk1074 = 1 << 30;
        std::vector<int> CLK_REF1074_FREQ = {clk1074TestPoint1, clk1074TestPoint2, nomClk1074};

        wrDat = (CLK1074_WINDOW_VAL << CLK1074_CSR_WINDOW_OFFSET) | CLK1074_CSR_WINDOW_WE;
        UTL_SYSTEMDIAG::WriteRegister(CLK1074_CSR, slot, 1, wrDat);

        tstPoint = 1;
        for (std::vector<int>::iterator freq = CLK_REF1074_FREQ.begin(); freq != CLK_REF1074_FREQ.end(); ++freq, ++tstPoint) {

            progClkRef1074(thcSlotNum, *freq);

            //Start counting clocks in specified window.
            UTL_SYSTEMDIAG::WriteRegister(CLK1074_CSR, slot, 1, CLK1074_CSR_CNT_EN);
            TIME.QueueDelay("WINDOW DELAY", 1e-3);
            TIME.Wait("WINDOW DELAY");

            int expDat = *freq/100e3;
            int rdDat = (UTL_SYSTEMDIAG::ReadRegister(CLK1074_CSR, slot, 1) & CLK1074_CSR_CNT_RB) >> CLK1074_CSR_CNT_RB_OFFSET;

            if (isSim)
                rdDat = expDat;

            std::stringstream ref1074DlogMsg("");
            ref1074DlogMsg << "Clock 1074 test point " << tstPoint << std::endl;

            testID += DLOG_INCREMENT;
            m_dlog->DLog(testID, thcSlotNum, 0, rdDat, expDat, expDat - 10, expDat + 10,
                    DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, 
                    ref1074DlogMsg.str().c_str(), 0);
        }
    } // cage

    executeCleanUp = false;

} // end ThClocksTask::DCVTaskExecute()

void ThClocksTask::TaskCleanup(bool is_reset) {

    if( DCVTrace )
        std::cout << std::endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << std::endl;

    const utl_IPinML iPins = GetTaskConfiguredPins();
    PinGroupFilter filtGrpBy1(iPins, 1);
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

    CageIPinMLMap::iterator cageItr;
    for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end() && executeCleanUp; cageItr++) {
        int const cageNum((*cageItr).first);

        int thcSlotNum = FIRST_THCTL_SLOT;

        if (cageNum == 1)
            continue;

        progClkRef50(thcSlotNum, 50000000);
        progClkRef1074(thcSlotNum, 1 << 30);
    }
}
