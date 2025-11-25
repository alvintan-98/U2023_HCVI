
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
// Module: GX1_MeasureCurrentCal.cpp
//
// Purpose: Do PPMU measure current calibration.
//
// History:
//          04/29/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/UTLPropertyManager.h"
#include "GX1_MeasureCurrentCal.h"                              // Class definition (must be first #include)
#include "dev/PinGroupFilter.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"                 // isSimMode()
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "core/testerbus/resource/SlotRsrcIter.h"

#include <math.h>

#define ALPHA_CHIP_ENABLE			0
#define	DRIVER_VALIDATION_DISABLE	1

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace DCV::GX1;
using namespace PHX_GX1;
using namespace UTL;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;

static const	int	MEASURE_CURRENT_CHK_TEST_POINTS = 4;
static const	int	MEASURE_CURRENT_CAL_TEST_POINTS = 5;
static const	int NUM_SAMPLES						= 100;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_MeasureCurrentCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("I_Range",				range);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",		vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",		vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",		vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",				verbose);
}

void
GX1_MeasureCurrentCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("I_Range",				range);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",		vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",		vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",		vrf_point_count);
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",				verbose);
}


//***********************************************************************************************
//* 1. Connect corresponding cal resistor to cal bus.
//* 2. Using VI driver to force the voltage V1 from PPMU.
//* 3. Using ADC to measure the voltage V2.
//* 4. expect current = V1 / Resistance; measure current = V2 / Resistance.
//***********************************************************************************************

//***********************************************************************************************
// MI cal and Verify  setup procedure, Version 2, (avoid divide by zero) -- From Howard Maassen
// 
// Variables used:
// 
// Rcal = the cal'ed value of the selected load resistor
//   eg. 
// 33.3xxx ohms for 50mA range
// 500.xxx ohms for 2mA range
// 8.06xxxk ohms for 200uA range
// 125.xxxk ohms for 20uA range
// 499.xxxl ohms for 2uA range
// Rf  = the resistance of the Force bus path, set to 50 ohms nominal
// ADC_offset = the zero volt erro of the ADc, nominally 0V
// V_offset is the nominal offset voltage at the common side of the load resistors, nominal 0V for positive current loads and +2.5V for negative current loads.
// I_target is the desired current load,  +35mA to -25mA
// V_target is the calculated Voltage needed across Rcal to produce I_target
// FV is the Force voltage used on the pin under test
// FV_adj is an adjustment to the nominal FV voltage that changes with the measurements.(nominally 0V)
// MV is the ADC voltage measured by the pin adjacent to the pin under test
// MI is the current measured by the ADC of the pin under test
// 
// Note, use ADC_MEAS_STIME = 100uS for all tests.  Use Number of sample =16
// 
// 
// To Create a specific current in the PMU., eg I_target...
// 
// 1. Connect  the appropriate resistor (eg 33.3 ohms for the 50mA range) to H/L sense,  and H force
// 
// 2. If the current is 0 or Positive,  Set V_offset=0V and ground CALR_common by opening K12 and closing K11 on the GX1 board.
//    If the current is Negative, set V_offset=2.5V and connect CALR_common to 2.5V by closing K12  and opening  K11 on the GX1 board.
// 
// 3. Route HF through to the Pin under test with the force bus on the Spear , (using register CALBUS_FRC and the appropriate segment Force relay register bit).
// 	  - Note that the  Spear force bus adds another  50 ohms or so to the path.
// 
// 4. Configure the pin under test for FV/MI in the desired range
// 	  -  Its Chan_Bus should be set for MI  (0x0303)
// 
// 5.  Calculate V_target - Rcal  * I_target.
// 	   Also initialize FV_adj to 0V
// 
// 6. Route the ADC of the adjacent pin to ground for an offset measurement  by ...
// 	  - Configure its pin for MV
// 	  - Open HS and LS connections on this Spear channel (register  ADCBUS_XCTR)
// 	  - Set Chan_Bus to 0C02 to connect both ADC inputs to PMU GND_REF
// 	  - Measure ADC ( no extra delay needed),  save value as "ADC_offset" 
// 
// 7.  Route MH of the ADC of the adjacent pin to the H sense bus using switch on the Spear and the appropriate segment sense relay
// 	  - Route ML of the ADC of the adjacent pin to the L sense bus switch on the Spear and the appropriate segment sense relay
// 	  - The Adjacent pin  Chan_Bus should be set to allow MV  between HS and LS  (Chan_Bus 0x0000  with appropriate ADCBUS_XCTRL settings)
// 	
// 8. Calculate FV = FV_adj + (Rf * I_target) + V_target +Voffset
// 	  - Force FV  on the Pin under test in FV/MI mode
// 
// Wait for not busy and (see chart) uS
// Irange               Settle Time
// +/-50mA                  500 uS
// +/-2mA                   500 uS
// +/-200uA                 500 uS
// +/-20uA                  5   mS
// +/-2uA                   35  mS
// ---------------------------------
// 9. Make an MV ADC measurement on the adjacent pin to find out how far off we are, ( error sources include Rf inaccuracies, FV errors, and DGS offsets)
// 
// 10. Calculate New FV_adj = FV_adj (previous) +   [V_target - (MV- ADC_offset)]*[(Rcal+Rf)/Rcal)]
// 
// 11. Calculate new FV  = FV_adj (new) + (Rf * I_target) + V_target +Voffset
// 	  - Force FV  on the Pin under test in FV/MI mode
// 
// Wait for not busy and (see chart) uS
// Irange               Settle Time
// +/-50mA                  125 uS
// +/-2mA                   125 uS
// +/-200uA                 125 uS
// +/-20uA                  600 uS
// +/-2uA                   3   mS
// -------------------------------------
// 12. Make an MV ADC measurement on the adjacent pin to find out how far off we are, ( error sources include Rf inaccuracies, FV errors, and DGS offsets)
// 
// 13. Calculate New FV_adj = FV_adj (previous) +   [V_target - (MV- ADC_offset)]*[(Rcal+Rf)/Rcal)]
// 
// 14. Calculate new FV  = FV_adj + (Rf * I_target) + V_target +Voffset
// 	   - Force FV  on the Pin under test in FV/MI mode
// -------------------------------------------
// 
// *** After 2 loops, error should be close to zero (the 2nd loop is only needed to compensate for a non-linear Rf )
// 
// Wait for not busy and (see chart) uS
// Irange               Settle Time
// +/-50mA                  125 uS
// +/-2mA                   125 uS
// +/-200uA                 125 uS
// +/-20uA                  600 uS
// +/-2uA                   3   mS
// 
// 15. Make the MI measurement
// 
//***********************************************************************************************

