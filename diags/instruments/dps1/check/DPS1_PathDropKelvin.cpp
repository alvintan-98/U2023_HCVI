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
// Module: DPS1_PathDropKelvinTest.cpp
//
// Purpose: Check Kelvin alarm
//
// History:
//  04/01/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////
#include "DPS1_Checker.h"                                       // Class definition (must be first #include)
#include "UnisonDiag.h"                                         // For utl_IPinML, FloatS1D
#include "vector"
#include "string"
#include "DcvApiDiagSupport.h"
#include "dev/PinGroupFilter.h"                                 // PinGroupFilter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "DPS1_Check_TestID_Registry.h"
#include "../common/DPS1_DiagUtil.h"
#include "libdiags/thctl_DcvPmu/thctl_DcvPmu.h"
#include "config/phx_dps1/DPS1Globals.h"

static const int	SAMPLE_COUNT		= 30;
static const int	WAIT_IN_USEC		= 20000;

static FloatM1D		kelvin_save;

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG0::CPIN;
using namespace PHX_DPS1::SEG1::HHOG;
using namespace DCV;
using namespace LTXC::DCVAPI;
using namespace UTL;

static void GetRegisterDump(const utl_IPinML &ipins, int test_point)
{
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		int 	slot = rItr.getSlotId();
	   	int		chan = rItr.getInstrRelativeId();

		reg.setResource(hwc.getResource());
		unsigned int data1 = reg.read(KDAC_TH);
		unsigned int data2 = reg.read(CAL_SW_HI);
		unsigned int data3 = reg.read(CAL_SW_LO);
		unsigned int data4 = reg.read(CAL_CONNECT);
		unsigned int data5 = reg.read(DPS_CTRL);
		unsigned int data6 = reg.read(KDAC_CFG);

		printf("Test point %d: s=%d c=%d kdac_th=%X sw_hi=%X sw_lo=%X cal_connect=%X dps_ctrl=%X kdac_cfg=%X\n",
				test_point, slot, chan, data1, data2, data3, data4, data5, data6);
	}
}
	
static void SetKelvinDAC(const utl_IPinML &ipins, double data)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	unsigned int value = static_cast<unsigned int>(static_cast<int>(data / 0.016 + 0.5));
	value = (( value & 0xFF) << 4) | KDAC_TH_DAC_CODE_WE;

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );

		reg.write(KDAC_TH, value);
	};  // for sItr
}

static void connectChannelToCalBus(const utl_IPinML &ipins, int connect)
{
	// Translate utl_IPinML to Core::Resource
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &reg(hwc.getRegister());

	// Loop through all selected channels, one slot / segment at a time.
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setResource( *sItr );
		unsigned data1 = CAL_CONNECT_EN_WE;
		unsigned data2 = DPS_CTRL_OUTPUT_CONNECT_WE;

		if (connect)
		{
			data1 |= (connect << CAL_CONNECT_EN_OFFSET);
		}
		else
		{
			data2 |= (connect << DPS_CTRL_OUTPUT_CONNECT_OFFSET);
		}
		reg.write(CAL_CONNECT, data1);
		reg.write(DPS_CTRL,    data2);
	};  // for sItr
}

static void GetKelvinStatus(const utl_IPinML &ipins, unsigned id, unsigned expect, int type)
{
	char str[128];
	const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	// Loop through all selected PPMU's.
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);

		int 	slot = rItr.getSlotId();
	   	int		chan = rItr.getInstrRelativeId();

		reg.setResource(hwc.getResource());
		unsigned int data = (reg.read(DPS_CTRL) & (DPS_CTRL_KELVIN_H_ERR | DPS_CTRL_KELVIN_L_ERR)) >> DPS_CTRL_KELVIN_L_ERR_OFFSET;
	
		switch (type)
		{
			case 0:
			default:
				sprintf(str, "Path Drop Kelvin Test, KDAC=1.0V");
				break;
			case 1:
				sprintf(str, "Path Drop Kelvin Test, KDAC=1.4V");
				break;
			case 2:
				sprintf(str, "Open-Kelvin High Alarm Test");
				break;
			case 3:
				sprintf(str, "Open-Kelvin Low Alarm Test");
				break;
		}
		GenericDlog::DLog(id, slot, chan+1, data, expect, expect, expect,
   			 						DCV::DLOG_SCALE_NONE,
									DCV::DLOG_UNIT_HEX32, str);

	};  // for sItr
}


