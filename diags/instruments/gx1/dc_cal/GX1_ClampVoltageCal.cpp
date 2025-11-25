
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
// Module: GX1_ClampVoltageCal.cpp
//
// Purpose: Do PPMU clamp voltage calibration.
//
// History:
//          05/21/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_ClampVoltageCal.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "libdiags/DcvUtils/DcvUtils.h"
#include "dev/UTLDriverManager.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

#define	ALPHA_TESTING_ENABLE	0
#define	TEMP_TESTING_ENABLE		0
#define	MORE_CAL_POINTS_ENABLE	1

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace Core;
using namespace UTL;
using namespace	LTXC::PHX_GX1::SEG1;
using namespace	LTXC::PHX_GX1::SEG1::PE;

static const int	SAMPLE_COUNT = 30;

enum GX1ClampVType
{
	GX1_CLAMPV_LOW = 0,
	GX1_CLAMPV_HIGH,
	GX1_CLAMPV_TYPE_COUNT
};

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

#if (!ALPHA_TESTING_ENABLE)
using namespace LTXC::PHX_GX1::SEG1;

//*****************************************************************************
// 
//*****************************************************************************
static bool enableVClampLow(const utl_IPinML &pins, bool enable)
{
#if (0)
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

		if (!enable)
		{
			reg.write(PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE | PMU_FI_VCL_CLL_DIS);
		}
		else
		{
			reg.write(PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE);
		}
	}
#else
		if (!enable)
		{
			DcvUtils::RegWrite(pins, PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE | PMU_FI_VCL_CLL_DIS, false, 500);
		}
		else
		{
			DcvUtils::RegWrite(pins, PMU_FI_VCL, PMU_FI_VCL_CLL_DIS_WE,                      false, 500);
		}
#endif

	return true;
}
#endif // ALPHA_TESTING_ENABLE

void
GX1_ClampVoltageCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Max_Point",    vrf_ch_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Min_Point",    vrf_ch_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Point_Count",  vrf_ch_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Max_Point",    vrf_cl_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Min_Point",    vrf_cl_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Point_Count",  vrf_cl_point_count);
}

void
GX1_ClampVoltageCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Max_Point",    vrf_ch_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Min_Point",    vrf_ch_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CH_Point_Count",  vrf_ch_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Max_Point",    vrf_cl_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Min_Point",    vrf_cl_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_CL_Point_Count",  vrf_cl_point_count);
}


//*********************************************************************************************
//*
//*********************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_ClampVoltageCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    bool		status			= true;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	bool		is_sim;
	int			test_id 		= 0;
	int			end_point;
    char		message1[64] = "";
    char		message2[128];
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

#	if (MORE_CAL_POINTS_ENABLE)
	const int		cal_point	= 21;
#	else
	const int		cal_point	= 2;
#	endif
	const int		chk_point	= 4;

#	if (MORE_CAL_POINTS_ENABLE)
	double	cal_test_points[GX1_CLAMPV_TYPE_COUNT][cal_point] = {// {-0.5, 0.0, 0.5, 1.0, 1.5, 2.0, 2.5},
																 {-0.5,  -0.35,  -0.20,  -0.05,
																   0.10,  0.25,   0.40,   0.55,
																   0.70,  0.85,   1.00,   1.15, 
																   1.30,  1.45,   1.60,   1.75,
																   1.90,  2.05,   2.20,   2.35,
																   2.50
																  },
																 // {1.1, 1.65, 2.2, 2.75, 3.30, 3.85, 4.4}
																 { 1.100, 1.265, 1.430, 1.595, 1.760,
																   1.925, 2.090, 2.255, 2.420, 2.585,
																   2.750, 2.915, 3.080, 3.245, 3.410,
																   3.575, 3.740, 3.905, 4.070, 4.235,
																   4.400
																 }
																 // {1.08008, 1.26792, 1.45576, 1.59664, 1,78448,
																 //  1.92536, 2.06624, 2.25408, 2.44192, 2.5828,
																 //  2.77064, 2.91152, 3.09936, 3.24024, 3.42808,
																 //  3.56896, 3.7568,  3.89768, 4.08552, 4.2264,
																 //  4.36728
																 // }
																};
#	else
	double	cal_test_points[GX1_CLAMPV_TYPE_COUNT][cal_point] = {{-0.5, 2.5}, {1.1, 4.4}};
