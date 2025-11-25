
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
// Module: GX1_MeasureVoltageCal.cpp
//
// Purpose: Do ADC calibration & PPMU measure voltage calibration.
//
// History:
//          05/14/2013   Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_MeasureVoltageCal.h"
#include "dev/PinGroupFilter.h"
#include "../common/GX1_CalSupport.h"
#include "../common/GX1PpmuTestSupport.h"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_CalIDRegistry.h"
#include "../common/GX1_DiagUtil.h"                             // for GX1DcvUtil
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "system/diag/SYSTEMDiag.h"						        // UTL::SYSTEMDIAG
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include <math.h>

#define	ALPHA_CHIP_ENABLE	0
#define DEBUG_ENABLE		0

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace DCVAPI;
using namespace PHX_GX1;
using namespace UTL;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace SEG0::CPIN;

static const	int ADC_TEST_POINTS		= 3;
static const	int	CHK_TEST_POINTS 	= 5;
static const	int	CAL_TEST_POINTS 	= 71;
static const	int	VRF_TEST_POINTS 	= 15;
static const	int	MAX_CAGE_COUNT 		= 2;
static const	int	SAMPLE_COUNT		= 30;
static const	int FIRST_THCTL_SLOT	= 30;
static const	int SECOND_THCTL_SLOT	= 62;
static const	int MAX_CHAN_PER_SPEAR	= 8;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

void
GX1_MeasureVoltageCal::InitParams(const utl_IPinML& /*iPins*/)
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Board_type",        board_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",     vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",     vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",   vrf_point_count);
}

void
GX1_MeasureVoltageCal::GetParams()
{
   DCVAPI::DiagSupportAPI::GetCharParameter("Board_type",        board_type);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Max_Point",     vrf_max_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Min_Point",     vrf_min_point);
   DCVAPI::DiagSupportAPI::GetCharParameter("Vrf_Point_Count",   vrf_point_count);
}

//*******************************************************************************************
//* 1. Coonect generic PMU to the tested instrument.
//* 2. Coonect ADC to the cal bus.
//* 3. Force voltage from generic PMU and measure the voltage using ADC as the standard readings.
//* 4. Using VI driver to measure the voltages for each channel.
//*******************************************************************************************
LTXC::DCVAPI::DiagStatus GX1_MeasureVoltageCal::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
	bool		status		 = true;
	bool		is_cal           = false;
	bool		is_vrf           = false;
	bool		sim_mode;
	int		index;
	int		test_id 	 = 0;
	int		save_slot_id	 = -1;
	char		message[128];
	double		current_val	 = 10.0e-3;
	double		gpmu_force_val[MAX_CAGE_COUNT];
	GX1DcvUtil *dcv_util		 = GX1DcvUtil::getInstance();

  //	double		cal_test_points[CAL_TEST_POINTS] = 
	//				{-1.400, -0.320, 0.010, 0.625, 1.000, 2.125, 3.970, 4.960, 5.320 };
  //	double		cal_test_points[CAL_TEST_POINTS] = 
  //  {-1.400, -1.0, -0.320, 0.010, 0.300, 0.625, 0.800, 1.000, 1.5000, 2.125, 3.000, 3.970, 4.500, 4.960, 5.160, 5.320, 5.420 };
	double		cal_test_points[CAL_TEST_POINTS] = 
	{-1.4,-1.3,-1.2,-1.1,-1,-0.9,-0.8,-0.7,-0.6,-0.5,-0.4,-0.3,-0.2,-0.1,0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1,1.1,1.2,1.3,1.4,1.5,1.6,1.7,1.8,1.9,2,2.1,2.2,2.3,2.4,2.5,2.6,2.7,2.8,2.9,3,3.1,3.2,3.3,3.4,3.5,3.6,3.7,3.8,3.9,4,4.1,4.2,4.3,4.4,4.5,4.6,4.7,4.8,4.9,5,5.1,5.2,5.3,5.4,5.5,5.6};

	double		chk_test_points[CHK_TEST_POINTS] = 
	{-1.400, 0.00, 1.000, 3.970, 5.50 };


	double		expect_value = 0.00;
	double		mv_offset_lo;
	double		mv_offset_hi;
	double		mv_percent_lo;
	double		mv_percent_hi;

	double		start_point;
	double		delta_point;
	double *	test_points;
	int 		end_points;

	std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
   
   	GX1PpmuMVCalfactors data;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	GenericDlog::useRegistry(localRegistry);

	GetParams();

