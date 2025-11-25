//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_REgisterTest.cpp
// Created: March 20, 2017
// Description:
//          Implementation of SD1 register test.
//
//////////////////////////////////////////////////////////////////////////

#include "SD1_RegisterTest.h"      // for class definition.
#include "instruments/hsi1x/PHX_HSI2x_RegTest.h"        // Structures that show registers to test
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                               // for GenericDlog::
#include "UDSDiagSupport.h"                            // DiagSupportLib::GetTaskParameter
#include "SD1_Check_TestID_Registry.h"                 // for CLIPON_ck_Registry
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "../common/SD1_DiagUtil.h"

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace DCV;                                   // for GenericDlog::

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int SD1_RegisterTest::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)

//using namespace LTXC::PHX_HSI1X::SEG0;

bool SD1_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
#if 0
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(CPIN::SBUS_STAT_S1) & CPIN::SBUS_STAT_S1_SB_OFF;
    if (errBits != 0) {
        reg.write(CPIN::SBUS_CTL_S1, CPIN::SBUS_CTL_S1_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    } 
#endif

    return false;
}

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus SD1_RegisterTest::RegisterTest(
        const utl_IPinML& iPins,
        const struct phxRegInfo *phxInfo, bool quickTest)
{
    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256];
    SD1_dcvReg testDcvReg;
    int testCrossTalk;
    int total = 0;
    std::vector<int> regFmt6Chs = {0, 6, 12, 18, 24, 30, 32, 40, 48, 56}; // use these channels to test for register with resource list 0,6,12,...,120

    utl_IPinML testPins = iPins;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::Resource allHsi1xRsrc("PHX_HSI1x");
    allHsi1xRsrc &= rsrc;

    DiagSupportLib::GetCharParameter("Verbose", m_verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;                          // IPinML map

    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
    {
        if (phxInfo->wrMask == 0)  // No bits to test
        { continue; }

        // Test selected registers
        if (quickTest)
        {
            if ((strcmp(PHX_HSI2x_REGTEST[regCnt].regName,"SEG_DIAG"      )!=0)&&
                    (strcmp(PHX_HSI2x_REGTEST[regCnt].regName,"DSQ_MEM_P" )!=0)&&
                    (strcmp(PHX_HSI2x_REGTEST[regCnt].regName,"GPIO_WR"   )!=0))
            {
                continue;
            }
        }

        if (allHsi1xRsrc.any())
        {
            if ((strcmp(PHX_HSI2x_REGTEST[regCnt].regName,"TRIG_DLY_1" )!=0)&&
                    (strcmp(PHX_HSI2x_REGTEST[regCnt].regName,"TRIG_DLY_2"   )!=0))
            {
                continue;
            }
        }

        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;

        if (pinInfoGrpMap.count(regFmt) == 0 && regFmt == 6) {
            formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt6Chs);
            pinInfoGrpMap[regFmt] = new utl_IPinML(formatFilterMap[regFmt]->PinMLGroup());
        } else if (pinInfoGrpMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
            pinInfoGrpMap[regFmt] = new utl_IPinML(formatFilterMap[regFmt]->PinMLGroup());
        }

        bool diffPinGroup(false);
        std::string regNameChk(phxInfo->regName);
        if ((regNameChk.find("CM_DAC_") != std::string::npos) || (regNameChk.find("CM_VCAL_") != std::string::npos)) {
            diffPinGroup = true;
            //Get Tx pins
            if (pinInfoGrpMap.count(999) == 0) {
                PinGroupFilter filtGrpTxP(testPins, 128, 0.25, 0); //only test TxP for register meeting criteria
                pinInfoGrpMap[999] = new utl_IPinML(filtGrpTxP.PinMLGroup());
            }
        }

        utl_IPinML *pinInfoGrp = (!diffPinGroup) ? pinInfoGrpMap[regFmt] : pinInfoGrpMap[999];

        dcvRegInfo regInfo = {
            pinInfoGrp,
            phxInfo->regName,
            (int)phxInfo->regNum,
            (int)phxInfo->wrMask,
            (int)phxInfo->weMask,
            (int)phxInfo->segNum,
            regFmt,
            testID,
            {true,true,true}
        };

        testDcvReg.addReg(regInfo);
        total++;
    }

    if (m_verbose)
    {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_HSI2x_REGTEST[0]);
        for (int cnt=0; cnt < total; cnt++)
        {
            if (phxInfo->wrMask == 0)  //No bits to test
            { continue; }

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
    while (FilterIter != formatFilterMap.end())
    {
        delete (*FilterIter).second;
        ++FilterIter;
    }

    std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
    while (PinInfoIter != pinInfoGrpMap.end())
    {
        delete (*PinInfoIter).second;
        ++PinInfoIter;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end RegisterTest()


LTXC::DCVAPI::DiagStatus SD1_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(SD1_ck_Registry);

    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    bool quickTest(true);

    if (taskName.compare("Databus Chk") == 0)
    {
        GenericDlog::DLogTestTitle("Databus Chk");
        quickTest = true;
    }
    else
    {
        GenericDlog::DLogTestTitle("Register Chk");
        quickTest = false;
    }

    PinML hsi1xPins;
    PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);

    utl_IPinML hsi1xIPins(UTL_GetInternalPinML(hsi1xPins));
    utl_IPinML hsi2xIPins(UTL_GetInternalPinML(hsi2xPins));

    if (hsi1xPins.GetNumPins() > 0) {
        RegisterTest(hsi1xIPins, &(PHX_HSI2x_REGTEST[0]), quickTest);
    }
    if (hsi2xPins.GetNumPins() > 0) {
        RegisterTest(hsi2xIPins, &(PHX_HSI2x_REGTEST[0]), quickTest);
    }

    return DIAGSTATUS_PASS;
}
