
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 10/03/2017
// Description:
//              Register Test 
// History:
//           10/03/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////
#include "PHX_AT1x_RegTest.h"           // Structures that show registers to test
#include "AT1x_Checker.h"               // for class definition.
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "AT1x_Check_TestID_Registry.h"                          // for AT1x_ck_Registry
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "config/phx_at1x/at1xGlobals.h"                          // for MAX_RESOURCES_PER_SEGMENT

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace DCV;                                            // for GenericDlog::

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int AT1x_RegisterTest::m_verbose(0);


namespace {
bool  isDataBus(false);


}

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool at1x_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(PHX_AT1x::SEG2::CPIN::SBUS_STAT) & PHX_AT1x::SEG2::CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(PHX_AT1x::SEG2::CPIN::SBUS_CTL, PHX_AT1x::SEG2::CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
	return false;
}

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus AT1x_RegisterTest::AT1xRegisterTest(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	at1x_dcvReg testDcvReg;
	int testCrossTalk;
	int totalRegAdded = 0;

	DiagSupportLib::GetCharParameter("Verbose", m_verbose);
	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

	for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
		if (phxInfo->wrMask == 0) {
			continue; // No bits to test
		}

   // Test selected registers for the DataBus test. The full register test will be done by Register test in Engineering mode..
    if (isDataBus){
      if (strcmp(phxInfo->regName,"BD_PINS" )!=0)
        {
          continue;
        }
    }

		int testID = phxInfo->regNum;
		int regFmt = phxInfo->regFmt;
		int numChan = regFmt ? regFmt : max_channels_per_section; // One register per segment

		// Bus registers include all of Segment 0 plus Page 0 of all other segments.
		if ((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100))
		{
			regFmt = 0;                          // 0 = Bus register
		}
		else if (regFmt == 0)
		{
			// Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
			regFmt = max_channels_per_section;  // Non-zero = resourced register
		}

		if (formatFilterMap.count(regFmt) == 0) {
			formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
		}
		PinGroupFilter *filtGrp = formatFilterMap[regFmt];

		if (pinInfoGrpMap.count(regFmt) == 0) {
			pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
		}
		utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

		dcvRegInfo regInfo = {
			pinInfoGrp,
			phxInfo->regName,
			static_cast<int>(phxInfo->regNum),
			static_cast<int>(phxInfo->wrMask),
			static_cast<int>(phxInfo->weMask),
			static_cast<int>(phxInfo->segNum),
			regFmt,
			testID,
			{true,true,true}};

		testDcvReg.addReg(regInfo);
		totalRegAdded++;
	}

	if (m_verbose) {
		std::cout << "\n";
		struct phxRegInfo *phxInfo = &(PHX_AT1x_REGTEST[0]);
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

} // end AT1xRegisterTest()


LTXC::DCVAPI::DiagStatus AT1x_RegisterTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(AT1x_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	if(taskName.compare("Databus Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Databus");
    isDataBus=true;
	}
	else
	{
		GenericDlog::DLogTestTitle("Register");
    isDataBus=false;
	}

	return AT1xRegisterTest(iPins, PHX_AT1x::MAX_RESOURCES_PER_SEGMENT, &(PHX_AT1x_REGTEST[0]));
}