#	if (ALPHA_CHIP_ENABLE)
	vrf_max_point = 5.5;
#	endif

	if(taskName.compare("Measure Voltage Cal") == 0)
	{
		GenericDlog::DLogTestTitle("Measure Voltage Cal");
		is_cal = true;
		test_points = cal_test_points;
		end_points  = CAL_TEST_POINTS;
		sprintf(message, "Measure Voltage Cal");

		mv_offset_lo  = -0.05;
		mv_offset_hi  =  0.05;
		mv_percent_lo = -0.00;
		mv_percent_hi =  0.00;
	}
	else if(taskName.compare("Measure Voltage Chk") == 0)
	{
		GenericDlog::DLogTestTitle("Measure Voltage Chk");
		test_points = chk_test_points;
		end_points  = CHK_TEST_POINTS;
		sprintf(message, "Measure Voltage Chk");

		mv_offset_lo  = -0.05;
		mv_offset_hi  =  0.05;
		mv_percent_lo = -0.00;
		mv_percent_hi =  0.00;
	}
	else if(taskName.compare("Measure Voltage Vrf") == 0)
	{
		GenericDlog::DLogTestTitle("Measure Voltage Vrf");
		is_vrf = true;
		// test_points = vrf_point_count;
		end_points = vrf_point_count;
		start_point = vrf_min_point;
		if (end_points < 3) end_points = 3;
		delta_point = (vrf_max_point - vrf_min_point) / (end_points - 1);
		sprintf(message, "Measure Voltage Verify");

		mv_offset_lo  = -0.005;
		mv_offset_hi  =  0.005;
		mv_percent_lo = -0.002;
		mv_percent_hi =  0.002;
      
	}

	DiagSupportLib::GetTaskLimits("MV_OFFSET",
		/* outputs  */ expect_value, mv_offset_lo, mv_offset_hi,
		/* defaults */ expect_value, mv_offset_lo, mv_offset_hi);


	if ((taskName.compare("Measure Voltage Vrf") == 0) && (!gx1SuppRef.isLessThanRevD(iPins))){
		DiagSupportLib::GetTaskLimits("MV_OFFSET_REVD",
			/* outputs  */ expect_value, mv_offset_lo, mv_offset_hi,
			/* defaults */ expect_value, mv_offset_lo, mv_offset_hi);
	}

	DiagSupportLib::GetTaskLimits("MV_PERCENT",
		/* outputs  */ expect_value, mv_percent_lo, mv_percent_hi,
		/* defaults */ expect_value, mv_percent_lo, mv_percent_hi);

	sim_mode = TesterBusIf::isSimMode();

	dcv_util->applyPmuCorrection(iPins, false);
	if (!is_vrf)
	{
   		data.GX1InitCal(iPins); //initialize and load calfactors
	}

	if (is_cal)
	{
		//std::vector for slot, channel, test pass/fail results, and actual measurements
		data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
	}

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(ADC_MEAS_STIME, 0x2710); // Wait for 100uS
	}

	//***************************************************************************************
	//***************************************************************************************
	//** Measure Voltage Calibration Section                                               ** 
	//***************************************************************************************
	//***************************************************************************************

	// Convert data type in order to use VI driver calls
   	PinML allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Set PPMU to 2.0e-3 current range for all the selected channels
	VI.SetMeasureIRange(allPinlist, 2.0e-3);

	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	// GX1DcvUtil::connectDriverToDut(iPins, 9);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	if (!is_cal)
	{
		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
	}
	else
	{
		GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, DUT_OUTPUT, PpmuToAdc, NO_CONNECTION);
	}

	//---------------------------------------------------------------------
	// Setup generic PMU to connect to cal bus and also route HF to HS
	//---------------------------------------------------------------------

	// Second argument of the pin group filter:
	// 0 : first available pin of the instrument
	// 1 : every available pins of the instrument
	PinGroupFilter	filtGrpOneChanSlot(iPins, 1);	// Select all available channels on the slot

	CageIPinMLMap 	cagePinGrpOneChanSlotMap(filtGrpOneChanSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;

	int index_base = 0;
	for (cageItr = cagePinGrpOneChanSlotMap.begin(); cageItr!= cagePinGrpOneChanSlotMap.end(); cageItr++ )
	{
		int				th_slot;
		const utl_IPinML 		ThisCagePinMl 	=((*cageItr).second); // this contains all the selected pins for this cage
		PinGroupFilter 			filtSlot(ThisCagePinMl, 1);
		SlotIPinMLMap 			slotPinMap(filtSlot.SlotPinMLGroupMap());

		SlotIPinMLMap::iterator		slotItr = slotPinMap.begin();
		int				slot_id = (*slotItr).first;

		if (slot_id < FIRST_THCTL_SLOT)
		{
			th_slot = FIRST_THCTL_SLOT;
		}
		else
		{
			th_slot = SECOND_THCTL_SLOT;
		}

		g_pmu->init(slot_id);

		g_pmu->force(slot_id, 1, 0.0, 0.0, current_val, current_val, DcvPmu::ForceVoltage); // Force 0V
		g_pmu->close_relay_cal_bus(slot_id, 1);
	
		// manually switch K22 & K26 (THCTL) to route HF to HS
		UTL::SYSTEMDIAG.SetRelay(th_slot, "R_BHS_BHF",   true);		// K22
		UTL::SYSTEMDIAG.SetRelay(th_slot, "VHS_BHS_N",   true);		// K9
		UTL::SYSTEMDIAG.SetRelay(th_slot, "O_VLS_BLS_N", true);		// K48
		UTL::SYSTEMDIAG.SetRelay(th_slot, "R_VLF_BLF",   false);	// K14
		UTL::SYSTEMDIAG.SetRelay(th_slot, "VHS_VHF_N",   false);	// K10
		UTL::SYSTEMDIAG.SetRelay(th_slot, "O_VLS_VLF_N", false);	// K12
		UTL::SYSTEMDIAG.SetRelay(th_slot, "R_VLF_GND",   false);	// K15

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(th_slot));
		const unsigned int segment = 2;  // THC FPGA is in bus seg 2
		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
		reg.setRegisterBus( regBus );
		hwc.usDelay().wait(reg.getTag(1000).get());

		for (slotItr = slotPinMap.begin(); slotItr != slotPinMap.end(); slotItr++)
		{
			utl_IPinML slot_IPinML = ((*slotItr).second);   
			PinML slot_PinML = UTL_GetPinMLFromPgid(slot_IPinML.GetPgid());

			// CWLEE 
			GX1DcvUtil::selectAdcMeasTarget(slot_IPinML, PpmuToAdc, NO_CONNECTION, PpmuToAdc, PMU_DGS);
			hwc.usDelay().wait(reg.getTag(500).get());

			const Core::Resource slot_rsrc(slot_IPinML.GetFilteredTesterBusResource());

			// Disable dut safe mode
#if (0)
			for (Core::RsrcItemIter rItr(slot_rsrc); !rItr.atEnd(); ++rItr) {
				// Push resource into the hardware context for access.
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				reg.setResource(hwc.getResource());
				reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE);
			}
#endif
 
			// Use a pinIter to get the channel number
			utl_IPinMLIter pinIter(slot_IPinML.Begin());
			int slot_id = (*pinIter).GetBoardSlot();

			FloatM1D	ppmu_meas(slot_IPinML.GetNumPins(), 0.0);
			FloatS1D	results(slot_IPinML.GetNumPins(), 0.0);
			FloatS1D	readings(slot_IPinML.GetNumPins(), 0.0);

			// Connect cal bus to PEx_Cal_Bus for all selected channels
			dcv_util->connectSpearToCalBusSense(slot_IPinML, true);
			hwc.usDelay().wait(reg.getTag(500).get());


			// Connect the cal bus sense lines of the slot to backplane
			dcv_util->connectCalBusToBackplane(slot_IPinML, 
        					CALBUS_LS_WE | CALBUS_LS | CALBUS_HS_WE | CALBUS_HS |
							CALBUS_LF_WE | CALBUS_HF_WE );
			hwc.usDelay().wait(reg.getTag(500).get());

			// Disconnect cal resistors 
			dcv_util->connectResistorToCalBus(slot_IPinML,
							ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
							ResistorLowForce::OPEN_RLY,
							ResistorLowSense::OPEN_RLY);

			// Connect board cal bus sense lines to PE cal bus sense lines
			dcv_util->connectSpearGroupToCalBus(slot_IPinML, true);

			// Connect switch D
			dcv_util->connectSpearToCalBusSense(slot_IPinML, true);

			// Connect switch C

			dcv_util->connectPeCalBusSenseToAdc(slot_IPinML, true);
			// dcv_util->tempconnectPeCalBusSenseToAdc(slot_IPinML, true);
			hwc.usDelay().wait(reg.getTag(1000).get());

			// Use PPMU to measure the voltage from THCTL
			FloatS timeout(0.1);
			VI.SetTimeout(timeout);
			VI.InitializeMeasure(slot_PinML);
			VI.SetMeasureVRange (slot_PinML, 5.5);
			VI.SetMeasureSamples(slot_PinML, SAMPLE_COUNT);
			VI.SetMeasureMethod(MEASURE_SERIAL);
#if (0)
			unsigned int chan_bus = reg.read(CHAN_BUS);
			for (Core::RsrcItemIter rItr(slot_rsrc); !rItr.atEnd(); ++rItr) {
				// Push resource into the hardware context for access.
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				reg.setResource(hwc.getResource());
				reg.write(CHAN_BUS, 0x8000);
			}
			DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 10, "CHAN_BUS set", "");
