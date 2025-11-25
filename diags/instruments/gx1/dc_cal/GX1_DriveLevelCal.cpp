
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
// Module: GX1_DriveLevelCal.cpp
//
// Purpose: Do drive level check/calibration/verify.
//
// History:
//          05/28/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/UTLPropertyManager.h"
#include "GX1_DriveLevelCal.h"                                  // Class definition must be the first #include
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"   						            // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                  			            // DCV::GenericDlog
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace LTXC::Core;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;
using LTXC::Cosmos::MicroSecDelay;

#define DRIVER_VALIDATION_DISABLE		1
#define	MEASURE_DUT_OUT					1
#define	DISPLAY_DIFF_DRIVER_AND_SETTING	0

static const double EXCEPTION_OFFSET		= 0.020;	// For Beta Spear
static const int	SAMPLE_COUNT 			= 100;
static const int	CAL_TEST_POINT_COUNT	= 64 * 2;	// 64 segments and 2 points per segment
static const int	VRF_TEST_POINT_COUNT	= 12;
static const int	CHK_TEST_POINT_COUNT	= 6;

// CWLEE: To do
//        Find out the proper values for HV and HS modes
static const int	HV_SLEW					= 0x01;
static const int	HV_BIAS					= 0x01;
static const int	HS_SLEW					= 0x03;
static const int	HS_BIAS					= 0x03;

static int	verbose = 0;

enum
{
	LEVEL_VIH = 0,
	LEVEL_VIL,
	LEVEL_VTT,
	LEVEL_DRIVE_MAX
};

//******************************************************************************
// For data collection usages
//
// measure_point = 0		==> DUT_OUTPUT		<--> DGS
//                 1		==> DUT_OUTPUT		<--> GND_REF
//                 2		==> DRVH/DRVL/VTT	<--> DGS
//                 3		==> GND_REF			<--> DGS
//******************************************************************************


void
GX1_DriveLevelCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Pre_Cal",			pre_cal);
   DCVAPI::DiagSupportAPI::GetCharParameter("Task_Type",		task_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Driver_Type",		driver_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Driver_Mode",		driver_mode);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",	vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",	vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",	vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",	        dac_ctrl_val);
   DCVAPI::DiagSupportAPI::GetCharParameter("Measure_Point",	measure_point);
}

void
GX1_DriveLevelCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Pre_Cal",			pre_cal);
   DCVAPI::DiagSupportAPI::GetCharParameter("Task_Type",		task_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Driver_Type",		driver_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Driver_Mode",		driver_mode);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",	vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",	vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",	vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("DAC_Ctrl",	        dac_ctrl_val);
   DCVAPI::DiagSupportAPI::GetCharParameter("Measure_Point",	measure_point);
}

//**********************************************************************************************************
//* 1. Using digital driver to set VIH/VIL/VTT to the voltage of the test point
//* 2. Using VI driver to measure the voltages.
//**********************************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_DriveLevelCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
    bool		status			= true;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	int			vec_index		= 0;
	int			test_id 		= 0;
	int			end_point;
	unsigned const buflen = 128;
    char		message[buflen];
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	double		hv_chk_test_points[LEVEL_DRIVE_MAX][CHK_TEST_POINT_COUNT] = {
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
	};
	double		hs_chk_test_points[LEVEL_DRIVE_MAX][CHK_TEST_POINT_COUNT] = {	// CWLEE: Test points have to be reassigned.
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
		{-0.4, 0.0, 1.2, 2.4, 4.3, 5.2 },
	};

