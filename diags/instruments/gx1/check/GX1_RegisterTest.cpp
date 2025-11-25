
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1_RegisterTest.cpp
// Purpose: Register Test for GX1
// History: 03/27/2013 Ming Fu.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"               // for class definition.
#include "PHX_GX1_RegTest.h"           // Structures that show registers to test
#include "config/phx_gx1/GX1Globals.h"                          // for MAX_CHANNELS_PER_SECTION
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "GX1_Check_TestID_Registry.h"                          // for GX1_ck_Registry
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace DCV;                                            // for GenericDlog::

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int GX1_RegisterTest::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool gx1_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
	return false;
}

//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus GX1_RegisterTest::GX_RegisterTest(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	gx1_dcvReg testDcvReg;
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
		struct phxRegInfo *phxInfo = &(PHX_GX1_REGTEST[0]);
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

} // end GX_RegisterTest()


LTXC::DCVAPI::DiagStatus GX1_RegisterTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(GX1_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	if(taskName.compare("Databus Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Databus");
	}
	else
	{
		GenericDlog::DLogTestTitle("Register");
	}

	return GX_RegisterTest(iPins, PHX_GX1::MAX_CHANNELS_PER_SECTION, &(PHX_GX1_REGTEST[0]));
}

int GX1_RegisterSmasher::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool gx1_dcvRegSmasher::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
	return false;
}
#include <algorithm>    // std::random_shuffle
#include <vector>       // std::vector
#include <ctime>        // std::time
#include <cstdlib>      // std::rand, std::srand

namespace{

  int _seed=0;

 // random generator function:
  int myrandom (int i) { 
    return std::rand()%i;
  }
  
  int shuffle (int length, std::vector<int> &myvector, int seed) {

    std::srand (seed );
    //std::vector<int> myvector;
    
    // set some values:
    for (int i=0; i<length; ++i)
      myvector.push_back(i); // 1 2 3 4 5 6 7 8 9
    //  for (int i=1; i<10; ++i) myvector.push_back(i); // 1 2 3 4 5 6 7 8 9
    
    // using built-in random generator:
    // std::random_shuffle ( myvector.begin(), myvector.end() );
    
    // using myrandom:
    std::random_shuffle ( myvector.begin(), myvector.end(), myrandom);
    
    // print out content:
#if 0
    std::cout << "My Shuffle Vector contains. with seed = "<<_seed;
    for (std::vector<int>::iterator it=myvector.begin(); it!=myvector.end(); ++it)
      std::cout << ' ' << *it;
    
    std::cout  << '\n';
#endif
    return 0;
  }

}//namespace


