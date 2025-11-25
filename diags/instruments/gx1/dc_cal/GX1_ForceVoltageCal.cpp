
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
// Module: GX1_ForceVoltageCal.cpp
//
// Purpose: Do PPMU force voltage calibration.
//
// History:
//          05/17/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/UTLPropertyManager.h"
#include "GX1_ForceVoltageCal.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "libdiags/DcvUtils/DcvUtils.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

#define ALPHA_CHIP_ENABLE			0
#define DEBUG_ENABLE				0
#define DRIVER_VALIDATION_DISABLE	1

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace Core;

static const	int		CAL_TEST_POINTS		= 64 * 2;	// 64 segments and 2 points per segment
static const	int		CAL_DAC_HI_POINT	= 0x03FF;	// High check point for each segment
static const	int		VRF_TEST_POINTS 	= 14;
static const	int		CHK_TEST_POINTS 	= 5;
static const	int		SAMPLE_COUNT		= 30;

static			int		verbose				= 0;

static const	double	FV_GAP				= 5.0e-3;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_ForceVoltageCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count", vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",        dac_ctrl_val);
}

void
GX1_ForceVoltageCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count", vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",        dac_ctrl_val);
}


//********************************************************************************************************
//* 1. Using VI driver to force voltage from each channel.
//* 2. Connect ADC to measure its voltage.
//********************************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_ForceVoltageCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    bool		status			= true;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	bool		apply_cal		= false;
	int			test_id = 0;
    char		message[128];
	double *	test_points;

//	double	vrf_test_points[VRF_TEST_POINTS] = 
//				{-1.0, -0.5, 0.0, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5 };

//	double	cal_test_points[CAL_TEST_POINTS] =
//				{ 
//				-1.40000,	-1.28450, -1.28439,	-1.16889, -1.16878,	-1.05328, -1.05317,	-0.93767,
//				-0.93756,	-0.82206, -0.82195,	-0.70646, -0.70634,	-0.59085, -0.59073,	-0.47524,
//				-0.47512,	-0.35963, -0.35951,	-0.24402, -0.24390,	-0.12841, -0.12829,	-0.01280,
//				-0.01268,	 0.10281,  0.10292,	 0.21842,  0.21853,	 0.33403,  0.33414,	 0.44964,
//				 0.44975,	 0.56525,  0.56536,	 0.68086,  0.68097,	 0.79647,  0.79658,	 0.91208,
//				 0.91219,	 1.02769,  1.02780,	 1.14330,  1.14341,	 1.25891,  1.25902,	 1.37452,
//				 1.37463,	 1.49013,  1.49024,	 1.60574,  1.60585,	 1.72135,  1.72146,	 1.83696,
//				 1.83707,	 1.95257,  1.95268,	 2.06818,  2.06829,	 2.18378,  2.18390,	 2.29939,	// <-- 0x8000
//				 2.29951,	 2.41500,  2.41512,	 2.53061,  2.53073,	 2.64622,  2.64634,	 2.76183,
//				 2.76195,	 2.87744,  2.87756,	 2.99305,  2.99316,	 3.10866,  3.10877,	 3.22427,
//				 3.22438,	 3.33988,  3.33999,	 3.45549,  3.45560,	 3.57110,  3.57121,	 3.68671,
//				 3.68682,	 3.80232,  3.80243,	 3.91793,  3.91804,	 4.03354,  4.03365,	 4.14915,
//				 4.14926,	 4.26476,  4.26487,	 4.38037,  4.38048,	 4.49598,  4.49609,	 4.61159,
//				 4.61170,	 4.72720,  4.72731,	 4.84281,  4.84292,	 4.95842,  4.95853,	 5.07402,
//				 5.07414,	 5.18963,  5.18975,	 5.30524,  5.30536,	 5.42085,  5.42097,	 5.53646,
//				 5.53658,	 5.65207,  5.65219,	 5.76768,  5.76780,	 5.88329,  5.88340,	 5.99890
//				};
// 

	double	chk_test_points[CHK_TEST_POINTS] = 
				{-1.0, 0.0, 2.0, 4.0, 5.5 };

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
   
	GetParams();

