
/*************************************************************************
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_CurrentClamp.cpp
//
// Purpose:   DPS1 Current Clamp check, cal, and verify
//
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>

#include "instruments/dps1/common/DPS1_CurrentClamp.h"
#include "UnisonDiag.h"
#include "instruments/dps1/common/DPS1_DiagUtil.h"
#include "dev/PinGroupFilter.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UDSDiagSupport.h"
#include "instruments/dps1/check/DPS1_Check_TestID_Registry.h"
#include "instruments/dps1/common/DPS1_Cal_Vrf_TestID_Registry.h"
#include "UnisonDlog.h"
#include "DPS1TestSupport.h"
#include "config/phx_dps1/DPS1CalData.h"
#include "DPS1_CalSupport.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace std;
using namespace PHX_DPS1::SEG1::HHOG;

static const int	MAX_CHANNELS_PER_BOARD	= 16;
static const int	SAMPLE_COUNT			= 100;
static const int	CHK_TEST_POINTS			= 2;
static const int	CAL_TEST_POINTS			= 2;
static const int	VRF_TEST_POINTS			= 0;
static const double	MEASURE_DELAY			= 2.0e-3;		// CWLEE
// static const double EXTRA_OFFSET			= 0.08;			// 80 mA
static const double	OVERFLOW_FACTOR			= EXTRA_OFFSET + 0.30;

//***************************************************
// Check current overflow
//***************************************************
static void currentOverflow(const utl_IPinML &ipins, char *message)
{
	char buff[132];

	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	snprintf(buff, sizeof(buff), "No current clamp happens, %s", message);

	int index = 0;
	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		int 	slot = rItr.getSlotId();
	   	int		chan = rItr.getInstrRelativeId();

		reg.setResource(hwc.getResource());

		unsigned data = reg.read(DAC_CSR);
		data = data & DAC_CSR_OVRCURRFLG;
		if (!data)
		{
			GenericDlog::DLogPassMessage(slot, chan, 10, buff, "");
		}
	} 
}


//***************************************************
// Connect channels to cal bus
//***************************************************
static void connectCalConnect(const utl_IPinML &ipins, bool yes)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		unsigned data = CAL_CONNECT_EN_WE;
		if (yes)
		{
        	data |= CAL_CONNECT_EN;
		}
		reg.write(CAL_CONNECT, data);

		// Always disable the remote sense
		reg.write(DPS_CTRL, DPS_CTRL_OUTPUT_CONNECT_WE);
	};  // for sItr
}

//***************************************************
//	
//***************************************************
static bool ConnectSensePToResistor(
	const utl_IPinML 	&ipins,
	int					state
)
{
	unsigned long long connect = 0;

	switch (state)
	{
		case DPS1DcvUtil::CAL_RESISTOR_300K_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_30K_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_3K_CONNECT:
			connect = SENSEP_BUS_TO_LC_CAL_HS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_300_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_30_CONNECT:
			connect = SENSEP_BUS_TO_HC_CAL_HS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_3_CONNECT:
			connect = SENSEP_BUS_TO_2A_CAL_HS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT:
			// connect = SENSEP_BUS_TO_2A_CAL_HS_CONNECT | SENSEP_BUS_TO_8A_CAL_HS_CONNECT;
			connect = SENSEP_BUS_TO_8A_CAL_HS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_0P2_CONNECT:
			connect = SENSEP_BUS_TO_8A_CAL_HS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL:
			connect = SENSEP_BUS_TO_LC_CAL_HS_DISCONNECT | SENSEP_BUS_TO_HC_CAL_HS_DISCONNECT |
					  SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT | SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT;
			break;
	}

	return DPS1DcvUtil::setupCalSupportSwitches(ipins, connect);
}

//***************************************************
//	
//***************************************************
static bool ConnectSenseNToResistor(
	const utl_IPinML 	&ipins,
	int					state
)
{
	unsigned long long connect = 0;

	switch (state)
	{
		case DPS1DcvUtil::CAL_RESISTOR_300K_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_30K_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_3K_CONNECT:
			connect = SENSEN_BUS_TO_LC_CAL_LS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_300_CONNECT:
		case DPS1DcvUtil::CAL_RESISTOR_30_CONNECT:
			connect = SENSEN_BUS_TO_HC_CAL_LS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_3_CONNECT:
			connect = SENSEN_BUS_TO_2A_CAL_LS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT:
			// connect = SENSEN_BUS_TO_2A_CAL_LS_CONNECT | SENSEN_BUS_TO_8A_CAL_LS_CONNECT;
			connect = SENSEN_BUS_TO_8A_CAL_LS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_0P2_CONNECT:
			connect = SENSEN_BUS_TO_8A_CAL_LS_CONNECT;
			break;
		case DPS1DcvUtil::CAL_RESISTOR_DISCONNECT_ALL:
			connect = SENSEP_BUS_TO_LC_CAL_HS_DISCONNECT | SENSEP_BUS_TO_HC_CAL_HS_DISCONNECT |
					  SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT | SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT;
			break;
	}

	return DPS1DcvUtil::setupCalSupportSwitches(ipins, connect);
}

LTXC::DCVAPI::DiagStatus Dps1CurrentClampCCV::Execute(const utl_IPinML& iPins)
{
	bool	isCal(false);
	bool	isVrf(false);
	bool	is_sim = LTXC::Core::TesterBusIf().isSimMode();
	int		numTestPoints;
	bool	status (true);
	double	expect(0.0);
	double	loLimit(0.0);
	double	hiLimit(0.0);
	double	expect_cal(0.0);
	double	loLimit_cal(0.0);
	double	hiLimit_cal(0.0);
   	double	max_vrf_point(0.0);
   	double	min_vrf_point(0.0);
   	int		num_vrf_point(0);

	double	chk_clamp_values[CHK_TEST_POINTS]				= {0.05, 5.0};
	double	chk_current_range[CHK_TEST_POINTS]				= {0.2,  8.0};
	double	chk_cal_res_values[CHK_TEST_POINTS] 			= {30.0, 0.1875};
	int		chk_cal_res_index[CHK_TEST_POINTS] 				= {4, 6};
	int		chk_cal_res_connect[CHK_TEST_POINTS]			= { DPS1DcvUtil::CAL_RESISTOR_30_CONNECT,
																DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT
												  		  	  };
	unsigned long long	chk_cal_res_ground[CHK_TEST_POINTS]	= { P5V0_TO_200MA_FET_ON_CONNECT,
																P5V0_TO_8A_FET_ON_CONNECT | P5V0_TO_2A_FET_ON_CONNECT 
												  		  	  };
													 
	double	cal_clamp_values[CAL_TEST_POINTS]				= {0.05, 5.5};
	double	cal_current_range[CHK_TEST_POINTS]				= {0.2,  8.0};
	double	cal_cal_res_values[CAL_TEST_POINTS] 			= {30.0, 0.1875};
	int		cal_cal_res_index[CHK_TEST_POINTS] 				= {4, 6};
	int		cal_cal_res_connect[CAL_TEST_POINTS]			= { DPS1DcvUtil::CAL_RESISTOR_30_CONNECT,
																DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT
													  		  };
	unsigned long long cal_cal_res_ground[CHK_TEST_POINTS]	= { P5V0_TO_200MA_FET_ON_CONNECT,
																// P5V0_TO_8A_FET_ON_CONNECT
																P5V0_TO_8A_FET_ON_CONNECT | P5V0_TO_2A_FET_ON_CONNECT 
													  		  };

	DPS1IClampCalfactors	cal_data;

	double *test_point;
	double *resistor_used;
	double *irange;
	unsigned long long *ground_ptr;
	int	   *resistor_conn;
	int	   *resistor_index;
	int		verbose = 0;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Register &reg(hwc.getRegister());

	int checkerMode = 0;
   	DCVAPI::DiagSupportAPI::GetCharParameter("CCV_MODE", checkerMode);
	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	switch (checkerMode) {
	case 1:		// Checker
		GenericDlog::useRegistry(DPS1_ck_Registry);
		DiagSupportLib::GetTaskLimits("checkerTest100", expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
		numTestPoints	= CHK_TEST_POINTS;
		test_point		= chk_clamp_values;
		resistor_used	= chk_cal_res_values;
		resistor_conn	= chk_cal_res_connect;
		resistor_index	= chk_cal_res_index;
		ground_ptr		= chk_cal_res_ground;
		irange			= chk_current_range;
		break;
	case 2:		// Cal
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		DiagSupportLib::GetTaskLimits("calTest100",     expect,     loLimit,     hiLimit,     0.0, 0.0, 0.0);
		DiagSupportLib::GetTaskLimits("calTest1000",    expect_cal, loLimit_cal, hiLimit_cal, 0.0, 0.0, 0.0);
		numTestPoints	= CHK_TEST_POINTS;
		test_point		= cal_clamp_values;
		resistor_used	= cal_cal_res_values;
		resistor_conn	= cal_cal_res_connect;
		resistor_index	= cal_cal_res_index;
		ground_ptr		= cal_cal_res_ground;
		irange			= cal_current_range;
		isCal			= true;
   		cal_data.DPS1InitCal(iPins); //initialize and load calfactors
   		//std::vector for slot, channel, test pass/fail results, and actual measurements
   		cal_data.pinInfoStatusData1D.assign(iPins.GetNumPins(), DCV::PinInfoStatusData());
		break;
	case 3:		// Verify
		GenericDlog::useRegistry(DPS1_cal_vrf_Registry);
		DiagSupportLib::GetTaskLimits("verifyTest100",  expect, loLimit, hiLimit, 0.0, 0.0, 0.0);
   		DCVAPI::DiagSupportAPI::GetCharParameter("MAX_VRF_POINT", max_vrf_point);
   		DCVAPI::DiagSupportAPI::GetCharParameter("MIN_VRF_POINT", min_vrf_point);
   		DCVAPI::DiagSupportAPI::GetCharParameter("NUM_VRF_POINT", num_vrf_point);
		numTestPoints	= num_vrf_point;
		isVrf			= true;
		break;
	}

	GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

	DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);

	double	vrf_base	= min_vrf_point;
	double	vrf_gap		= (max_vrf_point - min_vrf_point) / (num_vrf_point - 1);
	int		vec_index	= 0;

	for (int chan = 0; chan < MAX_CHANNELS_PER_BOARD; chan++)
	{
   		PinGroupFilter	filtGrpBySlot(iPins, MAX_CHANNELS_PER_BOARD, chan);

   		utl_IPinML		pinInfoGrpBySlot(filtGrpBySlot.PinMLGroup());

		int				numPins		= pinInfoGrpBySlot.GetNumPins();
		if (numPins == 0) continue;

		PinML 			pins = UTL_GetPinMLFromPgid(pinInfoGrpBySlot.GetPgid());

		const Core::Resource rsrc(pinInfoGrpBySlot.GetFilteredTesterBusResource());

		DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

		// Connect channel to cal bus
		connectCalConnect(pinInfoGrpBySlot, true);
		// Connect channel to HC cal bus
		DPS1DcvUtil::connectHCCalBus(pinInfoGrpBySlot, true);

		DPS1DcvUtil::rangeGateControl(pinInfoGrpBySlot, true /*gate on*/);
		DPS1DcvUtil::outputGateControl(pinInfoGrpBySlot, false /*gate off*/);
		DPS1DcvUtil::enableCurrentSinking(pinInfoGrpBySlot, true);  // Always enabled, per Dave Leip

		// Connect measure source to SenseP and SenseN
		DPS1DcvUtil::setMeasureSourceMux(pinInfoGrpBySlot, DPS1DcvUtil::DPS1MeasureVoltage);

		VI.SetMeasureVRange(pins, 8.0);

		int	tmp_index = 0;
		for (int clamp_point = 0; clamp_point < numTestPoints; clamp_point++)
		{
			char		message[256];
			int			res_conn(0);
			FloatM1D	volt(numPins, 0.0);
			FloatM1D	resistance(numPins, 0.0);
			FloatM1D	expect_volt(numPins, 0.0);
			double		expect_curr(0.0);
			double		ptr_irange(0.0);

			unsigned long long 	res_gnd(0);

 			if (!isVrf)
			{
				if (isCal)
				{
					//*********************************************************************************
					// Grab the correct resistance of cal resistor
					//*********************************************************************************
					// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
					SlotIPinMLMap onePinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

					SlotIPinMLMap::iterator slotItr;

					int n = 0;
					for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
					{
						int 		slot		= (*slotItr).first;

						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
						resistance[SITE_1][n] = caldata.resistor.accessElement()[resistor_index[clamp_point]].getD(0);
						n++;
					}
					//*********************************************************************************
					// End of grab the correct resistance of cal resistor
					//*********************************************************************************

					tmp_index = vec_index;
				}
				else
				{
					for (int n = 0; n < numPins; n++)
					{
						resistance[SITE_1][n] = resistor_used[clamp_point];
					}
				}

				expect_curr = test_point[clamp_point];
				res_conn	= resistor_conn[clamp_point];
				res_gnd		= ground_ptr[clamp_point];
				ptr_irange	= irange[clamp_point];
				DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, res_gnd);
			}
			else
			{
				double test_curr = 0.0;

				if (clamp_point == numTestPoints - 1)
				{
					// Force the highest point is tested.
					expect_curr = max_vrf_point;
				}
				else
				{
					expect_curr = vrf_base + vrf_gap * clamp_point;
				}

				test_curr = expect_curr + OVERFLOW_FACTOR;

				if (test_curr <= 0.02)
				{
					ptr_irange	= 0.02;
					res_conn	= DPS1DcvUtil::CAL_RESISTOR_300_CONNECT;
					DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, P5V0_TO_20MA_FET_ON_CONNECT);
					//*********************************************************************************
					// Grab the correct resistance of cal resistor
					//*********************************************************************************
					// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
					SlotIPinMLMap onePinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

					SlotIPinMLMap::iterator slotItr;

					int n = 0;
					for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
					{
						int 		slot		= (*slotItr).first;

						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
						resistance[SITE_1][n] = caldata.resistor.accessElement()[3].getD(0);
						n++;
					}
					//*********************************************************************************
					// End of grab the correct resistance of cal resistor
					//*********************************************************************************
				}
				else if (test_curr <= 0.2)
				{
					ptr_irange	= 0.2;
					res_conn	= DPS1DcvUtil::CAL_RESISTOR_30_CONNECT;
					DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, P5V0_TO_200MA_FET_ON_CONNECT);
					//*********************************************************************************
					// Grab the correct resistance of cal resistor
					//*********************************************************************************
					// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
					SlotIPinMLMap onePinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

					SlotIPinMLMap::iterator slotItr;

					int n = 0;
					for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
					{
						int 		slot		= (*slotItr).first;

						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
						resistance[SITE_1][n] = caldata.resistor.accessElement()[4].getD(0);
						n++;
					}
					//*********************************************************************************
					// End of grab the correct resistance of cal resistor
					//*********************************************************************************

				}
				else if (test_curr <= 2.0)
				{
					ptr_irange	= 2.0;
					res_conn	= DPS1DcvUtil::CAL_RESISTOR_3_CONNECT;
					DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, P5V0_TO_2A_FET_ON_CONNECT);
					//*********************************************************************************
					// Grab the correct resistance of cal resistor
					//*********************************************************************************
					// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
					SlotIPinMLMap onePinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

					SlotIPinMLMap::iterator slotItr;

					int n = 0;
					for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
					{
						int 		slot		= (*slotItr).first;

						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
						resistance[SITE_1][n] = caldata.resistor.accessElement()[5].getD(0);
						n++;
					}
					//*********************************************************************************
					// End of grab the correct resistance of cal resistor
					//*********************************************************************************

				}
				else
				{
					ptr_irange	= 8.0;
					res_conn	= DPS1DcvUtil::CAL_RESISTOR_0P1875_CONNECT;
					DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot,  P5V0_TO_8A_FET_ON_CONNECT |
																			P5V0_TO_2A_FET_ON_CONNECT);
					//*********************************************************************************
					// Grab the correct resistance of cal resistor
					//*********************************************************************************
					// Extract the resistance of the cal resistor from each board's cal data/vobs/diags/instruments/dps1/check/DPS1_CurrentSinkTest.cpp
					SlotIPinMLMap onePinPerSlotMap(filtGrpBySlot.SlotPinMLGroupMap());

					SlotIPinMLMap::iterator slotItr;

					int n = 0;
					for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
					{
						int 		slot		= (*slotItr).first;

						Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
						LTXC::DPS1::DPS1CalData &caldata(LTXC::DPS1::DPS1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL, false));
						resistance[SITE_1][n] = caldata.resistor.accessElement()[6].getD(0);
						n++;
					}
					//*********************************************************************************
					// End of grab the correct resistance of cal resistor
					//*********************************************************************************

				}
			}

			// Connect SenseP and SenseN to the target cal resistor.
			ConnectSensePToResistor(pinInfoGrpBySlot, res_conn);
			ConnectSenseNToResistor(pinInfoGrpBySlot, res_conn);

			VI.SetMeasureIRange(pins, ptr_irange);

			// expect_volt = resistance * expect_curr;

			// Increase the voltage setting to cause current over the clamping current.
			volt = resistance * (expect_curr + OVERFLOW_FACTOR);

			for (int i = 0; i < numPins; i++)
			{
				if (expect_curr <= 4.0)
				{
					if (volt[SITE_1][i] > 6.0) volt[SITE_1][i] = 6.0;
				}
				else
				{
					if (volt[SITE_1][i] > 1.5) volt[SITE_1][i] = 1.5;
				}

				if (verbose)
				{
					printf("%d. volt=%e expect_curr=%e real_curr=%e resis=%e\n", i, volt[SITE_1][i],
											expect_curr, expect_curr + OVERFLOW_FACTOR, resistance[SITE_1][i]);
				}
			}

			VI.SetClampsI(pins, expect_curr);

			VI.SetMeasureSamples(pins, SAMPLE_COUNT);
			VI.SetMeasureDelay(pins, MEASURE_DELAY);

			VI.ForceV(pins, volt);
			VI.Gate(pins, VI_GATE_ON);
			hwc.usDelay().wait(reg.getTag(8000).get());
			
			if (verbose)
			{
				GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point after ForceV and before gate on",  "");
			}

			sprintf(message, "ForceV=%0.7fV;IClamp=%0.7fA;IRange %0.1fA cal resistor used", volt[SITE_1][0], expect_curr, ptr_irange);

			currentOverflow(pinInfoGrpBySlot, message);

			FloatM1D	current_vals(pins.GetNumPins(), expect_curr);

			// if (clamp_point == numTestPoints - 1)
			{
				DPS1DcvUtil::AlarmClear(pinInfoGrpBySlot);
			}
			VI.MeasureIAverage(pins, current_vals, expect_curr + EXTRA_OFFSET);
			// if (clamp_point == numTestPoints - 1)
			{
				DPS1DcvUtil::AlarmCheck(pinInfoGrpBySlot, 10, true);
			}

			int index	= 0;
			for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
			{
				int 	chan	= rItr.getInstrRelativeId();
				int 	slot	= rItr.getSlotId();

				sprintf(message, "ForceV=%0.7fV;IClamp=%0.7fA;IRange %0.1fA cal resistor used", volt[SITE_1][index], expect_curr, ptr_irange);

				// Extra 80 mA is added
				if (isCal)
				{
					bool check = true;
					if (clamp_point == numTestPoints - 1)
					{
						check = GenericDlog::DLog(clamp_point * 100, slot, chan+1, 
											current_vals[SITE_1][index], 
											expect_curr + EXTRA_OFFSET,
											expect_curr + EXTRA_OFFSET + loLimit_cal,
											expect_curr + EXTRA_OFFSET + hiLimit_cal,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
					}
					else
					{
						check = GenericDlog::DLog(clamp_point * 100, slot, chan+1, 
											current_vals[SITE_1][index], 
											expect_curr + EXTRA_OFFSET,
											expect_curr + EXTRA_OFFSET + loLimit,
											expect_curr + EXTRA_OFFSET + hiLimit,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);
					}
					cal_data.pinInfoStatusData1D[tmp_index].slot  = slot;
					cal_data.pinInfoStatusData1D[tmp_index].chNum = chan;
					cal_data.pinInfoStatusData1D[tmp_index].meas1D.push_back(current_vals[SITE_1][index]);
					cal_data.pinInfoStatusData1D[tmp_index].expect1D.push_back(expect_curr + EXTRA_OFFSET);
  					cal_data.pinInfoStatusData1D[tmp_index].isPass &= check;
					tmp_index++;
				}
				else
				{
					bool check = GenericDlog::DLog(clamp_point * 100, slot, chan+1, 
											current_vals[SITE_1][index], 
											expect_curr + EXTRA_OFFSET,
											expect_curr + EXTRA_OFFSET + loLimit,
											expect_curr + EXTRA_OFFSET + hiLimit,
   				 							DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_AMP, message);

				}

				index++;
			}

			VI.Gate(pins, VI_GATE_OFF_LOZ);
			VI.ForceV(pins, 0.0, 6.0);
			VI.SetClampsI(pins, 10.0e-3);

			DPS1DcvUtil::setupCalSupportSwitches(pinInfoGrpBySlot, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
		}
		if (isCal)
		{
			vec_index = tmp_index;
		}

		DPS1DcvUtil::ConnectChSensePToHcCalResistor(pinInfoGrpBySlot, false);
		DPS1DcvUtil::ConnectChSenseNToHcCalResistor(pinInfoGrpBySlot, false);
		DPS1DcvUtil::connectHCCalBus(pinInfoGrpBySlot, false);
		connectCalConnect(pinInfoGrpBySlot, false);
	}

	if (isCal)
	{
		cal_data.DPS1CalcAndStoreCal(400);

		for (int n = 0; n < iPins.GetNumPins(); n++)
		{
   	 		cal_data.pinInfoStatusData1D[n].expect1D.clear();
			cal_data.pinInfoStatusData1D[n].meas1D.clear();
		}
		cal_data.pinInfoStatusData1D.clear();
	}

	// Return status does not really matter:  the DCV datalogger controls the
	// status displayed in the diag summary, and stored in the PDB.
	return DCVAPI::DIAGSTATUS_PASS;
}

