
/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_PpmuRiseTimeChk.cpp
//
// Purpose: Check PPMU rise time
//
// History:
//          01/13/2016   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "../dc_cal/GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace PHX_GX1;                                        // for MAX_CHANNELS_PER_BOARD
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

static const int	SAMPLE_COUNT	= 1; 
static const double CURRENT_FORCE	= 2.07e-3; 
static const double SENSE_RES		= 680.0;
static const int	SENSE_RES_INDEX = 9;


//*****************************************************************************
//  Select RLoad
//*****************************************************************************
static bool setupRLoad(const utl_IPinML &pins, unsigned int val)
{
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

		reg.write(RLOAD_VAL, val);
	}

	return true;
}

LTXC::DCVAPI::DiagStatus GX1_PpmuRiseTimeChk::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	int			test_id			= 0;
	double		expect_value	= 1.4;
	double		upper_limit		= 1.75;
	double		lower_limit		= 0.75;

    GenericDlog::useRegistry(localRegistry);

	GenericDlog::DLogTestTitle("PPMU Rise Time Vrf");

	bool sim_mode = TesterBusIf::isSimMode();

	PinML	allPin = UTL_GetPinMLFromPgid(iPins.GetPgid());

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	DiagSupportLib::GetTaskLimits("CHECK_LIMITS",
		/* outputs  */ expect_value, lower_limit, upper_limit,
		/* defaults */ expect_value, lower_limit, upper_limit);

	// Set rload to 680 Ohms
	setupRLoad(iPins, SENSE_RES_INDEX);

	DIGITAL.SetInstrumentMode(allPin, "GX1:PWRMODE:HISPEED");

	DIGITAL.SetVih (allPin, 0.0);
	DIGITAL.SetVil (allPin, 0.0);
	DIGITAL.SetVref(allPin, 0.0);

   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
   		utl_IPinML test_pinML(UTL_GetInternalPinML(UTL_GetPinMLFromPgid((*pinIter).GetPgid())));

   		PinML test_pin = UTL_GetPinMLFromPgid(test_pinML.GetPgid());

		int			pin_count	= test_pinML.GetNumPins();

		DIGITAL.SetDriveMode(test_pin, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(test_pin, DIGITAL_LD_MODE_RLOAD);
		DIGITAL.Connect(test_pin, DIGITAL_DCL_TO_DUT);
		hwc.usDelay().wait(reg.getTag(100).get());

		FloatS timeout(0.1);
		VI.SetTimeout(timeout);
		VI.SetMeasureSamples(test_pin, SAMPLE_COUNT);
		VI.SetMeasureMethod(MEASURE_PARALLEL);

		VI.SetBandwidthV(test_pin, VI_COMP_MIN_OVERSHOOT, 100.0e-12);

		// Force 3 mA
		VI.ForceI(test_pin, CURRENT_FORCE, 50.0e-3);
		VI.Connect(test_pin, VI_TO_DUT, VI_MODE_LOCAL);

		FloatM1D	meas(pin_count, 0.0);

		VI.StartMeasure(test_pin, VI_MEASURE_V, VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(test_pin, meas, CURRENT_FORCE * SENSE_RES);

		int		index = 0;
   		for (utl_IPinMLIter pinIter(test_pinML.Begin()); !pinIter.End(); ++pinIter)
		{
			int		slot_id = pinIter->GetBoardSlot();
			int		chan_id = pinIter->GetBoardChannel();

			// The total delay of the measurement is 300 uS, it contains
			// (1) Expect 200 uS from Driver
			// (2) Expect 100 uS from measure stime
			GenericDlog::DLog(test_id + 10, slot_id, chan_id, 
									meas[SITE_1][index], expect_value, lower_limit, upper_limit,
   		 							DCV::DLOG_SCALE_AUTO,
									DCV::DLOG_UNIT_VOLT, "Voltage after 300 uS");
			index++;
		}
		DIGITAL.SetLoadMode(test_pin, DIGITAL_LD_MODE_OFF);
		DIGITAL.Disconnect(test_pin, DIGITAL_DCL_TO_DUT);
		VI.ForceI(test_pin, 0.0, 50.0e-3);
		VI.Disconnect(test_pin);
	}

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
