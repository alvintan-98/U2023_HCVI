// This is an obsolete test.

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
// Module: GX1_AdcCal.cpp
//
// Purpose: Do ADC calibration.
//
// History:
//          03/28/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_AdcCal.h"                                         // Class definition (must be first #include)
#include "dev/PinGroupFilter.h"                                 // for PinGroupFilter
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"                 // for thctl_DcvPmu
#include "libdiags/phx_DcvMeter/phx_DcvMeter.h"                 // for phx_DcvMeter
#include "UDSDiagSupport.h"   						            // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                  			            // for GenericDlog::
#include "GX1_CalIDRegistry.h"                                  // testID registry
#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG access
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "XDB/Phoenix/derived/registers/THCTL.h"

static const int	ADC_SAMPLE_COUNT	= 30;
static const int	CAL_TEST_POINTS		= 2;
static const int	CHK_TEST_POINTS		= 3;
static const int	VRF_TEST_POINTS		= 3;
static const int	FIRST_THCTL_SLOT	= 30;
static const int	SECOND_THCTL_SLOT	= 62;

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;
using namespace UTL;
using namespace DCV::GX1;
using namespace LTXC::Core;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::THCTL::SEG2::THC;

void
GX1_AdcCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count", vrf_point_count);
}

void
GX1_AdcCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",   vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",   vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count", vrf_point_count);
}

