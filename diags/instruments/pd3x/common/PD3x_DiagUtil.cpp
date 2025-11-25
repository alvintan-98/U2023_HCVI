/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_DiagUtil.h
//
// Purpose: Utility functions for use by PD3x diags.
//
// History:
//          02/20/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "PD3x_DiagUtil.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "dev/PinGroupFilter.h"
#include "dev/PinSupport.h"                // for utl_IPinML, etc.
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"              // PD3x registers
#include "config/phx_pd3x/PD3xGlobals.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"                       // for systemThctl
#include "UDSDiagSupport.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "DCVDatalog/genericDlog.h"
#include <iomanip>
#include <string>
#include "system/diag/SYSTEMDiag.h"          // UTL_SYSTEMDIAG
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#include "vi/diag/VIDiag.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"


namespace {
	int const MEM_SWITCH_MAX_DELAY(500); //micro sec
	double const MEM_SWITCH_OPEN_DELAY(500); //micro sec
	double const MEM_SWITCH_CLOSE_DELAY(500); //micro sec
	double const DAC0_LVL_VAL_LSB(267.03e-6);
}

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace UTL;
using namespace DCVAPI;


// Copy constructor
PinInfoStatusData::PinInfoStatusData(const PinInfoStatusData &from)
{
	slot = from.slot;
	chNum = from.chNum;
	meas1D = from.meas1D;
	expect1D = from.expect1D;
	isPass = from.isPass;
}

PinInfoStatusData& PinInfoStatusData::operator=(const PinInfoStatusData &rhs)
{
	if (this != &rhs) {
		slot = rhs.slot;
		chNum = rhs.chNum;
		meas1D = rhs.meas1D;
		expect1D = rhs.expect1D;
		isPass = rhs.isPass;
	}
	return *this;
}

bool PD3xDcvUtil::checkFingerBoard(const utl_IPinML& iPins)
{
	bool ret_val = true;

	PinGroupFilter filterAllPinPerSlot(iPins, 1);         // Select all channels on the slot
	SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

	Core::Instrument *lbMod0(NULL);
	Core::Instrument *lbMod1(NULL);
	Core::Instrument *curLB(NULL);

	SlotIPinMLMap::iterator slotItr;
	for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); ++slotItr) {
		int slot = slotItr->first;
		int modNum = (slot < 32) ? 0 : 1;

		switch (modNum) {
			case 0:
				if (lbMod0 == NULL)
					lbMod0 = Phx_digitalUtils::getMainStreet(0);
				curLB = lbMod0;
				break;
			case 1:
				if (lbMod1 == NULL)
					lbMod1 = Phx_digitalUtils::getMainStreet(1);
				curLB = lbMod1;
				break;
		}

		if (curLB != NULL) {
			CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));
			if (!mainStreet) {
				DCV::GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Mainstreet is not found.","");
				ret_val = false;
				continue;
			}

			if (!DCVAPI::DiagSupportAPI::rightFingerBoard(curLB, slot, "LTXC_FB_PD1x")) {
				DCV::GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Improper/No Finger board.","");
				ret_val = false;
				continue;
			}

		} else {
			DCV::GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Cannot find Mainstreet for the slot.","");
			ret_val = false;
			continue;
		}
	}   // for (slotItr ...

	return ret_val;
}

void PD3xDcvUtil::connectCalBusToBackplane(utl_IPinML const & iPins, int calbusRly, PD3xSwitchState state)
{
	using namespace LTXC::PHX_PD3x::SEG0::CPIN;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	// do a polling before connect in case the runtime is in the middle of the sequence
	hwc.usDelay().wait();

	const unsigned seg0 = 0;
	int chSwState(0);
	int delayTime(0);

	//Check which relay should change
	if (state == CONNECT){

		chSwState =
			((calbusRly & HF)    ? CALBUS_HF | CALBUS_HF_WE : 0 )      |
			((calbusRly & LF)    ? CALBUS_LF | CALBUS_LF_WE : 0 )      |
			((calbusRly & HS)    ? CALBUS_HS | CALBUS_HS_WE : 0 )      |
			((calbusRly & LS)    ? CALBUS_LS | CALBUS_LS_WE : 0 )      |
			((calbusRly & GUARD) ? CALBUS_G  | CALBUS_G_WE  : 0 )      ;

		delayTime = MEM_SWITCH_CLOSE_DELAY;
	} else if (state == DISCONNECT) {
		chSwState =
			((calbusRly & HF)    ? CALBUS_HF_WE : 0 )      |
			((calbusRly & LF)    ? CALBUS_LF_WE : 0 )      |
			((calbusRly & HS)    ? CALBUS_HS_WE : 0 )      |
			((calbusRly & LS)    ? CALBUS_LS_WE : 0 )      |
			((calbusRly & GUARD) ? CALBUS_G_WE  : 0 )      ;

		delayTime = MEM_SWITCH_OPEN_DELAY;
	}

	// Loop through all selected boards.
	// This iterator selects one pin per board from the pin (resource) list.
	// That's appropriate, because the cal bus relays, are per-board resources.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		if (! instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					"Core::Instrument object not found", detail.str());
		}  // if instr

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
		reg.setRegisterBus(regBus);
		reg.write(CALBUS, chSwState);
	}  // for sItr
	hwc.usDelay().wait(reg.getTag(delayTime).get()); 
}


