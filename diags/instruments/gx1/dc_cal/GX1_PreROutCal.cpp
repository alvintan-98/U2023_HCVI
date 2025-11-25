
/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_PreROutCal.cpp
//
// Purpose: Pre-ROUT calibration.
//
// History:
//          11/26/2014   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_PreROutCal.h"
#include "PinSupport.h"
#include "map"
#include "vector"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "string"
#include "DcvApiDiagSupport.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace	LTXC::PHX_GX1::SEG1;
using namespace	LTXC::PHX_GX1::SEG1::PE;
using namespace	LTXC::PHX_GX1::SEG1::STG;
using namespace PHX_GX1;
using namespace UTL;

static const	int		FORCE_POINT_COUNT 	= 2;
// static const	int		VRF_TEST_POINTS 	= 5;
static const	int		CHK_TEST_POINTS 	= 3;
static const	int		SAMPLE_COUNT		= 32;
static const	int		FIRST_THCTL_SLOT	= 30;
static const	int		SECOND_THCTL_SLOT	= 62;

static const	double	PERFECT_IMPEDANCE	= 49.9;
static const	double	vtt_sink			= 0.0;
static const	double	vtt_source			= 2.0;
static const	double	pmu_source_0		= 1.990;
static const	double	pmu_source_1		= 1.000;
static const	double	pmu_sink_0			= 0.010;
static const	double	pmu_sink_1			= 1.000;
static			int 	verbose				= 0;


//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_PreROutCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",			verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",	superSpeed);
}

void
GX1_PreROutCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",			verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Super_Speed_Mode",	superSpeed);
}

