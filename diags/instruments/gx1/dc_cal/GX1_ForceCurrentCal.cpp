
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
// Module: GX1_ForceCurrentCal.cpp
//
// Purpose: Do PPMU force current calibration.
//
// History:
//          04/24/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_ForceCurrentCal.h"
#include "dev/PinGroupFilter.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "libdiags/DcvUtils/DcvUtils.h"                         // for RegWrite
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf


#include <math.h>

#include "core/testerbus/resource/SlotRsrcIter.h"

#define	DISPLAY_EXECUTION_TIME		0
#define	DISPLAY_SEARCH_TOP_BOTTOM	0
#define	DUMP_ADC_MEAS_SLOT			-1	// CWLEE: Used to dump ADC_MEAS fifo for debugging length of waiting period 
										//        required to call readADCVoltageMeasure().
										//        This dump only allow to select one GX1 board.
										//        If DUMP_ADC_MEAS_SLOT = -1, the dump is turned off

// CWLEE: PPMU power off is in better shape at this time, we should turn on the power in the final version.
#define	PPMU_POWER_ON		0

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace UTL;
using namespace PHX_GX1;                                        // for MAX_CHANNELS_PER_BOARD
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

static const	int		FORCE_CURRENT_CAL_TEST_POINTS	= 64 * 2;	// 64 segments and 2 points per segment
static const	int		FORCE_CURRENT_CHK_TEST_POINTS	= 5;
static const	int		SAMPLE_COUNT_FOR_CAL			= 16;
static const	int		SAMPLE_COUNT_FOR_VRF			= 8;
static const	int		SAMPLE_COUNT_FOR_DUMP			= 1024;

static const	double	VAL_200UA_LSB					= 6.25e-9;
static const	double	VAL_2MA_LSB						= 62.5e-9;
static const	double	VAL_50MA_LSB					= 1.563e-6;

static const	int 	SETTING_200UA_IRANGE 			= 2;
static const	int 	SETTING_2MA_IRANGE 				= 3;
static const	int 	SETTING_50MA_IRANGE 			= 4;

static			int		verbose							= 0;

static const 	double FI_R0_LSB						=  6.25e-9;
static const 	double FI_R1_LSB						=  62.5e-9;
static const 	double FI_R2_LSB						=  1.563e-6;

static const 	double FI_R0_LOW_VALUE					= -204.8e-6;
static const 	double FI_R0_HIGH_VALUE					=  204.8e-6 - FI_R0_LSB;
static const 	double FI_R1_LOW_VALUE					= -2.048e-3;
static const 	double FI_R1_HIGH_VALUE					=  2.048e-3 - FI_R1_LSB;
static const 	double FI_R2_LOW_VALUE					= -25.0e-3;
static const 	double FI_R2_HIGH_VALUE					=  35.0e-3 - FI_R2_LSB;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_ForceCurrentCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("I_Range",          range);

   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",     vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",     vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",   vrf_point_count);
}

void
GX1_ForceCurrentCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("I_Range",          range);

   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",     vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",     vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",   vrf_point_count);
}


