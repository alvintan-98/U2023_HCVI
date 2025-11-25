/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : CLIPON_GpioTest.cpp
// Purpose: Check the connectivity of GPIO.
// History: 05/08/2015 C. Lee  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "CLIPON_GpioTest.h"						// for class definition.
#include "XDB/Phoenix/derived/registers/PHX_CLIPON.h"
#include "map"
#include "vector"
#include "genericDlog.h"							// for GenericDlog::
#include "CLIPON_Check_TestID_Registry.h"			// for CLIPON_ck_Registry
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h" 	// TesterBusIf
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/Clipon_DcvUtil.h"
//
using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace DCV;							// for GenericDlog::
using namespace LTXC::PHX_CLIPON::SEG1::COBT;

Core::Instrument *lbMod0 = NULL;
Core::Instrument *lbMod1 = NULL;
Core::Instrument *curLB  = NULL;

LTXC::DCVAPI::DiagStatus CLIPON_GpioTest::Execute(const utl_IPinML& iPins)
{

	int		test_id = 0;
	bool	status  = true;
	bool	is_sim  = LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(CLIPON_ck_Registry);
	GenericDlog::DLogTestTitle("GPIO Chk");

	Core::Resource cliponRsrc;
	Clipon_DcvUtil::getCliponTestPinsRsrc(iPins, cliponRsrc);

	//************************************************************************
	//* Verify the proper finger cards are mounted.
	//************************************************************************
#if (0)
	bool	lb_check_status = true;

	for(Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
	{
		int slot = slotItr.getSlotId();
		int modNum = (slot < 32) ? 0 : 1;

		switch (modNum)
		{
			case 0:
				if (lbMod0 == NULL)
				{
					lbMod0 = Phx_digitalUtils::getMainStreet(0);
				}
				curLB = lbMod0;
				break;
			case 1:
				if (lbMod1 == NULL)
				{
					lbMod1 = Phx_digitalUtils::getMainStreet(1);
				}
				curLB = lbMod1;
				break;
		}

		if (curLB != NULL)
		{
			// To do: Find the finger card name to check whether the finger card is correct one.
			Core::Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

			if (Phx_digitalUtils::rightFingerBoard (instr,  slot, "finger_name"))
			{
    			GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find proper finger card for the slot.","");
				lb_check_status = false;
			}
		}
		else
		{
    		GenericDlog::DLogFailMessage(slot, 0, -1,"Cannot find LB for the slot.","");
			lb_check_status = false;
		}
	}
	if (lb_check_status == false)
	{
		return DCVAPI::DIAGSTATUS_FAIL;
	}
#endif

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int	data = 0;

	// Check SegBus
	for (Core::RsrcItemIter rItr(cliponRsrc); !rItr.atEnd(); ++rItr)
	{
		int		chan	= rItr.getInstrRelativeId();
		int		slot	= rItr.getSlotId();
		bool	check	= true;;

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		unsigned data 	= 0x00000001;
		unsigned enable = 0xFFFF0000;
		unsigned mask	= 0x00000001;
		unsigned reading;

		// Initialize every port to output port and drive low
		reg.write(GPIO_IO_SEL, 0xFFFFFFFF);
		reg.write(GPIO_WR, enable);

		for (int n = 0; n < 16; n++)
		{
			unsigned	expect;
			char		message[128];

			sprintf(message, "GPIO port %d connectivity check", n);

			// Trun on selected port to output port and the rest of ports are input ports
			reg.write(GPIO_IO_SEL, (enable | data));

			// Port 0 through 11 will be loop back to its next channels on the finger board.
			reg.write(GPIO_WR, (enable | data));

			if (n < 12)
			{
				// Read back
				reading = reg.read(GPIO_RD);
				reading = reading & mask;

				if (n % 2 == 0)
				{
					reading = reading & (mask << 1);
					expect  = data << 1;
				}
				else
				{
					reading = reading & (mask >> 1);
					expect = data >> 1;
				}

				if (is_sim)
				{
					check = GenericDlog::DLog(test_id + n * 2, message, expect, expect, expect, U_HEX32,
												"", slot, chan);
				}
				else
				{
					check = GenericDlog::DLog(test_id + n * 2, message, reading, expect, expect, U_HEX32,
												"", slot, chan);
				}

				status &= check;
			}
			else
			{
				//*************************************************************************
				// Port 12 through 15 will be grounded on the finger board.
				// If these four ports are testable, the following assumption must be true.
				// Otherwise these four ports are not testable.
				// (1) The port is connected to finger card, the reading from GPIO_RD must
				//     be low.
				// (2) The port is not connected to finger card, the pull up of the open
				//     circuit will cause the reading of GPIO_RD be high.
				//*************************************************************************

				// Change port back to input port
				reg.write(GPIO_IO_SEL, enable);
							
				// Read back
				reading = reg.read(GPIO_RD);
				reading = reading & mask;

				if (is_sim)
				{
					check = GenericDlog::DLog(test_id + n * 2, message, 0, 0, 0, U_HEX32,
												"", slot, chan);
				}
				else
				{
					check = GenericDlog::DLog(test_id + n * 2, message, reading, 0, 0, U_HEX32,
												"", slot, chan);
				}
			
				status &= check;
			}

			// Set all ports as output ports and drive low
			reg.write(GPIO_IO_SEL, 0xFFFFFFFF);
			reg.write(GPIO_WR, enable);

			data   = data   << 1;
			mask   = mask   << 1;
			status &= check;
		}
	}

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