LTXC::DCVAPI::DiagStatus GX1_MeasureCurrentCal::Execute(const utl_IPinML& ipinml)
{
    bool		status			= true;
	bool		loadResDefaults = false;
	bool		is_cal			= false;
	bool		is_vrf			= false;
	bool		sim_mode;
	int			test_id			= 0;
	int			end_points;
	double		delta_point;
	double		start_point;
    unsigned const buflen = 128;
	char		dlogMsg[buflen];
	char		test_name[buflen];
	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int range_resistor[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT] =
				{
					ResistorHighConnect::CAL_RESISTOR_500K_OHM,
					ResistorHighConnect::CAL_RESISTOR_32K_OHM,
					ResistorHighConnect::CAL_RESISTOR_8K_OHM,
					ResistorHighConnect::CAL_RESISTOR_500_OHM,
					ResistorHighConnect::CAL_RESISTOR_33_OHM
				};

	// CWLEE: The checker test points have to be reviewed.
	double	chk_test_point_current[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT][MEASURE_CURRENT_CHK_TEST_POINTS] =
				{
					{-1.20e-6,	0.5e-6,	1.32e-6,	1.84e-6		},
					{-12.0e-6,	5.0e-6,	13.2e-6,	18.4e-6		},
					{-120.0e-6,	50e-6,	132.0e-6,	184.0e-6	},
					{-1.20e-3,	0.5e-3,	1.32e-3,	1.84e-3		},
					{-15.0e-3,	5.0e-3,	21.12e-3,	45.00e-3	},
				};

	double	cal_test_point_current[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT][MEASURE_CURRENT_CAL_TEST_POINTS] =
				{
					{-1.84e-6,	-1.32e-6,	0.0,	1.32e-6,	1.84e-6		},
					{-18.4e-6,	-13.2e-6,	0.0,	13.2e-6,	18.4e-6		},
					{-184.0e-6,	-132.0e-6,	0.0,	132.0e-6,	184.0e-6	},
					{-1.84e-3,	-1.32e-3,	0.0,	1.32e-3,	1.84e-3		},
					{-25.0e-3,	-10.00e-3,	0.0,	21.12e-3,	35.0e-3		},
				};

	double	test_range[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT] =
				{2.0e-6, 20.0e-6, 200.0e-6, 2.0e-3, 50.0e-3};
	double	range_lsb[GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT] =
				{ 30.5176e-12, 305.176e-12, 3.05176e-9, 30.5176e-9, 762.939e-9};

	int		res_map[5] = {0, 2, 3, 5, 7};
	double	default_res[5] = { 500000.0, 32000.0, 8000.0, 500.0, 33.0};

	double	ppmu_res[5] = { 250000.0, 25000.0, 2500.0, 250.0, 10.0};

	double expect_value = 0.00;
	double mi_offset_lo;
	double mi_offset_hi;
	double mi_percent_lo;
	double mi_percent_hi;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

	GetParams();


	DiagSupportLib::GetTaskLimits("MI_OFFSET",
		/* outputs  */ expect_value, mi_offset_lo, mi_offset_hi,
		/* defaults */ expect_value, mi_offset_lo, mi_offset_hi);
	DiagSupportLib::GetTaskLimits("MI_PERCENT",
		/* outputs  */ expect_value, mi_percent_lo, mi_percent_hi,
		/* defaults */ expect_value, mi_percent_lo, mi_percent_hi);

    GenericDlog::useRegistry(localRegistry);
	if(taskName.compare(0, 19, "Measure Current Cal") == 0)
	{
		sprintf(test_name, "Measure Current Cal ");
		end_points = MEASURE_CURRENT_CAL_TEST_POINTS;
		sprintf(dlogMsg, "Measure Current Cal for range");
		is_cal = true;
	}
	else if(taskName.compare(0, 19, "Measure Current Chk") == 0)
	{
		sprintf(test_name, "Measure Current Chk ");
		end_points = MEASURE_CURRENT_CHK_TEST_POINTS;
		sprintf(dlogMsg, "Measure Current Chk for range");
	}
	else if(taskName.compare(0, 19, "Measure Current Vrf") == 0)
	{
		sprintf(test_name, "Measure Current Vrf ");
		end_points = vrf_point_count;
		sprintf(dlogMsg, "Measure Current Vrf for range");
		start_point = vrf_min_point;
		delta_point = (vrf_max_point - vrf_min_point) / (vrf_point_count - 1);
		is_vrf = true;
#		if (ALPHA_CHIP_ENABLE)
		switch (range)
		{
			case 0: 
				mi_offset_hi =  0.00000012;
				mi_offset_lo = -0.00000012;
				break;
			case 1: 
				mi_offset_hi =  0.0000010;
				mi_offset_lo = -0.0000010;
				break;
			case 2: 
				mi_offset_hi =  0.000009;
				mi_offset_lo = -0.000009;
				break;
			case 3: 
				mi_offset_hi =  0.000020; // 0.00005
				mi_offset_lo = -0.000020;
				break;
			case 4: 
				mi_offset_hi =  0.020;
				mi_offset_lo = -0.020;
				vrf_min_point= -0.035;
				break;
		}
#		endif
	}

	char test_name2[buflen];
	char dlogMsg2[buflen];
	switch(range)
	{
		case 0: snprintf(test_name2, buflen, "%s(Range 2uA)",   test_name);
				snprintf(dlogMsg2,   buflen, "%s 2uA",          dlogMsg);
				break;
		case 1: snprintf(test_name2, buflen, "%s(Range 20uA)",  test_name);
				snprintf(dlogMsg2,   buflen, "%s 20uA",         dlogMsg);
				break;
		case 2: snprintf(test_name2, buflen, "%s(Range 200uA)", test_name);
				snprintf(dlogMsg2,   buflen, "%s 200uA",        dlogMsg);
				break;
		case 3: snprintf(test_name2, buflen, "%s(Range 2mA)",   test_name);
				snprintf(dlogMsg2,   buflen, "%s 2mA",          dlogMsg);
				break;
		case 4: snprintf(test_name2, buflen, "%s(Range 50mA)",  test_name);
				snprintf(dlogMsg2,   buflen, "%s 50mA",         dlogMsg);
				break;
	}
	strncpy(test_name, test_name2, buflen);
	strncpy(dlogMsg, dlogMsg2, buflen);
	GenericDlog::DLogTestTitle(test_name);

	sim_mode = TesterBusIf::isSimMode();

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(false);
#	endif

	PinML	allPins;
	utl_IPinML iPins;
	if (range < 3)
	{
		GX1DcvUtil::FiltBoardUnderTest(ipinml, GX1DcvUtil::LOW_CURRENT_FOR_BETA_SPEAR, allPins);
		iPins = UTL_GetInternalPinML(allPins);
		Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
		for (LTXC::Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
			int slot = sItr.getSlotId();
			Core::InstrCal *caldata = Core::InstrCal::findCalTable(slot);
			PHX_GX1::GX1BoardCalData *gx1CalData =
					dynamic_cast<PHX_GX1::GX1BoardCalData *>(caldata);
			if (gx1CalData == 0)
							COSMOS_THROW(Cosmos::RuntimeError, "GX1_MeasureCurrentCal", "Cannot obtain cal data instance.");

			gx1CalData->ppmu.mi.accessElement()[range].markForUpdate(CalData::Element::Inactive);
		}
	}
	else
	{
		iPins = ipinml;
   		allPins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	}

	//*****************************************************************************
	//* Get cal resistor values from calfile container for cal resistor values
	//*****************************************************************************

	typedef std::vector<double> resVal1D;
	std::map<int, resVal1D> resValMap;

	// Pick one channel per board for each loop
    PinGroupFilter filtGrp(iPins, MAX_CHANNELS_PER_BOARD);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());

    Cosmos::ConstArrayOfDouble defaultResVal;

    SlotIPinMLMap::iterator slotItr;

	if (sim_mode)
	{
		loadResDefaults = true;
	}

	//*******************************************************
	// Collect the values of cal resistors
	//*******************************************************
	double	rdata[RESISTOR_MAX][100];

	for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
	{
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
				rdata[resIdx][thisSlot] = defaultResVal[resIdx];
			}
			else
			{
				rdata[resIdx][thisSlot] = caldata.adcTransfer.resistor.accessElement()[resIdx].getD();
			}
		}
		loadResDefaults = false;
	}

	//***************************************************************************************
	//* Calibration starts
	//***************************************************************************************