//****************************************************************************************
//* 1. Connect corresponding cal resistor R.
//* 2. Using VI driver to force current.
//* 3. Using ADC to measure voltage V.
//* 4. Calculate the real force current using V/R.
//****************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_ForceCurrentCal::Execute(const utl_IPinML& ipinml)
{
    bool		status			= true;
	bool		loadResDefaults = false;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	int			test_id			= 0;
	int			end_point;
	//int			irng_val;
	int			numSamples;

	unsigned const buflen = 128;
    char		message[64];
    char		dlogMsg[buflen];
    char		test_name[buflen];
	double *	test_points;
	double		start_point;
	double		delta_point;
	double		lsb;
	double		top_meas;
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	unsigned int range_resistor[GX1DcvUtil::FORCE_CURRENT_RANGE_COUNT] = {
		ResistorHighConnect::CAL_RESISTOR_8K_OHM,
		ResistorHighConnect::CAL_RESISTOR_500_OHM,
		ResistorHighConnect::CAL_RESISTOR_33_OHM
	};

	double	chk_test_points[GX1DcvUtil::FORCE_CURRENT_RANGE_COUNT][FORCE_CURRENT_CHK_TEST_POINTS] =
			{
				{-150.0e-6, -50.0e-6, 0.0, 100.0e-6, 150.0e-6 },
				{-1.5e-3,   -0.5e-3,  0.0, 1.0e-3,   1.5e-3   },
				{-25.0e-3,  -15.0e-3, 0.0, 15.0e-3,  25.0e-3  },
			};

	double	test_range[GX1DcvUtil::FORCE_CURRENT_RANGE_COUNT] = {200.0e-6, 2.0e-3, 50.0e-3};

	double expect_value = 0.00;
	double fi_offset_lo;
	double fi_offset_hi;
	double fi_percent_lo;
	double fi_percent_hi;

	int		cal_pnt_search_start_low;
	int		cal_pnt_search_start_high;

	double	cal_high_point;
	double	cal_low_point;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

    GenericDlog::useRegistry(localRegistry);

    GetParams();

	if(taskName.compare(0, 17, "Force Current Cal") == 0)
	{
		sprintf(test_name, "Force Current Cal ");
		sprintf(message, "FI Cal ");
		end_point = FORCE_CURRENT_CAL_TEST_POINTS;
		is_cal    = true;

		fi_percent_lo =  0.0;
		fi_percent_hi =  0.0;
		switch (range)
		{
			case 0: 
				fi_offset_lo  				= -0.00045;
				fi_offset_hi  				=  0.0005;
				cal_pnt_search_start_low	= 46;
				cal_pnt_search_start_high	= 94;
				cal_low_point				= FI_R0_LOW_VALUE;
				cal_high_point				= FI_R0_HIGH_VALUE;

				break;
			case 1:
				fi_offset_lo  				= -0.0052;
				fi_offset_hi  				=  0.005;
				cal_pnt_search_start_low	= 46;
				cal_pnt_search_start_high	= 94;
				cal_low_point				= FI_R1_LOW_VALUE;
				cal_high_point				= FI_R1_HIGH_VALUE;
				break;
			case 2:
				fi_offset_lo  				= -0.05;
				fi_offset_hi  				=  0.0605;
				cal_pnt_search_start_low	= 52;
				cal_pnt_search_start_high	= 90;
				cal_low_point				= FI_R2_LOW_VALUE;
				cal_high_point				= FI_R2_HIGH_VALUE;
				break;
		}
	}
	else if(taskName.compare(0, 17, "Force Current Chk") == 0)
	{
		sprintf(test_name, "Force Current Chk ");
		sprintf(message, "FI Chk ");
		end_point = FORCE_CURRENT_CHK_TEST_POINTS;

		fi_percent_lo = -1.5;
		fi_percent_hi =  1.5;
		switch (range)
		{
			case 0: 
				fi_offset_lo  = -0.0001;
				fi_offset_hi  =  0.0001;
				break;
			case 1:
				fi_offset_lo  = -0.001;
				fi_offset_hi  =  0.001;
				break;
			case 2:
				fi_offset_lo  = -0.02;
				fi_offset_hi  =  0.02;
				break;
		}
	}

	else if(taskName.compare(0, 17, "Force Current Vrf") == 0)
	{
		sprintf(test_name, "Force Current Vrf ");
		sprintf(message, "FI Vrf ");
		end_point	= vrf_point_count;
		start_point	= vrf_min_point;
		delta_point	= (vrf_max_point - vrf_min_point) / ( vrf_point_count - 1);
		is_vrf		= true;

		fi_percent_lo = -0.005;
		fi_percent_hi =  0.005;
		switch (range)
		{
			case 0: 
				fi_offset_lo  = -0.000002;
				fi_offset_hi  =  0.000002;
				break;
			case 1:
				fi_offset_lo  = -0.00002;
				fi_offset_hi  =  0.00002;
				break;
			case 2:
				fi_offset_lo  = -0.00050;
				fi_offset_hi  =  0.00050;
				break;
		}
	}

#	if (DUMP_ADC_MEAS_SLOT == -1)
	if (is_cal)
	{
		numSamples= SAMPLE_COUNT_FOR_CAL;
	}
	else
	{
		numSamples= SAMPLE_COUNT_FOR_VRF;
	}
#	else
	numSamples = SAMPLE_COUNT_FOR_DUMP;
#	endif

	char test_name2[buflen];
	switch (range)
	{
		case 0: snprintf(test_name2, buflen, "%s(Range 200uA)", test_name);
    			sprintf(dlogMsg, "%s(200uA)", message);
				lsb			= VAL_200UA_LSB;	
				//irng_val	= SETTING_200UA_IRANGE;
				top_meas	= 204.8e-6 - lsb;
				break;
		case 1: snprintf(test_name2, buflen, "%s(Range 2mA)",   test_name);
    			sprintf(dlogMsg, "%s(2mA)", message);
				lsb			= VAL_2MA_LSB;	
				//irng_val	= SETTING_2MA_IRANGE;
				top_meas	= 2.048e-3 - lsb;
				break;
		case 2: snprintf(test_name2, buflen, "%s(Range 50mA)",  test_name);
    			sprintf(dlogMsg, "%s(50mA)", message);
				lsb			= VAL_50MA_LSB;	
				//irng_val	= SETTING_50MA_IRANGE;
				top_meas	= 51.2e-3 - lsb;
				break;
	}
	strncpy(test_name, test_name2, buflen);

	DiagSupportLib::GetTaskLimits("FI_OFFSET",
		/* outputs  */ expect_value, fi_offset_lo, fi_offset_hi,
		/* defaults */ expect_value, fi_offset_lo, fi_offset_hi);
	DiagSupportLib::GetTaskLimits("FI_PERCENT",
		/* outputs  */ expect_value, fi_percent_lo, fi_percent_hi,
		/* defaults */ expect_value, fi_percent_lo, fi_percent_hi);

	GenericDlog::DLogTestTitle(test_name);

	bool sim_mode = TesterBusIf::isSimMode();

	int	range_resistor_map[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT] =
				{ 3, 5, 7};

	typedef std::vector<double> resVal1D;
	std::map<int, resVal1D> resValMap;

	PinML	allPinlist;
	utl_IPinML iPins;
	if (range < 1)
	{
		GX1DcvUtil::FiltBoardUnderTest(ipinml, GX1DcvUtil::LOW_CURRENT_FOR_BETA_SPEAR, allPinlist);
		iPins = UTL_GetInternalPinML(allPinlist);
		Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
		for (LTXC::Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
			int slot = sItr.getSlotId();
			Core::InstrCal *caldata = Core::InstrCal::findCalTable(slot);
			PHX_GX1::GX1BoardCalData *gx1CalData =
					dynamic_cast<PHX_GX1::GX1BoardCalData *>(caldata);
			if (gx1CalData == 0)
							COSMOS_THROW(Cosmos::RuntimeError, "GX1_ForceCurrentCal", "Cannot obtain cal data instance.");

			gx1CalData->ppmu.fi.accessElement()[range].markForUpdate(CalData::Element::Inactive);
		}

	}
	else
	{
		iPins = ipinml;
   		allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());
	}

	// Pick one channel per board for each loop
    PinGroupFilter	filtGrp(iPins, MAX_CHANNELS_PER_BOARD);
    SlotIPinMLMap	slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	if (sim_mode)
	{
		loadResDefaults = true;
	}
	//Get cal resistor values from calfile container for cal resistor values

	std::vector<double>			defaultResVal1D(RESISTOR_MAX, 0.0);//default Cal Resistor Values
      
	Cosmos::ConstArrayOfDouble 	defaultResVal;

	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	// SetTgmodeHiZ(iPins);

	UTL_SYSTEM::DisconnectAll();	// CWLEE

	// Collect the resistances of cal resistors of each slot from cal files
	int	slotIdx = 0;
	for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
	{
		resVal1D 	resTmp(RESISTOR_MAX, 0.0); //temporary storage
		int 		thisSlot = (*slotItr).first;
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
		PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(instr->getInstrInfo(),
												InstrCal::FIELD_CAL));
		if (loadResDefaults)
		{
			defaultResVal = caldata.adcTransfer.getDefaultResistor();
		}

		for(int resIdx = 0; resIdx < RESISTOR_MAX; resIdx++)
		{

			if(loadResDefaults)
			{
				// defaultResVal1D[resIdx] = defaultResVal[resIdx];
				resTmp[resIdx] = defaultResVal[resIdx];
			}
			else
			{
				resTmp[resIdx] = caldata.adcTransfer.resistor.accessElement()[resIdx].getD();
			}
		}
		loadResDefaults = false;
		resValMap[thisSlot] = resTmp;
		slotIdx++;
	}


	// The delay time for force current;
	int pnt_0_delay_time;
	int pnt_1_delay_time;
				
	switch (range)
	{
		case GX1DcvUtil::FORCE_CURRENT_RANGE_200UA:
		default:
			pnt_0_delay_time = 1000;
			pnt_1_delay_time = 200;
			break;
		case GX1DcvUtil::FORCE_CURRENT_RANGE_2MA:
			pnt_0_delay_time = 250;
			pnt_1_delay_time = 100;
			break;
		case GX1DcvUtil::FORCE_CURRENT_RANGE_50MA:
			pnt_0_delay_time = 500;
			pnt_1_delay_time = 100;
			break;
	}


	//***********************************************************************************
	//* Check/Calibration/Verify starts
	//***********************************************************************************
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	GX1DcvUtil::setMvMi(iPins, 0);		// MV

