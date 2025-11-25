/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: Spearlet_DutIo.cpp
//
// Purpose: Spearlet DUT I/O Test
//
// History:
//  11/05/2013
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UnisonDlog.h"                                         // for UnisonDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"
// #include "dev/UTLTesterBusTranslator.h"                         // UTLTesterBusTranslator

const int SAMPLE_COUNT = 30;

using namespace LTXC;
using namespace DCV;
using namespace DCV::GX1;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;

//***************************************************************
// state = -1 : Drive off
//       =  0 : Drive low
//       =  1 : Drive high
//***************************************************************
static bool SetDrvState(const utl_IPinML &pins, int state)
{
	//unsigned int	data;
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		
		if (state == 1) 			// drive high
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FIOE |	// Driver on
								 PE::TGFMT_FDAT_WE | PE::TGFMT_FDAT);	// Force high
			reg.write(PE::CMPH, 0x51D8);   // Approximately 1.0V
			/*data =*/ reg.read(PE::TGFMT);
		}
		else if (state == 0)		// drive low
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FIOE |	// Driver on
								 PE::TGFMT_FDAT_WE | 0x0800);			// Force low
		}
		else						// drive off
		{
			reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | 0x4000 |			// Driver off
								 PE::TGFMT_FDAT_WE | 0x0800);			// Force low
			reg.write(PE::CMPH, 0);   // Approximately -1.2V
		}
	}

	MicroSecDelay::wait(5000);

	return true;
}

//***************************************************************
// chan_select is used to specify one of the 4 channels	for 
// each ADC
//***************************************************************

static bool DutChannelSelect(const utl_IPinML &pins, int chan_select, bool connect)
{
	unsigned int	data;
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		unsigned int regval;

		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		
		if (connect)
		{

			switch (chan_select)
			{
				case 0:
					regval = PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R21 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R22 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R23;
					break;
				case 1:
					regval = PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R21 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R23;
					break;
				case 2:
					regval = PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R21 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R22 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE;
					break;
				case 3:
				default:
					regval = PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE | PHX_GX1::SEG1::STG::RLYCTRL1_R21 |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R22_WE |
							 PHX_GX1::SEG1::STG::RLYCTRL1_R23_WE;
					break;
			}
		}
		else
		{
			regval = PHX_GX1::SEG1::STG::RLYCTRL1_R21_WE;
		}
		reg.write(RLYCTRL1, regval | RLYCTRL1_DIRTY); // Start shifting out
	}

	MicroSecDelay::wait(5000);

	return true;
}

LTXC::DCVAPI::DiagStatus Spearlet_DutIo::Execute(const utl_IPinML& iPins)
{
	bool testPassed(true);

	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Spearlet DUT IO");

	//****************************************************************************
	// There are two ADC per Spear, the first ADC connects to even channels
	// and the second ADC connects to odd channels.
	// Grab needed pin list to generate a IPinML list for ADC related test.
	//****************************************************************************
	// Select the first odd channel of each Spear for ADC0
	// Select the first even channel of each Spear for ADC1
	PinGroupFilter	filtEven(iPins, EvenPins);
	utl_IPinML		evenPins(filtEven.PinMLGroup());	// Channels 0, 2, 4, 8, ...
	PinGroupFilter	filtOdd(iPins, OddPins);
	utl_IPinML		oddPins(filtOdd.PinMLGroup());		// Channels 1, 3, 5, 7, ...

	for (int group = 0; group < 4; group++)
	{
		PinGroupFilter	filtGrpBy8_0(evenPins, 8, group * 2 + 0); 			// Grab the group-th channel of 4 even channels group, 0, 8, 16,...
		PinGroupFilter	filtGrpBy8_1(oddPins,  8, group * 2 + 1); 			// Grab the group-th channel of 4 odd channels group, 1, 9, 17,...

		utl_IPinML 		pinInfoGrpBy8_0(filtGrpBy8_0.PinMLGroup());
		utl_IPinML 		pinInfoGrpBy8_1(filtGrpBy8_1.PinMLGroup());

		// Connect ADC to dirve high
    	SetDrvState(pinInfoGrpBy8_0,  1);
    	SetDrvState(pinInfoGrpBy8_1, -1);

		double		expect_value	= 2.5;
		double		loLim			= expect_value * 0.9;
		double		hiLim			= expect_value * 1.1;

		FloatS1D	results;

		DutChannelSelect(pinInfoGrpBy8_0, group, true);

		GX1DcvUtil::readADCVoltageMeasure(
			/* pins         */ pinInfoGrpBy8_1,
			/* numSamples   */ SAMPLE_COUNT,
			/* &FloatS1D    */ results,
			/* sim_value    */ expect_value);

		testPassed &= DCV::UnisonDlog::DLog(
			/* testID	*/ 0,
			/* slot     */ pinInfoGrpBy8_1,
			/* FloatS1D */ results,
			/* expected */ expect_value,
			/* loLimit  */ loLim,
			/* hiLimit  */ hiLim,
			/* scaling  */ DCV::DLOG_SCALE_NONE,
			/* baseUnit */ DCV::DLOG_UNIT_VOLT,
			/* comment  */ "");

    	SetDrvState(pinInfoGrpBy8_0, -1);
    	SetDrvState(pinInfoGrpBy8_1, 1);

		GX1DcvUtil::readADCVoltageMeasure(
			/* pins         */ pinInfoGrpBy8_0,
			/* numSamples   */ SAMPLE_COUNT,
			/* &FloatS1D    */ results,
			/* sim_value    */ expect_value);

		testPassed &= DCV::UnisonDlog::DLog(
			/* testID	*/ 0,
			/* slot     */ pinInfoGrpBy8_0,
			/* FloatS1D */ results,
			/* expected */ expect_value,
			/* loLimit  */ loLim,
			/* hiLimit  */ hiLim,
			/* scaling  */ DCV::DLOG_SCALE_NONE,
			/* baseUnit */ DCV::DLOG_UNIT_VOLT,
			/* comment  */ "");

    	SetDrvState(pinInfoGrpBy8_1, -1);
		DutChannelSelect(pinInfoGrpBy8_0, group, false);
	}

	// Disconnect all the instruments from the cal bus
	UTL_SYSTEM::DisconnectAll();

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end Spearlet_DutIo::Execute()