LTXC::DCVAPI::DiagStatus DPS1_PathDropKelvinTest::Execute(const utl_IPinML& iPins)
{
	int		test_id = 0;
	bool	is_sim	= LTXC::Core::TesterBusIf().isSimMode();

	verbose = false;

	GenericDlog::useRegistry(DPS1_ck_Registry);
	GenericDlog::DLogTestTitle("Kelvin Chk");

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	PinML		pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

	kelvin_save = VI.GetKelvinAlarmThreshold(pins);

	DCVAPI::DiagSupportAPI::GetCharParameter("Verbose",	verbose);

	DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
	DPS1DcvUtil::setupCalSupportSwitches(iPins, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);
	DPS1DcvUtil::setMeasureSourceMux(iPins, DPS1DcvUtil::DPS1MeasureVoltage);
	DPS1DcvUtil::connectHCCalBus(iPins, false);
	connectChannelToCalBus(iPins, 0);

	if (verbose)
	{
		GetRegisterDump(iPins, 0);
		GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point at the initial condition.",  "");
	}

	VI.Disconnect(pins);

	SetKelvinDAC(iPins, 1.0);
	hwc.usDelay().wait(reg.getTag(1000).get());
	GetKelvinStatus(iPins, 100, 3, 0);

	SetKelvinDAC(iPins, 1.4);
	hwc.usDelay().wait(reg.getTag(1000).get());
	GetKelvinStatus(iPins, 200, 0, 1);

	SetKelvinDAC(iPins, 4.08);
	hwc.usDelay().wait(reg.getTag(1000).get());

	if (verbose)
	{
		GetRegisterDump(iPins, 1);
		GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point at the end of path drop Kelvin test.",  "");
	}

	PinGroupFilter filtGrpAllChansPerSlot(iPins, 1);   // Select all chans for the slot
	CageIPinMLMap 	cagePinGrpSlotMap(filtGrpAllChansPerSlot.CagePinMLGroupMap());
	CageIPinMLMap::iterator cageItr;
	for (cageItr = cagePinGrpSlotMap.begin(); cageItr!= cagePinGrpSlotMap.end(); ++cageItr)
	{
		int				thc_slot 	= 0;
		utl_IPinML		cageIpins	= ((*cageItr).second);
		PinML 			cagePins	= UTL_GetPinMLFromPgid(cageIpins.GetPgid());
		utl_IPinMLIter	iPinItr(((*cageItr).second).Begin());
		int 			firstSlot	= (*iPinItr).GetBoardSlot();  // Slot associated with first DPS1 pin in crate
		if (firstSlot < 30)
		{
			thc_slot = 30;
		}
		else
		{
			thc_slot = 62;
		}

		if (verbose)
		{
			GetRegisterDump(iPins, 2);
			GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 0, "Break point at the beginning of open Kelvin test.",  "");
		}

		// Test Kelvin high alarm
		g_pmu->init(thc_slot);
		g_pmu->gate_off(thc_slot, 1);
		DPS1DcvUtil::connectCalBusToBackplane(cageIpins, DPS1DcvUtil::CAL_BUS_CONNECT);

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_FH_TO_HC_CAL_FH_CONNECT		|
														SENSEP_BUS_TO_HC_CAL_HS_CONNECT |
														SENSEN_BUS_TO_HC_CAL_LS_CONNECT);

		g_pmu->force(thc_slot, 1, -0.05, 10.0, 0.1, 0.1, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());
		g_pmu->gate_on(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(WAIT_IN_USEC).get());

		if (verbose)
		{
			GetRegisterDump(cageIpins, 3);
			GenericDlog::DLogPassMessage(firstSlot, 0, 0, "Break point before check Kelvin high alarm.",  "");
		}

		for (utl_IPinMLIter pinIter(cageIpins.Begin()); !pinIter.End(); ++pinIter)
		{
			int					pgid	= pinIter->GetPgid();
			UTL::PinML const &	isPinML	= UTL_GetPinMLFromPgid(pgid);
   		 	utl_IPinML 			isPin	= UTL_GetInternalPinML(isPinML);

			connectChannelToCalBus(isPin, 1);
			hwc.usDelay().wait(reg.getTag(1000).get());
			GetKelvinStatus(isPin, 300, 2, 2);
			connectChannelToCalBus(isPin, 0);
			hwc.usDelay().wait(reg.getTag(1000).get());
		}

		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_FH_TO_HC_CAL_FH_DISCONNECT		|
														SENSEN_BUS_TO_HC_CAL_LS_DISCONNECT	|
														SENSEP_BUS_TO_HC_CAL_HS_DISCONNECT);

		hwc.usDelay().wait(reg.getTag(2000).get());

		g_pmu->force(thc_slot, 1, 0.0, 10.0, 0.1, 0.1, DcvPmu::ForceVoltage);
		g_pmu->open_relay_cal_bus(thc_slot, 1);
		g_pmu->gate_off(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());


		// Test Kelvin low alarm
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_FH_TO_HC_CAL_FH_CONNECT);
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, SENSEP_BUS_TO_LC_CAL_HS_CONNECT);
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, SENSEN_BUS_TO_8A_CAL_LS_CONNECT);

		g_pmu->force(thc_slot, 1, -0.05, 10.0, 0.1, 0.1, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());
		g_pmu->gate_on(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(WAIT_IN_USEC).get());

		if (verbose)
		{
			GetRegisterDump(iPins, 4);
			GenericDlog::DLogPassMessage(firstSlot, 0, 0, "Break point before check Kelvin low alarm.",  "");
		}

		// On purpose to do one channel a time.
		// If I do all the channels ate once, some of the channels may fail
		for (utl_IPinMLIter pinIter(cageIpins.Begin()); !pinIter.End(); ++pinIter)
		{
			int					pgid	= pinIter->GetPgid();
			UTL::PinML const &	isPinML	= UTL_GetPinMLFromPgid(pgid);
   		 	utl_IPinML 			isPin	= UTL_GetInternalPinML(isPinML);

			connectChannelToCalBus(isPin, 1);
			hwc.usDelay().wait(reg.getTag(1000).get());
			GetKelvinStatus(isPin, 400, 1, 3);
			connectChannelToCalBus(isPin, 0);
			hwc.usDelay().wait(reg.getTag(1000).get());
		}

		g_pmu->gate_off(thc_slot, 1);
		g_pmu->force(thc_slot, 1, 0.0, 10.0, 0.1, 0.1, DcvPmu::ForceVoltage);
		g_pmu->open_relay_cal_bus(thc_slot, 1);
		hwc.usDelay().wait(reg.getTag(2000).get());
		DPS1DcvUtil::connectCalBusToBackplane(cageIpins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
		DPS1DcvUtil::setupCalSupportSwitches(cageIpins, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

		hwc.usDelay().wait(reg.getTag(50000).get());

		if (verbose)
		{
			GetRegisterDump(iPins, 5);
			GenericDlog::DLogPassMessage(firstSlot, 0, 0, "Break point at the end of test.",  "");
		}
	}

	VI.SetKelvinAlarmThreshold(pins, kelvin_save);

	return DCVAPI::DIAGSTATUS_PASS;
}