#if (0)
	for (int range = GX1DcvUtil::FORCE_CURRENT_RANGE_200UA; 
			 range < GX1DcvUtil::FORCE_CURRENT_RANGE_COUNT; range++)
#else
	if (1)
#endif
	{
		double		range_val = test_range[range];
		//double		cal_sim_seg;
		//double		cal_sim_base;

		int		resistor_connect = 0; // 0 : not connected; -1: vref used; +1: Ground used

		/*switch (range)
		{
			case GX1DcvUtil::FORCE_CURRENT_RANGE_200UA:
			default:
				cal_sim_seg  = 6.4e-6;
				cal_sim_base = 204.8e-6;
				break;
			case GX1DcvUtil::FORCE_CURRENT_RANGE_2MA:
				cal_sim_seg  = 64.0e-6;
				cal_sim_base = 2.048e-3;
				break;
			case GX1DcvUtil::FORCE_CURRENT_RANGE_50MA:
				cal_sim_seg  = 1.6e-3;
				cal_sim_base = 51.2e-3;
				break;
		}*/

		GX1PpmuFICalfactors data(range);

		if (is_cal)
		{
 			data.GX1InitCal(iPins);					//initialize and load calfactors
      		data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());

			// Compensation capacitors are also setup here
			// dcv_util->setIRange(iPins, irng_val);

			// Turn on FI
			DcvUtils::RegWrite(iPins, TG_PMU_CFG,
							TG_PMU_CFG_FI_FV_WE | TG_PMU_CFG_FI_FV, verbose, 500);

			// Turn on FI DAC power
			DcvUtils::RegWrite(iPins, DAC_PWRCTL,
        					DAC_PWRCTL_FI_ENA_WE | DAC_PWRCTL_FI_ENA, verbose, 500);
		}
		else if (!is_vrf)	// check
		{
			test_points = chk_test_points[range];
		}

