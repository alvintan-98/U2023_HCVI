
/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : DPS1_RegisterTest.cpp
// Purpose: Register Test for DPS1
// History: 10/23/2015  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "DPS1_Checker.h"							// for class definition.
#if (SYS_CONFIG_READY)
#include "PHX_DPS1_RegTest.h"						// Structures that show registers to test
#include "config/phx_dps1/DPS1Globals.h"			// for MAX_CHANNELS_PER_SECTION
#endif
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"							// for GenericDlog::
#include "UDSDiagSupport.h"							// DiagSupportLib::GetTaskParameter
#include "DPS1_Check_TestID_Registry.h"			// for GX1_ck_Registry
#include "core/testerbus/hwaccess/HWContext.h"		// LTXC::Core::HWContext

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1;
using namespace DCV;								//for DLOG
using namespace DCVAPI;

#if (!SYS_CONFIG_READY)
phxRegInfo PHX_DPS1_REGTEST[] = {
   { "LAST_REG",  -1,  -1,  -1,  -1,  -1,  -1}
};
#endif

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int DPS1_RegisterTest::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool DPS1_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
#if (SYS_CONFIG_READY)
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
	return false;
#else
	return true;
#endif
}

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus DPS1_RegisterTest::DPS_RegisterTest(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	DPS1_dcvReg testDcvReg;
	int testCrossTalk;
	int total = 0;

	DiagSupportLib::GetCharParameter("Verbose", m_verbose);
	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

	for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
		if (phxInfo->wrMask == 0) {
			continue; // No bits to test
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
			(int)phxInfo->regNum,
			(int)phxInfo->wrMask,
			(int)phxInfo->weMask,
			(int)phxInfo->segNum,
			regFmt,
			testID,
			{true,true,true}};

		testDcvReg.addReg(regInfo);
		total++;
	}

	if (m_verbose) {
		std::cout << "\n";
		struct phxRegInfo *phxInfo = &(PHX_DPS1_REGTEST[0]);
		for (int cnt=0; cnt < total; cnt++)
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
	// testDcvReg.doRegTest(UseDmaOnOtherPins);
	// testDcvReg.doRegTest(UseSingleReadPerRsrc);

/* TODO: Clean up to avoid memory leaks

	std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
	while (FilterIter != formatFilterMap.end()) {
		delete (*FilterIter).second;
		(*FilterIter).erase();
		++FilterIter;
	}

	std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
	while (PinInfoIter != pinInfoGrpMap.end()) {
		delete (*PinInfoIter).second;
		(*PinInfoIter).erase();
		++PinInfoIter;
	}
*/

	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end DPS_RegisterTest()


LTXC::DCVAPI::DiagStatus DPS1_RegisterTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(DPS1_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	if(taskName.compare("Databus Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Databus");
	}
	else
	{
		GenericDlog::DLogTestTitle("Register");
	}


#if (SYS_CONFIG_READY)
	return DPS_RegisterTest(iPins, MAX_RESOURCES_PER_BOARD_DPS1, &(PHX_DPS1_REGTEST[0]));
#else
	return DPS_RegisterTest(iPins, 16, &(PHX_DPS1_REGTEST[0]));
#endif
}

