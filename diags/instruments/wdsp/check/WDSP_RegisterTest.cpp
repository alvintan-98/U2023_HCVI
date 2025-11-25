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
// Module: WDSP_RegisterTest.cpp
//
// Purpose: Register Test 
//
// History:
//          01/29/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_RegisterTest.h"             //class definition
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "WDSP_RegTest.h"              //Structures that show registers 
#include "WDSP_Check_TestID_Registry.h"   //for WDSP_ck_Registry
#include "dev/PinGroupFilter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "../common/WDSP_DiagUtil.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/Instrument.h"         // Core::Instrument
#include "testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace WDSP_DIG;

//#define DEBUG_WDSP
#ifdef DEBUG_WDSP
    const int showDebug(1);
#else
    const int showDebug(0);
#endif

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int WDSP_RegisterTest::m_verbose(0);

namespace {
    bool isDataBus(false);
    int kayakSegNum(-1);

    // If the regName is a Kayak register then retun the segid for the kayak, otherwize return the segNum passed
    int getSegIdx(const utl_IPinML& iPins, const char* regName, int segNum) {
        std::string kayakSegName = "Kayak";
            
        if (kayakSegNum < 0) { // only do this the first time
            const Core::Resource AllgroupRsrc(iPins.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter slotItr(AllgroupRsrc); !slotItr.atEnd(); ++slotItr) {
                const Core::Instrument &inst(Core::SlotRsrcIter(*slotItr).getInstrument());
                const Core::InstrumentBusSM::RegBusTable &rbTbl(inst.getBus().getRegBuses());
                if (!rbTbl.empty()) {
                    for (unsigned int i(0); i < rbTbl.size(); ++i){
                        if (kayakSegName == rbTbl[i]->getName(false)){
                          kayakSegNum = i; // found it 
                          break;
                        }
                    }
                } // if (!rbTbl.empty())
            } //for (Core::SlotRsrcIter slotItr(AllgroupRsrc);
        } //	if (kayakSegNum < 0){
      
        //if the register name ends with "_Kayak" then send the kayak Segements Num otherwise just return the segment number passed in.
        if (strcmp(regName+strlen(regName)-5, kayakSegName.c_str()) == 0) {
            if (showDebug)  std::cout << "Found a match for appended " << kayakSegName << " regName=" << regName << " kayakSegNum=" << kayakSegNum << std::endl;
            return kayakSegNum;
        }
        return segNum;
    } // int getSegIdx
}

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool wdsp_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(WDSP_DIG::SEG1::CPIN::SBUS_STAT) & WDSP_DIG::SEG1::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(WDSP_DIG::SEG1::CPIN::SBUS_CTL, WDSP_DIG::SEG1::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    } 
    return false;
}

// The following function converts the instrRelId (used by the reg test engine
// by default) into a user channel (1-4).
int wdsp_dcvReg::getChannelToLog(int instrumentRelativeId)
{
    if (showDebug)  std::cout << "instrumentRelativeId= " <<instrumentRelativeId<<std::endl;
    return (WDSPConfigSupport::getDspRelChannelId(instrumentRelativeId));
}

