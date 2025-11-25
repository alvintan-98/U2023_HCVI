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
// Module: DPS1_GangSwitchTest.cpp
//
// Purpose: Check the gang switches
//
// History:
//  04/26/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UnisonDiagnosticDrivers.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"

#define	DEBUG_IRANG_SETTING	0
#define DEBUG_USING_2A_RANGE	0
#define	USING_DIFFERENT_ID	1

static const int	SAMPLE_COUNT		= 100;

#if (DEBUG_USING_2A_RANGE)
static const double sw_current_range	= 2.0;		// 2A
static const double	sw_current_range_id	= 5;
static const double	sw_load_resistor	= 3.0000;	// 3.0 Ohms
static const double	sw_volt_force		= 5.5;		// 5.5 V	
static const double	sw_current_clamp	= 2.0;		// 2 A
#else
static const double sw_current_range	= 8.0;		// 8A
static const double	sw_current_range_id	= 6;
static const double	sw_load_resistor	= 0.1875;	// 0.1875 Ohms
static const double	sw_volt_force		= 1.4;		// 1.4 V	
static const double	sw_current_clamp	= 8.0;		// 8 A
#endif

static const double max_gang_current    = 8.0;  // factor used to determine the number of channels to be ganged together

using namespace LTXC;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace PHX_DPS1::SEG1::HHOG;

namespace
{

PinML 		basePin;
utl_IPinML	internal_pin;
bool 		isGanged(false);  // flags whether SetConfigIndependent() needs to be performed in TaskCleanup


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
		unsigned data1 = CAL_CONNECT_EN_WE;
		unsigned data2 = (CAL_SW_CSR_HIGH_EN | CAL_SW_CSR_HIGH_EN_WE);

		if (connect)
		{
			data1 |= (connect << CAL_CONNECT_EN_OFFSET);
		}
		reg.write(CAL_CONNECT, data1);
		reg.write(CAL_SW_CSR, data2);
	}  // for rItr
}
}	// namespace

