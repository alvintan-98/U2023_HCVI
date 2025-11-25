/*************************************************************************
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PADPS1_DiagUtil.cpp
//
// Purpose:   Diag utility functions
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>

#include "Sba/Sba.h"
#include "InitTester.h"

#include "instruments/padps1/common/PADPS1_DiagUtil.h"
#include "dmm/diag/DMMDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "support_lib/padps1/PADps1CalData.h"
#include "genericDlog.h"
#include "UDSDiagSupport.h"
#include "utl_PinML.h"	// for utl_PinMCast
#include "config/rack_hp34401/DMMGlobals.h"


#undef SHOW_DEBUG
//#define SHOW_DEBUG 1

using namespace LTXC;
using namespace DCV;
using namespace UTL;
using namespace std;

namespace {
	bool isSimMode() {
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		return hwc.isSimMode();
	}

	int DEBUG_PRINT_PINS(0);
};

namespace DCV {

	// Constant arrays and structs used by the PADPS1	diags are defined (storage
	// allocated) here.  Descriptions for each are in the header file.

	double const iRangeMax[]    = { 1.0, 50e-3, 5e-3, 500e-6, 50e-6, 5e-6 };
	double const dacRangeMax[]  = { 4.6363, 0.102, 0.0102, 0.00102, 0.000102, 0.0000102 };
	double const inc[]               = { 0.2, 10e-3, 1e-3, 100e-6, 10e-6, 1e-6 };
	std::string const iRangeNames[]  = { "1A", "50mA", "5mA", "500uA", "50uA", "5uA" };
	std::string const iRangeNames4Chan[]  = { "2A", "100mA", "10mA", "1mA", "100uA", "10uA" };
	// While test limits in the compensation check change are based on board
	// variation, the limit names and the comment strings in the Dlog are based
	// on these gain names here (which are the gains in the -02 and newer
	// boards).
	std::string const compGain1Strings[] = {
		"X0",
		"X1/32",
		"X1/16",
		"X1/8",
		"X1/2"
	};
	std::string const compGain2Strings[] = {
		"X2.4",
		"X8"
	};
	std::string const compTimeStrings[] = {
		"9400uS",
		"940uS",
		"98uS",
		"14uS",
		"Infinite",
	};
	// What scaling to use for each current range when datalogging.  Do not use
	// "auto," because the scaling should not change within a single range.
	int const dlogScaling[] = {
		DCV::DLOG_SCALE_MILLI,   //  1A range
		DCV::DLOG_SCALE_MILLI,   //  50mA range
		DCV::DLOG_SCALE_MILLI,   //  5mA range
		DCV::DLOG_SCALE_MICRO,   //  500uA range
		DCV::DLOG_SCALE_MICRO,   //  50uA range
		DCV::DLOG_SCALE_MICRO    //  5uA range
	};
	// IForce settling delay, per range (in microsec)
	// TODO:  characterize the proper settling time.
	unsigned const iDelay[]     = { 100, 1000, 10000, 10000, 100000, 100000 }; 
	unsigned const numRanges = sizeof(iRangeMax) / sizeof(iRangeMax[0]);

	// Convert / map cal/diag current ranges (index) to PADps1CalData current
	// ranges (value).  Cal/diag ranges are highest current first, as shown
	// above, and PADps1CalData ranges are lowest current first.
	int const iRangeLookup[] = {
		LTXC::PADPS1::RANGEI_1A,
		LTXC::PADPS1::RANGEI_50mA,
		LTXC::PADPS1::RANGEI_5mA,
		LTXC::PADPS1::RANGEI_500uA,
		LTXC::PADPS1::RANGEI_50uA,
		LTXC::PADPS1::RANGEI_5uA
	};

};

// Xtor:  initialize "global" objects.
PADPS1_DiagUtil::PADPS1_DiagUtil()
{
}

// Wait for a hardware-relative delay to elapse.
// Args
//   rsrc  - specifies slot where the wait will occur
//   delay - delay in microseconds
void PADPS1_DiagUtil::hdwWait(Core::Resource rsrc, int delay)
{
#if defined(SHOW_DEBUG)
	cout << __PRETTY_FUNCTION__ << endl;
#endif
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		//Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		const Core::ResourceItem &rItem((*sItr).getFirstResourceItem());
		// need to get the regBus for the current slot & segment
		Core::RegisterBus &regBus(rItem.getRegisterBus());
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus( regBus );
		hwc.usDelay() |= reg.getTag(delay).get();
	}
	hwc.usDelay().wait();  // wait for queued delays on all segments
}

// See comments in header file.
bool PADPS1_DiagUtil::IsSequencerSMCPlus()
{
	bool rtnBool = tr_sp->GetSmcPid() > 0;
	return( rtnBool);
}

// See comments in header file.
bool PADPS1_DiagUtil::IsFactoryMode()
{
	if (IsSequencerSMCPlus()) {
		return(DiagSupportLib::GetFactoryMode());
	}
	else {  // optool
		bool factory = DiagSupportLib::GetBoolOpVar("FACTORY_FLOW");
		return(factory);
	}
}

// See comments in header file.
bool PADPS1_DiagUtil::fpequal(double a, double b, double precision)
{
	if (fabs(a-b) < precision) {
		return true;
	}
	else {
		return false;
	}
}

// Return a PinM object referring to the system DMM (independent of meter
// model).
UTL::PinM PADPS1_DiagUtil::getDmmPin()
{
	// Not thread-safe.
	static UTL::PinM dmmPin = UTL_VOID;
	if (dmmPin != UTL_VOID) {
		// Do the lookup only once.
		return dmmPin;
	}

	Core::Resource systemDmm(SYSTEM_METER_NAME);
	if (systemDmm.empty())
		COSMOS_THROW(Cosmos::RuntimeError, "No System meter detected.", "Please properly connect the System meter (data bus and calbus connectors).");

	 // Define the Unison PinM object for the system meter.  This pin object
	 // is needed for all calls to the Unison DMM driver.
	utl_PinSRec const &pinsrec(utl_PinSRec::Lookup(systemDmm.getFirstResourceItem()));
	dmmPin = UTL_GetPinMFromPgid(pinsrec.GetPgid());
	return dmmPin;
}  // getDmmPin()


// Given a PADPS1 pin, return a PinM object referring to the proper OVI (CPMU)
// pin in the same crate that can make a measurement of the PADPS1 pin.  Since
// the crate can change depending on dpsPin, do not cache:  look up the OVI
// pin every time.
// TODO:  it could be cached per crate.
// Args
//   dpsPin    - PADPS1 pin to be measured.
UTL::PinM PADPS1_DiagUtil::getOviPin(PinM dpsPin, int chanNum)  //chanNum default is 1
{
	// Get the UserSystemTranslator for the current tester type.
	Core::TesterBus::UserSystemTranslator const & xlator(Core::TesterBusIf().getUserSystemTranslator());
	UTL::PinM oviPin = UTL_VOID;
	utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
	utl_IPinMLIter itr = iPin.Begin();
	int dpsSlot = (*itr).GetBoardSlot();
	int crate = dpsSlot / xlator.getMaxLogicalSlotsPerCage();  // integer div
	int oviSlot = 2 + (crate * xlator.getMaxLogicalSlotsPerCage());

	if ((chanNum < 1) || (chanNum > 8))
	    chanNum = 1;  //__FIX_ME throw error here??

	std::ostringstream oviName;
	oviName << "Slot" << oviSlot << "_VI_" << chanNum;
	oviPin = oviName.str().c_str();

	if (!oviPin.Valid()) {
	std::ostringstream  detail;
	detail << "Pin name = " << oviName.str() << " " << __FILE__ << ", line " << __LINE__ ;
	COSMOS_THROW(Cosmos::ValidationError,
				 "Unable to create a valid PinM object. ",
				 detail.str());
	}
	return oviPin;
}  // getOviPin()

// See comments in header file.
int PADPS1_DiagUtil::getOviSlot(PinM dpsPin)
{
// TODO:  result could be cached per crate.
	// Get the UserSystemTranslator for the current tester type.
	Core::TesterBus::UserSystemTranslator const & xlator(Core::TesterBusIf().getUserSystemTranslator());
	utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
	utl_IPinMLIter itr = iPin.Begin();
	int dpsSlot = (*itr).GetBoardSlot();
	int crate = dpsSlot / xlator.getMaxLogicalSlotsPerCage();  // integer div
	int oviSlot = 2 + (crate * xlator.getMaxLogicalSlotsPerCage());

	return oviSlot;
}

// See comments in header file.
// Warning:  not thread-safe.
const char *PADPS1_DiagUtil::getLimitName(const char *baseName, unsigned iRange)
{
	static std::string _name("");
	std::string name = std::string(baseName) + "_" + iRangeNames[iRange];
	_name = name;
	return _name.c_str();
}

UTL::PinM PADPS1_DiagUtil::getSlavePin(utl_IPinML iPins, int masterSlot, int masterChanId)
{
	static UTL::PinM slavePinM = UTL_VOID;
	for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr)
	{
		int const slot((*iPinItr).GetBoardSlot());
		int const chanId((*iPinItr).GetTesterBusResourceItem().getInstrRelativeId());
		if (masterSlot == slot && chanId == (masterChanId + 1)) {
			slavePinM = UTL_GetPinMFromPgid((*(iPinItr)).GetPgid());
			break;
		} else
			slavePinM = UTL_VOID;
	}
	return slavePinM;
}

// See comments in header file.
PADPS1_DiagUtil::mapIntInt
PADPS1_DiagUtil::countPinsPerSlot(const utl_IPinML& allPins)
{
	// map is NOT static!  If user changes his pin selections, we want to update
	// the map.
	mapIntInt numPinsPerSlot;
	for (utl_IPinMLIter iPinItr(allPins.Begin()); !iPinItr.End(); ++iPinItr) {
		int slot = (*iPinItr).GetBoardSlot();
		if (numPinsPerSlot.find(slot) == numPinsPerSlot.end()) {
			// Do not assume the map is initialized to zero.
			numPinsPerSlot[slot] = 1;
		}
		else {
			numPinsPerSlot[slot]++;
		}
	}
	return numPinsPerSlot;
}

// See comments in header file.
bool PADPS1_DiagUtil::checkMinPins(const utl_IPinML& allPins, int checkerMode)
{
	mapIntInt numPinsPerSlot = countPinsPerSlot(allPins);
#if 0
	for (utl_IPinMLIter iPinItr(allPins.Begin()); !iPinItr.End(); ++iPinItr) {
		int const slot((*iPinItr).GetBoardSlot());
		int const chanId((*iPinItr).GetTesterBusResourceItem().getInstrRelativeId());
		if (numPinsPerSlot.find(slot) == numPinsPerSlot.end()) {
			// Do not assume the map is initialized to zero.
			numPinsPerSlot[slot] = 1;
		}
		else {
			numPinsPerSlot[slot]++;
		}
	}
#endif
	mapIntInt::iterator mItr(numPinsPerSlot.begin());
	for (; mItr != numPinsPerSlot.end(); ++mItr) {
		int slot = mItr->first;
		if (checkerMode == DCV::verify4chan) {
			if (numPinsPerSlot[slot] < 4) {
				cout << "ATTENTION!!!!! Slot " << slot << " has insufficient pins! At least 4 pins per slot must be selected for this test." << endl;
				return false;
			}
                } else {
			if (numPinsPerSlot[slot] < 2) {
				cout << "ATTENTION!!!!! Slot " << slot << " has insufficient pins! At least 2 pins per slot must be selected for this test." << endl;
				return false;
			}
		}
	}
	return true;
}

// See comments in header file.
unsigned PADPS1_DiagUtil::getChannelRegAddr(UTL::PinM dpsPin,
	unsigned baseAddr)
{
	utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
	utl_IPinMLIter itr = iPin.Begin();
	// PADPS1 channels are 1 based.
	unsigned const chanId((*itr).GetTesterBusResourceItem().getInstrRelativeId());
	unsigned addr = baseAddr + chanId;
	return addr;
}

// See comments in header file.
// Implementation borrows from HCOVI driver, but is not an exact copy
// (bit charts differ).
void PADPS1_DiagUtil::setCompensation(UTL::PinM dpsPin,
	PADPS1_COMP_GAIN1 gain1, PADPS1_COMP_GAIN2 gain2,
	PADPS1_COMP_TIME timeConstant, bool dcTest)
{
	using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

	unsigned addr = getChannelRegAddr(dpsPin, CH1_COMP);
	unsigned data = 0;
	if (dcTest)
		data = (CH1_COMP_DC_TEST);
	else
		data = 0;

	data |= gain1;
	data |= gain2;
	data |= timeConstant;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
	const Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
	// TODO:  change to setRegisterBus
	reg.setResource(rsrc);
//	cout << "setCompensation: write Chn_COMP addr " << hex << addr
//		<< " data " << data << dec << endl;
	reg.write(addr, data);
}

// See comments in header file.
double PADPS1_DiagUtil::CalculateGain(double rangeMax, double rangeMin,
		double measuredMax, double measuredMin)
{
	double gain = 0.0;
	double denominator = (measuredMax - measuredMin);
	if (denominator != 0.0)
		gain = (rangeMax - rangeMin) / denominator;
	return gain;
}


// See comments in header file.
void PADPS1_DiagUtil::CalbusRelayCtrl(UTL::PinM pin, bool state)
{
	using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	utl_IPinML iPin = UTL_GetInternalPinML(pin);
	const Core::Resource dpsRsrc(iPin.GetFilteredTesterBusResource());
	Core::RegisterBus &rbus(dpsRsrc.getRegisterBus());
	utl_IPinMLIter itr = iPin.Begin();
	unsigned const chanId((*itr).GetTesterBusResourceItem().getInstrRelativeId());

	reg.setRegisterBus(rbus);
	// CA_RELAY[7:0] connects the selected channel(s) to calbus Force High
	// AB_RELAY[4] connects all channels to calbus Force low (gnd)
	unsigned data = reg.read(CA_RELAY);  // CA_RELAY is for Force High
	state = !!state;  // ensure it is 1 or 0
	if (state) {
		data |= ((1 << (chanId)) << CA_RELAY_CH_OFFSET) & CA_RELAY_CH;
	}
	else {
		data = ~data;
		data |= ((1 << (chanId)) << CA_RELAY_CH_OFFSET) & CA_RELAY_CH;
		data = ~data;
	}
	reg.write(CA_RELAY, data);
	data = reg.read(AB_RELAY);
	if (state) {
		data |= (1 << AB_RELAY_CALBUS_OFFSET) & AB_RELAY_CALBUS;
	}
	else {
		data = ~data;
		data |= (1     << AB_RELAY_CALBUS_OFFSET) & AB_RELAY_CALBUS;
		data = ~data;
	}
	reg.write(AB_RELAY, data);
	// Wait relative to the PADPS1 slot -- close enough for this purpose.
	hdwWait(dpsRsrc, 1000 /*usec*/);
}