#	if (ALPHA_CHIP_ENABLE)
	vrf_max_point =  5.5;
	vrf_min_point = -0.5;
#	endif

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

	GenericDlog::useRegistry(localRegistry);
	if(taskName.compare("Force Voltage Cal") == 0)
	{
		GenericDlog::DLogTestTitle("Force Voltage Cal");
		sprintf(message, "Force Voltage Cal");
		is_cal      = true;
		end_points  = CAL_TEST_POINTS;

		fv_offset_lo  = -1.50;
		fv_offset_hi  =  6.00;
		fv_percent_lo =  0.0;
		fv_percent_hi =  0.0;
	}
	else if(taskName.compare("Force Voltage Vrf") == 0)
	{
		GenericDlog::DLogTestTitle("Force Voltage Vrf");
		sprintf(message, "Force Voltage Vrf");
		is_vrf      = true;
		end_points  = vrf_point_count;
		if (end_points < 3) end_points = 3; 
		// test_points = vrf_test_points;
		start_point = vrf_min_point;
		delta_point = (vrf_max_point - vrf_min_point) / (end_points - 1);

		fv_offset_lo  = -0.005;
		fv_offset_hi  =  0.005;
		fv_percent_lo = -0.002;
		fv_percent_hi =  0.002;
	}
	else if(taskName.compare("Force Voltage Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Force Voltage Chk");
		sprintf(message, "Force Voltage Chk");
		test_points = chk_test_points;
		end_points  = CHK_TEST_POINTS;

		fv_offset_lo  = -0.650;
		fv_offset_hi  =  0.650;
		fv_percent_lo =  0.0;
		fv_percent_hi =  0.0;
	}

	DiagSupportLib::GetTaskLimits("FV_OFFSET",
		/* outputs  */ expect_value, fv_offset_lo, fv_offset_hi,
		/* defaults */ expect_value, fv_offset_lo, fv_offset_hi);
	DiagSupportLib::GetTaskLimits("FV_PERCENT",
		/* outputs  */ expect_value, fv_percent_lo, fv_percent_hi,
		/* defaults */ expect_value, fv_percent_lo, fv_percent_hi);


  // for verify only, if rev D or higher then use a different limits.
  if (!gx1SuppRef.isLessThanRevD(iPins) && (is_vrf)){
    DiagSupportLib::GetTaskLimits("FV_OFFSET_REVD",
                                  /* outputs  */ expect_value, fv_offset_lo, fv_offset_hi,
                                  /* defaults */ expect_value, fv_offset_lo, fv_offset_hi);
    DiagSupportLib::GetTaskLimits("FV_PERCENT_REVD",
                                  /* outputs  */ expect_value, fv_percent_lo, fv_percent_hi,
                                  /* defaults */ expect_value, fv_percent_lo, fv_percent_hi);
  }



   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	if (is_cal)
	{
   		data.GX1InitCal(iPins); //initialize and load calfactors for force voltage
    	data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

		// Trying to warm up system for 1 minutes in order to reduce the chance of cal and vrf operate under 
		// different temerature environments.
#		if (0)
		DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HISPEED");
		DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_HIGH);
		DIGITAL.SetVih(allPinlist, 0.0);

		VI.SetMeasureIRange(allPinlist, 50.0e-3);
		VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
		VI.ForceV(allPinlist, 1.0);

		VI.Connect(allPinlist, VI_TO_DUT, VI_MODE_LOCAL);
		DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);

		hwc.usDelay().wait(reg.getTag(60000000).get()); // Wait for 1 minutes

		DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
		VI.ForceV(allPinlist, 0.1);

		VI.Disconnect(allPinlist);
		DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