void PD3xDcvUtil::connectResistorSwitch(utl_IPinML const & iPins, const int switchResistor, PD3xSwitchState state, int optional)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	// do a polling before connect in case the runtime is in the middle of the sequence
	hwc.usDelay().wait();

	int swResistor(switchResistor);
	int switchStateST1(0);
	int switchStateST2(0);
	int switchStateST3(0);
	int delayTime(0);
	const unsigned seg1(1);

	if ((swResistor & R24P9F) || (swResistor & R100F) || (swResistor & R_2P5V) || (swResistor & R_0V))
		delayTime = MEM_SWITCH_MAX_DELAY;

	//Check which relay should change
	if ((state == CONNECT) || optional){

		swResistor = (state == CONNECT) ? switchResistor : optional;

		switchStateST1 |=
			((swResistor & R24P9F) ? CPSW_ST1_24R9F | CPSW_ST1_24R9F_WE : 0)            |
			((swResistor & R100F) ? CPSW_ST1_100RF | CPSW_ST1_100RF_WE : 0)             |
			((swResistor & R499F) ? CPSW_ST1_499RF | CPSW_ST1_499RF_WE : 0)             |
			((swResistor & R2K37F) ? CPSW_ST1_2K37F | CPSW_ST1_2K37F_WE : 0)            |
			((swResistor & R10K2F) ? CPSW_ST1_10K2F | CPSW_ST1_10K2F_WE : 0)            |
			((swResistor & R47K5F) ? CPSW_ST1_47K5F | CPSW_ST1_47K5F_WE : 0)            |
			((swResistor & R200KF) ? CPSW_ST1_200KF | CPSW_ST1_200KF_WE : 0)            |
			((swResistor & R953KF) ? CPSW_ST1_953KF | CPSW_ST1_953KF_WE : 0)            |

			((swResistor & R24P9S) ? CPSW_ST1_24R9S | CPSW_ST1_24R9S_WE : 0)            |
			((swResistor & R100S) ? CPSW_ST1_100RS | CPSW_ST1_100RS_WE : 0)             |
			((swResistor & R499S) ? CPSW_ST1_499RS | CPSW_ST1_499RS_WE : 0)             |
			((swResistor & R2K37S) ? CPSW_ST1_2K37S | CPSW_ST1_2K37S_WE : 0)            |
			((swResistor & R10K2S) ? CPSW_ST1_10K2S | CPSW_ST1_10K2S_WE : 0)            |
			((swResistor & R47K5S) ? CPSW_ST1_47K5S | CPSW_ST1_47K5S_WE : 0)            |
			((swResistor & R200KS) ? CPSW_ST1_200KS | CPSW_ST1_200KS_WE : 0)            |
			((swResistor & R953KS) ? CPSW_ST1_953KS | CPSW_ST1_953KS_WE : 0)            ;

		switchStateST2 |=
			((swResistor & R_2P5V) ? CPSW_ST2_R_2P5V | CPSW_ST2_R_2P5V_WE : 0)          |
			((swResistor & R_0V) ? CPSW_ST2_R_0V | CPSW_ST2_R_0V_WE : 0)                ;

		switchStateST3 |=
			((swResistor & R_COM_LS) ? CPSW_ST3_R_COM_LS | CPSW_ST3_R_COM_LS_WE : 0)    ;

	}

	if ((state == DISCONNECT) || optional) {

		swResistor = (state == DISCONNECT) ? switchResistor : optional;

		switchStateST1 |=
			((swResistor & R24P9F) ? CPSW_ST1_24R9F_WE : 0)            |
			((swResistor & R100F) ? CPSW_ST1_100RF_WE : 0)             |
			((swResistor & R499F) ? CPSW_ST1_499RF_WE : 0)             |
			((swResistor & R2K37F) ? CPSW_ST1_2K37F_WE : 0)            |
			((swResistor & R10K2F) ? CPSW_ST1_10K2F_WE : 0)            |
			((swResistor & R47K5F) ? CPSW_ST1_47K5F_WE : 0)            |
			((swResistor & R200KF) ? CPSW_ST1_200KF_WE : 0)            |
			((swResistor & R953KF) ? CPSW_ST1_953KF_WE : 0)            |

			((swResistor & R24P9S) ? CPSW_ST1_24R9S_WE : 0)            |
			((swResistor & R100S) ? CPSW_ST1_100RS_WE : 0)             |
			((swResistor & R499S) ? CPSW_ST1_499RS_WE : 0)             |
			((swResistor & R2K37S) ? CPSW_ST1_2K37S_WE : 0)            |
			((swResistor & R10K2S) ? CPSW_ST1_10K2S_WE : 0)            |
			((swResistor & R47K5S) ? CPSW_ST1_47K5S_WE : 0)            |
			((swResistor & R200KS) ? CPSW_ST1_200KS_WE : 0)            |
			((swResistor & R953KS) ? CPSW_ST1_953KS_WE : 0)            ;

		switchStateST2 |=
			((swResistor & R_2P5V) ? CPSW_ST2_R_2P5V_WE : 0)           |
			((swResistor & R_0V) ? CPSW_ST2_R_0V_WE : 0)               ;

		switchStateST3 |=
			((swResistor & R_COM_LS) ? CPSW_ST3_R_COM_LS_WE : 0)       ;

	}

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Cal Resistor Switches, PE_BUSY");

	// Loop through all selected boards.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		if (!instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					"Core::Instrument object not found", detail.str());
		}  // if instr

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
		reg.setRegisterBus(regBus);
		reg.write(CPSW_ST1, switchStateST1);
		reg.write(CPSW_ST2, switchStateST2);
		reg.write(CPSW_ST3, switchStateST3);
		reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state
	}  // for sItr

	checkBusyStatus(iPins, "CPSW_BUSY", 10000, "Cal Resistor Switches, CPSW_BUSY");

	hwc.usDelay().wait(reg.getTag(delayTime).get());
}


void PD3xDcvUtil::connectChannelSwitch(utl_IPinML const & iPins, int chSwitch, PD3xSwitchState state)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	// do a polling before connect in case the runtime is in the middle of the sequence
	hwc.usDelay().wait();

	int chSwState(0);
	int delayTime(0);

	//Check which relay should change
	if (state == CONNECT){
		chSwState =
			((chSwitch & K_ADC) ? CHSW_STATE_K_ADC | CHSW_STATE_K_ADC_WE : 0 )   |
			((chSwitch & K_PMU) ? CHSW_STATE_K_PMU | CHSW_STATE_K_PMU_WE : 0 )   ;

		delayTime = MEM_SWITCH_CLOSE_DELAY;
	} else if (state == DISCONNECT) {
		chSwState =
			((chSwitch & K_ADC) ? CHSW_STATE_K_ADC_WE : 0 )   |
			((chSwitch & K_PMU) ? CHSW_STATE_K_PMU_WE : 0 )   ;

		delayTime = MEM_SWITCH_OPEN_DELAY;
	}

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Channel Switch, PE_BUSY");

	for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {   
		// Push resource into the hardware context for access.Node
		Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
		reg.setResource(hwc.getResource());
		reg.write(CHSW_STATE, chSwState);     
		reg.write(CHSW_CSR, CHSW_CSR_PROG);//update switch state      
	} //for (SegmentRsrcIter

	checkBusyStatus(iPins, "CHSW_BUSY", 10000, "Channel Switch, CHSW_BUSY");

	hwc.usDelay().wait(reg.getTag(delayTime).get()); 
}