//------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus GX1_RegisterSmasher::GX_RegisterSmasher(
	const utl_IPinML& iPins,
	int   max_channels_per_section,
	const struct phxRegInfo *phxInfo)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	gx1_dcvRegSmasher testDcvReg;
	int testCrossTalk;
	int totalRegAdded = 0;
  //int seed=0;

	DiagSupportLib::GetCharParameter("Verbose", m_verbose);
	DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);
	DiagSupportLib::GetCharParameter("SEED", _seed);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

  int numOfRegisters(0);
	for (int regCnt=0; strcmp(PHX_GX1_REGTEST[regCnt].regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
    ++numOfRegisters;
  }
  std::vector<int> myVector;

  if(_seed==-1)
    _seed= unsigned ( std::time(0) );

  shuffle(numOfRegisters, myVector, _seed);

  //	for (int regCnt=0; regCnt<numOfRegisters; ++regCnt)
  int regCnt(0);
  for (std::vector<int>::iterator it=myVector.begin(); it!=myVector.end(); ++it)
	{
    regCnt = *it;
    // ++regCnt ;
		if (PHX_GX1_REGTEST[regCnt].wrMask == 0) {
			continue; // No bits to test
		}

    //We only need the Spear registers
		if ((PHX_GX1_REGTEST[regCnt].regNum < 0xA04) ||(PHX_GX1_REGTEST[regCnt].regNum > 0xBB8) 	||
        (	PHX_GX1_REGTEST[regCnt].segNum > 3)||(	PHX_GX1_REGTEST[regCnt].segNum < 1)){
			continue; // Skip non spear registers.
		}

    //DEBUGGING
    //		if ((PHX_GX1_REGTEST[regCnt].regNum < 0xA04) ||(PHX_GX1_REGTEST[regCnt].regNum > 0xA38) )
    //		continue; // Skip non spear registers.
		
    if (PHX_GX1_REGTEST[regCnt].regNum == 0xA04) // Skip GLBL_CTRL(0xA04), it is causing the bits to be inverted
    		continue; // Skip non spear registers.
    if (PHX_GX1_REGTEST[regCnt].regNum == 0xB00) // Skip PWRCTRL(0xB00), it is causing the instrument to shutdown?.
    		continue; // Skip non spear registers.
    if (PHX_GX1_REGTEST[regCnt].regNum == 0xB6C) // Skip PMU_CFG (0xB6C), it is causing the instrument to shutdown?.
    		continue; // Skip non spear registers.
    if (PHX_GX1_REGTEST[regCnt].regNum == 0xA18) // Skip ADCBUS_SEL (0xA18), it is causing the instrument to shutdown?.
    		continue; // Skip non spear registers.
    if (PHX_GX1_REGTEST[regCnt].regNum == 0xA10) // Skip CALBUS_FRC(0xA10), it is causing the instrument to shutdown?.
    		continue; // Skip non spear registers.

    //std::cout << ' ' << *it;


		int testID =PHX_GX1_REGTEST[regCnt].regNum;
		int regFmt = PHX_GX1_REGTEST[regCnt].regFmt;
		int numChan = regFmt ? regFmt : max_channels_per_section; // One register per segment

		// Bus registers include all of Segment 0 plus Page 0 of all other segments.
		if ((PHX_GX1_REGTEST[regCnt].segNum == 0) || (PHX_GX1_REGTEST[regCnt].regNum < 0x100))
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

		dcvRegInfoSmasher regInfo = {
			pinInfoGrp,
			PHX_GX1_REGTEST[regCnt].regName,
			static_cast<int>(PHX_GX1_REGTEST[regCnt].regNum),
			static_cast<int>(PHX_GX1_REGTEST[regCnt].wrMask),
			static_cast<int>(PHX_GX1_REGTEST[regCnt].weMask),
			static_cast<int>(PHX_GX1_REGTEST[regCnt].segNum),
			regFmt,
			testID,
			true};

		testDcvReg.addReg(regInfo);
		totalRegAdded++;
	}

	if (m_verbose) {
		std::cout << "\n Seed= "<<_seed<<std::endl;
    int regCnt(0);
    for (int num=0; num<totalRegAdded; ++num)
      {
        regCnt = num;
        dcvRegInfoSmasher tmp = testDcvReg.getReg(regCnt);
        
        snprintf(strMsg, sizeof(strMsg),
                 "RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s",
                 regCnt,
                 tmp.pinsToTest->GetPgid(), 
                 tmp.pinsToTest->GetNumPins(),
                 tmp.segNum,
                 tmp.regFmt,
                 tmp.regName.c_str());
        
        std::cout << strMsg << std::endl;
      }
	}

	// run register test

 	testDcvReg.doRegTest(_seed, (LTXC::DCVAPI::testMethodEnumSmasher)testCrossTalk);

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

} // end GX_RegisterTest()


LTXC::DCVAPI::DiagStatus GX1_RegisterSmasher::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(GX1_ck_Registry);

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
  LTXC::DCVAPI::DiagStatus stat;

	GenericDlog::DLogTestTitle("Register Smasher");


  using namespace LTXC::PHX_GX1::SEG1::STG;
	// Disconnect driver and Pmu
  DcvUtils::RegWrite(iPins, DUT_CONNECT, DUT_CONNECT_DCL_CON_WE | DUT_CONNECT_PMU_CON_WE | DUT_CONNECT_SAFE_EN_WE,	0); 
  std::cout<<std::endl;
  for (int lp=0; lp<200; ++lp){
    std::cout<<lp<<" ";
    if ((lp == 50)||(lp == 100)||(lp == 150))
      std::cout<<std::endl;
    stat = GX_RegisterSmasher(iPins, PHX_GX1::MAX_CHANNELS_PER_SECTION, &(PHX_GX1_REGTEST[0]));
  }
  std::cout<<std::endl;

	return stat;
}