LTXC::DCVAPI::DiagStatus DPS1_GangSwitchTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	int		verbose	= 0;
	int		mode	= 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();
	double 	expect(0.0), loLimit(0.0), hiLimit(0.0);

	std::vector<std::string> const rangeNames = { "8A", "2A" };

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);
	DCVAPI::DiagSupportAPI::GetCharParameter("Mode",	mode);

	if (mode == 0) // Checker
	{
		GenericDlog::useRegistry(DPS1_ck_Registry);
		GenericDlog::DLogTestTitle("Gang Switch Chk");
	}
	else			// Verify
	{
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		GenericDlog::DLogTestTitle("Current Ganging Vrf");
		DiagSupportLib::GetTaskLimits("verifyError",  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
	}

 	PinGroupFilter	filterAllPins(iPins, 1);	// Select all tested channels
	SlotIPinMLMap	allPinsMap(filterAllPins.SlotPinMLGroupMap());

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	DPS1DcvUtil::setupCalSupportSwitches(iPins, 
					CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = allPinsMap.begin(); slotItr!= allPinsMap.end(); slotItr++ )
	{
		double		cal_resistance[2]	= { 0.0, 0.0 };
		int		slot			= (*slotItr).first;
		utl_IPinML	slot_pins		= (*slotItr).second;
   		PinML 		allPins			= UTL_GetPinMLFromPgid(slot_pins.GetPgid());

		int		valid[16]		= { 0, 0, 0, 0, 0, 0, 0, 0,
								0, 0, 0, 0, 0, 0, 0, 0 };

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
		if (mode == 0)
		{
			cal_resistance[0] = 0.1875;
#if (DEBUG_USING_2A_RANGE)
			cal_resistance[1] = 3.0000;
#endif
		}
		else
		{
			cal_resistance[0] = caldata.resistor.accessElement()[sw_current_range_id].getD(0);
			cal_resistance[1] = caldata.resistor.accessElement()[sw_current_range_id - 1].getD(0);
		}

		FloatM1D	save_clamp = VI.GetClampImax(allPins);

		VI.Gate(allPins, VI_GATE_OFF_LOZ);
		VI.Disconnect(allPins);
		VI.ForceV(allPins, 0.0, 1.5);
		VI.SetMeasureSamples(allPins, SAMPLE_COUNT);

		// Generate the valid pin information of ganging
		utl_IPinMLIter pinIter;
		for (pinIter = slot_pins.Begin(); !pinIter.End(); ++pinIter)
		{
			int	base_chan = pinIter->GetBoardChannel();

			valid[base_chan] = 1;
		}

		// Generate PinML for each selected pin
		PinML	pin_valid[16];
		for (PinMLIter pinMlItr = allPins.Begin(); !pinMlItr.End(); ++pinMlItr)
		{
			PinML		pin_local	= *pinMlItr;
			utl_IPinML	pinml_local	= UTL_GetInternalPinML(pin_local);
			utl_IPinMLIter 	pinItr_local	= pinml_local.Begin();
			int		chan_id 	= pinItr_local->GetBoardChannel();

			pin_valid[chan_id] = *pinMlItr;
		}

		for (pinIter = slot_pins.Begin(); !pinIter.End(); ++pinIter)
		{
			char	message[256]	= "0";
			char	out_message[256]= "0";
			int	base_chan	= pinIter->GetBoardChannel();
			int	gang_type[3]	= { 0, 0, 0 };
			int	gang_count	= 0;
			PinML	gang_pin[3];
			PinML	sub_pin[3];

			switch (base_chan)
			{
				case 0:
				case 8:
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1))
						{
							gang_count++;
							gang_type[0] = 2;
							gang_pin[0] = pin_valid[base_chan] + pin_valid[base_chan + 1];
							sub_pin[0]  = pin_valid[base_chan + 1];
						}
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1) &&
						    (valid[base_chan + 2] == 1) && (valid[base_chan + 3] == 1))
						{
							gang_count++;
							gang_type[1] = 4;
							gang_pin[1]  = pin_valid[base_chan + 0] + pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3];
							sub_pin[1]   = pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3];
						}
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1) &&
						    (valid[base_chan + 2] == 1) && (valid[base_chan + 3] == 1) &&
						    (valid[base_chan + 4] == 1) && (valid[base_chan + 5] == 1) &&
						    (valid[base_chan + 6] == 1) && (valid[base_chan + 7] == 1))
						{
							gang_count++;
							gang_type[2] = 8;
							gang_pin[2]  = pin_valid[base_chan + 0] + pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3] +
							               pin_valid[base_chan + 4] + pin_valid[base_chan + 5] +
							               pin_valid[base_chan + 6] + pin_valid[base_chan + 7]; 
							sub_pin[2]   = pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3] +
							               pin_valid[base_chan + 4] + pin_valid[base_chan + 5] +
							               pin_valid[base_chan + 6] + pin_valid[base_chan + 7]; 
						}
						break;
				case 2:
				case 10:
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1))
						{
							gang_count++;
							gang_type[0] = 2;
							gang_pin[0]  = pin_valid[base_chan] + pin_valid[base_chan + 1];
							sub_pin[0]   = pin_valid[base_chan + 1];
						}
						break;
				case 4:
				case 12:
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1))
						{
							gang_count++;
							gang_type[0] = 2;
							gang_pin[0]  = pin_valid[base_chan] + pin_valid[base_chan + 1];
							sub_pin[0]   = pin_valid[base_chan + 1];
						}
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1) &&
						    (valid[base_chan + 2] == 1) && (valid[base_chan + 3] == 1))
						{
							gang_count++;
							gang_type[1] = 4;
							gang_pin[1]  = pin_valid[base_chan + 0] + pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3];
							sub_pin[1]   = pin_valid[base_chan + 1] +
							               pin_valid[base_chan + 2] + pin_valid[base_chan + 3];
						}
						break;
				case 6:
				case 14:
						if ((valid[base_chan + 0] == 1) && (valid[base_chan + 1] == 1))
						{
							gang_count++;
							gang_type[0] = 2;
							gang_pin[0]  = pin_valid[base_chan] + pin_valid[base_chan + 1];
							sub_pin[0]   = pin_valid[base_chan + 1];
						}
						break;
				default:
						continue;
			}

    			PinGroupFilter	filtGrpBase(slot_pins, 16, base_chan);
    			utl_IPinML	pinInfoBase(filtGrpBase.PinMLGroup());

			basePin	= UTL_GetPinMLFromPgid(pinInfoBase.GetPgid());

			if (mode == 0)
			{
				sprintf(message, "Ganged channels: chan %d,", base_chan+1);
			}
			else
			{
				sprintf(message, "(Expect-Measurement). Ganged channels: chan %d,", base_chan+1);
			}

			for (int n = 0; n < gang_count; n++)
			{
				int		type = gang_type[n];
				double max_current(max_gang_current * type);
				switch (type)
				{
					case 2:
						VI.SetConfig(basePin, 1.5, max_current);
						isGanged = true;
						snprintf(out_message, sizeof(out_message), "%s %d;", message, base_chan + 2);
						break;
					case 4:
						VI.SetConfig(basePin, 1.5, max_current);
						isGanged = true;
						snprintf(out_message, sizeof(out_message), "%s %d, %d, %d;", message, base_chan + 2, base_chan + 3, base_chan + 4);
						break;
					case 8:
						VI.SetConfig(basePin, 1.5, max_current);
						isGanged = true;
						snprintf(out_message, sizeof(out_message), "%s %d, %d, %d, %d, %d, %d, %d;", message, base_chan + 2, base_chan + 3, base_chan + 4,
														base_chan + 5, base_chan + 6, base_chan + 7, base_chan + 8);
						break;
					default:
						break;
				}

   					internal_pin	= UTL_GetInternalPinML(gang_pin[n]);
   				utl_IPinML sub_pinML    = UTL_GetInternalPinML(sub_pin[n]);

				if (mode == 0) // Checker
				{
					char	ck_message[256];

					snprintf(ck_message, sizeof(ck_message), "%s Range=%2.1f A, FV=%2.1f V", out_message, ((2 == type) ? sw_current_range : sw_current_range/4.0), sw_volt_force);
#					if (DEBUG_IRANG_SETTING)
					VI.SetMeasureIRange(basePin, sw_current_range * type);
					VI.SetClampsI(basePin, sw_current_clamp * type);
#					else
					VI.SetMeasureIRange(basePin, sw_current_range);
					VI.SetClampsI(basePin, sw_current_clamp * type);
#					endif
					VI.ForceV(basePin, sw_volt_force);
					// In order to detect the faults on V-gang switches,
					// force 0 volts to those ganged channels  except the base channel.
					// setForceV_0V(sub_pinML);
					// if (verbose)
					// {
				 	//	GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Set Force voltage value to zero for sub_channels",  "");
					// }

					// Connect 0.1875 Ohm load resistor
#if (DEBUG_USING_2A_RANGE)
					DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_3_CONNECT);
#else
					DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT);
