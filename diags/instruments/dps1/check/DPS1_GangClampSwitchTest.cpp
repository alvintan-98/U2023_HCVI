/*************************************************************************\
* (c) Copyright 2016-2017, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_GangClampSwitchTest.cpp
//
// Purpose: Check the current clamp switches for the ganged channels
//
// History:
//  09/15/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UnisonDiagnosticDrivers.h"
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"

static const int	SAMPLE_COUNT	= 100;
static const double max_gang_current    = 8.0;  // factor used to determine the number of channels to be ganged together

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace PHX_DPS1::SEG1::HHOG;

namespace
{

PinML	testPins0;
bool	isGanged(false);  // flags whether SetConfigIndependent() needs to be performed in TaskCleanup

void connectChannelToCalBus(const utl_IPinML &ipins, int connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource() );
		unsigned data1 = CAL_CONNECT_EN_WE;

		if (connect)
		{
			data1 |= CAL_CONNECT_EN;
		}
		reg.write(CAL_CONNECT, data1);
	}  // for rItr
}

void connectChannelToHcCalBus(const utl_IPinML &ipins, int connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource() );
		unsigned data2 = CAL_SW_CSR_HIGH_EN_WE;

		if (connect)
		{
			data2 |= CAL_SW_CSR_HIGH_EN;
		}
		reg.write(CAL_SW_CSR, data2);
	}  // for rItr
}
}  // namespace

LTXC::DCVAPI::DiagStatus DPS1_GangClampSwitchTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	int		verbose	= 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();
	double 	expect(0.0), loLimit(0.0), hiLimit(0.0);

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("IClamp Gang Switch Chk");

	PinGroupFilter	filterAllPins(iPins, 1);	// Select all tested channels
	SlotIPinMLMap	allPinsMap(filterAllPins.SlotPinMLGroupMap());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

//	DPS1DcvUtil::setupCalSupportSwitches(iPins, 
//					CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = allPinsMap.begin(); slotItr!= allPinsMap.end(); slotItr++ )
	{
		int		slot				= (*slotItr).first;
		utl_IPinML	slotIpins			= (*slotItr).second;
   		PinML 		slotPins			= UTL_GetPinMLFromPgid(slotIpins.GetPgid());

		FloatM1D	save_clamp = VI.GetClampImax(slotPins);

		// Connect 3 Ohm load resistor
		DPS1DcvUtil::ConnectCalResistorToBoardCalBus(slotIpins, DPS1DcvUtil::CAL_RESISTOR_3_CONNECT);

		VI.Gate(slotPins, VI_GATE_OFF_LOZ);
		VI.Disconnect(slotPins);
		VI.ForceV(slotPins, 0.0, 6.0);
		VI.SetMeasureSamples(slotPins, SAMPLE_COUNT);

		//**************************************
		// Check the channels are valid
		//**************************************
		int	valid[16] = { 0, 0, 0, 0, 0, 0, 0, 0,
					 0, 0, 0, 0, 0, 0, 0, 0 };

		utl_IPinMLIter pinIter;
		for (pinIter = slotIpins.Begin(); !pinIter.End(); ++pinIter)
		{
			int	base_chan = pinIter->GetBoardChannel();
			valid[base_chan] = 1;
		}

		//*************************************************
		// Start to test gang 2 channels switches
		//*************************************************
		for (int ch=0; ch<MAX_RESOURCES_PER_BOARD_DPS1; ch=ch+2)
		{
			if ((valid[ch] == 1) && (valid[ch+1] == 1))
			{
				PinGroupFilter	testPinsFilter0(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch /*selPinFromGrp*/);
				utl_IPinML		testIpins0	= testPinsFilter0.PinMLGroup();

				testPins0	= UTL_GetPinMLFromPgid(testIpins0.GetPgid());

				PinGroupFilter	testPinsFilter1(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+1 /*selPinFromGrp*/);
				utl_IPinML		testIpins1	= testPinsFilter1.PinMLGroup();
				PinML 			testPins1	= UTL_GetPinMLFromPgid(testIpins1.GetPgid());

				//const Core::Resource testPinsRsrc0(testIpins0.GetFilteredTesterBusResource());
				double max_current(max_gang_current * 2);
				VI.SetConfig(testPins0, 1.5, max_current);	// Gang with the next channel
				isGanged = true;

				// Connect ganged channels to cal bus
				connectChannelToHcCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins1, 0);

				VI.ForceV(testPins0, 3.0, 6.0);
				VI.SetMeasureIRange(testPins0, 2.0);
				VI.SetMeasureVRange(testPins0, 4.0);
			   	VI.Gate(testPins0, VI_GATE_ON);
				VI.SetClampsI(testPins0, 0.7 * 2);
				hwc.usDelay().wait(reg.getTag(4000).get());

				{
					FloatM1D	curr_meas( 1, 0.0);
					double		expect_val(1.0);
					char		message[128] = "";
				
					DPS1DcvUtil::AlarmClear(testIpins0);
					VI.MeasureIAverage(testPins0, curr_meas, expect_val);
					DPS1DcvUtil::AlarmCheck(testIpins0, 2);

					FloatM2D    expect_ganged_curr(2, 2, expect_val);
					FloatM2D    actual_ganged_curr(2, 2, 0.0);
					VIDIAG.ReadMeasureGanged(testPins0, actual_ganged_curr, expect_ganged_curr);

					int switch_no = 0;
					switch (ch)
					{
						case 0:
						case 4:
						case 6:
						case 10:
								switch_no = ch + 3;
								break;
						case 8:
						case 12:
						case 14:
								switch_no = ch + 2;
								break;
						case 2:
								switch_no = ch + 4;
								break;
					}
					if (switch_no < 10)
					{
						sprintf(message, "Switch K00%d test with slave channel cal bus disconnected", switch_no); 
					}
					else
					{
						sprintf(message, "Switch K0%d test with slave channel cal bus disconnected", switch_no); 
					}

					for (int n = 0; n < 2; n++)
					{
						if (n ==  0)
						{
							expect_val = 1.0;
							GenericDlog::DLog(ch * 10 + n * 2 + 0, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									expect_val * 0.80,
									expect_val * 1.20,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);

						}
						else
						{
							expect_val = 0.0;
							GenericDlog::DLog(ch * 10 + n * 2 + 1, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									-0.5,
									0.5,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
						}
					}
				}

				VI.ForceV(testPins0, 0.0, 6.0);
				VI.Gate(testPins0, VI_GATE_OFF_LOZ);
				VI.SetConfigIndependent(testPins0);
				isGanged = false;

				// Disconnect ganged channels from cal bus
				connectChannelToHcCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins1, 0);
				hwc.usDelay().wait(reg.getTag(1000).get());
			}
		}

		//*************************************************
		// Start to test gang 4 channels switches
		//*************************************************
		for (int ch=0; ch<MAX_RESOURCES_PER_BOARD_DPS1; ch=ch+4)
		{
			if ((valid[ch] == 1) && (valid[ch+1] == 1) && (valid[ch+2] == 1) && (valid[ch+3] == 1))
			{
				PinGroupFilter	testPinsFilter0(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch /*selPinFromGrp*/);
				utl_IPinML		testIpins0	= testPinsFilter0.PinMLGroup();
				PinML 			testPins0	= UTL_GetPinMLFromPgid(testIpins0.GetPgid());
				PinGroupFilter	testPinsFilter1(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+1 /*selPinFromGrp*/);
				utl_IPinML		testIpins1	= testPinsFilter1.PinMLGroup();
				PinML 			testPins1	= UTL_GetPinMLFromPgid(testIpins1.GetPgid());
				PinGroupFilter	testPinsFilter2(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+2 /*selPinFromGrp*/);
				utl_IPinML		testIpins2	= testPinsFilter2.PinMLGroup();
				PinML 			testPins2	= UTL_GetPinMLFromPgid(testIpins2.GetPgid());
				PinGroupFilter	testPinsFilter3(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+3 /*selPinFromGrp*/);
				utl_IPinML		testIpins3	= testPinsFilter3.PinMLGroup();
				PinML 			testPins3	= UTL_GetPinMLFromPgid(testIpins3.GetPgid());

				//const Core::Resource testPinsRsrc0(testIpins0.GetFilteredTesterBusResource());
				double max_current(max_gang_current * 4);
				VI.SetConfig(testPins0, 1.5, max_current);	// Gang with the next channel
				isGanged = true;

				// Connect ganged channels to cal bus
				connectChannelToHcCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins1, 1);
				connectChannelToCalBus(testIpins2, 0);
				connectChannelToCalBus(testIpins3, 0);

				VI.ForceV(testPins0, 3.0, 6.0);
				VI.SetMeasureIRange(testPins0, 2.0);
				VI.SetMeasureVRange(testPins0, 4.0);
			   	VI.Gate(testPins0, VI_GATE_ON);
				VI.SetClampsI(testPins0, 3.0 / 8.0 * 4);
				hwc.usDelay().wait(reg.getTag(4000).get());

				{
					FloatM1D	curr_meas( 1, 0.0);
					double		expect_val(0.5);
					char		message[128] = "";
				
					DPS1DcvUtil::AlarmClear(testIpins0);
					VI.MeasureIAverage(testPins0, curr_meas, expect_val);
					DPS1DcvUtil::AlarmCheck(testIpins0, 2);

					FloatM2D    expect_ganged_curr(4, 4, expect_val);
					FloatM2D    actual_ganged_curr(4, 4, 0.0);
					VIDIAG.ReadMeasureGanged(testPins0, actual_ganged_curr, expect_ganged_curr);

					int switch_no = 0;
					switch (ch)
					{
						case 0:
						case 4:
								switch_no = ch + 4;
								break;
						case 8:
						case 12:
								switch_no = ch + 3;
								break;
					}
					if (switch_no < 10)
					{
						sprintf(message, "Switch K00%d test with last two slave channels cal bus disconnected", switch_no); 
					}
					else
					{
						sprintf(message, "Switch K0%d test with last two slave channels cal bus disconnected", switch_no); 
					}

					for (int n = 0; n < 4; n++)
					{
						if (n <  2)
						{
							expect_val = 0.5;
							GenericDlog::DLog(200 + ch * 10 + n * 2 + 0, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									expect_val * 0.70,
									expect_val * 1.30,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
						}
						else
						{
							expect_val = 0.0;
							GenericDlog::DLog(200 + ch * 10 + n * 2 + 1, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									-0.5,
									0.5,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
						}
					}
				}

				VI.ForceV(testPins0, 0.0, 6.0);
				VI.Gate(testPins0, VI_GATE_OFF_LOZ);
				VI.SetConfigIndependent(testPins0);
				isGanged = false;

				// Disconnect ganged channels from cal bus
				connectChannelToHcCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins1, 0);
				connectChannelToCalBus(testIpins2, 0);
				connectChannelToCalBus(testIpins3, 0);
				hwc.usDelay().wait(reg.getTag(1000).get());
			}
		}

		//*************************************************
		// Start to test gang 8 channels switches
		//*************************************************
		for (int ch=0; ch<MAX_RESOURCES_PER_BOARD_DPS1; ch=ch+8)
		{
			if ((valid[ch+0] == 1) && (valid[ch+1] == 1) && (valid[ch+2] == 1) && (valid[ch+3] == 1) &&
			    (valid[ch+4] == 1) && (valid[ch+5] == 1) && (valid[ch+6] == 1) && (valid[ch+7] == 1))
			{
				PinGroupFilter	testPinsFilter0(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch /*selPinFromGrp*/);
				utl_IPinML		testIpins0	= testPinsFilter0.PinMLGroup();
				PinML 			testPins0	= UTL_GetPinMLFromPgid(testIpins0.GetPgid());
				PinGroupFilter	testPinsFilter1(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+1 /*selPinFromGrp*/);
				utl_IPinML		testIpins1	= testPinsFilter1.PinMLGroup();
				PinML 			testPins1	= UTL_GetPinMLFromPgid(testIpins1.GetPgid());
				PinGroupFilter	testPinsFilter2(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+2 /*selPinFromGrp*/);
				utl_IPinML		testIpins2	= testPinsFilter2.PinMLGroup();
				PinML 			testPins2	= UTL_GetPinMLFromPgid(testIpins2.GetPgid());
				PinGroupFilter	testPinsFilter3(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+3 /*selPinFromGrp*/);
				utl_IPinML		testIpins3	= testPinsFilter3.PinMLGroup();
				PinML 			testPins3	= UTL_GetPinMLFromPgid(testIpins3.GetPgid());
				PinGroupFilter	testPinsFilter4(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+4 /*selPinFromGrp*/);
				utl_IPinML		testIpins4	= testPinsFilter4.PinMLGroup();
				PinML 			testPins4	= UTL_GetPinMLFromPgid(testIpins4.GetPgid());
				PinGroupFilter	testPinsFilter5(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+5 /*selPinFromGrp*/);
				utl_IPinML		testIpins5	= testPinsFilter5.PinMLGroup();
				PinML 			testPins5	= UTL_GetPinMLFromPgid(testIpins5.GetPgid());
				PinGroupFilter	testPinsFilter6(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+6 /*selPinFromGrp*/);
				utl_IPinML		testIpins6	= testPinsFilter6.PinMLGroup();
				PinML 			testPins6	= UTL_GetPinMLFromPgid(testIpins6.GetPgid());
				PinGroupFilter	testPinsFilter7(slotIpins, MAX_RESOURCES_PER_BOARD_DPS1,  ch+7 /*selPinFromGrp*/);
				utl_IPinML		testIpins7	= testPinsFilter7.PinMLGroup();
				PinML 			testPins7	= UTL_GetPinMLFromPgid(testIpins7.GetPgid());

				//const Core::Resource testPinsRsrc0(testIpins0.GetFilteredTesterBusResource());
				double max_current(max_gang_current * 8);
				VI.SetConfig(testPins0, 1.5, max_current);	// Gang with the next channel
				isGanged = true;

				// Connect ganged channels to cal bus
				connectChannelToHcCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins0, 1);
				connectChannelToCalBus(testIpins1, 1);
				connectChannelToCalBus(testIpins2, 1);
				connectChannelToCalBus(testIpins3, 1);
				connectChannelToCalBus(testIpins4, 0);
				connectChannelToCalBus(testIpins5, 0);
				connectChannelToCalBus(testIpins6, 0);
				connectChannelToCalBus(testIpins7, 0);

				VI.ForceV(testPins0, 3.0, 6.0);
				VI.SetMeasureIRange(testPins0, 2.0);
				VI.SetMeasureVRange(testPins0, 4.0);
			   	VI.Gate(testPins0, VI_GATE_ON);
				VI.SetClampsI(testPins0, 0.1 * 8);
				hwc.usDelay().wait(reg.getTag(4000).get());

				{
					FloatM1D	curr_meas( 1, 0.0);
					double		expect_val(0.5);
					char		message[128] = "";
				
					DPS1DcvUtil::AlarmClear(testIpins0);
					VI.MeasureIAverage(testPins0, curr_meas, expect_val);
					DPS1DcvUtil::AlarmCheck(testIpins0, 2);

					FloatM2D    expect_ganged_curr(8, 8, expect_val);
					FloatM2D    actual_ganged_curr(8, 8, 0.0);
					VIDIAG.ReadMeasureGanged(testPins0, actual_ganged_curr, expect_ganged_curr);

					int switch_no = 0;
					switch (ch)
					{
						case 0:
								switch_no = 5;
								break;
						case 8:
								switch_no = 12;
								break;
					}
					if (switch_no < 10)
					{
						sprintf(message, "Switch K00%d test with last four slave channels cal bus disconnected", switch_no); 
					}
					else
					{
						sprintf(message, "Switch K0%d test with last four slave channels cal bus disconnected", switch_no); 
					}

					for (int n = 0; n < 8; n++)
					{
						if (n <  4)
						{
							expect_val = 0.25;
							GenericDlog::DLog(400 + ch * 10 + n * 2 + 0, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									expect_val * 0.60,
									expect_val * 1.40,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
						}
						else
						{
							expect_val = 0.0;
							GenericDlog::DLog(400 + ch * 10 + n * 2 + 1, slot, ch+n+1, 
									actual_ganged_curr[SITE_1][0][n],
									expect_val,
									-0.5,
									0.5,
   	 								DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
						}
					}
				}

				VI.ForceV(testPins0, 0.0, 6.0);
				VI.Gate(testPins0, VI_GATE_OFF_LOZ);
				VI.SetConfigIndependent(testPins0);
				isGanged = false;

				// Disconnect ganged channels from cal bus
				connectChannelToHcCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins0, 0);
				connectChannelToCalBus(testIpins1, 0);
				connectChannelToCalBus(testIpins2, 0);
				connectChannelToCalBus(testIpins3, 0);
				connectChannelToCalBus(testIpins4, 0);
				connectChannelToCalBus(testIpins5, 0);
				connectChannelToCalBus(testIpins6, 0);
				connectChannelToCalBus(testIpins7, 0);

				hwc.usDelay().wait(reg.getTag(1000).get());
			}
		}

		// Disconnect 3 Ohm load resistor
		DPS1DcvUtil::ConnectCalResistorToBoardCalBus(slotIpins, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);

		VI.SetClampsI(slotPins, save_clamp);
	}

//	DPS1DcvUtil::setupCalSupportSwitches(iPins, 
//					CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_GangClampSwitchTest::Execute()


void DPS1_GangClampSwitchTest::TaskCleanup(const utl_IPinML& iPins)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	if ( isGanged )
	{
		VI.Gate(testPins0, VI_GATE_OFF_LOZ);
		VI.SetConfigIndependent(testPins0);  // This should restore clamps to 10mA and MIrange to 2A
		isGanged = false;
	}

	// Set Measure Source Mux to 0
//	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);

	// Disconnect all cal support switches.
//	DPS1DcvUtil::setupCalSupportSwitches(iPins,
//			CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

//	DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	DPS1DcvUtil::ConnectCalResistorToBoardCalBus(iPins, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
	connectChannelToCalBus(iPins, 0);
	connectChannelToHcCalBus(iPins, 0);

//	VI.ClearMeasurements(pins);
//	DPS1DcvUtil::enableCurrentSinking(iPins, true);

	VI.ForceV(pins, 0.0, 6.0);
	VI.SetMeasureVRange(pins, 8.0);
	VI.SetMeasureSamples(pins, 1);
	hwc.usDelay().wait(reg.getTag(500).get());
}

