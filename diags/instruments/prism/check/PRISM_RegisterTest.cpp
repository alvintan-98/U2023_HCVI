/*************************************************************************
 * (c) Copyright 2018-2019, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 *************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_RegisterTest.cpp
//
// Purpose: Register Test
//
// History:
//          09/13/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_RegisterTest.h"             //class definition
#include "PHX_PRISM_RegTest.h"              //Structures that show registers
#include "PRISM_Check_TestID_Registry.h"   //for PRISM_ck_Registry
#include "dev/DcvReg.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG access
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "core/testerbus/hwaccess/Register.h"                   // LTXC::Core::Register
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/Instrument.h"         // Core::Instrument
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead
#include "config/phx_prism/PRISMGlobals.h"                      // for MAX_RESOURCES_PER_SEGMENT
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include "../common/PRISM_DiagUtil.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_PRISM;
//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int PRISM_RegisterTest::m_verbose(0);

// ---------------------------------------------------------------------------

namespace {
    bool  isDataBus(false);
    int cpldSegNum(-1);

    // If the regName is a CPLD register then retun the segid for the CPLD, otherwise return the segNum passed
    int getSegIdx(const utl_IPinML& iPins, unsigned int regNum, int segNum) {
        std::string cpldSegName = "CPLD";

        if (cpldSegNum < 0) { // only do this the first time
            const Core::Resource AllgroupRsrc(iPins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter slotItr(AllgroupRsrc); !slotItr.atEnd(); ++slotItr) {
                const Core::Instrument &inst(Core::SlotRsrcIter(*slotItr).getInstrument());
                const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
                if (!rbTbl.empty()) {
                    for (unsigned int i(0); i < rbTbl.size(); ++i){
                        if (cpldSegName == rbTbl[i]->getName(false)){
                            cpldSegNum = i; // found it
                            break;
                        }
                    }
                } // if (!rbTbl.empty())
            } //for (Core::SlotRsrcIter slotItr(AllgroupRsrc);
        } // if (cpldSegNum < 0){
        //if the register is a CPLD register, then send the CPLD Segements Num otherwise just return the segment number passed in.
        if((regNum == 8)  || (regNum == 12)){
            // std::cout << "Found a match for appended " << cpldSegName << " regNum=" << regNum << " cpldSegName=" << cpldSegName << std::endl;
            return cpldSegNum;
        }
        return segNum;
    } // int getSegIdx
}

// ---------------------------------------------------------------------------

// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool prism_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(PHX_PRISM::SEG2::CPIN::SBUS_STAT) & PHX_PRISM::SEG2::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(PHX_PRISM::SEG2::CPIN::SBUS_CTL, PHX_PRISM::SEG2::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------

// The following function converts the instrRelId (used by the reg test engine
// by default) into a user channel (1-8).
int prism_dcvReg::getChannelToLog(int instrumentRelativeId)
{
    return (PrismConfigSupport::getDspRelChannelId(instrumentRelativeId) + 1);
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_RegisterTest::PRISMRegisterTest(const utl_IPinML& iPins,
                                                               int   max_channels_per_segment,
                                                               const struct phxRegInfo *phxInfo)
{
    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256];
    prism_dcvReg testDcvReg;
    int testCrossTalk;
    int totalRegAdded = 0;

    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    utl_IPinML pinInfoGrpBySlot_src =  UTL_GetInternalPinML(srcPins);
    utl_IPinML pinInfoGrpBySlot_dig =  UTL_GetInternalPinML(digPins);

    DiagSupportLib::GetCharParameter("Verbose", m_verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;              // IPinML map

    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
    {
        bool isDig = false;
        if (phxInfo->wrMask == 0) {
            continue; // No bits to test
        }
        // Test selected registers for the DataBus test. The full register test will be done by Register test in Engineering mode..
        if (isDataBus){
            if ((strcmp(phxInfo->regName,"FPGA_DIAG" )!=0) && (strcmp(phxInfo->regName,"SEG_DIAG" )!=0)){
                continue;
            }
        }
        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;
        if (regFmt == 12) //Dig Pins
        {
            regFmt = 4;
            isDig = true;
        }
        int numChan = regFmt ? regFmt : max_channels_per_segment; // One register per segment
        // Bus registers include all of Segment 0 plus Page 0 of all other segments.
        if ((phxInfo->segNum == 0))
        {
            regFmt = 0;                          // 0 = Bus register
        }
        else if (regFmt == 0)
        {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
            regFmt = max_channels_per_segment;  // Non-zero = resourced register
        }

        if (formatFilterMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
        }
        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if (pinInfoGrpMap.count(regFmt) == 0) {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }
        utl_IPinML *pinInfoGrp;
        if(isDig) pinInfoGrp = &pinInfoGrpBySlot_dig;                 //DIG Reg
        else if(regFmt == 16) pinInfoGrp = pinInfoGrpMap[regFmt];     //Global Reg
        else pinInfoGrp = &pinInfoGrpBySlot_src;                      //AWG Reg

        dcvRegInfo regInfo = {
            pinInfoGrp,
            phxInfo->regName,
            static_cast<int>(phxInfo->regNum),
            static_cast<int>(phxInfo->wrMask),
            static_cast<int>(phxInfo->weMask),
            getSegIdx( iPins, static_cast<int>(phxInfo->regNum), static_cast<int>(phxInfo->segNum)),
            regFmt,
            testID,
            {true,true,true}};
        testDcvReg.addReg(regInfo);
        totalRegAdded++;
    }
    if (m_verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_PRISM_REGTEST[0]);
        for (int cnt=0; cnt < totalRegAdded; cnt++)
        {
            if (phxInfo->wrMask == 0) {
                continue; // No bits to test
            }

            dcvRegInfo tmp = testDcvReg.getReg(cnt);

            snprintf(strMsg, sizeof(strMsg),
                    "RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s",
                    cnt,
                    tmp.pinsToTest->GetPgid(),
                    tmp.pinsToTest->GetNumPins(),
                    tmp.segNum,
                    tmp.regFmt,
                    tmp.regName.c_str());
            std::cout << strMsg << std::endl;
        }
    }

    // run register test
    testDcvReg.doRegTest((LTXC::DCVAPI::testMethodEnum)testCrossTalk);

    // clean up the pgid's.
    std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
    while (FilterIter != formatFilterMap.end()) {
        delete (*FilterIter).second;
        ++FilterIter;
    }
    std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
    while (PinInfoIter != pinInfoGrpMap.end()) {
        delete (*PinInfoIter).second;
        ++PinInfoIter;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end PRISMRegisterTest()

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PRISM_ck_Registry);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    if(taskName.compare("Databus Chk") == 0)
    {
        GenericDlog::DLogTestTitle("Databus Chk");
        isDataBus=true;
    }
    else
    {
        GenericDlog::DLogTestTitle("Register Chk");
        isDataBus=false;
    }
    return PRISMRegisterTest(iPins, 16 /*PHX_PRISM::MAX_RESOURCES_PER_SEGMENT*/, &(PHX_PRISM_REGTEST[0]));
}

// ---------------------------------------------------------------------------