#if (0)
	double		hv_cal_test_points[LEVEL_DRIVE_MAX][CAL_TEST_POINT_COUNT] = {

		{ 
			-1.40000,	-1.28450, -1.28439,	-1.16889, -1.16878,	-1.05328, -1.05317,	-0.93767,
			-0.93756,	-0.82206, -0.82195,	-0.70646, -0.70634,	-0.59085, -0.59073,	-0.47524,
			-0.47512,	-0.35963, -0.35951,	-0.24402, -0.24390,	-0.12841, -0.12829,	-0.01280,
			-0.01268,	 0.10281,  0.10292,	 0.21842,  0.21853,	 0.33403,  0.33414,	 0.44964,
			 0.44975,	 0.56525,  0.56536,	 0.68086,  0.68097,	 0.79647,  0.79658,	 0.91208,
			 0.91219,	 1.02769,  1.02780,	 1.14330,  1.14341,	 1.25891,  1.25902,	 1.37452,
			 1.37463,	 1.49013,  1.49024,	 1.60574,  1.60585,	 1.72135,  1.72146,	 1.83696,
			 1.83707,	 1.95257,  1.95268,	 2.06818,  2.06829,	 2.18378,  2.18390,	 2.29939,	// <-- 0x8000
			 2.29951,	 2.41500,  2.41512,	 2.53061,  2.53073,	 2.64622,  2.64634,	 2.76183,
			 2.76195,	 2.87744,  2.87756,	 2.99305,  2.99316,	 3.10866,  3.10877,	 3.22427,
			 3.22438,	 3.33988,  3.33999,	 3.45549,  3.45560,	 3.57110,  3.57121,	 3.68671,
			 3.68682,	 3.80232,  3.80243,	 3.91793,  3.91804,	 4.03354,  4.03365,	 4.14915,
			 4.14926,	 4.26476,  4.26487,	 4.38037,  4.38048,	 4.49598,  4.49609,	 4.61159,
			 4.61170,	 4.72720,  4.72731,	 4.84281,  4.84292,	 4.95842,  4.95853,	 5.07402,
			 5.07414,	 5.18963,  5.18975,	 5.30524,  5.30536,	 5.42085,  5.42097,	 5.53646,
			 5.53658,	 5.65207,  5.65219,	 5.76768,  5.76780,	 5.88329,  5.88340,	 5.99890
		},
		{ 
			-1.40000,	-1.28450, -1.28439,	-1.16889, -1.16878,	-1.05328, -1.05317,	-0.93767,
			-0.93756,	-0.82206, -0.82195,	-0.70646, -0.70634,	-0.59085, -0.59073,	-0.47524,
			-0.47512,	-0.35963, -0.35951,	-0.24402, -0.24390,	-0.12841, -0.12829,	-0.01280,
			-0.01268,	 0.10281,  0.10292,	 0.21842,  0.21853,	 0.33403,  0.33414,	 0.44964,
			 0.44975,	 0.56525,  0.56536,	 0.68086,  0.68097,	 0.79647,  0.79658,	 0.91208,
			 0.91219,	 1.02769,  1.02780,	 1.14330,  1.14341,	 1.25891,  1.25902,	 1.37452,
			 1.37463,	 1.49013,  1.49024,	 1.60574,  1.60585,	 1.72135,  1.72146,	 1.83696,
			 1.83707,	 1.95257,  1.95268,	 2.06818,  2.06829,	 2.18378,  2.18390,	 2.29939,	// <-- 0x8000
			 2.29951,	 2.41500,  2.41512,	 2.53061,  2.53073,	 2.64622,  2.64634,	 2.76183,
			 2.76195,	 2.87744,  2.87756,	 2.99305,  2.99316,	 3.10866,  3.10877,	 3.22427,
			 3.22438,	 3.33988,  3.33999,	 3.45549,  3.45560,	 3.57110,  3.57121,	 3.68671,
			 3.68682,	 3.80232,  3.80243,	 3.91793,  3.91804,	 4.03354,  4.03365,	 4.14915,
			 4.14926,	 4.26476,  4.26487,	 4.38037,  4.38048,	 4.49598,  4.49609,	 4.61159,
			 4.61170,	 4.72720,  4.72731,	 4.84281,  4.84292,	 4.95842,  4.95853,	 5.07402,
			 5.07414,	 5.18963,  5.18975,	 5.30524,  5.30536,	 5.42085,  5.42097,	 5.53646,
			 5.53658,	 5.65207,  5.65219,	 5.76768,  5.76780,	 5.88329,  5.88340,	 5.99890
		},
		{ 
			-1.40000,	-1.28450, -1.28439,	-1.16889, -1.16878,	-1.05328, -1.05317,	-0.93767,
			-0.93756,	-0.82206, -0.82195,	-0.70646, -0.70634,	-0.59085, -0.59073,	-0.47524,
			-0.47512,	-0.35963, -0.35951,	-0.24402, -0.24390,	-0.12841, -0.12829,	-0.01280,
			-0.01268,	 0.10281,  0.10292,	 0.21842,  0.21853,	 0.33403,  0.33414,	 0.44964,
			 0.44975,	 0.56525,  0.56536,	 0.68086,  0.68097,	 0.79647,  0.79658,	 0.91208,
			 0.91219,	 1.02769,  1.02780,	 1.14330,  1.14341,	 1.25891,  1.25902,	 1.37452,
			 1.37463,	 1.49013,  1.49024,	 1.60574,  1.60585,	 1.72135,  1.72146,	 1.83696,
			 1.83707,	 1.95257,  1.95268,	 2.06818,  2.06829,	 2.18378,  2.18390,	 2.29939,	// <-- 0x8000
			 2.29951,	 2.41500,  2.41512,	 2.53061,  2.53073,	 2.64622,  2.64634,	 2.76183,
			 2.76195,	 2.87744,  2.87756,	 2.99305,  2.99316,	 3.10866,  3.10877,	 3.22427,
			 3.22438,	 3.33988,  3.33999,	 3.45549,  3.45560,	 3.57110,  3.57121,	 3.68671,
			 3.68682,	 3.80232,  3.80243,	 3.91793,  3.91804,	 4.03354,  4.03365,	 4.14915,
			 4.14926,	 4.26476,  4.26487,	 4.38037,  4.38048,	 4.49598,  4.49609,	 4.61159,
			 4.61170,	 4.72720,  4.72731,	 4.84281,  4.84292,	 4.95842,  4.95853,	 5.07402,
			 5.07414,	 5.18963,  5.18975,	 5.30524,  5.30536,	 5.42085,  5.42097,	 5.53646,
			 5.53658,	 5.65207,  5.65219,	 5.76768,  5.76780,	 5.88329,  5.88340,	 5.99890
		}
	};