//*****************************************************************************************
//* 1. Force voltage from THCTL and measure the voltage using DMM to get the accurate
//*    voltage readings.
//* 2. Connect ADC to the corresponding channels.
//* 3. Force voltage from THCTL and measure voltage using ADC.
//* 4. Calculate the gain and offset for the ADC.
//*****************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_AdcCal::Execute(const utl_IPinML& iPins)
{
    bool		status			= true;
	bool		sim_mode        = LTXC::Core::TesterBusIf::isSimMode();
	bool		is_vrf			= false;
	bool		is_cal			= false;

	int			index;
	int			count;						// test point counter
	int			test_id 		= 0;
	int			end_points;

	GX1DcvUtil *dcv_util		= GX1DcvUtil::getInstance();

	GX1ADCTransferCalfactors	adc_data;

	double	cal_test_points[CAL_TEST_POINTS]	= {-1.0, 5.0};
	double	chk_test_points[CHK_TEST_POINTS]	= {0.0, -1.0, 5.0};

	double	start_point;
	double	delta_point;
	double *test_points;

	double	expect_offset;
	double	low_offset;
	double	high_offset;
	double	expect_rate;
	double	low_rate;
	double	high_rate;

	char	message[128];

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	GenericDlog::useRegistry(localRegistry);

	verbose = 0;

	GetParams();

	DiagSupportLib::GetTaskLimits("ADC_OFFSET",
		/* outputs  */ expect_offset, low_offset, high_offset,
		/* defaults */ expect_offset, low_offset, high_offset);
	DiagSupportLib::GetTaskLimits("ADC_RATE",
		/* outputs  */ expect_rate, low_rate, high_rate,
		/* defaults */ expect_rate, low_rate, high_rate);

	if(taskName.compare("ADC Cal") == 0)
	{
		GenericDlog::DLogTestTitle("ADC Cal");
		is_cal = true;
		test_points = cal_test_points;
		end_points	= CAL_TEST_POINTS;
		sprintf(message, "ADC Cal");
	}
    else if(taskName.compare("ADC Chk") == 0)
	{
		GenericDlog::DLogTestTitle("ADC Chk");
		test_points = chk_test_points;
		end_points	= CHK_TEST_POINTS;
		sprintf(message, "ADC Chk");
	}
	else if(taskName.compare("ADC Vrf") == 0)
	{
		GenericDlog::DLogTestTitle("ADC Vrf");
		is_vrf = true;
		start_point = vrf_min_point;
		delta_point	= (vrf_max_point - vrf_min_point) / (vrf_point_count - 1);
		end_points	= vrf_point_count;
		sprintf(message, "ADC Verify");
	}

	// CWLEE : Temp use for Beta Spear environments
	GX1DcvUtil::tempTouchDacCtrl(iPins, 0x5544);

#if (0)
	if (!is_vrf)
	{
		dcv_util->applyPmuCorrection(iPins, false);
	}
	else
	{
		dcv_util->applyPmuCorrection(iPins, true);
	}
#endif

	//****************************************************************************
	//****************************************************************************
	//**               ADC calibration/verify section                           **
	//****************************************************************************
	//****************************************************************************

	//****************************************************************************
   	// There are two ADC per Spear, the first ADC connects to even channels
	// and the second ADC connects to odd channels.
	// Grab needed pin list to generate a IPinML list for ADC related test.
	//****************************************************************************
	// Select the first odd channel of each Spear for ADC0
	// Select the first even channel of each Spear for ADC1
	PinGroupFilter	filtEven(iPins, EvenPins);
	utl_IPinML		evenPins(filtEven.PinMLGroup());	// Channels 0, 2, 4, 8, ...
	PinGroupFilter	filtOdd(iPins, OddPins);
	utl_IPinML		oddPins(filtOdd.PinMLGroup());		// Channels 1, 3, 5, 7, ...

	PinGroupFilter	filtGrpBy8_0(evenPins, 8); 			// Grab the first channel of 4 even channels group, 0, 8, 16,...
	PinGroupFilter	filtGrpBy8_1(oddPins,  8); 			// Grab the first channel of 4 odd channels group, 1, 9, 17,...

	utl_IPinML 		pinInfoGrpBy8_0(filtGrpBy8_0.PinMLGroup());
	utl_IPinML 		pinInfoGrpBy8_1(filtGrpBy8_1.PinMLGroup());

	PinML 			allpins = UTL_GetPinMLFromPgid(iPins.GetPgid());
	PinML 			pins8_0 = UTL_GetPinMLFromPgid(pinInfoGrpBy8_0.GetPgid());
	PinML 			pins8_1 = UTL_GetPinMLFromPgid(pinInfoGrpBy8_1.GetPgid());

	PinML			pins;
	PinMLIter		pinMlItr;

	const Core::Resource rsrc8_0(pinInfoGrpBy8_0.GetFilteredTesterBusResource());
   	Core::HWContext &adc_hwc(Core::TesterBusIf().getThreadInfo() .getHWContext());
   	Core::Register	&reg(adc_hwc.getRegister());

	//********************************************************************************************
	// Intend to form a pin list in the channel ascending order, such as 0, 1, 8, 9, 16, 17, ...
	//********************************************************************************************
	for (pinMlItr = allpins.Begin(); !pinMlItr.End(); ++pinMlItr)
	{
		PinML	pin = *pinMlItr;
		if ((pin.HasIntersection(pins8_0)) || (pin.HasIntersection(pins8_1)))
		{
			pins += pin;
		}
	}
	// Convert it back to utl_IPinML data type
   	const utl_IPinML pin_adc = UTL_GetInternalPinML(pins);


	GX1DcvUtil::setMvMi(pin_adc, 0);		// Set to measure voltage

	// CWLEE_0427
	VI.Disconnect(allpins);
	DIGITAL.Disconnect(allpins, DIGITAL_DCL_TO_DUT);

	//********************************************************************************************
	// Prepare cal data
	//********************************************************************************************
	if (is_cal)
	{
   		adc_data.GX1InitCal(pin_adc); //initialize and load calfactors
   		//std::vector for slot, channel, test pass/fail results, and actual measurements
   		adc_data.pinInfoStatusData1D.assign(pin_adc.GetNumPins(), DCV::PinInfoStatusData());
	}

	FloatS1D	adc_meas(pin_adc.GetNumPins());	

	FloatS1D	adc_cal_gain(pin_adc.GetNumPins());
	FloatS1D	adc_cal_offset(pin_adc.GetNumPins());

	bool		dmm_ima0		= false;			// status of the connection between DMM and cage 0
	bool		dmm_ima1		= false;			// status of the connection between DMM and cage 1
	int			ima0_slot		= -1;				// one of the slots selected in cage 0
	int			ima1_slot		= -1;				// one of the slots selected in cage 1
   	int			slot;
	double		dmm_meas[2][end_points];			// real generic PMU voltage measured by DMM [cage][test_point]

	if (is_cal)
	{
		if (g_dcv_meter == 0)
		{
			g_dcv_meter = new phx_DcvMeter();
		}

   		// The DVM is required for calibration under non-simulation mode.
		if (!sim_mode)
		{
			int dmm_exist = g_dcv_meter->DVMPresent(FIRST_THCTL_SLOT, true, 0);

			if (dmm_exist != 1)
			{
				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
								"DMM must be connected for this calibration.", "");
				g_dcv_meter = 0;
				return DCVAPI::DIAGSTATUS_FAIL;
			}
			g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
										DcvMeter::DCVM_FAST_RATE, 0.0001);
		}

		// Disconnect all the innstruments from the cal bus
		UTL_SYSTEM::DisconnectAll();

		//*****************************************************************************
		// Using DVM to measure the real voltage outputs from THCTL voltage source.
		//*****************************************************************************
   		for(Core::SlotRsrcIter slotItr(rsrc8_0);!slotItr.atEnd();++slotItr)
		{
			double	vrange;
			int		cage;
			int		thc_slot;

			slot = slotItr.getSlotId();
			if (slot < FIRST_THCTL_SLOT)
			{
				if (ima0_slot != -1)	continue;
				cage		= 0;
				ima0_slot	= FIRST_THCTL_SLOT;
				thc_slot	= FIRST_THCTL_SLOT;
				g_pmu->init(slot);
				g_dcv_meter->ConnectDVMVoltage(slot, false);	// Using photo MOS to connect
				dmm_ima0 = true;
			}
			else if (slot > FIRST_THCTL_SLOT)
			{
				if (ima1_slot != -1)	continue;
				cage		= 1;
				ima1_slot	= SECOND_THCTL_SLOT;
				thc_slot	= SECOND_THCTL_SLOT;
				g_pmu->init(slot);
		
				// If the cage 0 is connected to DMM, disconnect it.
				if (dmm_ima0 == true)
				{
					g_dcv_meter->DisconnectDVM(ima0_slot);
					dmm_ima0 = false;
				}

				g_dcv_meter->ConnectDVMVoltage(slot, false);	// Using photo MOS to connect
				dmm_ima1 = true;
			}

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thc_slot));
			const unsigned int segment = 2;  // THC FPGA is in bus seg 2
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
			reg.setRegisterBus( regBus );
			hwc.usDelay().wait(reg.getTag(500).get());

			//*****************************************************************************************
			// Loop on the test points to record the real THCTL outputs for all three test points.
			//*****************************************************************************************
			for (count = 0; count < end_points; count++)
			{
				double	force_val = *(test_points + count);

				if (force_val >= 0)	vrange = 16.0;
				else				vrange = -16.0;

				g_pmu->force(slot, 1, force_val, vrange,
										10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		    	UTL_SYSTEMDIAG::SetVoltageForceConfig(thc_slot, force_val, vrange);

				g_pmu->close_relay_cal_bus(slot, 1);
				reg.setRegisterBus( regBus );
				hwc.usDelay().wait(reg.getTag(1000).get());

				g_pmu->gate_on(slot, 1);

#if (1)
				int		 loop = 0;
				while (1)
				{
            		unsigned int reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  thc_slot, 2, 0);
            		if (reg_data & TH_CSR_BSY2)
            		{
						if (loop >= 20)
						{
						
            	    		GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id + 200,  "", 
               	                     "DAC busy bit stays on when force is set.");
							break;
						}
						reg.setRegisterBus( regBus );
						hwc.usDelay().wait(reg.getTag(1000).get());

						loop++;
            		}
					else
					{
						break;
					}
				}
