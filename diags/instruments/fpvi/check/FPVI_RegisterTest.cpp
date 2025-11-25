///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2023-2023 by LTX-Credence, Milpitas, California.         //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : FPVI_RegisterTest.cpp
// Created: 02/14/2023
// Description:
//              Register Test
// History:
//
///////////////////////////////////////////////////////////////////////////
#include "FPVI_RegTest.h" // Register with "struct phxRegInfo" format
#include "FPVI_RegisterTest.h"
#include "FPVI_Check_TestID_Registry.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "../common/FPVI_DiagUtil.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_FPVI;
//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool FPVI_dcvReg::recoverReg(int /*slot*/, Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(SEG1::CPIN::SBUS_STAT) & SEG1::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(SEG1::CPIN::SBUS_CTL, SEG1::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}

// Converts the instrRelId into a user channel
int FPVI_dcvReg::getChannelToLog(int instrumentRelativeId)
{
    return FPVI_DcvUtil::getRelChannelId(instrumentRelativeId);
}

//------------------------------------------------------------------------
DCVAPI::DiagStatus FPVI_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(FPVI_ck_Registry);

    bool isDataBus(true);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    if(taskName.compare("Register Chk") == 0) {
        GenericDlog::DLogTestTitle("Register Chk");
        isDataBus = false;
    }
    else {
        GenericDlog::DLogTestTitle("Databus Chk");
        isDataBus = true;
    }
    // SPIBUS::SMTX register
    struct smtxRegInfo
    {
        const char* regName;
        unsigned int regNum;

        smtxRegInfo(
            const char* regName,
            unsigned int regNum) :
            regName(regName),
            regNum(regNum) {}
    };
    std::vector <smtxRegInfo> smtxRegArr = {
        {"RLY",        SPIBUS::SMTX::RLY},
        {"WAIT",       SPIBUS::SMTX::WAIT},
        {"DSEL_P",     SPIBUS::SMTX::DSEL_P},
        {"DSEL",       SPIBUS::SMTX::DSEL},
        {"DVAL_P",     SPIBUS::SMTX::DVAL_P},
        {"DVAL",       SPIBUS::SMTX::DVAL},
        {"STATUS",     SPIBUS::SMTX::STATUS},
        {"FPGA_REV",   SPIBUS::SMTX::FPGA_REV},
        {"SPI_LFSR",   SPIBUS::SMTX::SPI_LFSR},
        {"FPGA_DIAG",  SPIBUS::SMTX::FPGA_DIAG},
        {"RSRC_MSK",   SPIBUS::SMTX::RSRC_MSK},
        {"RSRC_MSK_P", SPIBUS::SMTX::RSRC_MSK_P} };
    // max_channels_per_section 96=8*2*6;  8 channels, HF/LF,  6-SmartMatrixPorts
    const int max_channels_per_section = NUM_RESOURCES_PER_BOARD_FPVI;

    const struct phxRegInfo *phxInfo = &(PHX_FPVI_REGTEST[0]);

    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256] = "";
    FPVI_dcvReg testDcvReg;
    int testCrossTalk = 0;
    int totalRegAdded = 0;
    int verbose(0);
    std::vector<int> regFmtHalfChs = {0, 1, 2, 3};

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;
    std::map<int, utl_IPinML *> pinInfoGrpMap;

    PinML viAPins;
    utl_IPinML viAiPins;
    FPVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo) {

        // Short test for "DataBus". Run one register for each segment.
        if (isDataBus) {
            if ((strcmp(phxInfo->regName,"FPGA_DIAG" ) != 0) && (strcmp(phxInfo->regName,"DSQ_MFIFO_P") != 0))
                continue;
        }
        if (phxInfo->wrMask == 0)
            continue; // No bits to test
        // In FPVI, since SEG2::CPIN is no used, skip it.
        if (phxInfo->segNum == 2)
            continue;
        // TODO: Skip SPIBUS::SMTX until driver are ready
        if (phxInfo->segNum == 0) {
            bool skipSMTX(false);
            for (unsigned int i=0; i < smtxRegArr.size(); ++i ) {
                if ((strcmp(phxInfo->regName, smtxRegArr[i].regName) == 0) && (phxInfo->regNum == smtxRegArr[i].regNum)) {
                    skipSMTX = true;
                    break;
                }
            }
            if (skipSMTX == true)
                continue;
        }
        int testID = phxInfo->regNum;
        // regFmt: Resource spacing - One register per how many resources
        int regFmt = phxInfo->regFmt;
        int numChan = regFmt ? regFmt : max_channels_per_section;

        // Bus registers include all of Segment 0 plus Page 0 of all other segments
        if ((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100)) {
            regFmt = 0;                          // 0 = Bus register
        }
        else if (regFmt == 0) {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
            regFmt = max_channels_per_section;  // Non-zero = resourced register
        }

        if (formatFilterMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(viAiPins, numChan);
        }

        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if (pinInfoGrpMap.count(regFmt) == 0) {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }

        bool diffPinGroup(false);
        std::string regNameChk(phxInfo->regName);
        if (regNameChk.compare("RAIL_MISC") == 0) {
            diffPinGroup = true;
            //Get Half pins
            if (pinInfoGrpMap.count(999) == 0) {
                PinGroupFilter filtGrpHalfChs(viAiPins, regFmtHalfChs);
                pinInfoGrpMap[999] = new utl_IPinML(filtGrpHalfChs.PinMLGroup());
            }
        }

        utl_IPinML *pinInfoGrp = (!diffPinGroup) ? pinInfoGrpMap[regFmt] : pinInfoGrpMap[999];

        dcvRegInfo regInfo = {
        /*pinsToTest*/     pinInfoGrp,
        /*regName*/        phxInfo->regName,
        /*regAddress*/     static_cast<int>(phxInfo->regNum),
        /*reg_Msk*/        static_cast<int>(phxInfo->wrMask),
        /*reg_Wprtct*/     static_cast<int>(phxInfo->weMask),
        /*segNum*/         static_cast<int>(phxInfo->segNum),
        /*regFmt*/         regFmt,
        /*testID*/         testID,
        /*patternsToTest*/ {true,true,true}};

        testDcvReg.addReg(regInfo);
        totalRegAdded++;
    }

    if (verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_FPVI_REGTEST[0]);
        for (int cnt=0; cnt < totalRegAdded; cnt++) {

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
    dlogPassed = testDcvReg.doRegTest((DCVAPI::testMethodEnum)testCrossTalk);

    // clean up the pgid's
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
}