bool PD3xDcvUtil::checkBusyStatus(const utl_IPinML &iPins, const std::string &statItem, int timeout, const std::string &dbgMsg, int delay)
{
	bool isTimeout(false);
	Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
	Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		Core::Register &reg(hwc.getRegister());
		reg.setResource(*segItr);
		if (!waitStatus(reg, statItem, Core::HwStatus::IsClear, timeout, delay)) {
			std::cout << "Slot: " << (*segItr).getSlotId() << " " << dbgMsg << " timed out. " << std::endl;
			isTimeout = true;
		} 
	}
	return isTimeout;
}

#if 0
//NOTE: do not delete; this code is to be used as reference for other instruments to implement busy bits
bool PD3xDcvUtil::checkBusyStatus(utl_IPinML const & iPins, unsigned int statusFlag, int totalTimeout, int stepTimeOut, std::string dbgMsg) {

	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	//pol CPSW BU
	const unsigned seg1(1);
	std::map<int,int>slotBusy;
	bool busy(true);
	int timeOutMax = totalTimeout/stepTimeOut; // loops * 500us each = 5ms
	for (int tryIdx = 0; busy; ++tryIdx)
	{
		busy = false;
		if (statusFlag == STATUS_CPSW_BUSY) { //This will handle busy bits in STATUS used by per board resources
			for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
				// Push resource into the hardware context for access.
				Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
				Core::Register &reg(hwc.getRegister());
				reg.setResource(hwc.getResource());

				int slot = (*sItr).getSlotId();
				Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
				if (!instr) {
					std::stringstream detail;
					detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
					COSMOS_THROW(Cosmos::RuntimeError,
							"Core::Instrument object not found", detail.str());
				}  // if instr

				Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
				reg.setRegisterBus(regBus);

				unsigned int switchesBusy = reg.read(STATUS);

				if (switchesBusy & statusFlag) {
					busy = true;
					slotBusy[slot]= true;
				}
			}
		} else {
			for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
				// Push resource into the hardware context for access.
				Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
				reg.setResource(hwc.getResource());
				int slot = (*segItr).getSlotId();

				unsigned int switchesBusy = reg.read(STATUS);

				if (switchesBusy & statusFlag) {
					busy = true;
					slotBusy[slot]= true;
				}
			}
		}
		if (tryIdx >= timeOutMax) {
			// indicate which slot and bit timeout
			for(std::map <int, int>::iterator it = slotBusy.begin(); it!=slotBusy.end() ; ++it){
				int slot = it->first;
				bool statusSw = it->second;

				if(statusSw)
					std::cout << "Slot: " << slot << " " << dbgMsg << " timed out. " << std::endl;

			}
			return true;//exit tryIdx loop
		}
		if (busy)
			hwc.usDelay().wait(reg.getTag(stepTimeOut).get()); // Delay in uS
	}

	return false;

}
#endif

#ifdef PD3X_DIAG_UTIL_DEBUG
void PD3xDcvUtil::connectAdcVcomRefSwitch(utl_IPinML const & iPins, int segVcomSw, PD3xSwitchState state)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	// do a polling before connect in case the runtime is in the middle of the sequence
	hwc.usDelay().wait();

	int segSwState(0);
	int delayTime(0);

	//Check which relay should change
	if (state == CONNECT){
		segSwState =
			((segVcomSw & SW_HRNG) ? ADCREF_SW_HRNG | ADCREF_SW_HRNG_WE : 0 )            |
			((segVcomSw & SW_GND_DGS) ? ADCREF_SW_GND_DGS | ADCREF_SW_GND_DGS_WE : 0 )   ;

		delayTime = MEM_SWITCH_CLOSE_DELAY;
	} else if (state == DISCONNECT) {
		segSwState =
			((segVcomSw & SW_HRNG) ? ADCREF_SW_HRNG_WE : 0 )         |
			((segVcomSw & SW_GND_DGS) ? ADCREF_SW_GND_DGS_WE : 0 )   ;

		delayTime = MEM_SWITCH_OPEN_DELAY;
	}

	for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {   
		// Push resource into the hardware context for access.Node
		Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
		reg.setResource(hwc.getResource());
		reg.write(ADCREF_SW, segSwState);     
	} //for (SegmentRsrcIter


	hwc.usDelay().wait(reg.getTag(delayTime).get()); 
}
#endif

void PD3xDcvUtil::setCalDacFV(const utl_IPinML& iPins, double valVoltage, bool isHVRange) {

	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());
	const unsigned seg1(1);

	//DAC is set to straight binary with offset adjustment
	int regValue = valVoltage / DAC0_LVL_VAL_LSB + 0x20000;

	if (regValue < 0x0)
		regValue = 0x0;
	else if (regValue >= 0x40000)
		regValue = 0x3FFFF;

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Cal DAC Level, PE_BUSY");

	// Loop through all selected boards.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		if (!instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					"Core::Instrument object not found", detail.str());
		}  // if instr

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
		reg.setRegisterBus(regBus);
		reg.write(DAC0_LVL, regValue);
	}

	checkBusyStatus(iPins, "DAC_BUSY", 10000, "Cal DAC Level, DAC0_BUSY");

}