#		if (DISPLAY_EXECUTION_TIME)
		Cosmos::CpuTickTime	exec_time;
#		endif

		int		vec_index  = 0;
		for (int chan = 0; chan < MAX_CHANNELS_PER_BOARD; chan++)
		{
#			if (DISPLAY_EXECUTION_TIME)
			{
				double my_time(Cosmos::CpuTickTime().time(exec_time));
				std::cout<<"Chan " << chan <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
			}
#			endif


			// Pick one channel of each board per loop
   			PinGroupFilter filtGrpBySlot(iPins, MAX_CHANNELS_PER_BOARD, chan);
   			utl_IPinML pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());

        	if (pinInfoGrpBySlot.GetNumPins() == 0) continue;	// Do no t have pin in the group

    		PinML pinlist = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());

			FloatM1D	current_range(pinInfoGrpBySlot.GetNumPins(), range_val);

#			if (PPMU_POWER_ON)
			GX1DcvUtil::powerOnPmu(pinInfoGrpBySlot, true);
#			endif
				
			// Connect PPMU FH to Spear local cal bus (Connect switch A)
			dcv_util->connectPpmuToPeCalBusFH(pinInfoGrpBySlot, true);

			// Connect CAL_MH, CAL_ML & CAL_FH between board cal bus and Spear loacal bus.
			dcv_util->connectSpearToCalBusSense(pinInfoGrpBySlot, true);	// Switch D
			dcv_util->connectSpearToCalBusForce(pinInfoGrpBySlot, true);	// Switch E

			// Connect board cal bus FH to cal resistors
			dcv_util->connectCalBusHfToCalResistor(pinInfoGrpBySlot, true);

			// Connect Board sense lines to cal resistors.
			dcv_util->connectCalBusSenseToCalResistor(pinInfoGrpBySlot, true);

			// Connect Spear MH & ML to ADC
			dcv_util->connectPeCalBusSenseToAdc(pinInfoGrpBySlot, true);		// Switch C

			// This settings might be redundant, but it will confirm no non-expected connection exist.
			// dcv_util->selectAdcMeasTarget(pinInfoGrpBySlot, PpmuToAdc, NO_CONNECTION,
            //                                                 PpmuToAdc, NO_CONNECTION);

			if (range == GX1DcvUtil::FORCE_CURRENT_RANGE_50MA)
			{
				GX1DcvUtil::setPpmuComp(pinInfoGrpBySlot, true, true);
			}
			else
			{
				GX1DcvUtil::setPpmuComp(pinInfoGrpBySlot, true, false);
			}
			VI.SetMeasureIRange(pinlist, test_range[range]);
			VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
			VI.Connect(pinlist, VI_TO_DUT, VI_MODE_LOCAL);
			// hwc.usDelay().wait(reg.getTag(500).get());

			BoolS1D   is_ground(pinInfoGrpBySlot.GetNumPins(), false);
			FloatS1D  voltage_meas0(pinInfoGrpBySlot.GetNumPins(), 0.0);
			FloatM1D  zero_force(pinInfoGrpBySlot.GetNumPins(),	0.0);
			FloatS1D  cal_low_zone_0(pinInfoGrpBySlot.GetNumPins(),	0.0);
			FloatS1D  cal_low_zone_1(pinInfoGrpBySlot.GetNumPins(),	0.0);
			FloatS1D  cal_high_zone_0(pinInfoGrpBySlot.GetNumPins(),	0.0);
			FloatS1D  cal_high_zone_1(pinInfoGrpBySlot.GetNumPins(),	0.0);

			if (is_cal)
			{
				// Since we starts from the low segment, the current value must be the negative value, 
				// we initialize the circuits to connect to VREF first.
				dcv_util->connectResistorToCalBus(pinInfoGrpBySlot, range_resistor[range], 
									ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
			}
			hwc.usDelay().wait(reg.getTag(500).get());

			// Avoid lock up problem
			if (is_cal)
			{
				DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, 0,	verbose, 500);
			}

			if (is_cal)
			{
				// Serach valid low segment
				bool	first_point = true;
				bool	found_point = false;
				for (int points = cal_pnt_search_start_low; points >= 0; points-=2)
				{
					int reg_val = ((points / 2) * 0x400) + ((points % 2) * 0x3FF) - 0x8000;
					double force_val = reg_val * lsb;
					reg_val   = reg_val & 0x0FFFF;

					// Force Current
				    VI.ForceI(pinlist, zero_force, current_range);
					DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, reg_val,	verbose, 500);
					VI.SetMeasureIRange(pinlist, test_range[range]);
					VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12); // CWLEE

					// Cofirm the ADC & level are not busy (2 mS)
					bool status = dcv_util->checkLevAdcBusy(pinInfoGrpBySlot);
					if (status == false)
					{
						DCV::GenericDlog::DLogFailMessage(-1, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
					}

					if (first_point)
					{
						hwc.usDelay().wait(reg.getTag(pnt_0_delay_time).get());
						first_point = false;
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(pnt_1_delay_time).get());
					}
	
					//bool ret_val;
					double	voltage_sim = force_val * DCV::GX1::cal_resistor[range_resistor_map[range]];
	    			/*ret_val =*/ dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim);

					int index = 0;
					bool	not_good = false;
		    		for (utl_IPinMLIter pinIter(pinInfoGrpBySlot.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						double	current_meas;

						cal_low_zone_0[index] = voltage_meas0[index];
						current_meas = voltage_meas0[index] / (resValMap.find(slot_id)->second[range*2+3]);

#						if (DISPLAY_SEARCH_TOP_BOTTOM)
						printf("Floor searching: index=%d point %d I=%f low_point_target=%f\n", index, points, current_meas, cal_low_point);
#						endif

						if (current_meas >= cal_low_point)
						{
							not_good = true;
							break;
						}
						index++;
					}
					if (not_good)
					{
						continue;
					}

					reg_val = (((points + 1) / 2) * 0x400) + (((points + 1) % 2) * 0x3FF) - 0x8000;
					force_val = reg_val * lsb;
					reg_val   = reg_val & 0x0FFFF;

					// Force Current
				    VI.ForceI(pinlist, zero_force, current_range);
					DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, reg_val,	verbose, 500);
					VI.SetMeasureIRange(pinlist, test_range[range]);
					VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12); // CWLEE

					// Cofirm the ADC & level are not busy (2 mS)
					status = dcv_util->checkLevAdcBusy(pinInfoGrpBySlot);
					if (status == false)
					{
						DCV::GenericDlog::DLogFailMessage(-1, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
					}

					hwc.usDelay().wait(reg.getTag(pnt_1_delay_time).get());
	
					voltage_sim = force_val * DCV::GX1::cal_resistor[range_resistor_map[range]];
	    			/*ret_val =*/ dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim);

					index = 0;
					not_good = false;
		    		for (utl_IPinMLIter pinIter(pinInfoGrpBySlot.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						double	current_meas;

						cal_low_zone_1[index] = voltage_meas0[index];
						current_meas = voltage_meas0[index] / (resValMap.find(slot_id)->second[range*2+3]);

#						if (DISPLAY_SEARCH_TOP_BOTTOM)
						printf("Floor searching: index=%d point %d I=%f low_point_target=%f\n", index, points + 1, current_meas, cal_low_point);
#						endif

						if (current_meas >= cal_low_point)
						{
							not_good = true;
							break;
						}
						index++;
					}
					if (not_good)
					{
						continue;
					}

					cal_pnt_search_start_low = points;
					found_point = true;
					break;
				}

				// Fail to find the low point fit to all the boards
				if (!found_point)
				{
					cal_pnt_search_start_low = 0;
				}

				dcv_util->connectResistorToCalBus(pinInfoGrpBySlot, range_resistor[range], 
									ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
				hwc.usDelay().wait(reg.getTag(500).get());

				// Search valid high segment
				first_point = true;
				found_point = false;
				for (int points = cal_pnt_search_start_high; points <= 126; points+=2)
				{

					int reg_val = ((points / 2) * 0x400) + ((points % 2) * 0x3FF) - 0x8000;
					double force_val = reg_val * lsb;
					reg_val   = reg_val & 0x0FFFF;

					// Force Current
				    VI.ForceI(pinlist, zero_force, current_range);
					DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, reg_val,	verbose, 500);
					VI.SetMeasureIRange(pinlist, test_range[range]);
					VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12); // CWLEE

					// Cofirm the ADC & level are not busy (2 mS)
					bool status = dcv_util->checkLevAdcBusy(pinInfoGrpBySlot);
					if (status == false)
					{
						DCV::GenericDlog::DLogFailMessage(-1, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
					}

					if (first_point)
					{
						hwc.usDelay().wait(reg.getTag(pnt_0_delay_time).get());
						first_point = false;
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(pnt_1_delay_time).get());
					}
	
					//bool ret_val;
					double	voltage_sim = force_val * DCV::GX1::cal_resistor[range_resistor_map[range]];
	    			/*ret_val =*/ dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim);

					int index = 0;
					bool	not_good = false;
		    		for (utl_IPinMLIter pinIter(pinInfoGrpBySlot.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						double	current_meas;

						cal_high_zone_0[index] = voltage_meas0[index];
						current_meas = voltage_meas0[index] / (resValMap.find(slot_id)->second[range*2+3]);

#						if (DISPLAY_SEARCH_TOP_BOTTOM)
						printf("Ceiling searching: index=%d point %d I=%f high_point_target=%f\n", index, points, current_meas, cal_high_point);
#						endif

						if (current_meas <= cal_high_point)
						{
							not_good = true;
							break;
						}
						index++;
					}
					if (not_good)
					{
						continue;
					}

					reg_val = (((points + 1) / 2) * 0x400) + (((points + 1) % 2) * 0x3FF) - 0x8000;
					force_val = reg_val * lsb;
					reg_val   = reg_val & 0x0FFFF;

					// Force Current
				    VI.ForceI(pinlist, zero_force, current_range);
					DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, reg_val,	verbose, 500);
					VI.SetMeasureIRange(pinlist, test_range[range]);
					VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12); // CWLEE

					// Cofirm the ADC & level are not busy (2 mS)
					status = dcv_util->checkLevAdcBusy(pinInfoGrpBySlot);
					if (status == false)
					{
						DCV::GenericDlog::DLogFailMessage(-1, TR_NO_INT, test_id,
								"ADC is busy, measurements may not be trustable.", "");
					}

					hwc.usDelay().wait(reg.getTag(pnt_1_delay_time).get());
	
					voltage_sim = force_val * DCV::GX1::cal_resistor[range_resistor_map[range]];
	    			/*ret_val =*/ dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim);

					index = 0;
					not_good = false;
		    		for (utl_IPinMLIter pinIter(pinInfoGrpBySlot.Begin()); !pinIter.End(); ++pinIter)
					{
						int		slot_id = pinIter->GetBoardSlot();
						double	current_meas;

						cal_high_zone_1[index] = voltage_meas0[index];
						current_meas = voltage_meas0[index] / (resValMap.find(slot_id)->second[range*2+3]);

#						if (DISPLAY_SEARCH_TOP_BOTTOM)
						printf("Ceiling searching: index=%d point %d I=%f high_point_target=%f\n", index, points + 1, current_meas, cal_high_point);
#						endif

						if (current_meas <= cal_high_point)
						{
							not_good = true;
							break;
						}
						index++;
					}
					if (not_good)
					{
						continue;
					}

					cal_pnt_search_start_high = points;
					found_point = true;
					break;
				}

				// Fail to find the high point fit to all the boards
				if (!found_point)
				{
					cal_pnt_search_start_high = 161;
				}
				dcv_util->connectResistorToCalBus(pinInfoGrpBySlot, range_resistor[range], 
									ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
				hwc.usDelay().wait(reg.getTag(500).get());
			}

			int			data_index;

			for (int points = 0; points < end_point; points++)
			{
				unsigned int 	fi_data;
				double 			force_val;

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<"Point " << points <<" Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				data_index = vec_index;

#				if (DISPLAY_EXECUTION_TIME)
				{
					double my_time(Cosmos::CpuTickTime().time(exec_time));
					std::cout<<"Before ForceI " <<"Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
				}
#				endif

				// If force current is positive current, ground the cal resistor low side.
				// If force current is negative current, connect the cal resistor low side 
				// to Vref/2.
				// In order to reduce the redundant relay settings, the previous relay conditions
				// will be checked to determine whether the resistor connection call is reqired.
				if (!is_cal)
				{
					if (is_vrf)
					{
						force_val = start_point + delta_point * points;
						if (force_val > vrf_max_point)
						{
							force_val = vrf_max_point;
						}
					}
					else	// check
					{
						force_val = *(test_points + points);
					}

					FloatM1D  current_force(pinInfoGrpBySlot.GetNumPins(), 	force_val);

					VI.ForceI(pinlist, current_force, current_range);
					VI.Gate(pinlist, VI_GATE_ON);
				}
				else
				{
					if ((points >= cal_pnt_search_start_low) || (points <= cal_pnt_search_start_high))
					{
						int reg_val = ((points / 2) * 0x400) + ((points % 2) * 0x3FF) - 0x8000;

						force_val = reg_val * lsb;
						reg_val   = reg_val & 0x0FFFF;

						// Force Current
				    	VI.ForceI(pinlist, zero_force, current_range);
						DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, reg_val,	verbose, 500);
						VI.SetMeasureIRange(pinlist, test_range[range]);
						VI.SetBandwidthV(pinlist, VI_COMP_MIN_OVERSHOOT, 100.0e-12); // CWLEE

					}
				}

				if (!is_cal)
				{
					if ((force_val >= 0.0) && (resistor_connect != 1))
					{
						dcv_util->connectResistorToCalBus(pinInfoGrpBySlot, range_resistor[range], 
											ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
						resistor_connect = 1;
					}
					else if ((force_val < 0.0) && (resistor_connect != -1))
					{
						dcv_util->connectResistorToCalBus(pinInfoGrpBySlot, range_resistor[range], 
											ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
						resistor_connect = -1;
					}
					hwc.usDelay().wait(reg.getTag(500).get());
				}

				if ((is_cal) && ((points < cal_pnt_search_start_low) || (points > cal_pnt_search_start_high)))
				{
					if ( points > cal_pnt_search_start_high)
					{
						if (points % 2)
						{
							voltage_meas0 = cal_high_zone_1;
						}
						else
						{
							voltage_meas0 = cal_high_zone_0;
						}
					}
					else
					if ( points < cal_pnt_search_start_low)
					{
						if (points % 2)
						{
							voltage_meas0 = cal_low_zone_1;
						}
						else
						{
							voltage_meas0 = cal_low_zone_0;
						}
					}
				}
				else
				{
					// Cofirm the ADC & level are not busy (2 mS)
					bool status = dcv_util->checkLevAdcBusy(pinInfoGrpBySlot);
					if (status == false)
					{
						DCV::GenericDlog::DLogFailMessage(-1, TR_NO_INT, test_id,
									"ADC is busy, measurements may not be trustable.", "");
					}
					hwc.usDelay().wait(reg.getTag(500).get());
#					if (DISPLAY_EXECUTION_TIME)
					{
						double my_time(Cosmos::CpuTickTime().time(exec_time));
						std::cout<<"After ForceI " <<"Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
					}
#					endif

					double	voltage_sim = force_val * DCV::GX1::cal_resistor[range_resistor_map[range]];

					// Never use driver to measure the voltage.
					// The driver will measure dut output voltage by default

					int delay_time;
				
					if ((is_cal) && (points != 0))
					{
						hwc.usDelay().wait(reg.getTag(pnt_1_delay_time).get());
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(pnt_0_delay_time).get());
					}
	
					bool ret_val;

					if (is_cal || is_vrf)
					{
	   		 			ret_val = dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim);
					}
					else
					{
	    				ret_val = dcv_util->readADCVoltageMeasure(pinInfoGrpBySlot, numSamples, voltage_meas0, voltage_sim, false);
					}

					if (!ret_val)
					{
						GenericDlog::DLogFailMessage(-1, TR_NO_INT, 0, "ADC failed to be triggered.", "");
					}
#					if (DISPLAY_EXECUTION_TIME)
					{
						double my_time(Cosmos::CpuTickTime().time(exec_time));
						std::cout<<"After ADC measure " <<"Execution time since exec_time is: "<< Cosmos::SecondsValue(my_time)<<std::endl;
					}
#					endif
				}
			