#		endif
	}

	bool	sim_mode	= TesterBusIf::isSimMode();
	int 	pin_count	= iPins.GetNumPins();

	if (is_vrf)
	{
		GX1DcvUtil::tempTouchDacCtrl(iPins, dac_ctrl_val);
	}

	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	// GX1DcvUtil::connectDriverToDut(iPins, 9);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	GX1DcvUtil::setPpmuComp(iPins, true, true);

	VI.SetMeasureIRange(allPinlist, 50.0e-3);
	VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	VI.ForceV(allPinlist, 0.1);
	VI.Gate(allPinlist, VI_GATE_ON);
	VI.Connect(allPinlist, VI_TO_DUT, VI_MODE_LOCAL);
	// GenericDlog::DLog(0, "test 1", 0, 0, 0, U_INT, "", 0, 0);	// Debugging tool statement

	// Connect PPMU to drive cal bus sense high
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, PMU_DGS);
	// Connect PPMU to ADC through Sprar cal bus
	// Firmware will handle switch B automatically during the time the measure ADC
	// Switch C and D should be opened.
	GX1DcvUtil::connectPeCalBusSenseToAdc(iPins, false);
	GX1DcvUtil::connectSpearToCalBusSense(iPins, false);
	// Connect PPMU to DUT
	// GX1DcvUtil::connectPmuToDut(iPins, true);
	// Disconnect driver from DUT
	// GX1DcvUtil::connectDriverToDut(iPins, 9);

	hwc.usDelay().wait(reg.getTag(1000).get()); // Wait for 1ms

	FloatM1D pmu_meas0(iPins.GetNumPins(), 0.0);
	FloatM1D pmu_meas1(iPins.GetNumPins(), 0.0);

	// To prevent lock up problem
	if (is_cal)
	{
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,	0x8000,	verbose, 500);
	}

	for (int points = 0; points < end_points; points++)
	{
		double			force_val;
		double			simValues;
		int				vec_index = 0;
		unsigned int	fv_data;
		char			message2[256];

		if (is_cal)
		{
			unsigned int	reg_val;

			reg_val = 0x400 * (points / 2) + 0x3FF * (points % 2);
			force_val = 112.9e-6 * reg_val - 1.40;

			// Force Voltage
			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::TG_PMU_CFG,
										LTXC::PHX_GX1::SEG1::STG::TG_PMU_CFG_FI_FV_WE, 	verbose, 500);
			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,	reg_val,	verbose, 500);
			DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::PE::DAC_PWRCTL,
										LTXC::PHX_GX1::SEG1::PE::DAC_PWRCTL_FV_ENA_WE |
										LTXC::PHX_GX1::SEG1::PE::DAC_PWRCTL_FV_ENA, 	verbose, 500);
		}
		else
		{
			if (is_vrf)
			{
				force_val = start_point + delta_point * points;
   				if (force_val > vrf_max_point)
				{
   					force_val = vrf_max_point;
				}
			}
			else
			{
				force_val = *(test_points + points);
			}
			VI.ForceV(allPinlist, force_val);
		}

		// Cofirm the ADC & level are not busy (2 mS)
		bool status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements are not trustable.", "");
		}

		hwc.usDelay().wait(reg.getTag(500).get()); // Wait for 0.5ms

		FloatS timeout(0.1);
		VI.SetTimeout(timeout);
		VI.SetMeasureSamples(allPinlist, SAMPLE_COUNT);
		VI.SetMeasureVRange (allPinlist, 5.5);
		VI.SetMeasureMethod(MEASURE_SERIAL);

		// CWLEE: Force to measure voltage mode, delete it later
		// DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_CFGN, 0x2, verbose, 500);

		VI.StartMeasure(allPinlist, VI_MEASURE_V, VI_MEASURE_AVERAGE);

		if ((is_cal) && (points % 2 == 1))
		{
			VI.ReadMeasureAverage(allPinlist, pmu_meas1, force_val);
		}
		else
		{
			VI.ReadMeasureAverage(allPinlist, pmu_meas0, force_val);
		}

		// Datalog the measurements
		int		index = 0;
    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
		{
			int			slot_id = pinIter->GetBoardSlot();
			int			chan_id = pinIter->GetBoardChannel();
			bool		check;

			if (is_cal)
			{
				if (points == 0)
				{
					// Give a very wide limits here. Do not expect any failure.
					sprintf(message2, "Measurement of Segment 0 point 0" );
					check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											pmu_meas0[SITE_1][index],
											force_val, fv_offset_lo, fv_offset_hi,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_VOLT, "Measurement of Segment 0 point 0" );
				}
				else
				{
					if (points % 2 == 0)
					{
						// Give a very wide limits here. Do not expect any failure.
						sprintf(message2, "Measurement of Segment %d point 0", (points / 2));
						check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											pmu_meas0[SITE_1][index],
											force_val, fv_offset_lo, fv_offset_hi,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_VOLT, message2);

						if (pmu_meas0[SITE_1][index] > (pmu_meas1[SITE_1][index] + FV_GAP))
						{
							sprintf(message2, "The range of Segment %d is not overlapped with ithe range of segment %d", points/2, points/2 - 1);
							GenericDlog::DLogFailMessage(slot_id, chan_id, -1, message2, "");
						}
					}
					else
					{
						// Give a very wide limits here. Do not expect any failure.
						sprintf(message2, "Measurement of Segment %d point 1", (points / 2));
						check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											pmu_meas1[SITE_1][index],
											force_val, fv_offset_lo, fv_offset_hi,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_VOLT, message2);

#						if (0) // CWLEE: If we check this, must be very loose checking because of boundary condition
						if (pmu_meas1[SITE_1][index] <= pmu_meas0[SITE_1][index])
						{
							sprintf(message2, "The range of Segment %d is zero or negative.", points/2); 
							GenericDlog::DLogFailMessage(slot_id, chan_id, -1, message2, "");
						}
#						endif
					}
				}
       			data.pinInfoStatusData1D[vec_index].slot = slot_id;
       			data.pinInfoStatusData1D[vec_index].chNum = chan_id;
       			data.pinInfoStatusData1D[vec_index].expect1D.push_back(0.0);	// Don't care value
				if (points % 2 == 0)
				{
	  				data.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][index]);
				}
				else
				{
	  				data.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas1[SITE_1][index]);
				}
	  			data.pinInfoStatusData1D[vec_index].isPass &= check;
				vec_index++;
			}
			else
			{
				double u_lim = force_val + (fabs(force_val) * fv_percent_hi)+ fv_offset_hi;
				double l_lim = force_val + (fabs(force_val) * fv_percent_lo)+ fv_offset_lo;

				sprintf(message2, "Measurement"),
				check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											pmu_meas0[SITE_1][index], force_val, 
											l_lim, u_lim,
   				 							DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT, message2);

			}
			index++;
			status &= check;
		}