#endif
 
 			int vectorIndex = 0;
			for (int points = 0; points < end_points; points++)
			{
				double		testPoint;

				vectorIndex = index_base;

				if (is_vrf)
				{
					testPoint = start_point + delta_point * points;
		   			if (testPoint > vrf_max_point)
					{
   						testPoint = vrf_max_point;
					}
				}
				else
				{
					testPoint = test_points[points];
				}

				g_pmu->force(slot_id, 1, testPoint, testPoint,
								current_val, current_val, DcvPmu::ForceVoltage);
				g_pmu->gate_on(slot_id, 1);

				reg.setRegisterBus( regBus );
				hwc.usDelay().wait(reg.getTag(1000).get());

				int wait_status = GX1DcvUtil::checkLevAdcBusy(slot_IPinML);
				if (wait_status == false)
				{
					DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id,
							"ADC is busy, measurements are not trustable.", "");
				}
				hwc.usDelay().wait(reg.getTag(500).get());

				VI.StartMeasure(slot_PinML, VI_MEASURE_V, VI_MEASURE_AVERAGE);
				VI.ReadMeasureAverage(slot_PinML, ppmu_meas, testPoint);
 
// 				char aaaa[123];
//				sprintf(aaaa, "CWLEE Thctl Force %f V", testPoint); 
//				DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 10,
//							aaaa, "");
				GX1DcvUtil::selectAdcMeasTarget(slot_IPinML, PpmuToAdc, NO_CONNECTION, PpmuToAdc, PMU_DGS);
				hwc.usDelay().wait(reg.getTag(500).get());


				// Debug statement
				// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Before ADC measure", "");
				if (is_cal)
				{
					GX1DcvUtil::readADCVoltageMeasure(slot_IPinML, SAMPLE_COUNT, readings, testPoint, true);
					GX1DcvUtil::readADCVoltageMeasure(slot_IPinML, SAMPLE_COUNT, results, testPoint, false);
				}
				else if (is_vrf)
				{
					GX1DcvUtil::readADCVoltageMeasure(slot_IPinML, SAMPLE_COUNT, readings, testPoint, true);
					GX1DcvUtil::applyPmuCorrection(slot_IPinML, true);
					GX1DcvUtil::readADCVoltageMeasure(slot_IPinML, SAMPLE_COUNT, results, testPoint, false);
					GX1DcvUtil::applyPmuCorrection(slot_IPinML, false);
				}
				else
				{
					GX1DcvUtil::readADCVoltageMeasure(slot_IPinML, SAMPLE_COUNT, results, testPoint, false);
				}
