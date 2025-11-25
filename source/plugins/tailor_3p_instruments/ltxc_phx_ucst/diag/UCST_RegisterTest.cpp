/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : UCST_RegisterTest.cpp
// Purpose: Register Test for UCST
// History: 05/26/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "UCST_RegisterTest.h"          // for class definition.
#include "PHX_UCST_RegTest.h"           // auto-generated register list
#include "dev/DcvApiGenericDlog.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "UcstDiagUtil.h"

#include "dev/DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace std;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int UCST_RegisterTest::m_verbose(0);

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)

using namespace LTXC::PHX_UCST::SEG1;
bool UCST_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
#if 0
	// A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
	int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
	int errBits = reg.read(CPIN::SBUS_STAT) & CPIN::SBUS_STAT_SB_OFF;
	if (errBits != 0) {
		reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);
		hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
		return true;
	} 
#endif

	return false;
}

//------------------------------------------------------------------------

// Add a register to the list of special (UCST-C) registers to test.
void UCST_dcvReg::addSpecialReg(DCVAPI::dcvRegInfo regInfo)
{
  m_specialRegisters.push_back(regInfo);
}

// Return the requested UCST-C register from the list.
DCVAPI::dcvRegInfo UCST_dcvReg::getSpecialReg(int i)
{
  return m_specialRegisters[i];
}

// This tests the UCST-C registers, which have an unusual way of setting the
// register bus (there are two RegBus per UCST-C FPGA).
bool UCST_dcvReg::doSpecialRegTest(const utl_IPinML& iPins,
	DCVAPI::testMethodEnum tMethod)
{
	bool status=true;
	int slot=0;
	int channel=0;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::Resource ucstRsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter sItr(ucstRsrc); !sItr.atEnd(); ++sItr) {
		slot = sItr.getSlotId();
		// Loop on all registers
		for (int regNum = 0;  regNum < m_specialRegisters.size(); regNum++) {
			int segNum=m_specialRegisters[regNum].segNum; // current register segment number;

			if (verbose >= 3) {
					cout << "\nregNum " << regNum << " : "
										<< "Pgid="
										<< m_specialRegisters[regNum].pinsToTest->GetPgid()
										<< ", numPins="
										<<  m_specialRegisters[regNum].pinsToTest->GetNumPins()
										<< ", ucstRsrc=" << ucstRsrc << endl;
			}

			// Compose bus name as string, and set active register bus.  There are 16
			// UCST-C FPGAs, with two FPGAs per GX1 slot.  They are named UCST_C0BusA,
			// C0BusB, ... C7BusB.
			Core::Instrument const *instr = UcstDiagUtil::getInstrumentForSlot(slot);
			bool isProtoBoard = UcstDiagUtil::isProtoBoard(slot);
			for (int fpga=(isProtoBoard ? 7 : 0); fpga<8; ++fpga) {
				for (char AB = 'A'; AB <= 'B'; ++AB) {
					channel = (*sItr).getInstrRelativeId();
											
					ostringstream busName;
					busName << "UCST_C" << fpga << "Bus" << AB ;
					reg.setRegisterBus(instr->getRegisterBusByName(busName.str()));

					if (verbose >= 3)
						cout << "bus name: " << busName.str() << endl;
					DLOG::DLogTestMessage(0, busName.str().c_str());
					
					// This is a trick to force the base class doWriteRead() method to
					// operate on a register from the "special" register list.
					addReg(m_specialRegisters[regNum]);
					int extraRegNum = getRegListSize() - 1; 

					bool reg_passed = doWriteRead(reg,
						hwc, extraRegNum, slot, channel, 1 /* seg num */);
					status &= reg_passed;

					// Now remove the extra register that was pushed onto the regular
					// register list.
					removeLastReg();

					// Don't do crosstalk check for UCST-C registers:  given the serial
					// nature of the SPI bus, crosstalk is not possible between FPGAs,
					// and the base class methods for testing this call
					// reg.SetResource(), which could change the current RegisterBus.
#if 0
					if (reg_passed) {
						if (tMethod == UseDmaOnOtherPins)
							status &= doReadOtherDma(reg, thisSegRsrc, hwc, regNum, slot, channel);
						else if (tMethod == UseSingleReadPerRsrc)
							status &= doReadOther(reg, thisSegRsrc, hwc, regNum, slot, channel);
					}
#endif

					// restore this register to 0.
					reg.write(m_specialRegisters[regNum].regAddress,
						0x0 | m_specialRegisters[regNum].reg_Wprtct);
				}  // for AB
			}  // for fpga
		}  // for regNum
	}  // for sItr
	
	return status;
}