void PD3xDcvUtil::setCalSwitch(utl_IPinML const & iPins, const unsigned int calSw, PD3xSwitchState state)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	// do a polling before connect in case the runtime is in the middle of the sequence
	hwc.usDelay().wait();

	int switchStateST0(0);
	int switchStateST1(0);
	int switchStateST2(0);
	int switchStateST3(0);
	int delayTime(500);
	const unsigned seg1(1);

	//Check which relay should change
	if (state == CONNECT){

		switchStateST0 =
			((calSw & GND_SENSE4) ? CPSW_ST0_GND_SENSE4 | CPSW_ST0_GND_SENSE4_WE : 0)                  |
			((calSw & GND_SENSE3) ? CPSW_ST0_GND_SENSE3 | CPSW_ST0_GND_SENSE3_WE : 0)                  |
			((calSw & GND_SENSE2) ? CPSW_ST0_GND_SENSE2 | CPSW_ST0_GND_SENSE2_WE : 0)                  |
			((calSw & GND_SENSE1) ? CPSW_ST0_GND_SENSE1 | CPSW_ST0_GND_SENSE1_WE : 0)                  |
			((calSw & CAL_SENSE4) ? CPSW_ST0_CAL_SENSE4 | CPSW_ST0_CAL_SENSE4_WE : 0)                  |
			((calSw & CAL_SENSE3) ? CPSW_ST0_CAL_SENSE3 | CPSW_ST0_CAL_SENSE3_WE : 0)                  |
			((calSw & CAL_SENSE2) ? CPSW_ST0_CAL_SENSE2 | CPSW_ST0_CAL_SENSE2_WE : 0)                  |
			((calSw & CAL_SENSE1) ? CPSW_ST0_CAL_SENSE1 | CPSW_ST0_CAL_SENSE1_WE : 0)                  |
			((calSw & BD_CAL_MON_REF) ? CPSW_ST0_BD_CAL_MON_REF | CPSW_ST0_BD_CAL_MON_REF_WE : 0)      |
			((calSw & BD_CAL_MON) ? CPSW_ST0_BD_CAL_MON | CPSW_ST0_BD_CAL_MON_WE : 0)                  |
			((calSw & CAL_HS_TIE) ? CPSW_ST0_CAL_HS_TIE | CPSW_ST0_CAL_HS_TIE_WE : 0)                  |
			((calSw & CDAC_TIE) ? CPSW_ST0_CDAC_TIE | CPSW_ST0_CDAC_TIE_WE : 0)                        |
			((calSw & GS4_TIE) ? CPSW_ST0_GS4_TIE | CPSW_ST0_GS4_TIE_WE : 0)                           |
			((calSw & GS3_TIE) ? CPSW_ST0_GS3_TIE | CPSW_ST0_GS3_TIE_WE : 0)                           |
			((calSw & GS2_TIE) ? CPSW_ST0_GS2_TIE | CPSW_ST0_GS2_TIE_WE : 0)                           |
			((calSw & GS1_TIE) ? CPSW_ST0_GS1_TIE | CPSW_ST0_GS1_TIE_WE : 0)                           ;

		switchStateST2 =
			((calSw & CDAC4_CF4) ? CPSW_ST2_CDAC4_CF4 | CPSW_ST2_CDAC4_CF4_WE : 0)                     |
			((calSw & CDAC3_CF3) ? CPSW_ST2_CDAC3_CF3 | CPSW_ST2_CDAC3_CF3_WE : 0)                     |
			((calSw & CDAC2_CF2) ? CPSW_ST2_CDAC2_CF2 | CPSW_ST2_CDAC2_CF2_WE : 0)                     |
			((calSw & CDAC1_CF1) ? CPSW_ST2_CDAC1_CF1 | CPSW_ST2_CDAC1_CF1_WE : 0)                     |
			((calSw & CDAC4_HS) ? CPSW_ST2_CDAC4_HS | CPSW_ST2_CDAC4_HS_WE : 0)                        |
			((calSw & CDAC3_HS) ? CPSW_ST2_CDAC3_HS | CPSW_ST2_CDAC3_HS_WE : 0)                        |
			((calSw & CDAC2_HS) ? CPSW_ST2_CDAC2_HS | CPSW_ST2_CDAC2_HS_WE : 0)                        |
			((calSw & CDAC1_HS) ? CPSW_ST2_CDAC1_HS | CPSW_ST2_CDAC1_HS_WE : 0)                        |
			((calSw & K_F3) ? CPSW_ST2_K_F3 | CPSW_ST2_K_F3_WE : 0)                                    |
			((calSw & K_F2) ? CPSW_ST2_K_F2 | CPSW_ST2_K_F2_WE : 0)                                    |
			((calSw & K_F1) ? CPSW_ST2_K_F1 | CPSW_ST2_K_F1_WE : 0)                                    |
			((calSw & K_F0) ? CPSW_ST2_K_F0 | CPSW_ST2_K_F0_WE : 0)                                    ;

		switchStateST3 =
			((calSw & GND_LS) ? CPSW_ST3_GND_LS | CPSW_ST3_GND_LS_WE : 0)                              |
			((calSw & CDAC_HS) ? CPSW_ST3_CDAC_HS | CPSW_ST3_CDAC_HS_WE : 0)                           |
			((calSw & CDAC_HR) ? CPSW_ST3_CDAC_HR | CPSW_ST3_CDAC_HR_WE : 0)                           ;

		delayTime = MEM_SWITCH_CLOSE_DELAY;

	} else if ((state == DISCONNECT) && (calSw == CAL_SW_DISCONNECT_ALL)) {

		switchStateST0 = 0xAAAAAAAA;
		switchStateST1 = 0xAAAAAAAA;
		switchStateST2 = 0xAAAAAAAA;
		switchStateST3 = 0xAAAAAAAA;
		delayTime = MEM_SWITCH_OPEN_DELAY;

	} else if (state == DISCONNECT) {

		switchStateST0 =
			((calSw & GND_SENSE4) ? CPSW_ST0_GND_SENSE4_WE : 0)                  |
			((calSw & GND_SENSE3) ? CPSW_ST0_GND_SENSE3_WE : 0)                  |
			((calSw & GND_SENSE2) ? CPSW_ST0_GND_SENSE2_WE : 0)                  |
			((calSw & GND_SENSE1) ? CPSW_ST0_GND_SENSE1_WE : 0)                  |
			((calSw & CAL_SENSE4) ? CPSW_ST0_CAL_SENSE4_WE : 0)                  |
			((calSw & CAL_SENSE3) ? CPSW_ST0_CAL_SENSE3_WE : 0)                  |
			((calSw & CAL_SENSE2) ? CPSW_ST0_CAL_SENSE2_WE : 0)                  |
			((calSw & CAL_SENSE1) ? CPSW_ST0_CAL_SENSE1_WE : 0)                  |
			((calSw & BD_CAL_MON_REF) ? CPSW_ST0_BD_CAL_MON_REF_WE : 0)          |
			((calSw & BD_CAL_MON) ? CPSW_ST0_BD_CAL_MON_WE : 0)                  |
			((calSw & CAL_HS_TIE) ? CPSW_ST0_CAL_HS_TIE_WE : 0)                  |
			((calSw & CDAC_TIE) ? CPSW_ST0_CDAC_TIE_WE : 0)                      |
			((calSw & GS4_TIE) ? CPSW_ST0_GS4_TIE_WE : 0)                        |
			((calSw & GS3_TIE) ? CPSW_ST0_GS3_TIE_WE : 0)                        |
			((calSw & GS2_TIE) ? CPSW_ST0_GS2_TIE_WE : 0)                        |
			((calSw & GS1_TIE) ? CPSW_ST0_GS1_TIE_WE : 0)                        ;

		switchStateST2 =
			((calSw & CDAC4_CF4) ? CPSW_ST2_CDAC4_CF4_WE : 0)                    |
			((calSw & CDAC3_CF3) ? CPSW_ST2_CDAC3_CF3_WE : 0)                    |
			((calSw & CDAC2_CF2) ? CPSW_ST2_CDAC2_CF2_WE : 0)                    |
			((calSw & CDAC1_CF1) ? CPSW_ST2_CDAC1_CF1_WE : 0)                    |
			((calSw & CDAC4_HS) ? CPSW_ST2_CDAC4_HS_WE : 0)                      |
			((calSw & CDAC3_HS) ? CPSW_ST2_CDAC3_HS_WE : 0)                      |
			((calSw & CDAC2_HS) ? CPSW_ST2_CDAC2_HS_WE : 0)                      |
			((calSw & CDAC1_HS) ? CPSW_ST2_CDAC1_HS_WE : 0)                      |
			((calSw & K_F3) ? CPSW_ST2_K_F3_WE : 0)                              |
			((calSw & K_F2) ? CPSW_ST2_K_F2_WE : 0)                              |
			((calSw & K_F1) ? CPSW_ST2_K_F1_WE : 0)                              |
			((calSw & K_F0) ? CPSW_ST2_K_F0_WE : 0)                              ;

		switchStateST3 =
			((calSw & GND_LS) ? CPSW_ST3_GND_LS_WE : 0)                          |
			((calSw & CDAC_HS) ? CPSW_ST3_CDAC_HS_WE : 0)                        |
			((calSw & CDAC_HR) ? CPSW_ST3_CDAC_HR_WE : 0)                        ;

		delayTime = MEM_SWITCH_OPEN_DELAY;
	}

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Cal Switches, PE_BUSY");

	// Loop through all selected boards.
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
		reg.setResource(hwc.getResource());
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		if (!instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					"Core::Instrument object not found", detail.str());
		}  // if instr

		Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
		reg.setRegisterBus(regBus);
		reg.write(CPSW_ST0, switchStateST0);
		reg.write(CPSW_ST1, switchStateST1);
		reg.write(CPSW_ST2, switchStateST2);
		reg.write(CPSW_ST3, switchStateST3);
		reg.write(CPSW_CSR, CPSW_CSR_PROG);//update switch state
	}  // for sItr

	checkBusyStatus(iPins, "CPSW_BUSY", 10000, "Cal Switches, CPSW_BUSY");

	hwc.usDelay().wait(reg.getTag(delayTime).get());
}