void Dps1CurrentClampCCV::TaskCleanup(const utl_IPinML& iPins)
{
	// Select any available channel on the slot
	PinGroupFilter	filtGrpOneChanSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);
	PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	// Cleanup must iterate through each selected crate/cage, because DcvPmu
	// functions require a single slot number as input.  It can be any slot in
	// the cage.
	CageIPinMLMap 	cagePinGrpOneChanSlotMap(filtGrpOneChanSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpOneChanSlotMap.begin(); cageItr!= cagePinGrpOneChanSlotMap.end(); ++cageItr ) {

		utl_IPinML cageIpins = ((*cageItr).second);
		PinML cagePins = UTL_GetPinMLFromPgid(cageIpins.GetPgid());
		utl_IPinMLIter iPinItr(((*cageItr).second).Begin());
		int slot = (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate

		// Disconnect cal bus from backplane, CPIN::CALBUS
		DPS1DcvUtil::connectCalBusToBackplane(cageIpins, DPS1DcvUtil::CAL_BUS_DISCONNECT);

		// Disconnect cal bus from daughterboard (DPS1::LOAD_CAL_CTRL)
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

		// Set Measure Source Mux to 0 (cal)
		DPS1DcvUtil::setMeasureSourceMux(cageIpins, DPS1DcvUtil::DPS1MeasureCurrent);
	} // for cageItr

	VI.Gate(pins, VI_GATE_OFF_LOZ);
	VI.ForceV(pins, 0.0, 6.0);
	VI.SetMeasureIRange(pins, 2.0);
	VI.SetClampsI(pins, 10.0e-3);
	VI.SetMeasureDelay(pins, 4.0e-6);
	VI.SetMeasureSamples(pins, 1);
	DPS1DcvUtil::connectHCCalBus(iPins, false);
	connectCalConnect(iPins, false);
}
