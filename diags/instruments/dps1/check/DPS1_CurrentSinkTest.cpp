/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CurrentSinkTest.cpp
//
// Purpose: Check current sink circuits
//
// History:
//  12/17/2015 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DcvDlogControl.h"
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"

static const int	SAMPLE_COUNT		= 2048;
static const int	STABLE_DELAY		= 1000000;		// 100 mS.
static const double	MEASURE_DELAY		= 10.0e-6;
static const double	HIGH_VOLTAGE		= 6.0;
static const double	LOW_VOLTAGE		= 0.0;
static const double	VRANGE			= 6.0;

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

LTXC::DCVAPI::DiagStatus DPS1_CurrentSinkTest::Execute(const utl_IPinML& iPins)
{
	int	verbose = 1;
	int	test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Current Sink Chk");

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Do not save datalog to STDF file
	DcvDlogControl::SetStdfEnable(false);

 	PinGroupFilter	filtGrpBySlot(iPins, 1);	// Select all available channels on the slot
   	utl_IPinML 	pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());
	SlotIPinMLMap	pinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = pinPerSlotMap.begin(); slotItr != pinPerSlotMap.end(); ++slotItr)
	{
		int		slot_id			= ((*slotItr).first);   
		utl_IPinML	slot_iPins		= ((*slotItr).second);   
		PinML		allPins			= UTL_GetPinMLFromPgid(slot_iPins.GetPgid());

		FloatM2D	readings_on(allPins.GetNumPins(), SAMPLE_COUNT, 0.0);
		FloatM2D	readings_off(allPins.GetNumPins(), SAMPLE_COUNT, 0.0);
		FloatM2D	sim_on(allPins.GetNumPins(), SAMPLE_COUNT, 0.0);
		FloatM2D	sim_off(allPins.GetNumPins(), SAMPLE_COUNT, 0.0);

		for (int pin = 0; pin < allPins.GetNumPins(); ++pin)
		{
			for (int samp = 0; samp < SAMPLE_COUNT; ++samp)
			{
				sim_on[SITE_1][pin][samp]  = HIGH_VOLTAGE - 0.047 * samp;
				sim_off[SITE_1][pin][samp] = HIGH_VOLTAGE - 0.006 * samp;
			}
		}

		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
		VI.SetMeasureDelay(allPins, MEASURE_DELAY);
		VI.SetMeasureIRange(allPins, 200.0e-3);
		VI.SetMeasureVRange(allPins, 8.0);

		// Turn on 500 mA sink on U1031 port 18 on page 22 C3
		DPS1DcvUtil::enableCurrentSinking(slot_iPins, true);

		VI.ClearMeasurements(allPins);
		VI.ForceV(allPins, 0.0, VRANGE);
		VI.Gate(allPins, VI_GATE_ON);
		hwc.usDelay().wait(reg.getTag(10000).get());

		// Force high voltage (6.0 V)
		VI.ForceV(allPins, HIGH_VOLTAGE, VRANGE);

		// Wait for 100 mS to make sure the 6.0 V is stable enough
		hwc.usDelay().wait(reg.getTag(STABLE_DELAY).get());

		VI.StartMeasure(allPins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

		// Force low volatge (0.0 V)
		VI.ForceV(allPins, LOW_VOLTAGE, VRANGE);

		VI.ReadMeasureSamples(allPins, readings_on, sim_on);

		int	index = 0;
		for (utl_IPinMLIter pinIter(slot_iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			//bool	data_check		= true;
			int	chan_id			= pinIter->GetBoardChannel();
			double	first_sample		= 0.0;
			int	valid_first_sample	= 0;
			int	valid_last_sample	= 0;

			first_sample = readings_on[SITE_1][index][0];
			for (int samp = 1; samp < SAMPLE_COUNT; ++samp)
			{
				if (readings_on[SITE_1][index][samp] <= first_sample * 0.98)
				{
					valid_first_sample = samp;
					break;
				}
			}

			if (valid_first_sample + 80 >= SAMPLE_COUNT - 1)
			{
				valid_last_sample = SAMPLE_COUNT - 1;
			}
			else
			{
				valid_last_sample = valid_first_sample + 80;
			}

			if (verbose)
			{
				std::cout << "Isink On valid first sample # = " << valid_first_sample << std::endl;
				std::cout << "Isink On valid last  sample # = " << valid_last_sample << std::endl;
				for (int samp = 0; samp < SAMPLE_COUNT; ++samp)
				{
					/*data_check =*/ GenericDlog::DLog(test_id + 1000 + samp + 1,
									slot_id, chan_id + 1,
									readings_on[SITE_1][index][samp],
									6.0, 0.0, 6.0,
   	 								DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "sample of 500 mA sink path on");
				}
			}

			/*data_check =*/ GenericDlog::DLog(test_id + 100, slot_id, chan_id + 1,
					readings_on[SITE_1][index][valid_first_sample] - readings_on[SITE_1][index][valid_last_sample],
					4.5, 3.1, 5.9,
    					DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "500 mA sink path on");
			index++;
		}

		// Turn off 500 mA sink on U1031 port 18 on page 22 C3
		DPS1DcvUtil::enableCurrentSinking(slot_iPins, false);

		VI.ClearMeasurements(allPins);
		// Force high voltage (6.0 V)
		VI.ForceV(allPins, HIGH_VOLTAGE, VRANGE);
		// Wait for 100 mS to make sure the 6.0 V is stable enough
		hwc.usDelay().wait(reg.getTag(STABLE_DELAY).get());

		VI.StartMeasure(allPins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

		// Force low volatge (0.0 V)
		VI.ForceV(allPins, LOW_VOLTAGE, VRANGE);

		VI.ReadMeasureSamples(allPins, readings_off, sim_off);

		index = 0;
		for (utl_IPinMLIter pinIter(slot_iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			//bool	data_check 		= true;
			int	chan_id 		= pinIter->GetBoardChannel();
			double	first_sample		= 0.0;
			int	valid_first_sample	= 0;
			int	valid_last_sample	= 0;

			first_sample = readings_off[SITE_1][index][0];
			for (int samp = 1; samp < SAMPLE_COUNT; ++samp)
			{
				if (readings_off[SITE_1][index][samp] <= first_sample * 0.98)
				{
					valid_first_sample = samp;
					break;
				}
			}

			if (valid_first_sample + 80 >= SAMPLE_COUNT - 1)
			{
				valid_last_sample = SAMPLE_COUNT - 1;
			}
			else
			{
				valid_last_sample = valid_first_sample + 80;
			}

			if (verbose)
			{
				std::cout << "Isink off valid first sample # = " << valid_first_sample << std::endl;
				std::cout << "Isink off valid last  sample # = " << valid_last_sample << std::endl;
				for (int samp = 0; samp < SAMPLE_COUNT; ++samp)
				{
					/*data_check =*/ GenericDlog::DLog(test_id + 5000 + samp + 1,
									slot_id, chan_id + 1,
									readings_off[SITE_1][index][samp],
									0.0, 0.0, 6.0,
    									DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "sample of 500 mA sink path off");
				}
			}

			/*data_check =*/ GenericDlog::DLog(test_id + 500, slot_id, chan_id + 1,
							readings_off[SITE_1][index][valid_first_sample] - readings_off[SITE_1][index][valid_last_sample],
							1.25, 0.6, 1.9,
    							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "500 mA sink path off");
			index++;
		}

		DPS1DcvUtil::enableCurrentSinking(slot_iPins, true);
		VI.Gate(allPins, VI_GATE_OFF_LOZ);
		VI.SetMeasureIRange(allPins, 2.0);
		VI.SetMeasureDelay(allPins, 4.0e-6);
		VI.SetMeasureSamples(allPins, 1);
		VI.ClearMeasurements(allPins);
	}

	DcvDlogControl::SetStdfEnable(true);

	return  DCVAPI::DIAGSTATUS_PASS;

}; // end DPS1_CurrentSinkTest::Execute()

void DPS1_CurrentSinkTest::TaskCleanup(const utl_IPinML& iPins)
{
   	PinML	allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DcvDlogControl::SetStdfEnable(true);

	DPS1DcvUtil::enableCurrentSinking(iPins, true);
	VI.Gate(allPins, VI_GATE_OFF_LOZ);
	VI.SetMeasureIRange(allPins, 2.0);
	VI.SetMeasureDelay(allPins, 4.0e-6);
	VI.SetMeasureSamples(allPins, 1);
	VI.ClearMeasurements(allPins);
}