int PD3xDcvUtil::buildPmuCmd(int rw, int parallel, int regBit, int centBit, int dacFunc, int rsrcAddr)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	int pmuSPICmd =
		(PE_SPI_CMD_RW_WE   | (rw       << PE_SPI_CMD_RW_OFFSET))     |
		(PE_SPI_CMD_PL_WE   | (parallel << PE_SPI_CMD_PL_OFFSET))     |
		(PE_SPI_CMD_REG_WE  | (regBit   << PE_SPI_CMD_REG_OFFSET))    |
		(PE_SPI_CMD_CENT_WE | (centBit  << PE_SPI_CMD_CENT_OFFSET))   |
		(PE_SPI_CMD_ADDR_WE | (0        << PE_SPI_CMD_ADDR_OFFSET))   |
		(PE_SPI_CMD_DAC_WE  | (dacFunc  << PE_SPI_CMD_DAC_OFFSET))    |
		(PE_SPI_CMD_RA_WE   | (rsrcAddr << PE_SPI_CMD_RA_OFFSET))     ;

	return pmuSPICmd;
}


void PD3xDcvUtil::setPmuCmdWrite(const utl_IPinML& iPins, const int pmuSPICmd, const int pmuSPIData)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	PD3xDcvUtil::checkBusyStatus(iPins, "MEAS_BUSY", 10000, "setPmuCmdWrite, MEAS_BUSY"); //PMU SPI clock is supressed during measurements and commands may not get through, wait until meas completes.
	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "setPmuCmdWrite, PE_BUSY");
	PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "setPmuCmdWrite, PMU_SPI_BUSY");

	//Write a PMU SPI command every PMU IC on the segment.
	if (pmuSPICmd & PE_SPI_CMD_PL) {
		for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
			Core::HWContext::ResourcePusher pushit(hwc, *segItr);
			reg.setResource(hwc.getResource());

			reg.write(PE_SPI_WDAT, pmuSPIData);
			reg.write(PE_SPI_CMD, pmuSPICmd);
		}
		PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "PMU SPI parallel command");
	} else {
		//Write a PMU SPI command every on selected PMU channels on the segment.
		//This will iterate per PMU IC and write to a selected channel at a time on all PMU
		//to avoid having to wait for a command to finish on each individual resource channel.
		for (int idxPmuCh = 0; idxPmuCh < 8; ++idxPmuCh) {
			for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
				///int const slot(segItr.getSlotId());
				for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
					int const chan(rItr.getInstrRelativeId());
					int const chanPMU(chan%8);

					if (chanPMU != idxPmuCh)
						continue;

					Core::HWContext::ResourcePusher pushit(hwc, *rItr);
					reg.setResource(hwc.getResource());

					int valCmd = pmuSPICmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
					reg.write(PE_SPI_WDAT, pmuSPIData);
					reg.write(PE_SPI_CMD, valCmd);
				}
			}
			PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "PMU SPI per channel command");
		}
	}
}