#				if (DUMP_ADC_MEAS_SLOT >= 0)
				if (is_cal || is_vrf)
				{
				if ((is_cal) && ((points >= cal_pnt_search_start_low) || (points <= cal_pnt_search_start_high)))
				{
					using namespace LTXC::PHX_GX1::SEG1::STG;
					int sign_bit = PMU_ADC_ADC ^ (PMU_ADC_ADC >> 1);
					int	slot = DUMP_ADC_MEAS_SLOT;
					DcvUtils::RegWrite(iPins, ADC_MEAS_P, 0, false, 0);
					double hi_lim, lo_lim;

					switch (range)
					{
						case 0:
							hi_lim =  0.0005;
							lo_lim = -0.0005;
							break;
						case 1:
							hi_lim =  0.005;
							lo_lim = -0.005;
							break;
						case 2:
							hi_lim =  0.150;
							lo_lim = -0.150;
							break;
					}
					for (int m = 0; m < numSamples; m++)
					{
						char	message[128];
						double	result;
						UnsignedS1D adcRawData(iPins.GetNumPins(), 0.0);

						DcvUtils::RegRead(iPins, ADC_MEAS, adcRawData, 0);
						for (int n = 0; n < 1; n++)
						{
							int data = (adcRawData[n] & PMU_ADC_ADC);
							if (data & sign_bit)
							{
								data |= (~PMU_ADC_ADC); // sign-extend
							}
							result = data * PMU_ADC_ADC_LSB;

							sprintf(message, "ADC check, point=%d sample=%d", points, m);
							GenericDlog::DLog(200 + range * 1000 + chan * 500 + points * 2, slot, chan, 
											result / (resValMap.find(slot)->second[range*2+3]), 0.0, lo_lim, hi_lim,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_AMP, message);
						}
					}
				}	// is_cal
				}