//				GX1DcvUtil::selectAdcMeasTarget(slot_IPinML, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
//				hwc.usDelay().wait(reg.getTag(500).get());

				g_pmu->gate_off(slot_id, 1);

				//****************************************
				// Process measurements
				//****************************************
				int 	counter			= 0;
				int	valid_count		= 0;
				double	sum			= 0.0;
				double	average_adc		= 0.0;

				// Calculate average ADC readins of all the selected channels.
				// If the ADC readings are off 100 mV from test point voltage, ignore them.
				if (is_cal || is_vrf)
				{
					for (RsrcItemIter rItr(slot_rsrc); !rItr.atEnd(); ++rItr)
					{
						if (((readings[counter] - testPoint) <  0.1) && 
						    ((readings[counter] - testPoint) > -0.1))
						{
							sum += readings[counter];
							valid_count++;
						}
						counter++;

					}
					if (valid_count == 0)
					{
						DCV::GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, test_id + 500,
									"There is no valid ADC reading.", "");
						break;
					}

					average_adc = sum / valid_count;
				}

				index 	= 0;
				test_id = 20;
				for (RsrcItemIter rItr(slot_rsrc); !rItr.atEnd(); ++rItr)
				{
					bool	data_check;
					double	meas_val;
					double	u_lim(0.0);
					if (testPoint <= 5.0)
						u_lim = testPoint + mv_offset_hi;
					else
						u_lim = testPoint + mv_percent_hi * (testPoint - 5.0) + mv_offset_hi;
					double	l_lim(0.0);
					if (testPoint <= 5.0)
						l_lim = testPoint + mv_offset_lo;
					else
						l_lim = testPoint + mv_percent_lo * (testPoint - 5.0) + mv_offset_lo;
					int 	slot = rItr.getSlotId();
		   			int	chan = rItr.getInstrRelativeId();

					if (is_cal)
					{
						meas_val = results[index];

						data_check = GenericDlog::DLog(test_id + points * 4,
										slot, chan,
										meas_val, testPoint, l_lim, u_lim,
    										DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);

						// printf("chan=%d ADC=%f MV=%f\n", chan, results[index], ppmu_meas[SITE_1][index]);
						data.pinInfoStatusData1D[vectorIndex].slot = slot;
						data.pinInfoStatusData1D[vectorIndex].chNum = chan;
						data.pinInfoStatusData1D[vectorIndex].meas1D.push_back(results[index]);
						data.pinInfoStatusData1D[vectorIndex].expect1D.push_back(average_adc);
						data.pinInfoStatusData1D[vectorIndex].isPass &= data_check;
						vectorIndex++;
					}
					else
					{
						meas_val = results[index];

						if (is_vrf)
						{
							char	new_message[256];
							double	offset = average_adc - testPoint;	// offset between ADC reading and test point

							meas_val = meas_val - offset;
						 	sprintf(new_message, "%s (ADC - TEST_POINT = %f)", message, offset);
							data_check = GenericDlog::DLog(test_id + points * 4,
											slot, chan,
											meas_val, testPoint, l_lim, u_lim,
    											DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, new_message);
						}
						else
						{
							data_check = GenericDlog::DLog(test_id + points * 4,
											slot, chan,
											meas_val, testPoint, l_lim, u_lim,
    											DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, message);
						}
					}


					status &= data_check;
					index++;
				}	// end for (RsrcItemIter ...

			}		// end for (points ...

			index_base = vectorIndex;

			// Restore the relays back to open states
			dcv_util->connectSpearGroupToCalBus(slot_IPinML, false);
			dcv_util->connectSpearToCalBusSense(slot_IPinML, false);
			dcv_util->connectPeCalBusSenseToAdc(slot_IPinML, false);

