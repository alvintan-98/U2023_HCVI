/*************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_FpgaRevTest.cpp
//
// Purpose: Report FPGA revision
//
// History:
//  10/22/2015 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"										// Class definition (must be first #include)
#if (SYS_CONFIG_READY)
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"				// DPS1 registers
#endif
#include "PinSupport.h"
#include "map"
#include "vector"
#include "core/testerbus/manager/InstrumentTable.h"				// for InstrumentTable
#include "core/instrument_generic/generic/Instrument.h"			// LTXC::Core::Resource::Instrument
#include "core/testerbus/manager/TesterBusIf.h"					// TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"										// for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"


using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_FpgaRevTest::Execute(const utl_IPinML& iPins)
{
	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("FPGA Revision Chk");

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
	{
		char rev_str[128];
		int slot = slotItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(/*segment*/1));
		reg.setRegisterBus(regBus);
		
#if (SYS_CONFIG_READY)
		unsigned int data = reg.read(FPGA_REV);
#else
		unsigned int data = 0x00AABBCC;
#endif
		sprintf(rev_str, "FPGA Revision: %u.%u.%u", (data & 0xFF0000) >> 16, (data & 0xFF00) >> 8, (data & 0xFF));

		GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, rev_str, "");
	}

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_FpgaRevTest::Execute()