#				endif // DUMP_ADC_MEAS_SLOT

				// VI.Gate(pinlist, VI_GATE_OFF_LOZ);
				// VI.ForceI(pinlist, zero_force, current_range);

				int		index = 0;
	    		for (utl_IPinMLIter pinIter(pinInfoGrpBySlot.Begin()); !pinIter.End(); ++pinIter)
				{
					int		slot_id = pinIter->GetBoardSlot();
					int		chan_id = pinIter->GetBoardChannel();
					double	current_meas;
					double	current_meas_1;
					double	ulim;
					double	llim;
					bool	data_check;
					char	message2[256];

					ulim= force_val + (fabs(force_val) * fi_percent_hi) + fi_offset_hi;
					llim= force_val + (fabs(force_val) * fi_percent_lo) + fi_offset_lo;

					// printf("CWLEE Resistor=%f vol=%f\n", resValMap.find(slot_id)->second[range*2+3], voltage_meas0[index]);
					current_meas = voltage_meas0[index] / (resValMap.find(slot_id)->second[range*2+3]);
					if (is_cal)
					{
						// Switch the ground to VREF 2.5V -- CWLEE_0121
						if ((voltage_meas0[index] >= 0.000000) && (is_ground[index] == false))
						{
							int					pgid	= pinIter->GetPgid();
							UTL::PinML const &	isPinML	= UTL_GetPinMLFromPgid(pgid);
   		 					utl_IPinML 			isPin	= UTL_GetInternalPinML(isPinML);

							dcv_util->connectResistorToCalBus(isPin, range_resistor[range], 
												ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
							is_ground[index] = true;
							hwc.usDelay().wait(reg.getTag(500).get());
						}

						sprintf(message2, "Measurement of seg %d:point %d (%s)", (points / 2), (points % 2), dlogMsg);
						data_check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											current_meas, force_val, llim, ulim,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_AMP, message2);
	       				data.pinInfoStatusData1D[data_index].slot = slot_id;
	       				data.pinInfoStatusData1D[data_index].chNum = chan_id;
	       				data.pinInfoStatusData1D[data_index].expect1D.push_back(force_val);	// Don't care value
						if (current_meas > top_meas)
						{
		  					data.pinInfoStatusData1D[data_index].meas1D.push_back(top_meas);
						}
						else
						{
		  					data.pinInfoStatusData1D[data_index].meas1D.push_back(current_meas);
						}
		  				data.pinInfoStatusData1D[data_index].isPass &= data_check;
					}
					else
					{

						sprintf(message2, "Measurement of %s", dlogMsg);

						data_check = GenericDlog::DLog(test_id + points * 4, slot_id, chan_id, 
											current_meas, force_val, llim, ulim,
   				 							DCV::DLOG_SCALE_AUTO,
											DCV::DLOG_UNIT_AMP, message2);
					}


					status &= data_check;
					index++;
					data_index++;	// CWLEE
				}
				VI.Gate(pinlist, VI_GATE_OFF_LOZ);
				VI.ForceI(pinlist, zero_force, current_range);

			} 		// for (int points = 0; ....

			// Avoid lock up problem
			if (is_cal)
			{
				DcvUtils::RegWrite(pinInfoGrpBySlot, LTXC::PHX_GX1::SEG1::STG::PMU_FI_REF, 0,	verbose, 500);
			}

			vec_index = data_index;

			dcv_util->connectResistorToCalBus(
						pinInfoGrpBySlot,
						ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
						ResistorLowForce::OPEN_RLY,
						ResistorLowSense::OPEN_RLY);

			resistor_connect = 0;