#endif



	double *	test_points;
	double		start_point;
	double		delta_val;

	double 		expect_value = 0.00;
	double 		meas_offset_lo;
	double 		meas_offset_hi;
	double 		meas_percent_lo;
	double 		meas_percent_hi;
	double 		hi_lo_meas_offset_lo;
	double 		hi_lo_meas_offset_hi;
	double 		hi_lo_meas_percent_lo;
	double 		hi_lo_meas_percent_hi;

	char		test_name[buflen];
					
#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

	pre_cal = 0;		// Pre-test only for cal

	GetParams();

	if (pre_cal == 1)
	{
		switch (driver_type)
		{
			case LEVEL_VIH:		// VIH
			default:
				sprintf(test_name, "PreDrive High");
				sprintf(message, "Pre-VIH");
				break;
			case LEVEL_VIL:		// VIL
				sprintf(test_name, "PreDrive Low");
				sprintf(message, "Pre-VIL");
				break;
			case LEVEL_VTT:		// VTT
				sprintf(test_name, "PreDrive Term");
				sprintf(message, "Pre-VTT");
				break;
		}
	}
	else
	{
		switch (driver_type)
		{
			case LEVEL_VIH:		// VIH
			default:
				sprintf(test_name, "Drive High");
				sprintf(message, "VIH");
				break;
			case LEVEL_VIL:		// VIL
				sprintf(test_name, "Drive Low");
				sprintf(message, "VIL");
				break;
			case LEVEL_VTT:		// VTT
				sprintf(test_name, "Drive Term");
				sprintf(message, "VTT");
				break;
		}
	}

	DiagSupportLib::GetTaskLimits("MEAS_OFFSET",
		/* outputs  */ expect_value, meas_offset_lo, meas_offset_hi,
		/* defaults */ expect_value, meas_offset_lo, meas_offset_hi);
	DiagSupportLib::GetTaskLimits("HI_LO_MEAS_OFFSET",
		/* outputs  */ expect_value, hi_lo_meas_offset_lo, hi_lo_meas_offset_hi,
		/* defaults */ expect_value, hi_lo_meas_offset_lo, hi_lo_meas_offset_hi);
    DiagSupportLib::GetTaskLimits("MEAS_PERCENT",
                                  /* outputs  */ expect_value, meas_percent_lo, meas_percent_hi,
                                  /* defaults */ expect_value, meas_percent_lo, meas_percent_hi);

	char test_name2[buflen];
	char message2[buflen];
	switch (task_type)
	{
		case 0:		// Check
		default:
			snprintf(test_name2, buflen, "%s Chk", test_name);
			snprintf(message2, buflen, "%s Chk", message);
			end_point = CHK_TEST_POINT_COUNT;
			break;
		case 1:		// Cal
			snprintf(test_name2, buflen, "%s Cal", test_name);
			snprintf(message2, buflen, "%s Cal", message);
			end_point = CAL_TEST_POINT_COUNT;
			is_cal    = true;
			break;
		case 2:		// Verify
			snprintf(test_name2, buflen, "%s Vrf", test_name);
			snprintf(message2, buflen, "%s Vrf", message);
			end_point = vrf_point_count;
			start_point = vrf_min_point;
			delta_val = (vrf_max_point - vrf_min_point) / (vrf_point_count - 1);
			is_vrf = true;
      
      // for verify only, if rev D or higher then use a different limits.
      if (!gx1SuppRef.isLessThanRevD(iPins)){ 
        DiagSupportLib::GetTaskLimits("MEAS_OFFSET_REVD",
                                      /* outputs  */ expect_value, meas_offset_lo, meas_offset_hi,
                                      /* defaults */ expect_value, meas_offset_lo, meas_offset_hi);
        DiagSupportLib::GetTaskLimits("HI_LO_MEAS_OFFSET_REVD",
                                      /* outputs  */ expect_value, hi_lo_meas_offset_lo, hi_lo_meas_offset_hi,
                                      /* defaults */ expect_value, hi_lo_meas_offset_lo, hi_lo_meas_offset_hi);
        DiagSupportLib::GetTaskLimits("MEAS_PERCENT_REVD",
                                      /* outputs  */ expect_value, meas_percent_lo, meas_percent_hi,
                                      /* defaults */ expect_value, meas_percent_lo, meas_percent_hi);
      }

			break;
	}
	strncpy(test_name, test_name2, buflen);
	strncpy(message, message2, buflen);


	DiagSupportLib::GetTaskLimits("HI_LO_MEAS_PERCENT",
		/* outputs  */ expect_value, hi_lo_meas_percent_lo, hi_lo_meas_percent_hi,
		/* defaults */ expect_value, hi_lo_meas_percent_lo, hi_lo_meas_percent_hi);

	strncpy(test_name2, "", buflen);
	strncpy(message2, "", buflen);
	switch (driver_mode)
	{
		case 0:		// High voltage
		default:
			snprintf(test_name2, buflen, "%s (HV)", test_name);
			snprintf(message2, buflen, "%s (HV)", message);
			break;
		case 2:		// Super Speed
			snprintf(test_name2, buflen, "%s (SS)", test_name);
			snprintf(message2, buflen, "%s (SS)", message);
			break;
		case 1:		// High Speed
			snprintf(test_name2, buflen, "%s (HS)", test_name);
			snprintf(message2, buflen, "%s (HS)", message);
			break;
	}
	strncpy(test_name, test_name2, buflen);
	strncpy(message, message2, buflen);

	if (!is_vrf)
	{
		measure_point = 0;
	}

    GenericDlog::useRegistry(localRegistry);
   	GenericDlog::DLogTestTitle(test_name);

	GX1LevelHvDVHCalfactors data_vih_hv;
	GX1LevelHvDVLCalfactors data_vil_hv;
	GX1LevelHvVTTCalfactors data_vtt_hv;
	GX1LevelHsDVHCalfactors data_vih_hs;
	GX1LevelHsDVLCalfactors data_vil_hs;
	GX1LevelHsVTTCalfactors data_vtt_hs;
	GX1LevelSsDVHCalfactors data_vih_ss;
	GX1LevelSsDVLCalfactors data_vil_ss;
	GX1LevelSsVTTCalfactors data_vtt_ss;
	GX1LevelSsDVHCalfactors data_vih_ssu;
	GX1LevelSsDVLCalfactors data_vil_ssu;
	GX1LevelSsVTTCalfactors data_vtt_ssu;

	// Disable VClamp
	GX1DcvUtil::enableVClamp(iPins, false);

	// GenericDlog::DLog(50000, "CWLEE Test point 1", 0, 0, 0, U_INT, "", 0, 0);

	// CWLEE: Should be deleted leter when cmiService include these settings
	if (is_vrf)
	{
		dcv_util->tempTouchDacCtrl(iPins, dac_ctrl_val);
	}

	//***************************************************************************************
	//* Calibration starts
	//***************************************************************************************
   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Set driver back to 0.0V
	DIGITAL.SetVih(allPinlist,  0.0);
	DIGITAL.SetVil(allPinlist,  0.0);
	DIGITAL.SetVref(allPinlist, 0.0);

	// GenericDlog::DLog(50000, "CWLEE Test point 2", 0, 0, 0, U_INT, "", 0, 0);
	VI.SetMeasureIRange(allPinlist, 2.0e-3);
	// GenericDlog::DLog(50000, "CWLEE Test point 3", 0, 0, 0, U_INT, "", 0, 0);
	VI.SetBandwidthV(allPinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	// GenericDlog::DLog(50000, "CWLEE Test point 4", 0, 0, 0, U_INT, "", 0, 0);

	// apply the proper cal factors and speed settings
	if (is_vrf)
	{
		if (driver_mode == 2)
		{
			gx1SuppRef.updateCal(iPins, 2);
		}
	}
    else if (is_cal)
    {
			gx1SuppRef.updateCal(iPins, 0);
    }


#	if (1)
	if (1)
#	else
	for (int level = LEVEL_VIH; level < LEVEL_DRIVE_MAX; level++)
#	endif
	{
		FloatM1D forceI(iPins.GetNumPins(), 0.0);
		FloatM1D rangeI(iPins.GetNumPins(), 2.0e-3);
		FloatM1D pmu_meas0(iPins.GetNumPins(), 0.0);
		FloatM1D pmu_meas1(iPins.GetNumPins(), 0.0);

		switch(driver_type)
		{
			case LEVEL_VIH:
			default:
#				if (MEASURE_DUT_OUT)
				switch (measure_point)
				{
					case 0:
						// dcv_util->connectDriverToDut(iPins, 0);	// Connect DRVH to DUT
						// GenericDlog::DLog(50000, "CWLEE Test point 5", 0, 0, 0, U_INT, "", 0, 0);
						DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_HIGH);
						// GenericDlog::DLog(50000, "CWLEE Test point 6", 0, 0, 0, U_INT, "", 0, 0);
						DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
						// GenericDlog::DLog(50000, "CWLEE Test point 7", 0, 0, 0, U_INT, "", 0, 0);
						dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT,
                    		                                 PpmuToAdc, DRV_ML_DGS);
						break;
					case 1:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DUT_OUTPUT,
                    		                                 DriverToAdc, DRV_ML_INT_GND);
						break;
					case 2:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DVH_DAC,
                    		                                 DriverToAdc, DRV_ML_DGS);
						break;
					case 3:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DRV_MH_INT_GND,
                    		                                 DriverToAdc, DRV_ML_DGS);
						break;
				}