LTXC::DCVAPI::DiagStatus UCST_RegisterTest::RegisterTest(
	const utl_IPinML& iPins,
	const struct phxRegInfo *phxInfo, bool quickTest)
{
	using namespace UTL;
	bool dlogPassed(true);
	char strMsg[256];
	UCST_dcvReg testDcvReg;
	int testCrossTalk;
	int total = 0;

	utl_IPinML testPins = iPins;

	LTXC::DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", m_verbose);
	LTXC::DCVAPI::DiagSupportAPI::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

	std::map<int, PinGroupFilter *> formatFilterMap; 	// Pin filter map
	std::map<int, utl_IPinML *> pinInfoGrpMap;				// IPinML map

	for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
	{
		if (phxInfo->wrMask == 0) {
			continue; // No bits to test
		}

	 // Test selected registers
		if (quickTest){
			if ((strcmp(PHX_UCST_REGTEST[regCnt].regName,"SEG_DIAG"        ) !=0 )
				  && (strcmp(PHX_UCST_REGTEST[regCnt].regName,"DSQ_MEM_P"    ) !=0 )
					&& (strcmp(PHX_UCST_REGTEST[regCnt].regName,"GPIO_WR"      ) !=0 ) 
					&& (strcmp(PHX_UCST_REGTEST[regCnt].regName,"HV_MODE_11"   ) !=0 )
					)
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

		// UCST-C registers require special handling; the normal register test
		// engine is not designed for them.
		if (phxInfo->specialHandling == 1) {
			testDcvReg.addSpecialReg(regInfo);
		}
		else {
			testDcvReg.addReg(regInfo);
			total++;
		}
	}

	if (m_verbose) {
		std::cout << "\n";
		struct phxRegInfo *phxInfo = &(PHX_UCST_REGTEST[0]);
		for (int cnt=0; cnt < total; cnt++)
		{
			if (phxInfo->wrMask == 0) {
				continue; // No bits to test
			}

			dcvRegInfo tmp = testDcvReg.getReg(cnt);

			snprintf(strMsg, sizeof(strMsg),
				"RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s", //SPR 161389
				cnt,
				tmp.pinsToTest->GetPgid(), 
				tmp.pinsToTest->GetNumPins(),
				tmp.segNum,
				tmp.regFmt,
				tmp.regName.c_str());

			std::cout << strMsg << std::endl;
		}

		std::cout << "\n";
		for (int cnt=0; cnt < testDcvReg.getNumSpecialRegisters(); cnt++)
		{
			dcvRegInfo tmp = testDcvReg.getSpecialReg(cnt);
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

	testDcvReg.doRegTest((DCVAPI::testMethodEnum)testCrossTalk);
	testDcvReg.doSpecialRegTest(iPins, (DCVAPI::testMethodEnum)testCrossTalk);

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


DCVAPI::DiagStatus UCST_RegisterTest::Execute(const utl_IPinML& iPins)
{
	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
	bool quickTest(true);

	if(taskName.compare("Databus Chk") == 0)
	{

		DCVAPI::DLOG::DLogTestTitle("Databus Chk", 200000, 300000);
    	quickTest=true;
	}
	else
	{
		DCVAPI::DLOG::DLogTestTitle("Register Chk", 300000, 400000);
		quickTest=false;
	}

	return RegisterTest(iPins, &(PHX_UCST_REGTEST[0]), quickTest);
}