/*
** Execute is intended for testing Ref Clock
*/
LTXC::DCVAPI::DiagStatus 
GX1_PreROutCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
	int			test_id		= 0;
    bool		status		= true;
	//bool		sim_mode;
	char		name[32];

	double		pmu_0;
	double		pmu_1;
	double		vtt_set;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	GenericDlog::useRegistry(localRegistry);

	GetParams();

	GX1LevelSsPREROUTCalfactors ss_data;
   	GX1LevelPREROUTCalfactors	data;

	//std::vector for slot, channel, test pass/fail results, and actual measurements
	if (superSpeed)
	{
		sprintf(name, "PreROUT Cal (SS)");
		GenericDlog::DLogTestTitle(name);
   		ss_data.GX1InitCal(iPins); //initialize and load calfactors
		// GX1DcvUtil::updateCal(iPins, 0, GX1DcvUtil::PREROUT_CALS);
   		ss_data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
	}
	else
	{
		sprintf(name, "PreROUT Cal");
		GenericDlog::DLogTestTitle(name);
   		data.GX1InitCal(iPins); //initialize and load calfactors
   		data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
	}

	//sim_mode = TesterBusIf::isSimMode();

	int			pin_count = iPins.GetNumPins();

	PinML		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	IntS1D		hs_srcsnk(pin_count, 0);
	IntS1D		hv_srcsnk(pin_count, 0);
	char		buff[128];

	GX1DcvUtil::powerOnDac(iPins, true, 0x7F);

	GX1DcvUtil::connectResistorToCalBus(iPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);

	hwc.usDelay().wait(reg.getTag(1000).get());

	// Connect PPMU to drive cal bus sense high
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, MI_OUTPUT, PpmuToAdc, PMU_2P25_REF);

	// Connect sense line to ADC (Switch C)
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, true);

	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_HIGH);

	for (int mode = 0; mode < 2; mode++)	// 0 : High speed; 1 : High voltage
	{
		if (mode == 1)
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HIVOLTAGE");
			sprintf(buff, "HV:");
			gx1SuppRef.useCalMode(iPins, 0);  // Temp function
			GX1DcvUtil::powerOnDriver(iPins, true, 0);
			vtt_set = vtt_source * 2;
		}
		else
		{
			DIGITAL.SetInstrumentMode(allPins, "GX1:PWRMODE:HISPEED");
			if (superSpeed)
			{
				sprintf(buff, "SS:");
				gx1SuppRef.useCalMode(iPins, 3);  // Temp function
				GX1DcvUtil::powerOnDriver(iPins, true, 2);	// Super Speed
			}
			else
			{
				sprintf(buff, "HS:");
				gx1SuppRef.useCalMode(iPins, 1);  // Temp function
				GX1DcvUtil::powerOnDriver(iPins, true, 1);
			}
			vtt_set = vtt_source;
		}

		FloatS timeout(0.1);
		VI.SetTimeout(timeout);

		// Set DRV_ROUT.RO_SRC and DRV_ROUT.RO_SNK to mid-point 0
		GX1DcvUtil::setupRout(iPins, 0, 0);

		DIGITAL.SetVref(allPins, 0.0);

		GX1DcvUtil::setMvMi(iPins, 1);		// Measure current mode
		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);
		// CWLEE_0123 DcvUtils::RegWrite(iPins, TG_PMU_IRNG, 0x8FD0, verbose, 100);		// Set PPMU_IRNG to 0xF90 CWLEE
		// CWLEE_0123 GX1DcvUtil::connectPmuToDut(iPins, true);

		VI.ForceV(allPins, vtt_set);

		VI.SetMeasureIRange(allPins, 50.0e-3);

		// Doing source pre-cal
		DIGITAL.SetVref(allPins, vtt_set);

		// Connect VTT to DUT OUTPUT

		DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_VTT);
		DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

	   	VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
		VI.Gate(allPins, VI_GATE_ON);

		// CWLEE_0123GX1DcvUtil::connectDriverToDut(iPins, 2);
		// Connect PPMU to DUT
		// CWLEE_0123 GX1DcvUtil::connectPmuToDut(iPins, true);
		hwc.usDelay().wait(reg.getTag(1000).get());

		FloatS1D res_src_data_0(pin_count, 0.0);
		FloatS1D res_src_data_1(pin_count, 0.0);
		FloatS1D res_src_data_2(pin_count, 0.0);
		FloatS1D res_src_data_3(pin_count, 0.0);

		if (mode == 0)
		{
			pmu_0 = pmu_source_0;
			pmu_1 = pmu_source_1;
		}
		else
		{
			pmu_0 = pmu_source_0 * 2;
			pmu_1 = pmu_source_1 * 2;
		}

		for (unsigned int count = 0; count < 4; count++)
		{
			FloatM1D result_0(pin_count, 0.0);
			FloatM1D result_1(pin_count, 0.0);

			FloatM1D volt_0(pin_count, pmu_0);
			FloatM1D volt_1(pin_count, pmu_1);
			FloatM1D expect(pin_count, 0.0);

			// Set RO_SRCSINK under ANA_MISC
			GX1DcvUtil::setROutPortion(iPins, count);
			VI.ForceV(allPins, pmu_0);
			hwc.usDelay().wait(reg.getTag(500).get());

			VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
			hwc.usDelay().wait(reg.getTag(1000).get());
			VI.ReadMeasureAverage(allPins, result_0, expect);

			if (verbose)
			{
				int			d_index = 0;
				FloatS1D	reading = result_0[SITE_1];
				char		message[132];
				sprintf(message, "Source FV=%f ", pmu_0);
	 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
						
					GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 0,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
					d_index++;
				}
			}

			VI.ForceV(allPins, pmu_1);
			hwc.usDelay().wait(reg.getTag(500).get());

			VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
			hwc.usDelay().wait(reg.getTag(1000).get());
			VI.ReadMeasureAverage(allPins, result_1, expect);

			if (verbose)
			{
				int			d_index = 0;
				FloatS1D	reading = result_1[SITE_1];
				char		message[132];
				sprintf(message, "Source FV=%f ", pmu_1);
	 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
						
					GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 4,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
					d_index++;
				}
			}

			expect = (volt_0 - volt_1) / (result_0 - result_1);

			int			nn = 0;
			FloatS1D	resistor = expect[SITE_1];
			char		message[132];

			sprintf(message, "Source Resistance(setting=%d)", count);
	 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();
						
				GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 8,
												buff, resistor[nn], PERFECT_IMPEDANCE - 25.0,
												PERFECT_IMPEDANCE + 50.0, U_Ohms, message, slot_id, chan_id);
				nn++;
			}

			switch (count)
			{
				case 0: res_src_data_0 = expect[SITE_1]; break;
				case 1: res_src_data_1 = expect[SITE_1]; break;
				case 2: res_src_data_2 = expect[SITE_1]; break;
				default:
				case 3: res_src_data_3 = expect[SITE_1]; break;
			}
		}

		// Doing sink pre-cal
		DIGITAL.SetVref(allPins, vtt_sink);

		FloatS1D res_snk_data_0(pin_count, 0.0);
		FloatS1D res_snk_data_1(pin_count, 0.0);
		FloatS1D res_snk_data_2(pin_count, 0.0);
		FloatS1D res_snk_data_3(pin_count, 0.0);

		if (mode == 0)
		{
			pmu_0 = pmu_sink_0;
			pmu_1 = pmu_sink_1;
		}
		else
		{
			pmu_0 = pmu_sink_0 * 2;
			pmu_1 = pmu_sink_1 * 2;
		}

		for (unsigned int count = 0; count < 4; count++)
		{
			FloatM1D result_0(pin_count, 0.0);
			FloatM1D result_1(pin_count, 0.0);
			FloatM1D volt_0(pin_count, pmu_0);
			FloatM1D volt_1(pin_count, pmu_1);
			FloatM1D expect(pin_count, 0.0);

			// Set RO_SRCSINK under ANA_MISC
			GX1DcvUtil::setROutPortion(iPins, count);
			VI.ForceV(allPins, pmu_0);
			hwc.usDelay().wait(reg.getTag(500).get());

			VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
			hwc.usDelay().wait(reg.getTag(1000).get());
			VI.ReadMeasureAverage(allPins, result_0, expect);
			if (verbose)
			{
				int			d_index = 0;
				FloatS1D	reading = result_0[SITE_1];
				char		message[132];
				sprintf(message, "Sink FV=%f ", pmu_0);
	 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
						
					GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 12,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
					d_index++;
				}
			}

			VI.ForceV(allPins, pmu_1);
			hwc.usDelay().wait(reg.getTag(500).get());

			VI.StartMeasure(allPins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
			hwc.usDelay().wait(reg.getTag(1000).get());
			VI.ReadMeasureAverage(allPins, result_1, expect);
			if (verbose)
			{
				int			d_index = 0;
				FloatS1D	reading = result_1[SITE_1];
				char		message[132];
				sprintf(message, "Sink FV=%f ", pmu_1);
	 	   		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
						
					GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 16,
												buff, reading[d_index], -10.0,
												10.0, U_A, message, slot_id, chan_id);
					d_index++;
				}
			}

			expect = (volt_0 - volt_1) / (result_0 - result_1);

			int nn = 0;
			FloatS1D resistor = expect[SITE_1];
			char		message[132];

			sprintf(message, "Sink Resistance(setting=%d)", count);

	 	   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int		slot_id = pinIter->GetBoardSlot();
				int		chan_id = pinIter->GetBoardChannel();
						
				GenericDlog::DLog(test_id + 100 + mode * 100 + count * 25 + 20,
												buff, resistor[nn], PERFECT_IMPEDANCE - 25.0,
												PERFECT_IMPEDANCE + 50.0, U_Ohms, message, slot_id, chan_id);
				nn++;
			}

			switch (count)
			{
				case 0: res_snk_data_0 = expect[SITE_1]; break;
				case 1: res_snk_data_1 = expect[SITE_1]; break;
				case 2: res_snk_data_2 = expect[SITE_1]; break;
				default:
				case 3: res_snk_data_3 = expect[SITE_1]; break;
			}
		}

		for (int index1 = 0; index1 < pin_count; index1++)
		{
			double	min = 9999999.9999;
			int		set = 0;

			for (int index2 = 0; index2 < 4; index2++)
			{
				double src_diff = 0.0;
				double snk_diff = 0.0;

				switch (index2)
				{
					case 0:
						src_diff = fabs(res_src_data_0[index1] - PERFECT_IMPEDANCE);
						snk_diff = fabs(res_snk_data_0[index1] - PERFECT_IMPEDANCE);
						break;
					case 1:
						src_diff = fabs(res_src_data_1[index1] - PERFECT_IMPEDANCE);
						snk_diff = fabs(res_snk_data_1[index1] - PERFECT_IMPEDANCE);
						break;
					case 2:
						src_diff = fabs(res_src_data_2[index1] - PERFECT_IMPEDANCE);
						snk_diff = fabs(res_snk_data_2[index1] - PERFECT_IMPEDANCE);
						break;
					case 3:
						src_diff = fabs(res_src_data_3[index1] - PERFECT_IMPEDANCE);
						snk_diff = fabs(res_snk_data_3[index1] - PERFECT_IMPEDANCE);
				}
				if (src_diff < min)
				{
					min = src_diff;
					set = index2;
				}
				if (snk_diff < min)
				{
					min = snk_diff;
					set = index2;
				}
			}
			if (mode == 0)
			{
				hs_srcsnk[index1] = set;
			}
			else
			{
				hv_srcsnk[index1] = set;
			}
		}

		// CWLEE_0123 GX1DcvUtil::powerOnDriver(iPins, false, 1);  // CWLEE
		// CWLEE_0123 GX1DcvUtil::connectDriverToDut(iPins, 9);
		DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT); 
	   	VI.Disconnect(allPins);
		hwc.usDelay().wait(reg.getTag(1000).get());
	}

	GX1DcvUtil::powerOnDac(iPins, true, 0x1F);
	gx1SuppRef.useCalMode(iPins, 0);  // Temp function

	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	GX1DcvUtil::setROutCal(iPins, hs_srcsnk, hv_srcsnk);

	int mm = 0;
   	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
	{
		unsigned int	reg_data = 0;
		int				slot_id = pinIter->GetBoardSlot();
		int				chan_id = pinIter->GetBoardChannel();
		
		if (!superSpeed)
		{
		    GenericDlog::DLog(test_id + 10, "HS RO_SRCSNK Adjust", hs_srcsnk[mm], 0, 3, U_INT, "",
												slot_id, chan_id);
			GenericDlog::DLog(test_id + 20, "HV RO_SRCSNK Adjust", hv_srcsnk[mm], 0, 3, U_INT, "",
												slot_id, chan_id);

			reg_data =	ROUT_CAL_HS_RO_SRCSINK_WE | (hs_srcsnk[mm] << ROUT_CAL_HS_RO_SRCSINK_OFFSET) |
						ROUT_CAL_HV_RO_SRCSINK_WE | (hv_srcsnk[mm] << ROUT_CAL_HV_RO_SRCSINK_OFFSET);

	   		data.pinInfoStatusData1D[mm].slot = slot_id;
	  		data.pinInfoStatusData1D[mm].chNum = chan_id;
	   		data.pinInfoStatusData1D[mm].expect1D.push_back(0);
			data.pinInfoStatusData1D[mm].fixData1D.push_back(reg_data);
			data.pinInfoStatusData1D[mm].isPass = true;
		}
		else
		{
		    GenericDlog::DLog(test_id + 10, "SS RO_SRCSNK Adjust", hs_srcsnk[mm], 0, 3, U_INT, "",
												slot_id, chan_id);

			reg_data =	ROUT_CAL_HS_RO_SRCSINK_WE | (hs_srcsnk[mm] << ROUT_CAL_HS_RO_SRCSINK_OFFSET) |
						ROUT_CAL_HV_RO_SRCSINK_WE | (hv_srcsnk[mm] << ROUT_CAL_HV_RO_SRCSINK_OFFSET);

	   		ss_data.pinInfoStatusData1D[mm].slot = slot_id;
	  		ss_data.pinInfoStatusData1D[mm].chNum = chan_id;
	   		ss_data.pinInfoStatusData1D[mm].expect1D.push_back(0);
			ss_data.pinInfoStatusData1D[mm].fixData1D.push_back(reg_data);
			ss_data.pinInfoStatusData1D[mm].isPass = true;
		}
		mm++;
	}

	int ret;
	
	if (superSpeed)
	{
		ret = ss_data.GX1CalcAndStoreCal(test_id + 1000);

		// Save to H/W
		// GX1DcvUtil::updateCal(iPins, 2, GX1DcvUtil::PREROUT_CALS);

		status &= (ret == 0)? true : false;

		// data.GX1SaveCalToFile();

		for (int n = 0; n < iPins.GetNumPins(); n++)
		{
 			ss_data.pinInfoStatusData1D[n].expect1D.clear();
			ss_data.pinInfoStatusData1D[n].meas1D.clear();
			ss_data.pinInfoStatusData1D[n].fixData1D.clear();
		}
		ss_data.pinInfoStatusData1D.clear();
	}
	else
	{
		ret = data.GX1CalcAndStoreCal(test_id + 1000);

		status &= (ret == 0)? true : false;

		// data.GX1SaveCalToFile();

		for (int n = 0; n < iPins.GetNumPins(); n++)
		{
 			data.pinInfoStatusData1D[n].expect1D.clear();
			data.pinInfoStatusData1D[n].meas1D.clear();
			data.pinInfoStatusData1D[n].fixData1D.clear();
		}
		data.pinInfoStatusData1D.clear();
	}

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