#				else
				dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DVH_DAC,
                                                     DriverToAdc, DRV_ML_DGS);
#				endif

				if (driver_mode == 0)		// High voltage
				{
					if (is_cal)
					{
    					data_vih_hv.GX1InitCal(iPins); //initialize and load calfactors
    					data_vih_hv.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				else if (driver_mode == 2)	// Super speed
				{
					if (is_cal)
					{
    					data_vih_ss.GX1InitCal(iPins); //initialize and load calfactors
    					data_vih_ss.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
    					data_vih_ssu.GX1InitCal(iPins); //initialize and load calfactors
    					data_vih_ssu.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}

				else						// High speed
				{
					if (is_cal)
					{
    					data_vih_hs.GX1InitCal(iPins); //initialifze and load calfactors
    					data_vih_hs.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				break;
			case LEVEL_VIL:
#				if (MEASURE_DUT_OUT)
				switch (measure_point)
				{
					case 0:
						// dcv_util->connectDriverToDut(iPins, 1);	// Connect DRVL to DUT
						DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_LOW);
						DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
						dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT,
                    		                                 PpmuToAdc, DRV_ML_DGS);
						break;
					case 1:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DUT_OUTPUT,
															 DriverToAdc, DRV_ML_INT_GND);
						break;
					case 2:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DVL_DAC,
                    		                                 DriverToAdc, DRV_ML_DGS);
						break;
					case 3:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DRV_MH_INT_GND,
                    		                                 DriverToAdc, DRV_ML_DGS);
						break;
				}
