
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_FVTool.cpp
//
// Purpose: Check PPMU force voltage oscillation.
//
// History:
//          04/21/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/UTLPropertyManager.h"
#include "GX1_FVTool.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil

#include <math.h>

#define DEBUG_ENABLE				0
#define DRIVER_VALIDATION_DISABLE	1

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace Core;

static const	int		SAMPLE_COUNT		= 30;
static			int		verbose				= 0;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

static bool ToggleCompc(utl_IPinML pins)
{
	const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		reg.write(STG::TG_PMU_IRNG,	STG::TG_PMU_IRNG_COMP_WE | (0x0 << STG::TG_PMU_IRNG_COMPC_OFFSET));
	};  // for rItr
	hwc.usDelay().wait(reg.getTag(1000).get());
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		reg.write(STG::TG_PMU_IRNG,	STG::TG_PMU_IRNG_COMP_WE | (0x18 << STG::TG_PMU_IRNG_COMPC_OFFSET));
	};  // for rItr
	hwc.usDelay().wait(reg.getTag(1000).get());

	return true;
}

void
GX1_FVTool::InitParams(const utl_IPinML& /*iPins*/)
{
}

void
GX1_FVTool::GetParams()
{
}


//********************************************************************************************************
//* 1. Using VI driver to force voltage from each channel.
//* 2. Connect ADC to measure its voltage.
//********************************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_FVTool::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	bool		apply_cal		= false;
	int			test_id = 0;
    char		message[128];
	int			point_count		= 1;
	double 		test_points[1]  = {2.5};

	double	start_point;
	double	delta_point;
	int		end_points;

	double expect_value = 0.00;
	double fv_offset_lo;
	double fv_offset_hi;
	double fv_percent_lo;
	double fv_percent_hi;

   	GX1PpmuFVCalfactors data;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());
   
	GetParams();

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

	GenericDlog::useRegistry(localRegistry);

	GenericDlog::DLogTestTitle("FV Oscillation Vrf");
	sprintf(message, "FV Oscillation Chk");

	DiagSupportLib::GetTaskLimits("FV_OFFSET",
		/* outputs  */ expect_value, fv_offset_lo, fv_offset_hi,
		/* defaults */ expect_value, fv_offset_lo, fv_offset_hi);
	DiagSupportLib::GetTaskLimits("FV_PERCENT",
		/* outputs  */ expect_value, fv_percent_lo, fv_percent_hi,
		/* defaults */ expect_value, fv_percent_lo, fv_percent_hi);

   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	bool	sim_mode	= TesterBusIf::isSimMode();
	int 	pin_count	= iPins.GetNumPins();

	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	GX1DcvUtil::setPpmuComp(iPins, true, true);

	VI.SetMeasureIRange(allPinlist, 50.0e-3);
	VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	VI.ForceV(allPinlist, 0.1);
	VI.Gate(allPinlist, VI_GATE_ON);
	VI.Connect(allPinlist, VI_TO_DUT, VI_MODE_LOCAL);

	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);
	// Switch C and D should be opened.
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	GX1DcvUtil::connectSpearToCalBusSense(iPins, false);

	hwc.usDelay().wait(reg.getTag(1000).get());

	FloatM1D pmu_meas0(iPins.GetNumPins(), 0.0);
	FloatM1D pmu_meas1(iPins.GetNumPins(), 0.0);

	for (int points = 0; points < point_count; points++)
	{
		double			force_val;
		double			simValues;
		int				vec_index = 0;
		unsigned int	fv_data;
		char			message2[256];

		force_val = *(test_points + points);
		VI.ForceV(allPinlist, force_val);

		// Cofirm the ADC & level are not busy (2 mS)
		bool status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements are not trustable.", "");
		}

		hwc.usDelay().wait(reg.getTag(500).get());// Wait for 0.5ms

		ToggleCompc(iPins);

		FloatS timeout(0.1);
		VI.SetTimeout(timeout);
		VI.SetMeasureSamples(allPinlist, SAMPLE_COUNT);
		VI.SetMeasureVRange (allPinlist, 5.5);
		VI.SetMeasureMethod(MEASURE_SERIAL);

		VI.StartMeasure(allPinlist, VI_MEASURE_V, VI_MEASURE_AVERAGE);

		VI.ReadMeasureAverage(allPinlist, pmu_meas0, force_val);

		// Datalog the measurements
		int		index = 0;
    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			int			slot_id = pinIter->GetBoardSlot();
			int			chan_id = pinIter->GetBoardChannel();
			bool		check;

			double u_lim = force_val + 25.0e-3;
			double l_lim = force_val - 25.0E-3;

			sprintf(message2, "Measurement"),
			check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											pmu_meas0[SITE_1][index], force_val, 
											l_lim, u_lim,
   				 							DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT, message2);

			index++;
			status &= check;
		}
	}

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}

void GX1_FVTool::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
