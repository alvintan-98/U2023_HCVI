/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : CLIPON_RegisterTest.cpp
// Purpose: Register Test for CLIPON
// History: 03/12/2015 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "CLIPON_RegisterTest.h"      // for class definition.
#include "instruments/clipon/PHX_CLIPON_RegTest.h"           // Structures that show registers to test
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "CLIPON_Check_TestID_Registry.h"                          // for CLIPON_ck_Registry
#include "dev/Clipon_DcvUtil.h"

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace DCV;                                            // for GenericDlog::
//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int CLIPON_RegisterTest::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)

using namespace LTXC::PHX_CLIPON::SEG0;
bool CLIPON_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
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

LTXC::DCVAPI::DiagStatus CLIPON_RegisterTest::RegisterTest(
	const utl_IPinML& iPins,
	const struct phxRegInfo *phxInfo, bool quickTest)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	CLIPON_dcvReg testDcvReg;
	int testCrossTalk;
	int total = 0;

  utl_IPinML testPins = iPins;

	DiagSupportLib::GetCharParameter("Verbose", m_verbose);
	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

	for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
		if (phxInfo->wrMask == 0) {
			continue; // No bits to test
		}

   // Test selected registers
    if (quickTest){
      if ((strcmp(PHX_CLIPON_REGTEST[regCnt].regName,"SEG_DIAG"      )!=0)&&
          (strcmp(PHX_CLIPON_REGTEST[regCnt].regName,"DSQ_MEM_P" )!=0)&&
          (strcmp(PHX_CLIPON_REGTEST[regCnt].regName,"GPIO_WR"   )!=0))
        {
          continue;
        }
    }


		int testID = phxInfo->regNum;
		int regFmt = phxInfo->regFmt;
		int numChan = regFmt; 

    if (formatFilterMap.count(regFmt) == 0) {
      formatFilterMap[regFmt] = new PinGroupFilter(testPins, regFmt);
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
		total++;
	}

	if (m_verbose) {
		std::cout << "\n";
		struct phxRegInfo *phxInfo = &(PHX_CLIPON_REGTEST[0]);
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

} // end RegisterTest()


LTXC::DCVAPI::DiagStatus CLIPON_RegisterTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(CLIPON_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
  bool quickTest(true);

	if(taskName.compare("Databus Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Databus");
    quickTest=true;
	}
	else
	{
		GenericDlog::DLogTestTitle("Register");
    quickTest=false;
	}

	utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
	Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
	return RegisterTest(clipon_iPins, &(PHX_CLIPON_REGTEST[0]), quickTest);
}

