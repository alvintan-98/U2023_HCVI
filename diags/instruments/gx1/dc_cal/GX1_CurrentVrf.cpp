
/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_CurrentVrf.cpp
//
// Purpose: Do 50mA current verify of extreme spots.
//
// History:
//          03/10/2015   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_CurrentVrf.h"
#include "dev/PinGroupFilter.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf

#include <math.h>

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace PHX_GX1;                                        // for MAX_CHANNELS_PER_BOARD
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

static const	int 	SETTING_50MA_IRANGE 			= 4;
static const	double	VAL_50MA_LSB					= 1.563e-6;
static const	int		NUM_SAMPLES						= 30;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

static bool SetBias(const utl_IPinML &pins, int value)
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

		unsigned int reg_data = reg.read(PWRCTL);

		reg_data = (reg_data & 0xE7FF) | (value << PWRCTL_BIAS_OFFSET) | PWRCTL_DRVCTRL_WE;

		reg.write(PWRCTL, reg_data);
	}
	return true;
}


void
GX1_CurrentVrf::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}

void
GX1_CurrentVrf::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}


LTXC::DCVAPI::DiagStatus GX1_CurrentVrf::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	int			test_id			= 0;
   	PinML 		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

    GenericDlog::useRegistry(localRegistry);

	verbose = 0;

    GetParams();

	GenericDlog::DLogTestTitle("Full Current Vrf");

	bool sim_mode = TesterBusIf::isSimMode();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());
	DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HISPEED");
	// Set VTT mode
	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetLoadMode(allPinlist, DIGITAL_LD_MODE_VTT);

	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(allPinlist);

	//***********************************************************************************
	//* Verify starts
	//***********************************************************************************
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	// GX1DcvUtil::setMvMi(iPins, 1);		// MI
	// Disable VClamp
	GX1DcvUtil::enableVClamp(iPins, false);

	FloatS timeout(0.1);
	for (int chan = 0; chan < 8; chan+=2)
	{
		// Pick two adjancent channels per board for each loop
   		PinGroupFilter	filtGrpBySlot_0(iPins, 8, chan);
   		PinGroupFilter	filtGrpBySlot_1(iPins, 8, chan + 1);

   		utl_IPinML		pinInfoGrpBySlot_1(filtGrpBySlot_1.PinMLGroup());
   		utl_IPinML		pinInfoGrpBySlot_0(filtGrpBySlot_0.PinMLGroup());

		int				pin_count = pinInfoGrpBySlot_0.GetNumPins() + pinInfoGrpBySlot_1.GetNumPins();
   		if (pin_count == 0) continue;	// Do not have pin in the group

		PinML 			pins_0	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_0.GetPgid());
		PinML 			pins_1	= UTL_GetPinMLFromPgid(pinInfoGrpBySlot_1.GetPgid());
		PinML			pins_pair;

		//********************************************************************************************
		// Intend to form a pin list in the channel ascending order.
		//********************************************************************************************
		for (PinMLIter pinMlItr = allPins.Begin(); !pinMlItr.End(); ++pinMlItr)
		{
			PinML	pin = *pinMlItr;
			if ((pin.HasIntersection(pins_0)) || (pin.HasIntersection(pins_1)))
			{
				pins_pair += pin;
			}
		}
		// Convert it back to utl_IPinML data typeconnectCalBusSenseToCalResistor
   		const utl_IPinML pin_test = UTL_GetInternalPinML(pins_pair);


		//********************************************************************
		// FVMI for +50 mA starts
		//********************************************************************
		DIGITAL.SetVref(pins_pair, 0.0);
		VI.SetMeasureIRange(pins_pair, 50.0e-3);
		VI.SetBandwidthV(pins_pair, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
		VI.ForceV(pins_pair, 0.0);
		VI.SetMeasureSamples(pins_pair,NUM_SAMPLES);  
		VI.Connect(pins_pair, VI_TO_DUT, VI_MODE_LOCAL);
		DIGITAL.Connect(pins_pair, DIGITAL_DCL_TO_DUT);

		SetBias(pin_test, 3);

		bool wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		FloatM1D	voltage_diff_0(pin_count, 1.25);
		FloatM1D	voltage_diff_1(pin_count, 1.0);
		FloatM1D	curr_meas_0(pin_count, 0.0);
		FloatM1D	curr_meas_1(pin_count, 0.0);
		FloatM1D	voltage_calc(pin_count, 0.0);

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_0, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = curr_meas_0[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 1, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI +50 mA meas_0");
			    n++;
			}
		}

		VI.ForceV(pins_pair, 1.25);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_1, 1.25);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = curr_meas_1[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 2, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI +50 mA meas_1");
			    n++;
			}
		}

		voltage_calc = (voltage_diff_0 / (curr_meas_1 - curr_meas_0)) * 0.05;
		for (int index = 0; index < pin_count; index++)
		{
			if (voltage_calc[index] > 3.0)
			{
				voltage_calc.SetValue(index, 3.0);
				continue;
			}
			if (voltage_calc[index] < 1.0)
			{
				voltage_calc.SetValue(index, 1.0);
			}
		}

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = voltage_calc[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 3, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FVMI +50 mA ppmu voltage");
			    n++;
			}
		}

		VI.ForceV(pins_pair, voltage_calc);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_0, 0.05);

		FloatS1D	curr_data(pin_count, 0.0);

		curr_data = curr_meas_0[SITE_1];

		int		n = 0;
 		for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
		{
			bool	data_check;
			int		slot_id = pinIter->GetBoardSlot();
			int		chan_id = pinIter->GetBoardChannel();

			data_check = GenericDlog::DLog(test_id + 10, slot_id, chan_id,
										curr_data[n], 0.05, 0.05 - 0.005, 0.05 + 0.005,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI +50 mA");
			status &= data_check;
			n++;
		}

		//********************************************************************
		// FVMI for -40 mA starts
		//********************************************************************
		DIGITAL.SetVref(pins_pair, 3.0);
		VI.ForceV(pins_pair, 3.0);
		SetBias(pin_test, 3);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_0, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = curr_meas_0[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 4, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI -40 mA meas_0");
			    n++;
			}
		}

		VI.ForceV(pins_pair, 2.0);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_1, 1.0);
		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = curr_meas_1[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 5, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI -40 mA meas_1");
			    n++;
			}
		}

		FloatM1D	volt_src(pin_count, 3.0);

		voltage_calc = volt_src - (voltage_diff_1 / (curr_meas_0 - curr_meas_1)) * 0.04;

		for (int index = 0; index < pin_count; index++)
		{
			if (voltage_calc[index] > 2.0)
			{
				voltage_calc.SetValue(index, 2.0);
				continue;
			}
			if (voltage_calc[index] < 0.0)
			{
				voltage_calc.SetValue(index, 0.0);
			}
		}

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = voltage_calc[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 6, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FVMI -40 mA ppmu voltage");
			    n++;
			}
		}

		VI.ForceV(pins_pair, voltage_calc);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_I,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, curr_meas_0, 0.04);

		curr_data = curr_meas_0[SITE_1];

		n = 0;
 		for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
		{
			bool	data_check;
			int		slot_id = pinIter->GetBoardSlot();
			int		chan_id = pinIter->GetBoardChannel();

			data_check = GenericDlog::DLog(test_id + 20, slot_id, chan_id,
										curr_data[n], -0.04, -0.04 - 0.01, -0.04  + 0.002,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "FVMI -40 mA");
			status &= data_check;
			n++;
		}

		//********************************************************************
		// FIMV for +50 mA starts
		//********************************************************************
		FloatM1D	volt_3p0(pin_count, 3.0);
		FloatM1D	volt_0p5(pin_count, 0.5);
		FloatM1D	volt_meas_0(pin_count, 0.0);
		FloatM1D	volt_meas_1(pin_count, 0.0);
		FloatM1D	drive_calc(pin_count, 0.0);
		FloatS1D	volt_data(pin_count, 0.0);

		DIGITAL.SetVref(pins_pair, 0.0);
		VI.ForceI(pins_pair, 0.0, 50.0e-3);

		SetBias(pin_test, 3);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_0, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = volt_meas_0[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 7, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV +50 mA meas_0");
			    n++;
			}
		}

		VI.ForceI(pins_pair, 25.0e-3, 50.0e-3);

		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_1, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = volt_meas_1[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 8, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV +50 mA meas_1");
			    n++;
			}
		}

		drive_calc = volt_3p0 - ((volt_meas_1 - volt_meas_0) / 0.025) * 0.05 - volt_meas_0;

		for (int index = 0; index < pin_count; index++)
		{
			if (drive_calc[index] > 2.0)
			{
				drive_calc.SetValue(index, 2.0);
				continue;
			}
			if (drive_calc[index] < 0.0)
			{
				drive_calc.SetValue(index, 0.0);
			}
		}

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = drive_calc[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 9, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV +50 mA VTT voltage");
			    n++;
			}
		}


		DIGITAL.SetVref(pins_pair, drive_calc);
		VI.ForceI(pins_pair, 50.0e-3, 50.0e-3);
		SetBias(pin_test, 3);

		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_0, 3.0);

		volt_data = volt_meas_0[SITE_1];

		n = 0;
 		for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
		{
			bool	data_check;
			int		slot_id = pinIter->GetBoardSlot();
			int		chan_id = pinIter->GetBoardChannel();

			data_check = GenericDlog::DLog(test_id + 30, slot_id, chan_id,
										volt_data[n], 3.0, 3.0 * (1 - 0.05), 3.0 * (1 + 0.05),
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV +50 mA");
			status &= data_check;
			n++;
		}

		//********************************************************************
		// FIMV for -40 mA starts
		//********************************************************************
		DIGITAL.SetVref(pins_pair, 2.5);
		VI.ForceI(pins_pair, 0.0, 50.0e-3);

		SetBias(pin_test, 3);
		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_0, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = volt_meas_0[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 11, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV -40 mA meas_0");
			    n++;
			}
		}

		VI.ForceI(pins_pair, -20.0e-3, 50.0e-3);

		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_1, 0.0);

		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = volt_meas_1[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 12, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV -40 mA meas_1");
			    n++;
			}
		}

		drive_calc = volt_0p5 + ((volt_meas_0 - volt_meas_1) / 0.020) * 0.04 - (volt_meas_0 - 2.5);

		for (int index = 0; index < pin_count; index++)
		{
			if (drive_calc[index] > 3.0)
			{
				drive_calc.SetValue(index, 3.0);
				continue;
			}
			if (drive_calc[index] < 1.0)
			{
				drive_calc.SetValue(index, 1.0);
			}
		}
		if (verbose)
		{
			FloatS1D	data(pin_count, 0.0);

			data = drive_calc[SITE_1];

			int		n = 0;
 			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();

				GenericDlog::DLog(test_id + 13, slot_id, chan_id,
										data[n], 0.0, -5.0, 5.0,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV -40 mA drive voltage");
			    n++;
			}
		}

		DIGITAL.SetVref(pins_pair, drive_calc);
		VI.ForceI(pins_pair, -40.0e-3, 50.0e-3);
		SetBias(pin_test, 3);

		wait_status = dcv_util->checkLevAdcBusy(pin_test);
		if (wait_status == false)
		{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		VI.StartMeasure(pins_pair,VI_MEASURE_V,VI_MEASURE_AVERAGE);
		VI.ReadMeasureAverage(pins_pair, volt_meas_0, 0.5);

		volt_data = volt_meas_0[SITE_1];

		n = 0;
 		for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
		{
			bool	data_check;
			int		slot_id = pinIter->GetBoardSlot();
			int		chan_id = pinIter->GetBoardChannel();

			data_check = GenericDlog::DLog(test_id + 40, slot_id, chan_id,
										volt_data[n], 0.5, 0.5 - 0.30, 0.5 + 0.30,
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "FIMV -40 mA");
			status &= data_check;
			n++;
		}

		DIGITAL.SetVref(pins_pair, 0.0);
		SetBias(pin_test, 1);
		VI.ForceI(pins_pair, 0.0, 50.0e-3);
		DIGITAL.Disconnect(pins_pair, DIGITAL_DCL_TO_DUT);
		VI.Disconnect(pins_pair);
	}
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	VI.Disconnect(allPinlist);

    return DCVAPI::DIAGSTATUS_PASS;
}