LTXC::DCVAPI::DiagStatus WDSP_RegisterTest::WDSPRegisterTest(
        const utl_IPinML& iPins,
        int   max_channels_per_segment,
        const struct phxRegInfo *phxInfo)
{
    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256];
    wdsp_dcvReg testDcvReg;
    int testCrossTalk;
    int totalRegAdded = 0;
    kayakSegNum=-1; // initialize it here just in case.

    DiagSupportLib::GetCharParameter("Verbose", m_verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    const WDSPSupport &suppRef(WDSPSupport::reference());

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;              // IPinML map

    bool isDmdx = suppRef.IsDmdx();

    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
    {
        // TODO: remove the following code after sprint 20 firmware is available
        if ((strcmp(phxInfo->regName,"DFA_DMA_CPU_L" )==0) || (strcmp(phxInfo->regName,"DFA_DMA_CPU_U" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_CMP0" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_CMP1" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_CMP2" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_MSK0" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_MSK1" )==0) || (strcmp(phxInfo->regName,"DFA_IPP_LOG_MSK2" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_CMP0" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_CMP1" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_CMP2" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_CMP3" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_MSK0" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_MSK1" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_MSK2" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_MSK3" )==0) || (strcmp(phxInfo->regName,"DFA_OPA_LOG_PTR" )==0) || (strcmp(phxInfo->regName,"DFA_DBG_DTA_P" )==0) || (strcmp(phxInfo->regName,"DFA_DBG_DCPL_P" )==0) || (strcmp(phxInfo->regName,"DFA_DBG_DMRX_P" )==0) || (strcmp(phxInfo->regName,"DFA_DBG_ISDC_P" )==0) || (strcmp(phxInfo->regName,"DFA_CFG_MEM_P" )==0)){
            continue;
        }
        //////

        // Skip deprecated registers when running WDSP on DMDx
        if (isDmdx)
        {
            if ((strcmp(phxInfo->regName,"DCV_SYNC_MON_Kayak" )==0) || (strcmp(phxInfo->regName,"DCV_TRIG_MON_SEG1_Kayak" )==0) || (strcmp(phxInfo->regName,"DCV_TRIG_MON_SEG2_Kayak" )==0) || (strcmp(phxInfo->regName,"TRG_INT_RCV_Kayak" )==0) || (strcmp(phxInfo->regName,"TRG_START_SEL_Kayak" )==0) || (strcmp(phxInfo->regName,"TRG_ARM_SEL_Kayak" )==0) || (strcmp(phxInfo->regName,"TRG_STOP_SEL_Kayak" )==0)){
                continue;
            }
        }
      
        if (phxInfo->wrMask == 0) {
            continue; // No bits to test
        }
        // Test selected registers for the DataBus test. The full register test will be done by Register test in Engineering mode..
        if (isDataBus){
            if ((strcmp(phxInfo->regName,"FPGA_DIAG" )!=0) && (strcmp(phxInfo->regName,"SEG_DIAG" )!=0)&&
		(strcmp(phxInfo->regName,"DBG_DIG_DCV" )!=0) && (strcmp(phxInfo->regName,"FPGA_DIAG_Kayak" )!=0)){
                continue;
            }
        }
        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;

        int numChan = regFmt ? regFmt : max_channels_per_segment; // One register per segment
        // Bus registers include all of Segment 0 plus Page 0 of all other segments.
        if (phxInfo->segNum == 0)
        {
            regFmt = 0;                          // 0 = Bus register
        }
        else if (regFmt == 0)
        {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 4)
            regFmt = max_channels_per_segment;  // Non-zero = resourced register
        }

        if (formatFilterMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
        }
        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if (pinInfoGrpMap.count(regFmt) == 0) {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }
        utl_IPinML * pinInfoGrp = pinInfoGrpMap[regFmt];     //Global Reg

        dcvRegInfo regInfo = {
            pinInfoGrp,
            phxInfo->regName,
            static_cast<int>(phxInfo->regNum),
            static_cast<int>(phxInfo->wrMask),
            static_cast<int>(phxInfo->weMask),
            getSegIdx( iPins, phxInfo->regName, static_cast<int>(phxInfo->segNum)),
            regFmt,
            testID,
            {true,true,true}};
        testDcvReg.addReg(regInfo);
        totalRegAdded++;
    }
    if (m_verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(WDSP_DIG_REGTEST[0]);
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

} // end WDSPRegisterTest()


LTXC::DCVAPI::DiagStatus WDSP_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(WDSP_ck_Registry);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    GenericDlog::DLogTestTitle(taskName.c_str());
    if(taskName.compare("Databus Chk") == 0)
    {
        isDataBus=true;
    }
    else
    {
        isDataBus=false;
    }

/*
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr)
    {
        int slotNum = rsrcItr.getSlotId();
        int chanNum = rsrcItr.getInstrRelativeId();
        std::cout << "rsrcItr: " << (*rsrcItr) << std::endl;
    }
*/

 //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    if (m_verbose) {
      
        PinGroupFilter filtGrpBy1(iPins, 1); 
        SlotIPinMLMap slotPinGrpBy1Map(filtGrpBy1.SlotPinMLGroupMap());
        Core::HWContext	&hwc(Core::TesterBusIf().getThreadInfo().getHWContext()); 

        // Loop on every slot.
        for (SlotIPinMLMap::iterator slotItr = slotPinGrpBy1Map.begin(); slotItr!= slotPinGrpBy1Map.end(); slotItr++ ) {
            utl_IPinML thisSlotPins = (*slotItr).second;
            int slot=(*slotItr).first;
            const Core::Resource rsrc(thisSlotPins.GetFilteredTesterBusResource());
            // Get the resources for the PinML.
            Core::HWContext::ResourcePusher myPush(hwc, rsrc); 
            std::cout << "SlotIPinMLMap::iterator slot= " << slot << std::endl;
            
            //Loop on every pin
            for (utl_IPinMLIter pItr = thisSlotPins.Begin(); !pItr.End(); ++pItr) {
                Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
                PinML Pins = UTL_GetPinMLFromPgid(pItr->GetPgid());
                PinM Pinm = UTL_GetPinMFromPgid(pItr->GetPgid());
                int slot = rsrcItem.getSlotId();
                int chan = WDSPConfigSupport::getDspRelChannelId(rsrcItem.getInstrRelativeId());
                std::cout << " " << slot << "." << chan << "_" << (*pItr).GetPinName() << " PinML Pins=" << Pins << " PinM Pins=" << Pinm << std::endl;
            } // for (utl_IPinMLIter pItr = thisSlotPins.Begin()...)
        } // for (SlotIPinMLMap::iterator slotIt...)
    } // if (m_verbose)
      
    return WDSPRegisterTest(iPins, MAX_RESOURCES_PER_SEGMENT, &(WDSP_DIG_REGTEST[0]));
}


