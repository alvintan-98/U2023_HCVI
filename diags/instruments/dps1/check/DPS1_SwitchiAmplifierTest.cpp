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
// Module: DPS1_SwitchAmplifierTest.cpp
//
// Purpose: Check the Switch amplifier
//
// History:
//  10/31/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"             // DPS1 registers
#include "PinSupport.h"
#include "map"
#include "vector"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace PHX_DPS1::SEG1::HHOG;

static void SetIRngDebug(const utl_IPinML &ipins, bool enable)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource() );
		if (enable)
		{
			reg.write(MEAS_CONFIG, 0x0F);
		}
		else
		{
			reg.write(MEAS_CONFIG, 0x09);
		}
	};  // for sItr
}

LTXC::DCVAPI::DiagStatus DPS1_SwitchAmplifierTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	int		verbose	= 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();
	double 	expect_0(0.0), lo_limit_0(0.0), hi_limit_0(0.0);
	double 	expect_6(0.0), lo_limit_6(0.0), hi_limit_6(0.0);

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::Register  &reg(hwc.getRegister());

	DiagSupportLib::GetTaskLimits("MEAS0",  expect_0, lo_limit_0, hi_limit_0, 0.0, 0.0, 0.0);
	DiagSupportLib::GetTaskLimits("MEAS6",  expect_6, lo_limit_6, hi_limit_6, 0.0, 0.0, 0.0);

  	PinML 		allPins	= UTL_GetPinMLFromPgid(iPins.GetPgid());
	int			numPins	= allPins.GetNumPins();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Switch Amplifier Chk");

	VI.SetMeasureIRange(allPins, 2.0);
	VI.SetMeasureVRange(allPins, 8.0);
	VI.SetMeasureSamples(allPins, 100);

	VI.ForceV(allPins, 0.0, 6.0);
	VI.Gate(allPins, VI_GATE_ON);
	hwc.usDelay().wait(reg.getTag(500).get());

	SetIRngDebug(iPins, true);

	FloatM1D	reading0V(numPins, 0.0);
	FloatM1D	reading6V(numPins, 0.0);

	VI.MeasureIAverage(allPins, reading0V, 0.2306);

	int index = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 	chan	= rItr.getInstrRelativeId();
		int 	slot	= rItr.getSlotId();

		// We are using Measure I API with 2.0 A range to measure voltage, the final reading has 
		// to multiply 2.0 to get the correct value.
		GenericDlog::DLog(100, slot, chan+1,
							reading0V[SITE_1][index] / 19.769 * 60.0 * 2,
							expect_0, lo_limit_0, hi_limit_0,
							DCV::DLOG_SCALE_NONE,
							DCV::DLOG_UNIT_VOLT,
							"Force 0.0 V");
		index++;
	}


	VI.ForceV(allPins, 6.0, 6.0);

	SetIRngDebug(iPins, true);

	VI.MeasureIAverage(allPins, reading6V, 2.207);

	index = 0;
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		int 	chan	= rItr.getInstrRelativeId();
		int 	slot	= rItr.getSlotId();

		// We are using Measure I API with 2.0 A range to measure voltage, the final reading has 
		// to multiply 2.0 to get the correct value.
		GenericDlog::DLog(200, slot, chan+1,
							reading6V[SITE_1][index] / 19.769 * 60.0 * 2,
							expect_6, lo_limit_6, hi_limit_6,
							DCV::DLOG_SCALE_NONE,
							DCV::DLOG_UNIT_VOLT,
							"Force 6.0 V");
		index++;
	}

	VI.ForceV(allPins, 0.0, 6.0);
	VI.Gate(allPins, VI_GATE_OFF_LOZ);
	SetIRngDebug(iPins, false);

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_SwitchAplifierTest::Execute()


void DPS1_SwitchAmplifierTest::TaskCleanup(const utl_IPinML& iPins)
{
  	PinML 		allPins	= UTL_GetPinMLFromPgid(iPins.GetPgid());
	VI.SetMeasureSamples(allPins, 1);
	VI.ForceV(allPins, 0.0, 6.0);
	VI.Gate(allPins, VI_GATE_OFF_LOZ);
	SetIRngDebug(iPins, false);
}