void PD3xDcvUtil::setPmuExtSwitch(const utl_IPinML& iPins, int writeMode, const int swPmuExt)
{
	int setPmuExtSwitch = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_EXT_FORCE_SENSE_RA);

	int cmdData = PMU_CON_EF_ES_WE | ((swPmuExt & 0x3) << PMU_CON_EF_ES_OFFSET);

	setPmuCmdWrite(iPins, setPmuExtSwitch, cmdData);
}

void PD3xDcvUtil::setPmuMonVoutSrc(const utl_IPinML& iPins, int writeMode, const int selectSrc, const int sdiag, const int vpos, const int vneg)
{
	int selOptions = (~PMU_SEL_DIAG_WE & selectSrc) | PMU_SEL_DIAG_WE_MT_EVANS;

	int setPmuMonSrc = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_MON_SRC_SEL_RA);

	int cmdData = selOptions | ((sdiag & 0x7) << PMU_SEL_DIAG_OFFSET) | ((vpos & 0x7) << PMU_SEL_VPOS_OFFSET) | ((vneg & 0x3) << PMU_SEL_VNEG_OFFSET);

	setPmuCmdWrite(iPins, setPmuMonSrc, cmdData);
}

void PD3xDcvUtil::setPmuMonVoutEnaShiftScale(const utl_IPinML& iPins, int writeMode, const int selOptions, const int mOutEna, const int mshift, const int mscale)
{
	int setPmuMonScaleShift = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_MON_SCALE_SHIFT_RA);

	int cmdData = selOptions | ((mOutEna & 0x1) << PMU_MON_OE_OFFSET) | ((mshift & 0xF) << PMU_MON_SHIFT_OFFSET) | ((mscale & 0x7) << PMU_MON_SCALE_OFFSET);

	setPmuCmdWrite(iPins, setPmuMonScaleShift, cmdData);
}

void PD3xDcvUtil::setPmuFBLoadBP(const utl_IPinML& iPins, int writeMode, const int selOptions, const int feedback, const int loadBP, const int selCapDgRtCpu, const int selRtdCpudFv)
{
	int setPmuChConfig = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_CH_CONFIG_RA);

	int cmdData = selOptions | (((0x2b & selCapDgRtCpu) << PMU_RT_CPU_OFFSET) | ((0x7 & selRtdCpudFv) << PMU_RTD_CPUD_FV_OFFSET) | ((0x3 & feedback) << PMU_SEL_FB_OFFSET) | ((0x1 & loadBP) << PMU_LOAD_BP_OFFSET));

	setPmuCmdWrite(iPins, setPmuChConfig, cmdData);
}

void PD3xDcvUtil::setPmuILenILAdjVrange(const utl_IPinML& iPins, int writeMode, const int selOptions, const int rILen, const int rILadj, const int rVrange)
{
	int setPmuRange = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_CH_RANGE_SEL_RA);

	int cmdData = selOptions | ((rILen & 0x1) << PMU_IEN_OFFSET) | ((rILadj & 0x7) << PMU_IADJ_OFFSET) | ((rVrange & 0x3) << PMU_VRANGE_SEL_OFFSET);

	setPmuCmdWrite(iPins, setPmuRange, cmdData);
}

void PD3xDcvUtil::setPmuVmid(const utl_IPinML& iPins, const int vmid)
{
	int cmdVmid = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_VMID_RA);

	int cmdVmidData = PMU_VMID_WE | ((vmid & 0xF) << PMU_VMID_OFFSET);

	setPmuCmdWrite(iPins, cmdVmid, cmdVmidData);
}

void PD3xDcvUtil::setPmuCompMonEnaSelInv(const utl_IPinML& iPins, int writeMode, const int selOptions, const int compMonOutEna, const int selComp)
{
	int setPmuCompConfig = buildPmuCmd(PMU_WRITE, writeMode, PMU_REGISTER, PMU_PERPIN, 0, PMU_COMP_CONFIG_RA);

	int cmdData = selOptions | ((compMonOutEna & 0x1) << PMU_COMP_MON_OE_OFFSET) | ((selComp & 0x3) << PMU_SEL_COMP_OFFSET);

	setPmuCmdWrite(iPins, setPmuCompConfig, cmdData);
}

void PD3xDcvUtil::setPmuDacLsbCal(const utl_IPinML& iPins, const int selDac, const int dacNLsbCalData, const int dacPLsbCalData)
{
	int cmdDacLsbCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_DAC_LSB_CAL_RA);

	int cmdDacLsbCalData = selDac | ((dacNLsbCalData & 0x7F) << PMU_DAC_LSB_CAL_N_OFFSET) | ((dacPLsbCalData & 0x7F) << PMU_DAC_LSB_CAL_P_OFFSET);

	setPmuCmdWrite(iPins, cmdDacLsbCal, cmdDacLsbCalData);
}

void PD3xDcvUtil::setPmuDacLsbCalEna(const utl_IPinML& iPins, const int dacLsbCalEnable)
{
	int cmdDacLsbCalEnable = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_DAC_LSB_CAL_EN_RA);

	int cmdDacLsbCalEnableData = PMU_DAC_LSB_CAL_EN_WE | ((dacLsbCalEnable & 0x1) << PMU_DAC_LSB_CAL_EN_OFFSET);

	setPmuCmdWrite(iPins, cmdDacLsbCalEnable, cmdDacLsbCalEnableData);
}