static const int	FIRST_THCTL_SLOT		= 30;
static const int	SECOND_THCTL_SLOT		= 62;

void DPS1_PathDropKelvinTest::TaskCleanup(const utl_IPinML& iPins)
{
	PinML		pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

   	PinGroupFilter filterOnePinPerSlot(iPins, MAX_RESOURCES_PER_BOARD_DPS1);	// Select any available channel on the slot
   	utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
	SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

	int	thc_valid[2] = {0, 0};

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = onePinPerSlotMap.begin(); slotItr!= onePinPerSlotMap.end(); slotItr++ )
	{
		int 	slot = (*slotItr).first;

		if (slot <= FIRST_THCTL_SLOT)	thc_valid[0] = 1;
		else							thc_valid[1] = 1;

	}
	if (thc_valid[0] == 1) UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);
	if (thc_valid[1] == 1) UTL_SYSTEMDIAG::InitDCSubSystem(SECOND_THCTL_SLOT);

	connectChannelToCalBus(iPins, 0);	// Disconnect channels from cal bus
	DPS1DcvUtil::connectCalBusToBackplane(iPins, DPS1DcvUtil::CAL_BUS_DISCONNECT);
	DPS1DcvUtil::setupCalSupportSwitches(iPins, CAL_SWITCH_LOW_DISCONNECT_ALL | CAL_SWITCH_HIGH_DISCONNECT_ALL);

	VI.SetKelvinAlarmThreshold(pins, kelvin_save);
}