#endif

					// Connect channel HC to cal bus
					connectChannelToHcCalBus(internal_pin, 1);

				 	// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE: Break before gate on",  "");

   		 			// VI.SetMeasureSamples(basePin, SAMPLE_COUNT);
	   	        		VI.Gate(basePin, VI_GATE_ON);

					// VI.SetMeasureIRange(basePin, sw_current_range);
					hwc.usDelay().wait(reg.getTag(6000).get());

					FloatM1D	curr_meas1(1, 0.0);
#if (DEBUG_USING_2A_RANGE)
					double		expect_val = sw_volt_force / cal_resistance[1];
#else
					double		expect_val = sw_volt_force / cal_resistance[0];
#endif
				 	// GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "CWLEE: Break before make measurement",  "");
					DPS1DcvUtil::AlarmClear(internal_pin);
					VI.MeasureIAverage(basePin, curr_meas1, expect_val);
					DPS1DcvUtil::AlarmCheck(internal_pin, 0);

					// An average current measurement of one or more ganged pins needs to be performed before calling ReadMeasureGanged
					FloatM2D    expect_ganged_curr(basePin.GetNumPins(), type, expect_val/type);
					FloatM2D    actual_ganged_curr(basePin.GetNumPins(), type, 0.0);
					VIDIAG.ReadMeasureGanged(basePin, actual_ganged_curr, expect_ganged_curr);

					char	chan_message[132];

					sprintf(chan_message, "Output from each ganged channel");
					for (int n = 0; n < type; n++)
					{
#						if (USING_DIFFERENT_ID)
						bool check = GenericDlog::DLog(10000 + type * 1000 + base_chan * 10, slot, base_chan + n + 1, 
#						else
						bool check = GenericDlog::DLog(100 + type * 20, slot, base_chan + n + 1, 
#						endif
											actual_ganged_curr[SITE_1][0][n],
											expect_val / type,
											expect_val / type * 0.75,
											expect_val / type * 1.25, 
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, chan_message);
					}

#					if (USING_DIFFERENT_ID)
					bool check = GenericDlog::DLog(10000 + type * 1000 + base_chan * 10 + 5, slot, base_chan + 1, 
#					else
					bool check = GenericDlog::DLog(100 + type * 20 + 10, slot, base_chan + 1, 
#					endif
											curr_meas1[SITE_1][0], 
											expect_val,
											expect_val * 0.9,
											expect_val * 1.1, 
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, ck_message);

					VI.ForceV(basePin, 0.0);
					VI.Gate(basePin, VI_GATE_OFF_LOZ);
					connectChannelToHcCalBus(internal_pin, 0);
					// Disconnect 0.1875 Ohm load resistor
					DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
				}
				else	// Verify
				{
					//**************************************************************************************
					// Gang x2: 8A range, Vprog=1.5V,	Rload = 0.2||3, Measure = 8A (4A on each channel)
  					// Gang x2: 8A range, Vprog=0.75V,	Rload = 0.2||3, Measure = 4A (2A on each channel)
  					// Gang x2: 2A range, Vprog=6V,		Rload = 3, 		Measure = 2A (1A on each channel)
  					// Gang x2: 2A range, Vprog=3V,		Rload = 3, 		Measure = 1A (0.5A on each channel)
					//
  					// Gang x4: 8A range, Vprog=1.5V,	Rload = 0.2||3, Measure = 8A (2A on each channel)
  					// Gang x4: 8A range, Vprog=0.75V,	Rload = 0.2||3, Measure = 4A (1A on each channel)
  					// Gang x4: 2A range, Vprog=6V,		Rload = 3, 		Measure = 2A (0.5A on each channel)
  					// Gang x4: 2A range, Vprog=3V,		Rload = 3, 		Measure = 1A (0.25A on each channel)
					//
  					// Gang x8: 8A range, Vprog=1.5V,	Rload = 0.2||3, Measure = 8A (1A on each channel)
  					// Gang x8: 8A range, Vprog=0.75V,	Rload = 0.2||3, Measure = 4A (0.5A on each channel)
  					// Gang x8: 2A range, Vprog=6V,		Rload = 3, 		Measure = 2A (0.25A on each channel)
  					// Gang x8: 2A range, Vprog=3V,		Rload = 3, 		Measure = 1A (0.125A on each channel)
					//**************************************************************************************
					const double irange[2] = {8.0,    2.0};
					const double vforce[2] = {1.5,    6.0};
					const double resis[2]  = {0.1875, 3.0};

					for (int range = 0; range < 2; range++)
					{
						double OffsetExpect(0.0),    OffsetLoLimit(0.0),    OffsetHiLimit(0.0);
						std::string limitName = rangeNames[range];
						limitName = "OffsetLimit" + rangeNames[range];
						DiagSupportLib::GetTaskLimits(limitName.c_str(), OffsetExpect, OffsetLoLimit, OffsetHiLimit, 0.0, 0.0, 0.0);

						if (range == 0)
						{
							DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT);
						}
						else
						{
							DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_3_CONNECT);
						}

						// Connect channel HC to cal bus
						connectChannelToHcCalBus(internal_pin, 1);

#						if (DEBUG_IRANG_SETTING)
						VI.SetMeasureIRange(basePin, irange[range] * type);
						VI.SetClampsI(basePin, irange[range] * type);
#						else
						VI.SetMeasureIRange(basePin, irange[range]);
						VI.SetClampsI(basePin, irange[range]*type);
#						endif

						for (int point = 0; point < 2; point++)
						{
							double	local_vforce = 0.0;
							if (point == 0)
							{
								local_vforce = vforce[range];
							}
							else
							{
								local_vforce = vforce[range] / 2.0;
							}
							VI.ForceV(basePin, local_vforce);
	   	        				VI.Gate(basePin, VI_GATE_ON);
							if ((range == 0) && (point == 0))
							{
								hwc.usDelay().wait(reg.getTag(10000).get());
							}
							else
							{
								hwc.usDelay().wait(reg.getTag(6000).get());
							}

							if (verbose)
							{
								bool check = true;

								FloatM1D	volt_meas1(1, 0.0);
								DPS1DcvUtil::setupCalSupportSwitches(internal_pin,
												CAL_FH_TO_CALP_CONNECT | CAL_FH_TO_HC_CAL_FH_SW3_CONNECT);
								DPS1DcvUtil::setMeasureSourceMux(internal_pin, DPS1DcvUtil::DPS1MeasureCalbus);
								VI.SetMeasureVRange(basePin, 4.0);

								VI.MeasureVAverage(basePin, volt_meas1, local_vforce);
#								if (USING_DIFFERENT_ID)
								GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 1, slot, base_chan + 1, 
#								else
								check = GenericDlog::DLog(100 + type * 40 + 12, slot, base_chan + 1, 
#								endif
											volt_meas1[SITE_1][0], 
											local_vforce,
											local_vforce * 0.8,
											local_vforce * 1.2,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Voltage cross the load (CalBus)");
								DPS1DcvUtil::setupCalSupportSwitches(internal_pin,
												CAL_FH_TO_CALP_DISCONNECT | CAL_FH_TO_HC_CAL_FH_SW3_DISCONNECT);

								FloatM1D	volt_meas2(1, 0.0);
								DPS1DcvUtil::setMeasureSourceMux(internal_pin, DPS1DcvUtil::DPS1MeasureVoltage);
								VI.SetMeasureVRange(basePin, 4.0);
								VI.MeasureVAverage(basePin, volt_meas2, local_vforce);
#								if (USING_DIFFERENT_ID)
								GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 2, slot, base_chan + 1, 
#								else
								check = GenericDlog::DLog(100 + type * 40 + range * 15 + point * 5 + 0, slot, base_chan + 1, 
#								endif
											volt_meas2[SITE_1][0], 
											local_vforce,
											local_vforce * 0.8,
											local_vforce * 1.2,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Voltage cross the load (Channel)");
								DPS1DcvUtil::setMeasureSourceMux(internal_pin, DPS1DcvUtil::DPS1MeasureCurrent);
							}

							FloatM1D	curr_meas1(1, 0.0);
							double		expect_val = local_vforce / cal_resistance[range];

							if (point == 0)
							{
								DPS1DcvUtil::AlarmClear(internal_pin);
							}
							VI.MeasureIAverage(basePin, curr_meas1, expect_val);
							if (point == 0)
							{
								DPS1DcvUtil::AlarmCheck(internal_pin, 2);
							}
							// VI.Gate(basePin, VI_GATE_OFF_LOZ);

							if (verbose)
							{
#								if (USING_DIFFERENT_ID)
								GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 3, slot, base_chan + 1, 
#								else
								GenericDlog::DLog(100 + type * 40 + range * 15 + point * 5 + 2, slot, base_chan + 1, 
#								endif
											local_vforce,
											local_vforce,
											local_vforce * 0.999,
											local_vforce * 1.001,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, "Voltage force");

#								if (USING_DIFFERENT_ID)
								GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 4, slot, base_chan + 1, 
#								else
								GenericDlog::DLog(100 + type * 40 + range * 15 + point * 5 + 3, slot, base_chan + 1, 
#								endif
											cal_resistance[range],
											resis[range],
											resis[range] * 0.9,
											resis[range] * 1.1,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_OHM, "Load resistor");

#								if (USING_DIFFERENT_ID)
								GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 5, slot, base_chan + 1, 
#								else
								GenericDlog::DLog(100 + type * 40 + range * 15 + point * 5 + 4, slot, base_chan + 1, 
#								endif
											curr_meas1[SITE_1][0], 
											expect_val,
											expect_val * 0.9,
											expect_val * 1.1, 
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, "Measurement of ganged current");
							}

							char comment[256];

							snprintf(comment, sizeof(comment), "%s Range=%2.1f A, FV=%3.2f V", out_message, irange[range], local_vforce); 
#							if (USING_DIFFERENT_ID)
							bool check = GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 6, slot, base_chan + 1, 
#							else
							bool check = GenericDlog::DLog(100 + type * 40 + range * 15 + point * 5 + 1, slot, base_chan + 1, 
#							endif
											expect_val - curr_meas1[SITE_1][0], 
											0.0,
											-1.0 * (expect_val * loLimit + OffsetLoLimit * type),
											 1.0 * (expect_val * hiLimit + OffsetHiLimit * type),
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, comment);

							VI.ForceV(basePin, 0.0);
							VI.Gate(basePin, VI_GATE_OFF_LOZ);

						}		//for (int point = 0; point < 2; point++)

						// Disconnect channel from cal bus
						connectChannelToHcCalBus(internal_pin, 0);
						DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);

					}		// for (int range = 0; range < 2; range++)

				}

				VI.SetConfigIndependent(basePin);
				isGanged = false;

			}	// for (int n = 0; n < gang_count; n++)

		}	// for (pinIter = slot_pins.Begin(); !pinIter.End(); ++pinIter)

		VI.SetClampsI(allPins, save_clamp);
		// VI.ForceV(allPins, 0.0);

	}	//	for (slotItr = allPinsMap.begin();

//	DPS1DcvUtil::setupCalSupportSwitches(iPins, 
//					CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
	// DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_GangSwitchTest::Execute()

void DPS1_GangSwitchTest::TaskCleanup(const utl_IPinML& iPins)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	if ( isGanged )
	{
		VI.Gate(basePin, VI_GATE_OFF_LOZ);
		VI.SetConfigIndependent(basePin);  // This should restore clamps to 10mA and MIrange to 2A
		isGanged = false;

		// Disconnect channel from cal bus
		connectChannelToHcCalBus(internal_pin, 0);
		DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);

		// Set Measure Source Mux to 0
		DPS1DcvUtil::setMeasureSourceMux(internal_pin, DPS1DcvUtil::DPS1MeasureCurrent);
	}

	// Disconnect all cal support switches.
//	DPS1DcvUtil::setupCalSupportSwitches(iPins,
//			CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
	// DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	VI.ForceV(pins, 0.0, 6.0);
	VI.SetMeasureVRange(pins, 8.0);
   	VI.SetMeasureSamples(pins, 1);
}