#	endif

	double	chk_test_points[GX1_CLAMPV_TYPE_COUNT][chk_point] = {{-1.5, -1.0, -0.5, 0.0},
														 		 { 0.0,  2.0,  4.0, 5.5}
																};
	double	expect_value = 0.0;
	double *test_points;
	double *clamp_hi;
	double *clamp_lo;
	double	start_point;
	double	delta_point;

	// CWLEE: Original statement. double	iforce[2] = {-5.0e-6, 5.0e-6};
	// double	iforce[2] = {-200.0e-6, 200.0e-6};	// CWLEE: Temp modify it to avoid Current leakage
	double	iforce[2] = {-1.0e-3, 1.0e-3};	// CWLEE: Temp modify it to avoid Current leakage

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

   	PinML 		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid()); // CWLEE

    GetParams();

	clamp_high_lo_lim = 0.0;
	clamp_high_hi_lim = 0.0;
	clamp_low_lo_lim  = 0.0;
	clamp_low_hi_lim  = 0.0;

	DiagSupportLib::GetTaskLimits("CLAMP_HI_OFFSET",
		/* outputs  */ expect_value, clamp_high_lo_lim, clamp_high_hi_lim,
		/* default  */ expect_value, clamp_high_lo_lim, clamp_high_hi_lim);
	DiagSupportLib::GetTaskLimits("CLAMP_LO_OFFSET",
		/* outputs  */ expect_value, clamp_low_lo_lim, clamp_low_hi_lim,
		/* default  */ expect_value, clamp_low_lo_lim, clamp_low_hi_lim);


    GenericDlog::useRegistry(localRegistry);
	if(taskName.compare("Clamp Voltage Cal") == 0)
	{
		GenericDlog::DLogTestTitle("Clamp Voltage Cal");
		sprintf(message1, "Clamp Voltage Cal");
		end_point = cal_point;
		is_cal    = true;
	}
	else if(taskName.compare("Clamp Voltage Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Clamp Voltage Chk");
		end_point = chk_point;
		sprintf(message1, "Clamp Voltage Chk");
	}
	else if(taskName.compare("Clamp Voltage Vrf") == 0)
	{
		GenericDlog::DLogTestTitle("Clamp Voltage Vrf");
		sprintf(message1, "Clamp Voltage Vrf");
		is_vrf = true;

    // for verify only, if rev D or higher then use a different limits.
    if (!gx1SuppRef.isLessThanRevD(iPins)){
      DiagSupportLib::GetTaskLimits("CLAMP_HI_OFFSET_REVD",
                                    /* outputs  */ expect_value, clamp_high_lo_lim, clamp_high_hi_lim,
                                    /* default  */ expect_value, clamp_high_lo_lim, clamp_high_hi_lim);
      DiagSupportLib::GetTaskLimits("CLAMP_LO_OFFSET_REVD",
                                    /* outputs  */ expect_value, clamp_low_lo_lim, clamp_low_hi_lim,
                                    /* default  */ expect_value, clamp_low_lo_lim, clamp_low_hi_lim);
    }
	}

	// Disable safe mode
	if (GX1DcvUtil::setSafeMode(iPins, false) == false)
	{
		DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"Level and ADC is busy, measurements may not be trustable.", "");
	}

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    is_sim = dvrMgr->isSimulator();

    GX1PpmuCVHCalfactors data_h;
    GX1PpmuCVLCalfactors data_l;

	DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
	DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_OFF);

	// Disconnect the driver for all channels
	DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

	// Setup PPMU compensation
	GX1DcvUtil::setPpmuComp(iPins, true, false);

	if (is_cal)
	{
    	data_l.GX1InitCal(iPins); //initialize and load calfactors
    	data_h.GX1InitCal(iPins); //initialize and load calfactors
	}

	// Enable voltage clamp
	GX1DcvUtil::enableVClamp(iPins, true);

	//***************************************************************************************
	//* Calibration starts
	//***************************************************************************************

	for (int clamp_type = GX1_CLAMPV_LOW; clamp_type < GX1_CLAMPV_TYPE_COUNT; clamp_type++)
	{
		double		low_lim;
		double		high_lim;

		if (clamp_type == GX1_CLAMPV_LOW)
		{
			low_lim  = clamp_low_lo_lim;
			high_lim = clamp_low_hi_lim;
			sprintf(message2, "%s Low", message1);
		}
		else
		{
			low_lim  = clamp_high_lo_lim;
			high_lim = clamp_high_hi_lim;
			sprintf(message2, "%s High", message1);
		}

		if (is_cal)
		{
			test_points = cal_test_points[clamp_type];
			clamp_hi    = cal_test_points[GX1_CLAMPV_HIGH];
			clamp_lo    = cal_test_points[GX1_CLAMPV_LOW];

    		//std::vector for slot, channel, test pass/fail results, and actual measurements
			if (clamp_type == GX1_CLAMPV_LOW)
			{
    			// data_l.GX1InitCal(iPins); //initialize and load calfactors

    			data_l.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
			}
			else
			{
    			// data_h.GX1InitCal(iPins); //initialize and load calfactors

    			data_h.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
			}
		}
		else if (is_vrf)
		{
			switch (clamp_type)
			{
				case GX1_CLAMPV_HIGH:
#					if (TEMP_TESTING_ENABLE)
					vrf_ch_min_point = 0.0;
					vrf_ch_max_point = 5.0;
#					endif
					start_point = vrf_ch_min_point;
					delta_point = (vrf_ch_max_point - vrf_ch_min_point) / (vrf_ch_point_count - 1);
					end_point = vrf_ch_point_count;
					break;
				case GX1_CLAMPV_LOW:
#					if (TEMP_TESTING_ENABLE)
					vrf_cl_min_point = -1.0;
					vrf_cl_max_point = 3.000;
#					endif
					start_point = vrf_cl_min_point;
					delta_point = (vrf_cl_max_point - vrf_cl_min_point) / (vrf_cl_point_count - 1);
					end_point = vrf_cl_point_count;
					break;
			}
		}

		FloatM1D	current_range(iPins.GetNumPins(), 2.0e-3);
		FloatM1D	current_force(iPins.GetNumPins(), iforce[clamp_type]);

		GX1DcvUtil::setPpmuComp(iPins, true, false);
		VI.SetMeasureIRange(allPins, current_range);
		VI.SetBandwidthV(allPins, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
		VI.ForceI(allPins, current_force, current_range);
		VI.Gate(allPins, VI_GATE_ON);

		VI.SetClampsV(allPins, 5.5, -1.5);

		VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);

		// Cofirm the ADC & level are not busy (2 mS)
		bool adc_status = GX1DcvUtil::checkLevAdcBusy(iPins);
		if (adc_status == false)
		{
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
						"ADC is busy, measurements are not trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(2000).get());

		// Driver will disable the clamp low, and we have to enable it back here 
		// to test clamp low.
		if  (clamp_type == GX1_CLAMPV_LOW)
		{
			enableVClampLow(iPins, true);
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		for (int point = 0; point < end_point; point++)
		{

			int		vec_index = 0;
			double	expect;
			double	llim;
			double	ulim;

			if (!is_vrf)
			{
				expect = *(test_points + point);
			}
			else
			{
				expect = start_point + delta_point * point; 
				if (expect > end_point)
				{
					expect = end_point;
				}
			}
			llim = expect + low_lim;
			ulim = expect + high_lim;

	    	int pin_count = iPins.GetNumPins();
			if (pin_count == 0) continue;

	    	FloatM1D results(pin_count, 0.0);

			// VI.Gate(allPins, VI_GATE_OFF_LOZ);

			if (is_vrf)
			{
				if (clamp_type == GX1_CLAMPV_HIGH)
				{
					VI.SetClampsV(allPins, expect, -1.50);
				}
				else
				{
					VI.SetClampsV(allPins, 5.5, expect);
				}
			}
			else
			{
				if (clamp_type == GX1_CLAMPV_HIGH)
				{
					VI.SetClampsV(allPins, clamp_hi[point], -1.50);
				}
				else
				{
					VI.SetClampsV(allPins, 5.5, clamp_lo[point]);
				}

				// VI.SetClampsV(allPins, clamp_hi[point], clamp_lo[point]);

#				if (0) // CWLEE
				char str[128];
				sprintf(str, "CH=%e CL=%e\n", clamp_hi[point], clamp_lo[point]);
				GenericDlog::DLog(50000, str, 0, 0, 0, U_INT, "", 0, 0);
#				endif
			}

			if  (clamp_type == GX1_CLAMPV_LOW)
			{
				enableVClampLow(iPins, true);
			}

			FloatS timeout(0.1);
			VI.SetTimeout(timeout);
	    	VI.SetMeasureSamples(allPins, SAMPLE_COUNT);

			// Cofirm the ADC & level are not busy (2 mS)
			bool adc_status = GX1DcvUtil::checkLevAdcBusy(iPins);
			if (adc_status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements are not trustable.", "");
			}
			hwc.usDelay().wait(reg.getTag(2000).get());

			VI.StartMeasure(allPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
	    	VI.MeasureVAverage(allPins, results, expect);

			FloatS1D	meas_data = results[SITE_1];

			int		index = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				int			log_id  = test_id + 2000 * clamp_type +  point;

				double		meas	= meas_data[index];

				bool 		check 	= GenericDlog::DLog(log_id, slot_id, chan_id,
											meas, expect, llim, ulim,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message2);

				// This is a reqiured statement, though it is a kind of redundant statement. Otherwise the datalogger
				// may report a NAN in some of the display fields. I have no clue why I need this extra statement to
				// resolve the problem at this time. -- CWLEE
				double	mm	= meas;

				if (is_cal)
				{
					if (clamp_type == GX1_CLAMPV_LOW)
					{
   	    				data_l.pinInfoStatusData1D[vec_index].slot   = slot_id;
   	    				data_l.pinInfoStatusData1D[vec_index].chNum  = chan_id;
						data_l.pinInfoStatusData1D[vec_index].isPass &= check;
						// V_adj = V_force * 0.5 + (23.48e-3 * (-43))
						// printf("CWLEE meas=%e expect=%e expect_adj=%e\n", mm, expect, expect * 0.5 - 1.00964);
   	    				data_l.pinInfoStatusData1D[vec_index].expect1D.push_back(expect * 0.5 - 1.00964);
						data_l.pinInfoStatusData1D[vec_index].meas1D.push_back(mm);
					}
					else
					{
   	    				data_h.pinInfoStatusData1D[vec_index].slot   = slot_id;
   	    				data_h.pinInfoStatusData1D[vec_index].chNum  = chan_id;
						data_h.pinInfoStatusData1D[vec_index].isPass &= check;
						// V_adj = V_force * 0.5
						data_h.pinInfoStatusData1D[vec_index].expect1D.push_back(expect * 0.5);
						data_h.pinInfoStatusData1D[vec_index].meas1D.push_back(mm);
					}
				}

				index++;
				vec_index++;
				status &= check;
			}

			// VI.Gate(allPins, VI_GATE_OFF_LOZ);
			
		}
		GX1DcvUtil::setPpmuComp(iPins, false, false);
		VI.Disconnect(allPins);

		if ((is_cal) && (!is_sim))
		{
			if (clamp_type == GX1_CLAMPV_LOW)
			{
				data_l.GX1CalcAndStoreCal();
				for (int n = 0; n < iPins.GetNumPins(); n++)
				{
	       			data_l.pinInfoStatusData1D[n].expect1D.clear();
					data_l.pinInfoStatusData1D[n].meas1D.clear();
				}
	       		data_l.pinInfoStatusData1D.clear();
			}
			else
			{
				data_h.GX1CalcAndStoreCal();
				for (int n = 0; n < iPins.GetNumPins(); n++)
				{
	       		 	data_h.pinInfoStatusData1D[n].expect1D.clear();
					data_h.pinInfoStatusData1D[n].meas1D.clear();
				}
	       		data_h.pinInfoStatusData1D.clear();
			}
		}
	}
	GX1DcvUtil::setPpmuComp(iPins, false, false);

	// Set the clamp voltage to out of the way and disable the voltage clamp.
	VI.SetClampsV(allPins, 5.6, -1.60);
	GX1DcvUtil::enableVClamp(iPins, false);

#	if (!ALPHA_TESTING_ENABLE)
	GX1DcvUtil::powerOnDac(iPins, false, 0x1F);
	GX1DcvUtil::powerOnDac(iPins, true, 0x06);
	// Power on DAC_PWRCTL to 1400
	GX1DcvUtil::tempTouchDacCtrl(iPins, 0x5544);
	// write DAC_CTRL 0xaa00;
#	endif

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
