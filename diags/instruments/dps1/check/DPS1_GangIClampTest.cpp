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
// Module: DPS1_GangIClampTest.cpp
//
// Purpose: Check the gang current clamp
//
// History:
//  06/26/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskLimits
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

#define	USING_DIFFERENT_ID	1

static const int	SAMPLE_COUNT	= 100;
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

LTXC::DCVAPI::DiagStatus DPS1_GangIClampTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	int		verbose	= 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();
	double 	expect(0.0), loLimit(0.0), hiLimit(0.0);

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
	GenericDlog::DLogTestTitle("Ganging IClamp Vrf");
	DiagSupportLib::GetTaskLimits("verifyError",  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);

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
		utl_IPinML	slot_pins			= (*slotItr).second;
   		PinML 		allPins				= UTL_GetPinMLFromPgid(slot_pins.GetPgid());

		int		valid[16]			= { 0, 0, 0, 0, 0, 0, 0, 0,
									0, 0, 0, 0, 0, 0, 0, 0 };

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

		// Generalet PinML for each selected pin
		PinML	pin_valid[16];
		for (PinMLIter pinMlItr = allPins.Begin(); !pinMlItr.End(); ++pinMlItr)
		{
			PinML		pin_local	= *pinMlItr;
			utl_IPinML	pinml_local	= UTL_GetInternalPinML(pin_local);
			utl_IPinMLIter 	pinItr_local	= pinml_local.Begin();
			int		chan_id		= pinItr_local->GetBoardChannel();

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

			sprintf(message, "IClamp channels: chan %d,", base_chan + 1);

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
					const double irange[2]			= {8.0,     2.0};
					const double vforce[2]			= {1.5,     6.0};
					const double resis[2]			= {0.1875,  3.0};

					for (int range = 0; range < 2; range++)
					{
						if (range == 0)
						{
							DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT);
						}
						else
						{
							DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_3_CONNECT);
						}

						// Connect channel to HC cal bus
						connectChannelToHcCalBus(internal_pin, 1);

						VI.SetMeasureIRange(basePin, irange[range]);

						for (int point = 0; point < 2; point++)
						{
							double	local_vforce = 0.0;
							double	local_iclamp = 0.0;
							if (point == 0)
							{
								local_vforce = vforce[range];
							}
							else
							{
								local_vforce = vforce[range] / 2.0;
							}
							local_iclamp = local_vforce / resis[range] - 0.2 * (type / 2);
							if (local_iclamp > 7.0)	local_iclamp = 7.0;

							VI.SetClampsI(basePin, local_iclamp);
							VI.ForceV(basePin, local_vforce);
	   	        				VI.Gate(basePin, VI_GATE_ON);

							if ((range == 0) && (point == 0))
							{
								hwc.usDelay().wait(reg.getTag(10000).get());
							}
							else
							{
								hwc.usDelay().wait(reg.getTag(4000).get());
							}

							FloatM1D	curr_meas1(1, 0.0);

							if (point == 0)
							{
								DPS1DcvUtil::AlarmClear(pinInfoBase);
							}
							VI.MeasureIAverage(basePin, curr_meas1, local_iclamp + 0.08);
							if (point == 0)
							{
								DPS1DcvUtil::AlarmCheck(pinInfoBase, 100, true);
							}

							char comment[256];

							snprintf(comment, sizeof(comment), "%s Range=%2.1f A, FV=%3.2f V I=%6.4f A", out_message, irange[range], local_vforce,
																			local_vforce / resis[range]); 
							bool check = GenericDlog::DLog(100000 + type * 20000 + range * 5000 + base_chan * 100 + point * 10 + 6, slot, base_chan+1, 
											curr_meas1[SITE_1][0], 
											local_iclamp + 0.08 * type,
											local_iclamp,
											local_iclamp + 0.16 * type,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, comment);

							VI.ForceV(basePin, 0.0);
							VI.Gate(basePin, VI_GATE_OFF_LOZ);
						}	// for (int point = 0; point < 2; point++)

						// Disconnect channel from HC cal bus
						connectChannelToHcCalBus(internal_pin, 0);
						DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);

					}	// for (int range = 0; range < 2; range++)

					VI.SetConfigIndependent(basePin);
					isGanged = false;
				}

			}	// for (int n = 0; n < gang_count; n++)

		}	// for (pinIter = slot_pins.Begin(); !pinIter.End(); ++pinIter)

		VI.SetClampsI(allPins, save_clamp);

	}	//	for (slotItr = allPinsMap.begin();

//	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);
//	DPS1DcvUtil::setupCalSupportSwitches(iPins, 
//					CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
	// DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	return  DCVAPI::DIAGSTATUS_PASS;

} // end DPS1_GangIClampTest::Execute()


void DPS1_GangIClampTest::TaskCleanup(const utl_IPinML& iPins)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	if ( isGanged )
	{
		VI.Gate(basePin, VI_GATE_OFF_LOZ);
		VI.SetConfigIndependent(basePin);  // This should restore clamps to 10mA and MIrange to 2A
		isGanged = false;

		// Disconnect HC cal bus and cal load resistor
		connectChannelToHcCalBus(internal_pin, 0);
		DPS1DcvUtil::ConnectCalResistorToBoardCalBus(internal_pin, DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL);
	}
	// Set Measure Source Mux to 0
//	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureCurrent);

	// Disconnect all cal support switches.
//	DPS1DcvUtil::setupCalSupportSwitches(iPins,
//			CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
	// DPS1DcvUtil::outputGateControl(iPins, false /*gate off*/);

	VI.ForceV(pins, 0.0, 6.0);
	VI.SetMeasureSamples(pins, 1);
}