#if (0)
			// Restore dut safe mode
			for (Core::RsrcItemIter rItr(slot_rsrc); !rItr.atEnd(); ++rItr) {
				// Push resource into the hardware context for access.
				Core::HWContext::ResourcePusher pushit(hwc, *rItr);
				reg.setResource(hwc.getResource());
				reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE | DUT_CONNECT_SAFE_EN);
				reg.write(CHAN_BUS, chan_bus | 0x8080);
			}
#endif
 
			GX1DcvUtil::selectAdcMeasTarget(slot_IPinML, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);
			hwc.usDelay().wait(reg.getTag(500).get());

			// Disconnect the cal bus of the board to backplane
			dcv_util->connectCalBusToBackplane(slot_IPinML, GX1DcvUtil::CAL_BUS_DISCONNECT);
			hwc.usDelay().wait(reg.getTag(1000).get());

		}		// end for (SlotIPinMLMap...

		g_pmu->init(slot_id);
	}			// end for (cageItr 

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(ADC_MEAS_STIME, 0x15E0); // Wait for 56uS
	}

	if ((!sim_mode) && (is_cal))
	{
		data.GX1CalcAndStoreCal();
		// data.GX1SaveCalToFile();
		// GenericDlog::DLog(99999, 0, 0, 0, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_VOLT, "After cal");

		for (int n = 0; n < iPins.GetNumPins(); n++)
		{
	   	 	data.pinInfoStatusData1D[n].expect1D.clear();
			data.pinInfoStatusData1D[n].meas1D.clear();
		}
		data.pinInfoStatusData1D.clear();
	}

	dcv_util->applyPmuCorrection(iPins, true);

    if (status == true) {
        return DCVAPI::DIAGSTATUS_PASS;
    } else {
        return DCVAPI::DIAGSTATUS_FAIL;
    }
}