#		if (DEBUG_ENABLE)
		GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE Check Point", "");
#		endif
	}

	// To prevent lock up problem
	if (is_cal)
	{
		DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,	0x8000,	verbose, 500);
	}

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif

	// Program force voltage to 0.0 V
	DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::PMU_FV_REF,	0x3070,	verbose, 500);

	// Disconnect PPMU from DUT
	// GX1DcvUtil::connectPmuToDut(iPins, false);
	// Disconnect Cal bus to ADC
	GX1DcvUtil::connectPpmuToAdc(iPins, false);
	// Disconnect PPMU to drive cal bus sense high
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
 	GX1DcvUtil::setPpmuComp(iPins, false, false);
	VI.Gate(allPinlist, VI_GATE_OFF_LOZ);
	VI.Disconnect(allPinlist);	// CWLEE
	hwc.usDelay().wait(reg.getTag(1000).get()); // Wait for 1ms

	if ((!sim_mode) && (is_cal))
	{
		int     ret = data.GX1CalcAndStoreCal(test_id + 4 * 128 + 10);
		status &= (ret == 0)? true : false;

		// data.GX1SaveCalToFile();

		for (int n = 0; n < iPins.GetNumPins(); n++)
		{
	   	 	data.pinInfoStatusData1D[n].expect1D.clear();
			data.pinInfoStatusData1D[n].meas1D.clear();
		}
		data.pinInfoStatusData1D.clear();
	}

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}

void GX1_ForceVoltageCal::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