// See comments in header file.
void PADPS1_DiagUtil::GuardRelayCtrl(UTL::PinM pin, bool state)
{
	StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);

	utl_IPinML iPin = UTL_GetInternalPinML(pin);
	const Core::Resource dpsRsrc(iPin.GetFilteredTesterBusResource());
	utl_IPinMLIter itr = iPin.Begin();
	unsigned slot = (*itr).GetBoardSlot();

	int cage = slot/32;  // use a const?
	SINGLE_CAGE scage = (SINGLE_CAGE)(cage+1);
	STISTATUS status = sba->SetCalBusRelay(SbaSlotFromCage(scage), SBA_RELAY_GUARD_GND,
		(!!state) ? SBA_RELAY_CLOSE : SBA_RELAY_OPEN);
	if (status != STISTATUS_OK) {
		std::ostringstream  detail;
		detail << "status = " << status << " " << __FILE__ << ", line " << __LINE__ ;
COSMOS_THROW(Cosmos::ValidationError,
		"StiSba::SetCalBusRelay failed ", detail.str());
	}

	hdwWait(dpsRsrc, 1000 /*usec*/);
}


// See comments in header file.
void PADPS1_DiagUtil::InitializeMeasure(UTL::PinM pin, int mode)
{
	if (mode == DCV::checker) {
		VI.InitializeMeasure(getOviPin(pin));
	}
	else {
		DMMDIAG.Initialize(getDmmPin());
	}
}

