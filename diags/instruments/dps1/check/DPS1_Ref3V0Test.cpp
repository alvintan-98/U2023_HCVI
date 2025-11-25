/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_Ref3V0Test.cpp
//
// Purpose: Check the 3.0V reference voltage
//
// History:
//  03/15/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "config/phx_dps1/DPS1Globals.h"

#define	OLD_METHOD_ENABLE		1

static const int	SAMPLE_COUNT		= 100;
static const double	MEASURE_DELAY		= 2.0e-3;

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_Ref3V0Test::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Ref 3.0V Chk");

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   	utl_IPinML	onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	PinML		pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());

	FloatM1D 	reading(onePinPerSlot.GetNumPins(), 0.0);

#	if (OLD_METHOD_ENABLE)
	DPS1DcvUtil::setupCalSupportSwitches(onePinPerSlot, CAL_SW5_TO_REF3V0_CONNECT);	// Connect Ref3.0V to CALP
	DPS1DcvUtil::setMeasureSourceMux(onePinPerSlot,DPS1DcvUtil::DPS1MeasureCalbus);
#   else
	// Connect Ref3.0V to SenseP and SenseN
	DPS1DcvUtil::setupCalSupportSwitches(onePinPerSlot, CAL_SW5_TO_REF3V0_CONNECT	|		// Connect VREF3.0V to CALP 
														CAL_FH_TO_CALP_CONNECT		|		// Connect CALP to CAL_FH
														CAL_FH_TO_HC_CAL_FH_CONNECT	|		// Connect CAL FH to HC_CAL_FH
														SENSEP_BUS_TO_HC_CAL_HS_CONNECT |	// Connect HC_CAL_HS to SENSEP
														SENSEN_BUS_TO_HC_CAL_LS_CONNECT);	// Connect Sense to HC_CAL_LS to Ground
#	endif

	VI.SetMeasureSamples(pins, SAMPLE_COUNT);
	VI.SetMeasureVRange(pins, 8.0);
	VI.SetMeasureDelay(pins, MEASURE_DELAY);

	hwc.usDelay().wait(reg.getTag(1000).get());

	VI.MeasureVAverage(pins, reading, 3.0/*simVal*/);

#	if (OLD_METHOD_ENABLE)
	DPS1DcvUtil::setMeasureSourceMux(onePinPerSlot,DPS1DcvUtil::DPS1MeasureVoltage);
#	endif

	int		index = 0;
   	for (utl_IPinMLIter pinIter(onePinPerSlot.Begin()); !pinIter.End(); ++pinIter)
	{
		int			slot_id = pinIter->GetBoardSlot();
		int			chan_id = pinIter->GetBoardChannel();
		//bool		check;

		/*check =*/ GenericDlog::DLog(test_id + 100, slot_id, TR_NO_INT, 
										reading[SITE_1][index],
										3.08, 2.98, 3.18,
   			 							DCV::DLOG_SCALE_AUTO,
										DCV::DLOG_UNIT_VOLT, "" );
		index++;
	}

	VI.SetMeasureSamples(pins, 1);
	VI.SetMeasureDelay(pins, 4.0e-6);

	DPS1DcvUtil::setupCalSupportSwitches(onePinPerSlot, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

	return DCVAPI::DIAGSTATUS_PASS;
}

void DPS1_Ref3V0Test::TaskCleanup(const utl_IPinML& iPins)
{
   	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   	utl_IPinML	onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	PinML		pins = UTL_GetPinMLFromPgid(onePinPerSlot.GetPgid());

	VI.SetMeasureSamples(pins, 1);
	VI.SetMeasureDelay(pins, 4.0e-6);

	DPS1DcvUtil::setupCalSupportSwitches(iPins, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
}