#				else

				dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DVL_DAC,
                                                     DriverToAdc, DRV_ML_DGS);
#				endif

				if (driver_mode == 0)			// High voltage
				{
    				if (is_cal)
					{
    					data_vil_hv.GX1InitCal(iPins); //initialize and load calfactors
    					data_vil_hv.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				else if (driver_mode == 2)		// Super speed
				{
    				if (is_cal)
					{
    					data_vil_ss.GX1InitCal(iPins); //initialize and load calfactors
    					data_vil_ss.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
    					data_vil_ssu.GX1InitCal(iPins); //initialize and load calfactors
    					data_vil_ssu.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				else
				{
    				if (is_cal)					// High speed
					{
    					data_vil_hs.GX1InitCal(iPins); //initialize and load calfactors
    					data_vil_hs.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				break;
			case LEVEL_VTT:
#				if (MEASURE_DUT_OUT)
				switch (measure_point)
				{
					case 0:
						DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
						DIGITAL.SetLoadMode(allPinlist, DIGITAL_LD_MODE_VTT);
						DIGITAL.Connect(allPinlist, DIGITAL_DCL_TO_DUT);
						dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT,
                    		                                 PpmuToAdc, DRV_ML_DGS);
						dcv_util->doDutConnect(iPins, false, true, true);
						break;
					case 1:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DUT_OUTPUT,
                    		                                 DriverToAdc, DRV_ML_INT_GND);
						break;
					case 2:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, VTT_DAC,
                    		                                 DriverToAdc, DRV_ML_DGS);
						break;
					case 3:
						dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, DRV_MH_INT_GND,
															 DriverToAdc, DRV_ML_DGS);
						break;
				}

#				else
				dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, VTT_DAC,
                                                     DriverToAdc, DRV_ML_DGS);
#				endif

				if (driver_mode == 0)			// High voltage
				{
    				if (is_cal)
					{
    					data_vtt_hv.GX1InitCal(iPins); //initialize and load calfactors
    					data_vtt_hv.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				else if (driver_mode == 2)		// Super speed
				{
    				if (is_cal)
					{
    					data_vtt_ss.GX1InitCal(iPins); //initialize and load calfactors
    					data_vtt_ss.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
    					data_vtt_ssu.GX1InitCal(iPins); //initialize and load calfactors
    					data_vtt_ssu.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				else							// High speed
				{
    				if (is_cal)
					{
    					data_vtt_hs.GX1InitCal(iPins); //initialize and load calfactors
    					data_vtt_hs.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
					}
				}
				break;
		}

		gx1SuppRef.useCalMode(iPins, driver_mode);  // Temp function
		if (driver_mode == 0)
		{
			DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HIVOLTAGE");

			if (task_type == 0)	// checker
			{
				test_points = hv_chk_test_points[driver_type];
			}
		}
		else if (driver_mode == 2)	// Super speed
		{
			DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HISPEED");
			// There is no checker available under super speed mode
			gx1SuppRef.useCalMode(iPins, 3);  // Temp function
		}

		else		// High speed
		{
			DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HISPEED");

			if (task_type == 0)	// checker
			{
				test_points = hs_chk_test_points[driver_type];
			}
		}
		dcv_util->powerOnDriver(iPins, true, driver_mode);

		// GenericDlog::DLog(50000, "CWLEE Test point 8", 0, 0, 0, U_INT, "", 0, 0);
		GX1DcvUtil::setPpmuComp(iPins, true, false);
		// GenericDlog::DLog(50000, "CWLEE Test point 9", 0, 0, 0, U_INT, "", 0, 0);

		// Force 0.0 current, range 2.0e-3 A
		VI.ForceI(allPinlist, forceI, rangeI);
		// GenericDlog::DLog(50000, "CWLEE Test point 10", 0, 0, 0, U_INT, "", 0, 0);
		VI.Gate(allPinlist, VI_GATE_ON);
		// GenericDlog::DLog(50000, "CWLEE Test point 10.5", 0, 0, 0, U_INT, "", 0, 0);
		VI.Disconnect(allPinlist);
		// GenericDlog::DLog(50000, "CWLEE Test point 11", 0, 0, 0, U_INT, "", 0, 0);
		MicroSecDelay::wait(1000);

	 	for (int point = 0; point < end_point; point++)
		{
			unsigned int drv_data;
			double       drive_val;

			if (is_cal)
			{
				double	lsb_val = LTXC::PHX_GX1::SEG1::STG::DRL_REF_VAL_LSB;

				drv_data  = 0x400 * (point / 2) + 0x3FF * (point % 2);

				// The last term is the compensation of the double/integer coversion truncation.
				drive_val = lsb_val * drv_data - 1.40 + 10.0e-6;

			}
			else
			{
				if (is_vrf)
				{
					drive_val = start_point + delta_val * point;
				}
				else
				{
					drive_val = *(test_points + point);
				}
			}

			switch(driver_type)
			{
				case LEVEL_VIH:
				default:
					// DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::DRH_REF, drv_data, verbose, 500);
					DIGITAL.SetVih(allPinlist, drive_val);
					// GenericDlog::DLog(50000, "CWLEE Test point 12", 0, 0, 0, U_INT, "", 0, 0);
#					if (DISPLAY_DIFF_DRIVER_AND_SETTING)
					if (is_cal)
					{
						UnsignedS1D readback(iPins.GetNumPins(), 0);
						DcvUtils::RegRead(iPins, LTXC::PHX_GX1::SEG1::STG::DRH_REF, readback, verbose);
						int index = 0;
			    		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int			slot_id = pinIter->GetBoardSlot();
							int			chan_id = pinIter->GetBoardChannel();
							if (readback[index] != drv_data)
							{
								printf("VIH Slot=%d chan=%d reading=%X expect=%X\n", slot_id, chan_id, readback[index], drv_data);
								index++;
							}
						}
					}
#					endif 	// DISPLAY_DIFF_DRIVER_AND_SETTING
					break;
				case LEVEL_VIL:
					// DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::DRL_REF, drv_data, verbose, 500);
					DIGITAL.SetVil(allPinlist, drive_val);
#					if (DISPLAY_DIFF_DRIVER_AND_SETTING)
					if (is_cal)
					{
						UnsignedS1D readback(iPins.GetNumPins(), 0);
						DcvUtils::RegRead(iPins, LTXC::PHX_GX1::SEG1::STG::DRL_REF, readback, verbose);
						int index = 0;
			    		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int			slot_id = pinIter->GetBoardSlot();
							int			chan_id = pinIter->GetBoardChannel();
							if (readback[index] != drv_data)
							{
								printf("VIL Slot=%d chan=%d reading=%X expect=%X\n", slot_id, chan_id, readback[index], drv_data);
								index++;
							}
						}
					}
#					endif 	// DISPLAY_DIFF_DRIVER_AND_SETTING
					break;
				case LEVEL_VTT:
					// DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::STG::VTERM_REF, drv_data, verbose, 500);
					DIGITAL.SetVref(allPinlist, drive_val);
#					if (DISPLAY_DIFF_DRIVER_AND_SETTING)
					if (is_cal)
					{
						UnsignedS1D readback(iPins.GetNumPins(), 0);
						DcvUtils::RegRead(iPins, LTXC::PHX_GX1::SEG1::STG::VTERM_REF, readback, verbose);
						int index = 0;
			    		for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
						{
							int			slot_id = pinIter->GetBoardSlot();
							int			chan_id = pinIter->GetBoardChannel();
							if (readback[index] != drv_data)
							{
								printf("VTT Slot=%d chan=%d reading=%X expect=%X\n", slot_id, chan_id, readback[index], drv_data);
								index++;
							}
						}
					}
#					endif 	// DISPLAY_DIFF_DRIVER_AND_SETTING
					break;
			} 

			// Turns driver on and force data 1
			// DcvUtils::RegWrite(iPins, LTXC::PHX_GX1::SEG1::PE::TGFMT, 0xFC00, verbose, 500); 

			// Cofirm the ADC & level are not busy (1200uS)
			bool status = dcv_util->checkLevAdcBusy(iPins);
			if (status == false)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"ADC is busy, measurements are not trustable.", "");
			}
			if (driver_mode == 0)
			{
				MicroSecDelay::wait(800);
			}
			else
			{
				MicroSecDelay::wait(500);
			}

			FloatS timeout(0.1);
			VI.SetTimeout(timeout);
			VI.SetMeasureSamples(allPinlist, SAMPLE_COUNT);
			VI.SetMeasureMethod(MEASURE_SERIAL);

			// GenericDlog::DLog(50000, "CWLEE Test point 13", 0, 0, 0, U_INT, "", 0, 0);
			VI.StartMeasure(allPinlist, VI_MEASURE_V, VI_MEASURE_AVERAGE);
			// GenericDlog::DLog(50000, "CWLEE Test point 14", 0, 0, 0, U_INT, "", 0, 0);

			VI.ReadMeasureAverage(allPinlist, pmu_meas0, drive_val);

			vec_index = 0;
	    	for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter)
			{
				int			slot_id = pinIter->GetBoardSlot();
				int			chan_id = pinIter->GetBoardChannel();
				bool		check;
				char		message2[128];

				if (is_cal)
				{
					sprintf(message2, "Measurement of seg %d:point %d", point/2, point%2);
					check = GenericDlog::DLog(test_id + point * 4, slot_id, chan_id,
												pmu_meas0[SITE_1][vec_index], drive_val,
												meas_offset_lo, meas_offset_hi,
   				 								DCV::DLOG_SCALE_AUTO,
												DCV::DLOG_UNIT_VOLT, message2);
					switch(driver_type)
					{
						case LEVEL_VIH:
						default:
							if (driver_mode == 0)
							{
	       						data_vih_hv.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vih_hv.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vih_hv.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vih_hv.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vih_hv.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);

							}
							else if (driver_mode == 1)
							{
	       						data_vih_hs.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vih_hs.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vih_hs.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vih_hs.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vih_hs.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							else
							{
	       						data_vih_ss.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vih_ss.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vih_ss.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vih_ss.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vih_ss.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);

	       						data_vih_ssu.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vih_ssu.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vih_ssu.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vih_ssu.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vih_ssu.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							break;
						case LEVEL_VIL:
							if (driver_mode == 0)
							{
	       						data_vil_hv.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vil_hv.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vil_hv.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vil_hv.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vil_hv.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							else if (driver_mode == 2)
							{
	       						data_vil_ss.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vil_ss.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vil_ss.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vil_ss.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vil_ss.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);

	       						data_vil_ssu.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vil_ssu.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vil_ssu.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vil_ssu.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vil_ssu.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							else
							{
	       						data_vil_hs.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vil_hs.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vil_hs.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vil_hs.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vil_hs.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							break;
						case LEVEL_VTT:
							if (driver_mode == 0)
							{
	       						data_vtt_hv.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vtt_hv.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vtt_hv.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vtt_hv.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vtt_hv.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							else if (driver_mode == 2)
							{
	       						data_vtt_ss.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vtt_ss.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vtt_ss.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vtt_ss.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vtt_ss.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);

	       						data_vtt_ssu.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vtt_ssu.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vtt_ssu.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vtt_ssu.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vtt_ssu.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							else
							{
	       						data_vtt_hs.pinInfoStatusData1D[vec_index].slot   = slot_id;
	       						data_vtt_hs.pinInfoStatusData1D[vec_index].chNum  = chan_id;
		  						data_vtt_hs.pinInfoStatusData1D[vec_index].isPass &= check;
	       						data_vtt_hs.pinInfoStatusData1D[vec_index].expect1D.push_back(drive_val);
		  						data_vtt_hs.pinInfoStatusData1D[vec_index].meas1D.push_back(pmu_meas0[SITE_1][vec_index]);
							}
							break;
					}
				}
				else
				{
					double	ulim;
					double	llim;
          //   verify  and HV mode and (less than 0 or bigger than 4)
					if ((is_vrf) && (driver_mode == 0) && ((drive_val < 0.0) || (drive_val > 4.0)))
					{
						ulim = drive_val +  fabs(drive_val) * hi_lo_meas_percent_hi + hi_lo_meas_offset_hi;
						llim = drive_val +  fabs(drive_val) * hi_lo_meas_percent_lo + hi_lo_meas_offset_lo;
					}
					else
					{
						ulim = drive_val +  fabs(drive_val) * meas_percent_hi + meas_offset_hi;
						llim = drive_val +  fabs(drive_val) * meas_percent_lo + meas_offset_lo;
					}

					snprintf(message2, sizeof(message2), "%s Measurement", message);

					check = GenericDlog::DLog(test_id + point * 2, slot_id, chan_id, 
											pmu_meas0[SITE_1][vec_index],
											drive_val, llim, ulim,
   				 							// CWLEE : Restore after complere DCV::DLOG_SCALE_AUTO,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_VOLT, message2);
				}
				vec_index++;

				status &= check;
			}

		}

		GX1DcvUtil::setPpmuComp(iPins, false, false);
		VI.Disconnect(allPinlist);

		dcv_util->powerOnDriver(iPins, false, driver_mode);

		// Set driver back to 0.0V
		DIGITAL.SetVih(allPinlist,  0.0);
		DIGITAL.SetVil(allPinlist,  0.0);
		DIGITAL.SetVref(allPinlist, 0.0);

		// Disconnect driver from DUT
		DIGITAL.SetInstrumentMode(allPinlist, "GX1:PWRMODE:HIVOLTAGE");
		DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(allPinlist, DIGITAL_LD_MODE_OFF);
		DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);

		// Deselect ADC measure target
		dcv_util->selectAdcMeasTarget(iPins, DriverToAdc, NO_CONNECTION,
                                           	 DriverToAdc, NO_CONNECTION);

		if (is_cal)
		{
			switch(driver_type)
			{
				case LEVEL_VIH:
				default:
					if (driver_mode == 0)
					{
						data_vih_hv.GX1CalcAndStoreCal(test_id + 600);
						// data_vih_hv.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vih_hv.pinInfoStatusData1D[n].expect1D.clear();
							data_vih_hv.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vih_hv.pinInfoStatusData1D.clear();
					}
					else if (driver_mode == 2)
					{
						data_vih_ss.GX1CalcAndStoreCal( test_id + 600, 0);
						data_vih_ssu.GX1CalcAndStoreCal(test_id + 600, 1);
						
						// Write to H/W
						// gx1SuppRef.updateCal(iPins, 2, GX1DcvUtil::VIH_CALS);

						// data_vih_hs.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vih_ss.pinInfoStatusData1D[n].expect1D.clear();
							data_vih_ss.pinInfoStatusData1D[n].meas1D.clear();
	   	 					data_vih_ssu.pinInfoStatusData1D[n].expect1D.clear();
							data_vih_ssu.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vih_ss.pinInfoStatusData1D.clear();
						data_vih_ssu.pinInfoStatusData1D.clear();
					}
					else
					{
						data_vih_hs.GX1CalcAndStoreCal(test_id + 600);
						// data_vih_hs.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vih_hs.pinInfoStatusData1D[n].expect1D.clear();
							data_vih_hs.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vih_hs.pinInfoStatusData1D.clear();
					}
					break;
				case LEVEL_VIL:
					if (driver_mode == 0)
					{
						data_vil_hv.GX1CalcAndStoreCal(test_id + 600);
						// data_vil_hv.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vil_hv.pinInfoStatusData1D[n].expect1D.clear();
							data_vil_hv.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vil_hv.pinInfoStatusData1D.clear();
					}
					else if (driver_mode == 2)
					{
						data_vil_ss.GX1CalcAndStoreCal( test_id + 600, 0);
						data_vil_ssu.GX1CalcAndStoreCal(test_id + 600, 1);

						// Write to H/W
						// gx1SuppRef.updateCal(iPins, 2, GX1DcvUtil::VIL_CALS);

						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vil_ss.pinInfoStatusData1D[n].expect1D.clear();
							data_vil_ss.pinInfoStatusData1D[n].meas1D.clear();
	   	 					data_vil_ssu.pinInfoStatusData1D[n].expect1D.clear();
							data_vil_ssu.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vil_ss.pinInfoStatusData1D.clear();
						data_vil_ssu.pinInfoStatusData1D.clear();

					}
					else
					{
						data_vil_hs.GX1CalcAndStoreCal(test_id + 600);
						// data_vil_hs.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vil_hs.pinInfoStatusData1D[n].expect1D.clear();
							data_vil_hs.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vil_hs.pinInfoStatusData1D.clear();

					}
					break;
				case LEVEL_VTT:
					if (driver_mode == 0)
					{
						data_vtt_hv.GX1CalcAndStoreCal(test_id + 600);
						// data_vtt_hv.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vtt_hv.pinInfoStatusData1D[n].expect1D.clear();
							data_vtt_hv.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vtt_hv.pinInfoStatusData1D.clear();
					}
					else if (driver_mode == 2)
					{
						data_vtt_ss.GX1CalcAndStoreCal( test_id + 600, 0);
						data_vtt_ssu.GX1CalcAndStoreCal(test_id + 600, 1);

						// Write to H/W
						gx1SuppRef.updateCal(iPins, 2, GX::GXDigitalSupport::VTT_CALS);

						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vtt_ss.pinInfoStatusData1D[n].expect1D.clear();
							data_vtt_ss.pinInfoStatusData1D[n].meas1D.clear();
	   	 					data_vtt_ssu.pinInfoStatusData1D[n].expect1D.clear();
							data_vtt_ssu.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vtt_ss.pinInfoStatusData1D.clear();
						data_vtt_ssu.pinInfoStatusData1D.clear();
					}
					else
					{
						data_vtt_hs.GX1CalcAndStoreCal(test_id + 600);
						// data_vtt_hs.GX1SaveCalToFile();
						for (int n = 0; n < iPins.GetNumPins(); n++)
						{
	   	 					data_vtt_hs.pinInfoStatusData1D[n].expect1D.clear();
							data_vtt_hs.pinInfoStatusData1D[n].meas1D.clear();
						}
						data_vtt_hs.pinInfoStatusData1D.clear();
					}
					break;
			}
		}
	}

	gx1SuppRef.useCalMode(iPins, 0);  // Temp function

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif

	if (is_vrf)
	{
		if (driver_mode == 2)
		{
			gx1SuppRef.updateCal(iPins, 1);
		}
	}

#if (0) // CWLEE
    GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 1, "Before swap the cal data", "");
    gx1SuppRef.updateCal(iPins, 2, GX1DcvUtil::ALL_CALS);
    GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 1, "After swap the cal data", "");
    gx1SuppRef.updateCal(iPins, 1, GX1DcvUtil::ALL_CALS);
    GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 1, "Restore the cal data to normal super speed", "");
#endif // CWLEE
            
    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}

void GX1_DriveLevelCal::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