#   if (0)
	for (int range = GX1DcvUtil::MEASURE_CURRENT_RANGE_2UA; 
			 range < GX1DcvUtil::MEASURE_CURRENT_RANGE_COUNT; range++)
#   else
	if (1)
#   endif
	{
		GX1PpmuMICalfactors data(range);

		data.SetRange(range);

		if (is_cal)
		{
			data.GX1InitCal(iPins); //initialize and load calfactors
			data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
		}

		// CWLEE : Set irnage when Measure ADC is used.
		dcv_util->setIRange(iPins, range);

		// Turn off driver and disable VTT
		DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
		DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_OFF);

		// Disconnect the driver for all channels
		DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

		for (int points = 0; points < end_points; points++)
		{
			double current_val;

			if (is_cal)
			{
				current_val = cal_test_point_current[range][points];
			}
			else if (is_vrf)
			{
				current_val = start_point + delta_point * points;
   				if (current_val > vrf_max_point)
				{
   					current_val = vrf_max_point;
				}
			}
			else
			{
				current_val = chk_test_point_current[range][points];
			}

			// 50 Ohms HF circuit resistance
			// Since we use remote sense, 50 Ohms should not be counted in

			if ((is_cal) || (is_vrf))
			{

			int	vec_index = 0;

			//********************************************************************
			// Assume that the paired channels are always selected 
			// There is one pair of channels selected per GX1 board.
			//********************************************************************
			for (int chan = 0; chan < MAX_CHANNELS_PER_BOARD; chan+=2)
			{
				// Pick two adjancent channels per board for each loop
    			PinGroupFilter	filtGrpBySlot_0(iPins, MAX_CHANNELS_PER_BOARD, chan);
    			PinGroupFilter	filtGrpBySlot_1(iPins, MAX_CHANNELS_PER_BOARD, chan + 1);

    			utl_IPinML		pinInfoGrpBySlot_1(filtGrpBySlot_1.PinMLGroup());
    			utl_IPinML		pinInfoGrpBySlot_0(filtGrpBySlot_0.PinMLGroup());

				int				pin_count = pinInfoGrpBySlot_0.GetNumPins();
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

				// CWLEE GX1DcvUtil::powerOnPmu(pin_test, true);	// Turn on power

				// 1. (Positive)Connect the appropriate cal resistor to H/L sense, H force and ground.
				//    (Negative)Connect the appropriate cal resistor to H/L sense, H force and 2.5V Ref.
				if (current_val >= 0.0)
				{
					dcv_util->connectResistorToCalBus(pin_test, range_resistor[range],
									ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
				}
				else
				{
					dcv_util->connectResistorToCalBus(pin_test, range_resistor[range],
									ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
				}
				hwc.usDelay().wait(reg.getTag(500).get());

				FloatM1D	curr_meas(pin_count, 0.0);
				FloatS1D	curr_data(pin_count, 0.0);

				for (int n1 = 0; n1 < 2; n1++)
				{
					PinML		pinlist_local;
					PinML		pinlist_remote;
    				utl_IPinML	pinMl_local;
    				utl_IPinML	pinMl_remote;

					if (n1 == 0)
					{
						pinMl_local		= pinInfoGrpBySlot_0;
						pinMl_remote	= pinInfoGrpBySlot_1;
						pinlist_local	= pins_0;
						pinlist_remote	= pins_1;
					}
					else
					{
						pinMl_local		= pinInfoGrpBySlot_1;
						pinMl_remote	= pinInfoGrpBySlot_0;
						pinlist_local	= pins_1;
						pinlist_remote	= pins_0;
					}

					int			counter		= pinlist_local.GetNumPins();
					FloatS1D	offset(counter, 0.0);
					FloatM1D	adc_offset(counter, 0.0);
					FloatM1D	v_target(counter, 0.0);
					FloatM1D	i_target(counter, current_val);
					FloatM1D	vforce_val(counter, 0.0);
					FloatM1D	rcal(counter, 0.0);
					FloatM1D	Rf(counter, 50.0);
					FloatM1D	mv_adc(counter, 0.0);
					FloatM1D	fv_adj(counter, 0.0);

					// Prepare the array for cal resistor vs. tested channel
					int		n2 = 0;
					for (PinMLIter pinMlItr = pinlist_local.Begin(); !pinMlItr.End(); ++pinMlItr)
					{
						PinML			pin_local		= *pinMlItr;
						utl_IPinML		pinml_local		= UTL_GetInternalPinML(pin_local);
	   					utl_IPinMLIter 	pinItr_local	= pinml_local.Begin();
						int				slot 			= pinItr_local->GetBoardSlot();

						rcal[SITE_1][n2] = rdata[res_map[range]][slot];
						n2++;
					}

					// 2. Route HF throug to the pin under test with the force bus on the Spear.
					// Connect CAL_F_? for first channel to cal resistor, close R16, R17 or R18.
					dcv_util->connectCalBusHfToCalResistor(pinMl_local, true);
					// Close switch E in the PE matrix, connect board CAL_FH to Spear CAL_FH. 
					dcv_util->connectSpearToCalBusForce(pinMl_local, true);
					// Close switch A in the PE matrix, connect Spear CAL_HF to tested channel ppmu.
					dcv_util->connectPpmuToPeCalBusFH(pinMl_local, true);

					// Set remote sense mode
					dcv_util->setRemoteSense(pinMl_local, true);
					dcv_util->setMvMi(pinMl_local,  1);	// MI
					dcv_util->setMvMi(pinMl_remote, 0);	// MV
					// Connect ADC to measure
					dcv_util->selectAdcMeasTarget(pinMl_local, PpmuToAdc, MI_OUTPUT, PpmuToAdc, PMU_2P25_REF);		// 0x0303

					// Calculate V = Cal_Resistor * I
					v_target = i_target * rcal;
				
					// Open switch C on remote channels
					dcv_util->connectPeCalBusSenseToAdc(pinMl_remote, false);
					// Open switch D on remote channels
					dcv_util->connectSpearToCalBusSense(pinMl_remote, false);
					// Connect ADC to measure on remote channels
					dcv_util->selectAdcMeasTarget(pinMl_remote, PpmuToAdc, PMU_MH_GND_REF, PpmuToAdc, PMU_GND_REF);		// 0x0C02
					
					bool  wait_status;

					// Record the voltage differneces between ground and DGS ground.
					dcv_util->readADCVoltageMeasure(pinMl_remote, NUM_SAMPLES, offset, 0.00, true);

					// Move data from FloatS1D to FloatM1D
					for (int m = 0; m < counter; m++)
					{
						adc_offset[SITE_1][m] = offset[m];
					}
					// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug point measure current", "");
					//******************************************************************************

					// 3. Configure the pin under test for FV/MI with remote sense on adjacent pin
					// Connect CAL_S_? for second channel from cal resistor, close R06, R07 or R08.
					dcv_util->connectCalBusSenseToCalResistor(pinMl_remote, true);
					// Connect switch C
					dcv_util->connectPeCalBusSenseToAdc(pinMl_remote, true);
					// Connect switc D for both CAL_MH and CAL_ML
					dcv_util->connectSpearToCalBusSense(pinMl_remote, true);

					dcv_util->selectAdcMeasTarget(pinMl_remote, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);	// 0x0000

					VI.ForceV(pinlist_local, 1.25);

					VI.SetMeasureIRange(pinlist_local, test_range[range]);
					VI.SetBandwidthV(pinlist_local, VI_COMP_MIN_OVERSHOOT, 100.0e-12);

					// PMU compensation setup
					if (range == GX1DcvUtil::MEASURE_CURRENT_RANGE_50MA)
					{
						dcv_util->setPpmuComp(pinMl_local, true, true);
					}
					else
					{
						dcv_util->setPpmuComp(pinMl_local, true, false);
					}

	    			VI.Connect(pinlist_local, VI_TO_DUT, VI_MODE_LOCAL);

					if (current_val < 0.0)
					{
						vforce_val = fv_adj + i_target * Rf + v_target + 2.5;
					}
					else
					{
						vforce_val = i_target * Rf + v_target;
					}

					VI.ForceV(pinlist_local, vforce_val);

					if (verbose)
					{
						int		index = 0;
						FloatS1D force_setting = vforce_val[SITE_1];
	    				for (utl_IPinMLIter pinIter(pinMl_local.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006001, slot_id, chan_id, 
											force_setting[index],
											force_setting[index], 
											force_setting[index] - 1.0,
											force_setting[index] + 1.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Force Voltage");
							index++;
						}
					}

					// Wait for Level & ADC is ready for measure
					wait_status = dcv_util->checkLevAdcBusy(pin_test);
					if (wait_status == false)
					{
						DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
											"Level is busy, measurements may not be trustable.", "");
					}
					if (range >=2)
					{
						hwc.usDelay().wait(reg.getTag(500).get());
					}
					else if (range == 1)
					{
						hwc.usDelay().wait(reg.getTag(5000).get());
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(35000).get());
					}

					FloatS1D	readings(counter);
					dcv_util->readADCVoltageMeasure(pinMl_remote, NUM_SAMPLES, readings, 0.002, true);

					if (verbose)
					{
						int		index = 0;
	    				for (utl_IPinMLIter pinIter(pinMl_remote.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006002, slot_id, chan_id, 
											readings[index],
											vforce_val[SITE_1][0],
											vforce_val[SITE_1][0] - 3.0,
											vforce_val[SITE_1][0] + 3.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Measure remote ADC");
							index++;
						}
					}

					// Move data from FloatS1D to FloatM1D
					for (int m = 0; m < counter; m++)
					{
						mv_adc[SITE_1][m] = readings[m];
					}

					fv_adj = fv_adj + (v_target - (mv_adc - adc_offset)) * ((rcal + Rf)/ rcal);
					if (current_val < 0.0)
					{
						vforce_val = fv_adj + (Rf * i_target) + v_target + 2.5;
					}
					else
					{
						vforce_val = fv_adj + (Rf * i_target) + v_target;
					}

					VI.ForceV(pinlist_local, vforce_val);

					if (verbose)
					{
						int		index = 0;
						FloatS1D force_setting = vforce_val[SITE_1];
	    				for (utl_IPinMLIter pinIter(pinMl_local.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006003, slot_id, chan_id, 
											force_setting[index],
											force_setting[index], 
											force_setting[index] - 1.0,
											force_setting[index] + 1.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Force Voltage with adjust");
							index++;
						}
					}

					// Wait for Level & ADC is ready for measure
					wait_status = dcv_util->checkLevAdcBusy(pin_test);
					if (wait_status == false)
					{
						DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
											"Level is busy, measurements may not be trustable.", "");
					}
					if (range >=2)
					{
						hwc.usDelay().wait(reg.getTag(125).get());
					}
					else if (range == 1)
					{
						hwc.usDelay().wait(reg.getTag(600).get());
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(3000).get());
					}

					dcv_util->readADCVoltageMeasure(pinMl_remote, NUM_SAMPLES, readings, 0.002, true);

					if (verbose)
					{
						int		index = 0;
	    				for (utl_IPinMLIter pinIter(pinMl_remote.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006004, slot_id, chan_id, 
											readings[index],
											vforce_val[SITE_1][0],
											vforce_val[SITE_1][0] - 3.0,
											vforce_val[SITE_1][0] + 3.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Measure remote ADC (Adjuested)");
							index++;
						}
					}

					// Move data from FloatS1D to FloatM1D
					for (int m = 0; m < counter; m++)
					{
						mv_adc[SITE_1][m] = readings[m];
					}

					fv_adj = fv_adj + (v_target - (mv_adc - adc_offset)) * ((rcal + Rf)/ rcal);
					if (current_val < 0.0)
					{
						vforce_val = fv_adj + (Rf * i_target) + v_target + 2.5;
					}
					else
					{
						vforce_val = fv_adj + (Rf * i_target) + v_target;
					}

					VI.ForceV(pinlist_local, vforce_val);

					if (verbose)
					{
						int		index = 0;
						FloatS1D force_setting = vforce_val[SITE_1];
	    				for (utl_IPinMLIter pinIter(pinMl_local.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006005, slot_id, chan_id, 
											force_setting[index],
											force_setting[index], 
											force_setting[index] - 1.0,
											force_setting[index] + 1.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Force Voltage with double adjusts");
							index++;
						}
					}


					// Wait for Level & ADC is ready for measure
					wait_status = dcv_util->checkLevAdcBusy(pin_test);
					if (wait_status == false)
					{
						DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
											"Level is busy, measurements may not be trustable.", "");
					}
					if (range >=2)
					{
						hwc.usDelay().wait(reg.getTag(125).get());
					}
					else if (range == 1)
					{
						hwc.usDelay().wait(reg.getTag(600).get());
					}
					else
					{
						hwc.usDelay().wait(reg.getTag(3000).get());
					}

					// 8. Make the MI measurement
					FloatS timeout(0.1);
					VI.SetTimeout(timeout);
					// VI.SetMeasureIRange(pinlist_local, test_range[range]);
					VI.SetMeasureSamples(pinlist_local,NUM_SAMPLES);  

					VI.StartMeasure(pinlist_local,VI_MEASURE_I,VI_MEASURE_AVERAGE);
					VI.ReadMeasureAverage(pinlist_local, curr_meas, current_val);
					curr_data = curr_meas[SITE_1];

					if (verbose)
					{
						int		index = 0;
	    				for (utl_IPinMLIter pinIter(pinMl_local.Begin()); !pinIter.End(); ++pinIter)
						{
							int		slot_id = pinIter->GetBoardSlot();
							int		chan_id = pinIter->GetBoardChannel();

							GenericDlog::DLog(15006006, slot_id, chan_id, 
											curr_data[index],
											i_target[SITE_1][0],
											i_target[SITE_1][0] - 1.0,
											i_target[SITE_1][0] + 1.0,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "Driver Measure Current local");
							index++;
						}
					}

					//==========================================================================================================

					int		index = 0;
	    			for (utl_IPinMLIter pinIter(pinMl_local.Begin()); !pinIter.End(); ++pinIter)
					{
						bool	data_check;
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						double	current_meas;
						double	expect_meas = current_val;
						double	u_lim = expect_meas + (fabs(expect_meas) * mi_percent_hi) + mi_offset_hi;
						double	l_lim = expect_meas + (fabs(expect_meas) * mi_percent_lo) + mi_offset_lo;

						current_meas = curr_data[index];

						data_check = GenericDlog::DLog(test_id + 10 + points  * 4,
										slot_id, chan_id,
										current_meas, expect_meas, l_lim, u_lim,
    									// DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, dlogMsg);
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, dlogMsg);
						if (is_cal)
						{
       						data.pinInfoStatusData1D[vec_index].slot = slot_id;
       						data.pinInfoStatusData1D[vec_index].chNum = chan_id;
    	   					data.pinInfoStatusData1D[vec_index].expect1D.push_back(expect_meas);
	  						data.pinInfoStatusData1D[vec_index].meas1D.push_back(current_meas);
	  						data.pinInfoStatusData1D[vec_index].isPass &= data_check;
						}

						status &= data_check;
						index++;
						vec_index++;
					}

					VI.ForceV(pinlist_local, 0.0);

					dcv_util->connectPpmuToPeCalBusFH(pinMl_local, false);
					dcv_util->connectSpearToCalBusForce(pinMl_local, false);
					dcv_util->connectCalBusHfToCalResistor(pinMl_local, false);
					dcv_util->connectCalBusSenseToCalResistor(pinMl_remote, false);
					// dcv_util->connectSpearCalMh(pinMl_remote, false);
					dcv_util->connectSpearToCalBusSense(pinMl_local, false);
					dcv_util->connectPeCalBusSenseToAdc(pinMl_remote, false);
					dcv_util->connectPpmuToPeCalBusSense(pinMl_remote, false);
					// CWLEE dcv_util->connectPpmuToPeCalBusSense(pinMl_local,  false);
					dcv_util->setRemoteSense(pinMl_local, false);
					// CWLEE dcv_util->doDutConnect(pinMl_local, true, false, false);
					// CWLEE dcv_util->doDutConnect(pinMl_remote, true, false, false);

					dcv_util->setPpmuComp(pinMl_local, false, true);

					VI.Disconnect(pinlist_local);
					VI.Disconnect(pinlist_remote);
					dcv_util->selectAdcMeasTarget(pinMl_local, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
					dcv_util->selectAdcMeasTarget(pinMl_remote, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

					hwc.usDelay().wait(reg.getTag(500).get());

				}	// for (n = 0; ...

				VI.Disconnect(allPins);
				hwc.usDelay().wait(reg.getTag(500).get());

				dcv_util->selectAdcMeasTarget(pin_test, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
				dcv_util->connectResistorToCalBus(pin_test, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
													ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
			}
			}
			else	// checker
			{
				for (int chan = 0; chan < MAX_CHANNELS_PER_BOARD; chan++)
				{
					// Pick one channel per board for each loop
    				PinGroupFilter	filtGrpBySlot(iPins, MAX_CHANNELS_PER_BOARD, chan);

    				utl_IPinML		pin_test(filtGrpBySlot.PinMLGroup());
					PinML 			pins	= UTL_GetPinMLFromPgid(pin_test.GetPgid());

					int				pin_count = pin_test.GetNumPins();
       	 			if (pin_count == 0) continue;	// Do not have pin in the group

					GX1DcvUtil::powerOnPmu(pin_test, true);	// Turn on power

					if (current_val >= 0.0)
					{
						dcv_util->connectResistorToCalBus(pin_test, range_resistor[range],
									ResistorLowForce::GND_RLY, ResistorLowSense::LOCAL_CALBUS);
					}
					else
					{
						dcv_util->connectResistorToCalBus(pin_test, range_resistor[range],
										ResistorLowForce::VREF_RLY, ResistorLowSense::LOCAL_CALBUS);
					}
					hwc.usDelay().wait(reg.getTag(1000).get());

					FloatM1D	curr_meas(pin_count, 0.0);
					FloatS1D	curr_data(pin_count, 0.0);

					// Close switch A in the PE matrix, connect Spear CAL_HF to tested channel ppmu.
					dcv_util->connectPpmuToPeCalBusFH(pin_test, true);
					// Close switch E in the PE matrix, connect board CAL_FH to Spear CAL_HF. 
					dcv_util->connectSpearToCalBusForce(pin_test, true);
					// Route HF throug to the pin under test with the force bus on the Spear.
					// Connect CAL_F_? for first channel to cal resistor, close R16, R17 or R18.
					dcv_util->connectCalBusHfToCalResistor(pin_test, true);

					// Configure the pin under test for FV/MI with remote sense on adjacent pin
					// Connect CAL_S_? for second channel from cal resistor, close R06, R07 or R08 and R15.
					dcv_util->connectCalBusSenseToCalResistor(pin_test, true);

					// Connect CAL_MH and CAL_ML
					dcv_util->connectSpearToCalBusSense(pin_test, true);	// Connect switch D
					dcv_util->connectPeCalBusSenseToAdc(pin_test, true);	// Connect switch C ???

					// Connect switch B
					dcv_util->connectPpmuToPeCalBusSense(pin_test, true);

					// FV on the pin under test for voltage needed to get the desired current.
					// Loop for one channel a time
					for (PinMLIter pinMlItr = pins.Begin(); !pinMlItr.End(); ++pinMlItr)
					{

						double			vforce;
						PinML			pin_local		= *pinMlItr;
						utl_IPinML		pinml_local		= UTL_GetInternalPinML(pin_local);
	    				utl_IPinMLIter 	pinItr_local	= pinml_local.Begin();
						int				slot 			= pinItr_local->GetBoardSlot();

						// Calculate vforce value for each channel
						vforce = current_val * (rdata[res_map[range]][slot] + 50.0);
						if (vforce < 0.0)
						{
							// In order to generate negative current, force voltage should be less than 2.5V.
							vforce = 2.5 + vforce;
						}

						VI.ForceV(pins, vforce);
					}

					VI.SetMeasureIRange(pins, test_range[range]);

					// PMU compensation setup
					if (range == GX1DcvUtil::MEASURE_CURRENT_RANGE_50MA)
					{
						dcv_util->setPpmuComp(pin_test, true, true);
					}
					else
					{
						dcv_util->setPpmuComp(pin_test, true, false);
					}

					VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 100.0e-12);
	    			VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

					hwc.usDelay().wait(reg.getTag(500).get());// This statement is required.

					FloatS timeout(0.1);
					VI.SetTimeout(timeout);
					VI.SetMeasureSamples(pins,NUM_SAMPLES);  
					// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug point 2 measure current", "");
					VI.StartMeasure(pins,VI_MEASURE_I,VI_MEASURE_AVERAGE);
					VI.ReadMeasureAverage(pins, curr_meas, current_val);
					// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Debug point 3 measure current", ""); // CWLEE
					curr_data = curr_meas[SITE_1];

					int		index = 0;
	    			for (utl_IPinMLIter pinIter(pin_test.Begin()); !pinIter.End(); ++pinIter)
					{
						bool	data_check;
						int		slot_id = pinIter->GetBoardSlot();
						int		chan_id = pinIter->GetBoardChannel();
						double	current_meas;
						double	expect_meas = current_val;
						double	u_lim = expect_meas + (fabs(expect_meas) * mi_percent_hi) + mi_offset_hi;
						double	l_lim = expect_meas + (fabs(expect_meas) * mi_percent_lo) + mi_offset_lo;

						current_meas = curr_data[index];

						data_check = GenericDlog::DLog(test_id + 10 + points  * 4,
										slot_id, chan_id,
										current_meas, expect_meas, l_lim, u_lim,
    									// DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, dlogMsg);
    									DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, dlogMsg);
						status &= data_check;
						index++;
					}

					VI.ForceV(pins, 0.0);
					hwc.usDelay().wait(reg.getTag(500).get());

					dcv_util->connectPpmuToPeCalBusFH(pin_test, false);
					dcv_util->connectSpearToCalBusForce(pin_test, false);
					dcv_util->connectCalBusHfToCalResistor(pin_test, false);
					dcv_util->connectCalBusSenseToCalResistor(pin_test, false);
					dcv_util->connectSpearToCalBusSense(pin_test, false);
					dcv_util->connectPeCalBusSenseToAdc(pin_test, false);

					dcv_util->setPpmuComp(pin_test, false, true);

					VI.Disconnect(pins);
					hwc.usDelay().wait(reg.getTag(500).get());
					GX1DcvUtil::powerOnPmu(pin_test, false);	// Turn off power
					dcv_util->selectAdcMeasTarget(pin_test, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
					dcv_util->connectResistorToCalBus(pin_test, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
													ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
					hwc.usDelay().wait(reg.getTag(500).get());
				}	// for (n = 0; ...
				VI.Disconnect(allPins);
			}
		}

		dcv_util->connectResistorToCalBus(iPins,
			ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
			ResistorLowForce::OPEN_RLY,
			ResistorLowSense::OPEN_RLY);

		if ((is_cal) && (!sim_mode))
		{
			data.GX1CalcAndStoreCal(0, range);
			// data.GX1SaveCalToFile();

			for (int n = 0; n < iPins.GetNumPins(); n++)
			{
	   	 		data.pinInfoStatusData1D[n].expect1D.clear();
				data.pinInfoStatusData1D[n].meas1D.clear();
			}
			data.pinInfoStatusData1D.clear();
		}
	}
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
	GX1DcvUtil::connectResistorToCalBus(iPins, ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
										ResistorLowForce::OPEN_RLY, ResistorLowSense::OPEN_RLY);
	GX1DcvUtil::setPpmuComp(iPins, false, false);
	GX1DcvUtil::setMvMi(iPins,  0);

#	if (DRIVER_VALIDATION_DISABLE)
	UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif

    return (status == true) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void GX1_MeasureCurrentCal::TaskCleanup(const utl_IPinML& Pins){
#	if (DRIVER_VALIDATION_DISABLE)
		UTL_PROPERTY_MANAGER::SetPropertyValidation(true);
#	endif
}