void PD3xDcvUtil::setPmuDacBitCal(const utl_IPinML& iPins, const int selDacBit, std::map<int,std::map<int,int>> &dacBitCalData, int options)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	int cmdDacBitCal(0);
	int dacBitCalMask(0);
	int dacBitCalOffset(0);
	int dacBitCalWE(0);
	int maxLsbValue(0);
	int smrSignBit(0);

	bool defaultCal = (options & 0x1);

	switch (selDacBit) {

		case 15:
			cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_UPPER_DAC_BIT_CAL_RA);
			dacBitCalWE = PMU_DAC_CAL_D15_WE;
			dacBitCalOffset = PMU_DAC_CAL_D15_OFFSET;
			dacBitCalMask = 0x3F;
			maxLsbValue = 93;
			smrSignBit = 0x20;
			break;
		case 14:
			cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_UPPER_DAC_BIT_CAL_RA);
			dacBitCalWE = PMU_DAC_CAL_D14_WE;
			dacBitCalOffset = PMU_DAC_CAL_D14_OFFSET;
			dacBitCalMask = 0x1F;
			maxLsbValue = 45;
			smrSignBit = 0x10;
			break;
		case 13:
			cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
			dacBitCalWE = PMU_DAC_CAL_D13_WE;
			dacBitCalOffset = PMU_DAC_CAL_D13_OFFSET;
			dacBitCalMask = 0xF;
			maxLsbValue = 21;
			smrSignBit = 0x8;
			break;
		case 12:
			cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
			dacBitCalWE = PMU_DAC_CAL_D12_WE;
			dacBitCalOffset = PMU_DAC_CAL_D12_OFFSET;
			dacBitCalMask = 0x7;
			maxLsbValue = 9;
			smrSignBit = 0x4;
			break;
		case 11:
			cmdDacBitCal = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_PARALLEL, PMU_REGISTER, PMU_CENTRAL, 0, PMU_MID_DAC_BIT_CAL_RA);
			dacBitCalWE = PMU_DAC_CAL_D11_WE;
			dacBitCalOffset = PMU_DAC_CAL_D11_OFFSET;
			dacBitCalMask = 0x3;
			maxLsbValue = 3;
			smrSignBit = 0x2;
			break;
		default:
			return;
	}

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "Master DAC Cal Bit, PE_BUSY");
	PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "Master DAC Cal Bit, PMU_SPI_BUSY");

	for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
		int const chan(rItr.getInstrRelativeId());
		int const slot(rItr.getSlotId());
		int dacBitCalWrite(0);

		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		int tmp = ((defaultCal) ? 0 : dacBitCalData[slot][chan]);

		if(tmp < 0) {
			tmp *= -1;
			if (tmp > maxLsbValue)
				tmp = maxLsbValue;
			dacBitCalWrite = ((tmp + 1)/3); //make values resulting in .66666 to move to the next whole number
			dacBitCalWrite |= smrSignBit; //add negative sign
		} else {
			if (tmp > maxLsbValue)
				tmp = maxLsbValue;
			dacBitCalWrite = (tmp + 1)/3; //make values resulting in .66666 to move to the next whole number
		}

		int cmdDacBitCalData = dacBitCalWE | ((dacBitCalWrite & dacBitCalMask) << dacBitCalOffset);

		reg.write(PE_SPI_WDAT, cmdDacBitCalData);
		reg.write(PE_SPI_CMD, cmdDacBitCal);

#if 0

		std::cout << "Slot: " << slot
			<< " chan: " << chan
			<< " DAC Bit: " << selDacBit
			<< " raw cal value: " << ((defaultCal) ? 0 : dacBitCalData[slot][chan])
			<< " cal value: " << std::hex << dacBitCalWrite << std::dec
			<< std::endl;

#endif
	}

	PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "Master DAC Cal Bit");

}

#ifdef PD3X_DIAG_UTIL_DEBUG
void PD3xDcvUtil::readPmuReg(const utl_IPinML& iPins, int pmuSPICmd) {

	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	for (Core::RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
		int const slot(rItr.getSlotId());
		int const chan(rItr.getInstrRelativeId());
		int const chanPMU(chan%8);

		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());
		int cmd = pmuSPICmd | (PE_SPI_CMD_ADDR_WE | (chanPMU    << PE_SPI_CMD_ADDR_OFFSET));

		reg.write(PE_SPI_CMD, cmd);

		hwc.usDelay().wait(reg.getTag(5000).get());

		int pmuSPIRead = reg.read(PE_SPI_RDAT);

		std::cout << "Slot: " << slot << " Chan: " << chan << std::hex << " PE_SPI_RDAT = 0x" << pmuSPIRead << std::dec << std::endl;
	}
}
#endif

void PD3xDcvUtil::getMICMCal(const utl_IPinML& iPins, int vRange, int iRange, std::map<int,std::map<int,double>> &chMICMCalGain) {

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		int slot = (*sItr).getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

		if (!instr) {
			std::stringstream detail;
			detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
			COSMOS_THROW(Cosmos::RuntimeError,
					"Core::Instrument object not found", detail.str());
		}  // if instr

		PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

		for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr){
			int const chan(rItr.getInstrRelativeId());

			switch (vRange) {
				case VRANGE_12p5V:
					chMICMCalGain[slot][chan] = calData.adc.miCmrrRail0.getElement()[iRange][chan].getD(0);
					break;
				case VRANGE_25V:
					chMICMCalGain[slot][chan] = calData.adc.miCmrrRail1.getElement()[iRange][chan].getD(0);
					break;
				default:
					chMICMCalGain[slot][chan] = 0.0;
					break;
			}
			//std::cout << "Slot: " << slot << " chan: " << chan << " vRange: " << vRange << " iRange: " << iRange << " MI CM gain= " << chMICMCalGain[slot][chan] << std::endl;
		}
	}  // for sItr

}

bool PD3xDcvUtil::waitStatus(
		Core::Register &reg,
		const std::string &statItem,
		Core::HwStatus::Condition status,
		int timeout,
		int delay)
{
	Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
	Core::HwStatus::TagPtr resetTag(reg.getTag(delay));
	if (!Core::TesterBusIf().isSimMode())
		resetTag->append(Core::HwStatus::Event(reset, status), timeout);
	reg.waitForTag(resetTag);
	return reset->isClear();
}