#			if (PPMU_POWER_ON)
			GX1DcvUtil::powerOnPmu(pinInfoGrpBySlot, false);
#			endif

			VI.Disconnect(pinlist);
			hwc.usDelay().wait(reg.getTag(500).get());

			// Disconnect Board sense lines to cal resistors.
			dcv_util->connectCalBusSenseToCalResistor(pinInfoGrpBySlot, false);

			// Disconnect board cal bus FH to cal resistors
			dcv_util->connectCalBusHfToCalResistor(pinInfoGrpBySlot, false);

			// Disconnect PPMU to local cal bus
			dcv_util->connectPpmuToPeCalBusFH(pinInfoGrpBySlot, false);

			// Disconnect switch D & E
			dcv_util->connectSpearToCalBusSense(pinInfoGrpBySlot, false);
			dcv_util->connectSpearToCalBusForce(pinInfoGrpBySlot, false);

			// disconnect ADC
			dcv_util->connectPeCalBusSenseToAdc(pinInfoGrpBySlot, false);

			hwc.usDelay().wait(reg.getTag(200).get());

		} 			// for (int chan = 0; ...

		// Turn off FI
		DcvUtils::RegWrite(iPins, TG_PMU_CFG,
							TG_PMU_CFG_FI_FV_WE, verbose, 500);

		// Turn off FI DAC power
		DcvUtils::RegWrite(iPins, DAC_PWRCTL,
        					DAC_PWRCTL_FI_ENA_WE, verbose, 500);

		// This section is used to clean up the settings before exit
		GX1DcvUtil::setPpmuComp(iPins, false, false);
		VI.Disconnect(allPinlist);
		hwc.usDelay().wait(reg.getTag(500).get());

		// Disconnect DUT_CONNECT	-- CWLEE
		// dcv_util->doDutConnect(iPins, true, false, false);

		if ((is_cal) && (!sim_mode))
		{
			data.GX1CalcAndStoreCal(test_id + 128 * 4 + 100, range);


			for (int n = 0; n < iPins.GetNumPins(); n++)
			{
	   	 		data.pinInfoStatusData1D[n].expect1D.clear();
				data.pinInfoStatusData1D[n].meas1D.clear();
			}
			data.pinInfoStatusData1D.clear();
		}

	} 			// for (int range = ....

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