#endif
   				reg.setRegisterBus( regBus );
   				hwc.usDelay().wait(reg.getTag(500).get());

				// Measure the THCTL voltage sources using DVM
			   	g_dcv_meter->stable_meter_reading(dmm_meas[cage][count], 1.0e-6, DcvMeter::DCVM_RELATIVE,
										force_val);

				if (verbose)
				{
					GenericDlog::DLog(test_id + count * 5 + 2, slot, 0, 
											dmm_meas[cage][count], 
											force_val, force_val - 1.0, force_val + 1.0,
   				 							DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT, "DMM measurements");
				}

				g_pmu->gate_off(slot, 1);
				g_pmu->open_relay_cal_bus(slot, 1);
				reg.setRegisterBus( regBus );
				hwc.usDelay().wait(reg.getTag(50000).get());

			}
		}
		// Disconnect DVM from cal bus
		if (dmm_ima0)
		{
			g_dcv_meter->DisconnectDVM(ima0_slot);
		}
		if (dmm_ima1)
		{
			g_dcv_meter->DisconnectDVM(ima1_slot);
		}
		hwc.usDelay().wait(reg.getTag(500).get());

	}
	else
	{
   		for(Core::SlotRsrcIter slotItr(rsrc8_0);!slotItr.atEnd();++slotItr)
		{
			slot = slotItr.getSlotId();
			if (slot < FIRST_THCTL_SLOT)
			{
				if (ima0_slot != -1)	continue;
				ima0_slot	= FIRST_THCTL_SLOT;
				g_pmu->init(slot);
			}
			else if (slot > FIRST_THCTL_SLOT)
			{
				if (ima1_slot != -1)	continue;
				ima1_slot	= SECOND_THCTL_SLOT;
				g_pmu->init(slot);
			}
		}
	}

	//****************************************************************************
	// Starting ADC cal 
	//****************************************************************************

	// Connect cal bus to backplane for every selected Stinger boards.
	dcv_util->connectCalBusToBackplane(pin_adc, GX1DcvUtil::CAL_BUS_CONNECT);

	// Disconnect the selected cal resistor to the cal bus
	// TODO: Disconnect should be the default state ...
	// What is this really trying to accomplish?
	dcv_util->connectResistorToCalBus(pin_adc,
							ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY,
							ResistorLowSense::OPEN_RLY);


	dcv_util->connectSpearGroupToCalBus(pin_adc, true);

	// Disconnect PPMU from Spear local cal bus
	dcv_util->connectPpmuToPeCalBusSense(iPins, false); // Disconnect all ppmu
	// Connect ADC to Spear local cal bus
	dcv_util->connectPeCalBusSenseToAdc(pin_adc, true);
	// Connect Spear local cal bus to board cal bus
	dcv_util->connectSpearToCalBusSense(pin_adc, true);

	dcv_util->selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	// manually switch K22 (THCTL) to route HF to HS
	// manually switch K26 (THCTL) to route LF to LS
	if (ima0_slot != -1)
	{
       	UTL::SYSTEMDIAG.SetRelay(ima0_slot, "R_BHS_BHF", true);
       	UTL::SYSTEMDIAG.SetRelay(ima0_slot, "R_BLS_BLF", true);
	}
	if (ima1_slot != -1)
	{
       	UTL::SYSTEMDIAG.SetRelay(ima1_slot, "R_BHS_BHF", true);
       	UTL::SYSTEMDIAG.SetRelay(ima1_slot, "R_BLS_BLF", true);
	}

	// Bypass PMU calibration 
	dcv_util->applyPmuCorrection(pin_adc, false);

	const Core::Resource rsrc(pin_adc.GetFilteredTesterBusResource());
	test_id = 20;

	// Loop on test points
	for (count = 0; count < end_points; count++)
	{
		int		vec_index = 0;
		double	vrange;
		double	force_val;

		if (is_vrf)
		{
			force_val = start_point + delta_point * count;
		}
		else
		{
			force_val = *(test_points + count);
		}
		if (force_val >= 0)	vrange =  16.0;
		else				vrange = -16.0;

		double sim_adc_meas(force_val);

		// Force the voltage from THCTL0 to cal bus, if there is any GX1 board selected in the cage 0.
		if (ima0_slot != -1)
		{
			g_pmu->force(ima0_slot, 1, force_val, vrange,
									10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		    UTL_SYSTEMDIAG::SetVoltageForceConfig(ima0_slot, force_val, vrange);

			g_pmu->close_relay_cal_bus(ima0_slot, 1);
			hwc.usDelay().wait(reg.getTag(1000).get());

			g_pmu->gate_on(ima0_slot, 1);

			int		loop = 0;
			while (1)
			{
            	unsigned int reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  ima0_slot, 2, 0);
            	if (reg_data & TH_CSR_BSY2)
            	{
					if (loop >= 20)
					{
						
                		GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id + 200,  "THCTL_0", 
                                    "DAC busy bit stays on when force is set.");
						break;
					}
					Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ima0_slot));
					const unsigned int segment = 2;  // THC FPGA is in bus seg 2
					Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
					reg.setRegisterBus( regBus );
					hwc.usDelay().wait(reg.getTag(1000).get());

					loop++;
            	}
				else
				{
					break;
				}
			}

		}
		// Force the voltage from THCTL1 to cal bus, if there is any GX1 board selected in the cage 1.
		if (ima1_slot != -1)
		{
			g_pmu->force(ima1_slot, 1, force_val, vrange,
									10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		    UTL_SYSTEMDIAG::SetVoltageForceConfig(ima1_slot, force_val, vrange);

			g_pmu->close_relay_cal_bus(ima1_slot, 1);
			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ima1_slot));
			const unsigned int segment = 2;  // THC FPGA is in bus seg 2
			Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
			reg.setRegisterBus( regBus );
			hwc.usDelay().wait(reg.getTag(1000).get());
			g_pmu->gate_on(ima1_slot, 1);

			int		loop = 0;
			while (1)
			{
            	unsigned int reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_CSR,  ima1_slot, 2, 0);
            	if (reg_data & TH_CSR_BSY2)
            	{
					if (loop >= 20)
					{
						
                		GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id + 200,  "THCTL_1", 
                                    "DAC busy bit stays on when force is set.");
						break;
					}
					reg.setRegisterBus( regBus );
					hwc.usDelay().wait(reg.getTag(1000).get());

					loop++;
            	}
				else
				{
					break;
				}
			}
		}


		bool status = dcv_util->checkLevAdcBusy(pin_adc);
		if (status == false)
		{
			GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements are not trustable.", "");
		}
		hwc.usDelay().wait(reg.getTag(500).get());
		
		// Use ADC to measure the voltage on the bus, no cal factor applied.
		// How it works?
		// Use register ADV_MEAS_P to control the data location and use register ADC_MEAS to
		// read the measurements.
		if (is_cal)
		{
			// There is no obvious reason to say the readings are more stable, if we strobe ADC twice.
			// But it is the fact to stablize the results. please keep it until the root cause is found.
			// dcv_util->readADCVoltageMeasure(pin_adc, ADC_SAMPLE_COUNT, adc_meas, sim_adc_meas, false);
			hwc.usDelay().wait(reg.getTag(1000).get());
			dcv_util->readADCVoltageMeasure(pin_adc, ADC_SAMPLE_COUNT, adc_meas, sim_adc_meas, false);
		}
		else
		{
			dcv_util->readADCVoltageMeasure(pin_adc, ADC_SAMPLE_COUNT, adc_meas, sim_adc_meas, true);
		}

		// Turn off the generic PMU
		if (ima0_slot != -1)
		{
			g_pmu->open_relay_cal_bus(ima0_slot, 1);
		}
		if (ima1_slot != -1)
		{
			g_pmu->open_relay_cal_bus(ima1_slot, 1);
		}

		hwc.usDelay().wait(reg.getTag(50000).get());

		if (ima0_slot != -1)
		{
			g_pmu->gate_off(ima0_slot, 1);
			g_pmu->force(ima0_slot, 1, 0.0, force_val,
									10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		}
		if (ima1_slot != -1)
		{
			g_pmu->gate_off(ima1_slot, 1);
			g_pmu->force(ima1_slot, 1, 0.0, force_val,
									10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
		}
		hwc.usDelay().wait(reg.getTag(500).get());

		index	= 0;
		for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
		{
			int 	chan	= rItr.getInstrRelativeId();
			int 	slot	= rItr.getSlotId();
			bool	check;
		
			if (!is_cal)
			{
				check = GenericDlog::DLog(test_id + count * 5, slot, chan, 
											adc_meas[index], 
											force_val,
											force_val * (1 + low_rate)  + low_offset,
											force_val * (1 + high_rate) + high_offset,
   				 							// CWLEE : Restore after complere DCV::DLOG_SCALE_AUTO,
   				 							DCV::DLOG_SCALE_NONE,
											DCV::DLOG_UNIT_VOLT, message);
			}
			else
			{
				adc_data.pinInfoStatusData1D[vec_index].slot = slot;
				adc_data.pinInfoStatusData1D[vec_index].chNum = (chan / 8 * 2) + ((chan % 2)? 1: 0);
				adc_data.pinInfoStatusData1D[vec_index].meas1D.push_back(adc_meas[index]);
				std::stringstream dlogMessage;
				dlogMessage << message << ": ADC error at target " << force_val << "V";           

				if (slot < FIRST_THCTL_SLOT)
				{
					check = GenericDlog::DLog(100 + test_id + count * 5, slot, chan, 
											adc_meas[index] - dmm_meas[0][count], 
											expect_offset,
											low_offset,
											high_offset,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, dlogMessage.str().c_str());
					adc_data.pinInfoStatusData1D[vec_index].expect1D.push_back(dmm_meas[0][count]);
				}
				else
				{
					check = GenericDlog::DLog(100 + test_id + count * 5, slot, chan,
											adc_meas[index] - dmm_meas[1][count], 
											expect_offset,
											low_offset,
											high_offset,
											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, dlogMessage.str().c_str());
					adc_data.pinInfoStatusData1D[vec_index].expect1D.push_back(dmm_meas[1][count]);
				}
				adc_data.pinInfoStatusData1D[vec_index].isPass &= check;
			}
			status &= check;
			index++;
			vec_index++;
		}
	}	// for (count = 

	dcv_util->connectSpearGroupToCalBus(pin_adc, false);

	// Turn on PMU calibration 
	dcv_util->applyPmuCorrection(pin_adc, true);

	// Calculate gain and offset and put them into cal file
	if (is_cal)
	{
		adc_data.GX1CalcAndStoreCal();
		adc_data.GX1SaveCalToFile();

		for (int n = 0; n < pin_adc.GetNumPins(); n++)
		{
   	 		adc_data.pinInfoStatusData1D[n].expect1D.clear();
			adc_data.pinInfoStatusData1D[n].meas1D.clear();
		}
		adc_data.pinInfoStatusData1D.clear();
	}

	// Disconnect Spear local cal bus to board cal bus
	dcv_util->connectSpearToCalBusSense(pin_adc, false);

	// Disconnect ADC to cal bus
	dcv_util->connectPeCalBusSenseToAdc(pin_adc, false);

	// Disconnect cal bus to backplane for every selected Stinger boards.
	dcv_util->connectCalBusToBackplane(pin_adc, GX1DcvUtil::CAL_BUS_DISCONNECT);

	// Open all the relays on THCTL DC subsystems
	if (ima0_slot != -1)
	{
		g_pmu->init(ima0_slot);
	}
	if (ima1_slot != -1)
	{
		g_pmu->init(ima1_slot);
	}

	UTL_SYSTEM::DisconnectAll();

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }

}