void PD3xDcvUtil::VI_StartMeasureSync(PinML &pins, bool modeAvg, double mvRangeVoltage, int measSamples, double measDelay, bool connect, int syncLine) {

	const int numPins(pins.GetNumPins());
	VIMeasureModeM1D modeM1D(numPins, ((modeAvg) ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES));
	FloatM1D rangeM1D(numPins, mvRangeVoltage);
	UnsignedM1D samplesM1D(numPins, measSamples);
	FloatM1D delayM1D(numPins, measDelay);
	VITriggerTypeS trigTypeS(VI_TRIGGER_START);
	ConnectStateM1D trigConnectStateM1D(numPins, ((connect) ? CONNECT_ON : CONNECT_OFF));
	UnsignedM1D syncLinesM1D(numPins, syncLine);

	VIDIAG.StartMeasureSync(
			pins,
			VI_MEASURE_V,
			modeM1D,
			rangeM1D,
			samplesM1D,
			delayM1D,
			trigTypeS,
			trigConnectStateM1D,
			syncLinesM1D);

}

void PD3xDcvUtil::setFVRegWithCal(const utl_IPinML& iPins, UTL::FloatM1D& miFvValM1D, const int selFvRange, const int vmid, const int mode, const bool useCalCoeff, bool useBestFitCode)
{
	using namespace LTXC::PHX_PD3x::SEG1::PD3;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

	const Core::Resource groupRsrc(hwc.getResource());
	Core::Register &reg(hwc.getRegister());

	PD3xDcvUtil::checkBusyStatus(iPins, "PE_BUSY", 10000, "setPmuCmdWrite, PE_BUSY");
	PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "setPmuCmdWrite, PMU_SPI_BUSY");

	double adjFactor = pow(2.0, selFvRange+1);
	double fvRangeLsb = 488.288e-6/16.0*adjFactor;
	double fvVmidLsb = 1.0/16.0*adjFactor;

	const double modeCodeOffset = adjFactor-fvVmidLsb*(vmid+1);

	int fvCmd = PD3xDcvUtil::buildPmuCmd(PMU_WRITE, PMU_SEQUENTIAL, PMU_RAM, PMU_PERPIN, 0, 0x0); //write to PMU FV0 ch reg directly

	for (int idxPmuCh = 0; idxPmuCh < 8; ++idxPmuCh) {
		for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
			int const slot(segItr.getSlotId());

			Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			PD3xCalData &calData(PD3xCalData::reference(instr->getInstrInfo()));

			utl_IPinMLIter pinItr;
			utl_IRWFloatM1DIter miFvValM1DIter(miFvValM1D, pinItr);

			for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
				int const chan ((*pinItr).GetBoardChannel());
				int const chanSlot ((*pinItr).GetBoardSlot());
				int const chanPMU(chan%8);
				int const numPMU(chan/8);

				if ((chanPMU != idxPmuCh) || (chanSlot != slot))
					continue;

				utl_PinSRec const & pinRec(*pinItr);
				Core::Resource rsrc(pinRec.GetTesterBusResourceItem());

				double fvVal = *miFvValM1DIter;

				double c0 = calData.ppmu.fvCalMI.getElement()[mode][chan].getD(0);
				double c1 = calData.ppmu.fvCalMI.getElement()[mode][chan].getD(1);
				double c2 = calData.ppmu.fvCalMI.getElement()[mode][chan].getD(2);
				double c3 = calData.ppmu.fvCalMI.getElement()[mode][chan].getD(3);

				double fvValCal(0.0);
				if (useCalCoeff)
					fvValCal = c0 + c1*fvVal + c2*fvVal*fvVal + c3*fvVal*fvVal*fvVal;
				else
					fvValCal = fvVal;

				///std::cout << "Slot: " << slot << " chan: " << chan << " fvVal: " << fvVal << " fvValCal: " << fvValCal << std::endl;

				int fvValCalInt = (fvValCal+modeCodeOffset)/fvRangeLsb;

				if (fvValCalInt > 0xFFFF)
					fvValCalInt = 0xFFFF;
				if (fvValCalInt < 0x0)
					fvValCalInt = 0x0;

				Core::HWContext::ResourcePusher pushit(hwc, rsrc);
				reg.setResource(hwc.getResource());

				int valCmd = fvCmd | (chanPMU << PE_SPI_CMD_ADDR_OFFSET);
				int valDat = (useBestFitCode) ? (calData.dac.masterDacLUT.getElement()[mode][numPMU].getI(fvValCalInt&0x7FF) | (fvValCalInt&0xF800)) : fvValCalInt;

				reg.write(PE_SPI_WDAT, valDat);
				reg.write(PE_SPI_CMD, valCmd);
			}
		}
	}

	PD3xDcvUtil::checkBusyStatus(iPins, "PMU_SPI_BUSY", 10000, "PMU SPI per channel command");

}

void PD3xDcvUtil::restorePmuVmid(const utl_IPinML& iPins)
{
	PD3x::ComplianceModeM1D compModeM1D;
	PD3x::RuntimeManager::Reference().getComplianceMode(iPins, compModeM1D);

	setPmuVmid(iPins, ((compModeM1D.GetScalarValue() == PD3x::COMPLIANCE_MODE_25V) ? 0xD : 0x1));
}

void PD3xDcvUtil::getStr2DoubleVector(std::string strData, std::vector<double>& vectorData)
{
    vectorData.clear(); // clear the previous data in the vector before parsing for new string
    std::size_t start(0); // start at the begin of the strData string
    std::string const del(","); // a delimiter
    std::size_t end(strData.find(del)); // find the first value in the strData string
    while (end != std::string::npos) {
        // parse the value number that end with a comma (ex. "2.0,")
        std::string const valStr(strData.substr(start, end - start));

        double const val(std::stod(valStr));
        vectorData.push_back(val);

        // find the next value after a comma
        start = end + del.size();
        end = strData.find(del, start);
    }
    // parse the number that end without a comma (ex. "12.0")
    std::string const valStr(strData.substr(start, end - start));

    double const val(std::stod(valStr));
    vectorData.push_back(val);

}