// See comments in header file.
void PADPS1_DiagUtil::CalbusConnect(UTL::PinM dpsPin,
	int checkerMode, bool voltageMode)
{
const Core::Resource dpsRsrc(UTL_GetInternalPinML(dpsPin).GetFilteredTesterBusResource());
Core::RegisterBus &rbus(dpsRsrc.getRegisterBus());
rbus.tracerMark("PADPS1_DiagUtil::CalbusConnect begin");
#if 1
  // Warning: because abus on padps1 shorts pair of subchannels, abus cannot be used in UDS unganged (8 channels) mode.
  // Thus SYS.Connect() behaves as follow:
  // - UDS unganged: only calbus is available for system connection
  // - UDS ganged or apps: both calbus and abus (depends on channels) are available for system connection. Priority is on abus.
	if (checkerMode == DCV::checker) {
		SYS.Connect(getOviPin(dpsPin), SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
			dpsPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
	}
	else {
		SYS.Connect(getDmmPin(), SYS_PATH_INSTRUMENT, (voltageMode) ? SYS_DMM_MODE_MEASURE_V : SYS_DMM_MODE_MEASURE_I,
			dpsPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
	}
#else
	{
		// Since the idriver is not complete yet, do a series of low-level
		// connects here.
		using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
		StiVi*  ovi = (StiVi*)  GetIDriverPointer(TH_SLOT_OVI);
		StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);

		utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
		utl_IPinMLIter itr = iPin.Begin();
		unsigned const slot((*itr).GetBoardSlot());
		unsigned const chanId((*itr).GetTesterBusResourceItem().getInstrRelativeId());

		// This handles the first half of the connection, on OVI or DMM (via
		// SSBA), depending on checker mode.
		// TODO:  this code does not update the driver cache, so be sure to
		// replace with SYS.Connect when it is ready.
		if (checkerMode == DCV::checker) {
#if 1
			// This should establish the OVI connection, and do nothing for PADPS1.
			// But, it appears to do nothing to the OVI cal bus relay register,
			// 0x4A, as shown in Fxpp.
			SYS.Connect(getOviPin(dpsPin), SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
				dpsPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);

			ovi->ConnectLocalGroundSense (getOviSlot(dpsPin), OVI_RELAY_CLOSE); 
			ovi->SetRelays(getOviSlot(dpsPin), 1 /*ovi chan*/, OVI_RELAY_CLOSE,
											OVI_RELAY_CALIBRATION);
#endif
		}
		else {
			int cage = slot/32;
			SINGLE_CAGE scage = (SINGLE_CAGE)(cage+1);
			if (voltageMode)
				sba->ConnectDVMVoltage(SbaSlotFromCage(scage));
			else
				sba->ConnectDVMCurrent(SbaSlotFromCage(scage));
		}
		// Wait relative to the PADPS1 slot -- close enough for this purpose.
		const Core::Resource dpsRsrc(iPin.GetFilteredTesterBusResource());
		hdwWait(dpsRsrc, 1000 /*usec*/);

		// Complete the other half of the connection on PADPS1.
		// TODO:  change to setRegisterBus
		reg.setResource(dpsRsrc);
		unsigned data = reg.read(CA_RELAY);
		data |= ((1 << (chanId)) << CA_RELAY_CH_OFFSET) & CA_RELAY_CH;
		reg.write(CA_RELAY, data);
		data = reg.read(AB_RELAY);
		data |= (1 << AB_RELAY_CALBUS_OFFSET) & AB_RELAY_CALBUS;
		reg.write(AB_RELAY, data);
		// Temporary:  dummy read to ensure write has completed, and for debug.
		data = reg.read(AB_RELAY);
	}
#endif
rbus.tracerMark("PADPS1_DiagUtil::CalbusConnect end");
}

void PADPS1_DiagUtil::CalbusDisconnect(UTL::PinM dpsPin,
	int checkerMode, bool voltageMode)
{
const Core::Resource dpsRsrc(UTL_GetInternalPinML(dpsPin).GetFilteredTesterBusResource());
Core::RegisterBus &rbus(dpsRsrc.getRegisterBus());
rbus.tracerMark("PADPS1_DiagUtil::CalbusDisconnect begin");
#if 1
	if (checkerMode == DCV::checker) {
		SYS.Disconnect(getOviPin(dpsPin), dpsPin);
	}
	else {
		SYS.Disconnect(getDmmPin(), dpsPin);
	}
#else
	{
		// Since the idriver is not complete yet, do a series of low-level
		// disconnects here.
		using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
		StiVi*  ovi = (StiVi*)  GetIDriverPointer(TH_SLOT_OVI);
		StiSba* sba = (StiSba*) GetIDriverPointer(TH_SLOT_SSBA);

		utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
		utl_IPinMLIter itr = iPin.Begin();
		unsigned const slot((*itr).GetBoardSlot());
		unsigned const chanId((*itr).GetTesterBusResourceItem().getInstrRelativeId());

		// This handles the first half of the connection, on OVI or DMM (via
		// SSBA), depending on checker mode.
		if (checkerMode == DCV::checker) {
			// This does not update the driver cache, so be sure to:
			// TODO:  replace with SYS.Connect when it is ready.
			ovi->ConnectLocalGroundSense (getOviSlot(dpsPin), OVI_RELAY_OPEN); 
			ovi->SetRelays(getOviSlot(dpsPin), 1 /*chan*/, OVI_RELAY_OPEN,
											OVI_RELAY_CALIBRATION);
		}
		else {
			// regardless of voltageMode
			sba->DisconnectDVM();
		}
		// Wait relative to the PADPS1 slot -- close enough for this purpose.
		const Core::Resource dpsRsrc(iPin.GetFilteredTesterBusResource());
		hdwWait(dpsRsrc, 1000 /*usec*/);

		// Complete the other half of the connection on PADPS1.
		// TODO:  change to setRegisterBus
		reg.setResource(dpsRsrc);
		unsigned data = reg.read(CA_RELAY);
		data &= ((0 << (chanId)) << CA_RELAY_CH_OFFSET) & CA_RELAY_CH;
		reg.write(CA_RELAY, data);
		data = reg.read(AB_RELAY);
		data &= (0 << AB_RELAY_CALBUS_OFFSET) & AB_RELAY_CALBUS;
		reg.write(AB_RELAY, data);
		// Temporary:  dummy read to ensure write has completed, and for debug.
		data = reg.read(AB_RELAY);
	}
#endif
rbus.tracerMark("PADPS1_DiagUtil::CalbusDisconnect end");
}

// See comments in header file.
void PADPS1_DiagUtil::GSConnect(UTL::PinM dpsPin, bool state)
{
	// Since the idriver is not complete yet, do a series of low-level
	// connects here.
	using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	utl_IPinML iPin = UTL_GetInternalPinML(dpsPin);
	utl_IPinMLIter itr = iPin.Begin();

	// Wait relative to the PADPS1 slot -- close enough for this purpose.
	const Core::Resource dpsRsrc(iPin.GetFilteredTesterBusResource());
	hdwWait(dpsRsrc, 1000 /*usec*/);
	Core::RegisterBus &rbus(dpsRsrc.getRegisterBus());
	rbus.tracerMark("PADPS1_DiagUtil::GSConnect begin");

	// Complete the other half of the connection on PADPS1.
	// TODO:  change to setRegisterBus
	reg.setResource(dpsRsrc);
	unsigned data = reg.read(SE_RELAY);
	// Is GS_TO_GND active hi or low?
	state = !! state;   // ensure either 1 or 0
	data &= (0 << SE_RELAY_GS_TO_GND_OFFSET) & SE_RELAY_GS_TO_GND;
	data |= ((state) << SE_RELAY_GS_TO_GND_OFFSET) & SE_RELAY_GS_TO_GND;
	reg.write(SE_RELAY, data);
	// Temporary:  dummy read to ensure write has completed, and for debug.
	data = reg.read(SE_RELAY);
	rbus.tracerMark("PADPS1_DiagUtil::GSConnect begin");
}

// See comments in header file.
void PADPS1_DiagUtil::SetVoltageConfig(PinM pin, int mode, double rng, double resolution)
{
	if (mode == DCV::checker) {
		PinM oviPin = getOviPin(pin);
		// resolution is ignored for OVI -- it always uses all available bits.
		VI.InitializeMeasure(oviPin);
		VI.SetMeasureVRange(oviPin, FloatM(rng));
		VI.Gate(oviPin, VI_GATE_OFF_LOZ);
	}
	else {
		DMMDIAG.SetVoltageConfig(getDmmPin(), fabs(rng), resolution);
	}
}

// See comments in header file.
void PADPS1_DiagUtil::SetCurrentConfig(PinM pin, int mode, double rng, double resolution)
{
	if (mode == DCV::checker) {
		PinM oviPin = getOviPin(pin);
		// resolution is ignored for OVI -- it always uses all available bits.
		// OVI must be gated on and low impedance in order for the PADPS1 current
		// to have a path to ground.
		VI.Gate(oviPin, VI_GATE_OFF_LOZ);
		VI.InitializeMeasure(oviPin);
		VI.SetMeasureIRange(oviPin, FloatM(rng));
		VI.SetMeasureSamples(oviPin, 10);
		VI.SetClampsI(oviPin, FloatM(rng), FloatM(-1.0 * rng));
		VI.ForceV(oviPin, 0.0, 16.0);
		VI.Gate(oviPin, VI_GATE_ON);
	}
	else {
		DMMDIAG.SetCurrentConfig(getDmmPin(), fabs(rng), resolution);
	}
}

// See comments in header file.
void PADPS1_DiagUtil::DisconnectMeasurement(UTL::PinM pin, int mode)
{
	if (mode == DCV::checker) {
		PinM oviPin = getOviPin(pin);
		VI.ForceI(oviPin, 0.0, 0.50);
		VI.ForceV(oviPin, 0.0, 16.0);
    VI.Gate(oviPin, VI_GATE_ON);
    VI.Gate(oviPin, VI_GATE_OFF_LOZ);
    VI.Disconnect(oviPin);
	}
	else {
		// nothing to do for DMM.
	}
}

// See comments in header file.
double PADPS1_DiagUtil::GetMeasureVRange(const PinM &pin, int mode, double simValue)
{
	double range = 0.0;
	if (mode == DCV::checker) {
		if (isSimMode())
			range = simValue;
		else {
			FloatM r = VI.GetMeasureVRange(getOviPin(pin));
			range = r[SITE_1];
		}
	}
	else {
		FloatM r = DMMDIAG.GetMeasureRange(getDmmPin());
		range = r[SITE_1];
	}
	return range;
}

// See comments in header file.
double PADPS1_DiagUtil::GetMeasureIRange(const PinM &pin, int mode, double simValue)
{
	double range = 0.0;
	if (mode == DCV::checker) {
		if (isSimMode())
			range = simValue;
		else {
			FloatM r = VI.GetMeasureIRange(getOviPin(pin));
			range = r[SITE_1];
		}
	}
	else {
		FloatM r = DMMDIAG.GetMeasureRange(getDmmPin());
		range = r[SITE_1];
	}
	return range;
}

// See comments in header file.
double PADPS1_DiagUtil::MeasureVoltage(PinM pin, int mode, double simValue)
{
	double result=0.0;
	if (mode == DCV::checker) {
		if (isSimMode())
			result = simValue;
		else {
			FloatM r;
			VI.MeasureVAverage(getOviPin(pin), r, simValue /*simVal*/);
			result = r[SITE_1];
		}
	}
	else {
		result = DMMDIAG.Measure(getDmmPin(), simValue /*simVal*/);
	}
	return result;
}

// See comments in header file.
double PADPS1_DiagUtil::MeasureCurrent(PinM pin, int mode, double simValue)
{
	double result=0.0;
	if (mode == DCV::checker) {
		if (isSimMode())
			result = simValue;
		else {
			FloatM r;
			VI.MeasureIAverage(getOviPin(pin), r, simValue /*simVal*/);
			// If PADPS1 is forcing +current, the OVI will measure this as -current.
			result = -1.0 * r[SITE_1];
		}
	}
	else {
		result = DMMDIAG.Measure(getDmmPin(), simValue /*simVal*/);
	}
	return result;
}

// See comments in header file.
void PADPS1_DiagUtil::StuffSlotVect(const utl_IPinML& ipins, std::vector<utl_IPinML>& stuffVect) {
    int curSlotNum(-1);
    int numSlots(0);
    int slotNum, chanNum;
    PinML slotPinML;
    bool firstSlot(true);

    //Iterate over all pins and store pins by slot in stuffVect
    for (utl_IPinMLIter iPinIter (ipins.Begin()); !iPinIter.End(); ++iPinIter) {
	//Populate PinML from iPins
	slotNum = (*iPinIter).GetBoardSlot();
	chanNum = (*iPinIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
	if (slotNum != curSlotNum) {
	    if (firstSlot) {
		if (DEBUG_PRINT_PINS)
		{ printf("Adding FIRST slot %d\n", slotNum); }
		firstSlot = false;
	    }
	    else {
		if (DEBUG_PRINT_PINS)
		{ printf("Adding NEW slot %d\n", slotNum);}
		stuffVect.push_back(UTL_GetInternalPinML(slotPinML));
		slotPinML.Clear();
	    }
	    curSlotNum = slotNum;
	    numSlots++;
	}

	if (DEBUG_PRINT_PINS)
	{ printf("Adding slot %d, channel %d\n", slotNum, chanNum); }

	PinM tempPinM(utl_PinMCast((*iPinIter).GetPgid()));
	if (tempPinM.ValidPin())
	{ slotPinML += tempPinM; }
    }  //end pin group setup loop

    //close out last slot
    stuffVect.push_back(UTL_GetInternalPinML(slotPinML));
    slotPinML.Clear();
}  //stuffSlotVect


////////////////////////////////////////////////////////////
// DLog() - Same as PADPS1_DiagUtil::DLog() except uses PinM instead of slot, chan.
// Converts PinM to slot, channel and calls GenericDlog::DLog().
bool PADPS1_DiagUtil::DLog(
                int                   testINumber,
                const UTL::PinM      &pinm,
                double                value,
                double                expected,
                double                loLimit,
                double                hiLimit,
                DLOG_SCALE_ENUM       scale,
                DLOG_UNIT_ENUM        baseUnit,
                const char*           comment,
                int                   numDigits,
                STDF_RATIO_ENUM       stdfRatio
                )
{
    int slot = -1;
    int chan = 0;

    // determine slot and channel
    const utl_IPinML &ipins =UTL_GetInternalPinML( pinm );
    utl_IPinMLIter ipinsIter = ipins.Begin();
    if( !ipinsIter.End() ){
		slot = (*ipinsIter).GetBoardSlot();
		//chan = (*ipinsIter).GetBoardChannel();
		chan = (*ipinsIter).GetTesterBusResourceItem().getInstrRelativeId()+1;
    }

    bool retval = GenericDlog::DLog(
		testINumber, 
		slot, 
		chan,
		value, 
		expected, 
		loLimit, 
		hiLimit,
		scale, 
		baseUnit, 
		comment, 
		numDigits, 
		stdfRatio);

    return( retval );
}
