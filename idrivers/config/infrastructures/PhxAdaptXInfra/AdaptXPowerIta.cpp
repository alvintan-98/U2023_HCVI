/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AdaptXPowerIta.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "registers/PHX_XADAPTER.h"

using namespace LTXC;
using Phoenix::AdaptXPower;

namespace {
	const double XCLKDCFREQ(1/10e-9); // 10ns LSB (100MHz).
	const int    XCLKDCMIN(2);      // 2 lsbs min (50MHz).
	const int    XCLKDCMAX(0xffff); // 65K max   (1.5kHz).
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
AdaptXPower::AdaptXPower(Core::InstrumentTypeInfo &tInfo, double min, double max, double dflt):
	ItaConnect::InstrPowerIta::Factory(tInfo)
{
	if ((min > 99e3) && (max < 5e6) && (min < max) && (dflt >= min) && (dflt <= max)) {
		_minLim  = min; // Full definition provided, use it.
		_maxLim  = max;
		_dfltVal = dflt;
	}
	else if (min > 399e3) { // Type2 default.
		_minLim  = 400e3;
		_maxLim  = 780e3;
		_dfltVal = 625e3;
	}
	else {
		_minLim  = 200e3;  // Type1 default.
		_maxLim  = 400e3;
		_dfltVal = 312.5e3;
	}
}

AdaptXPower::~AdaptXPower()
{
}

AdaptXPower::PowerIta *AdaptXPower::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
	PowerIta *dvr(static_cast<PowerIta*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new PowerIta(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
AdaptXPower::PowerIta::PowerIta(AdaptXPower &p):
	InstrPowerIta(p)
{
}

AdaptXPower::PowerIta::~PowerIta()
{
}

void AdaptXPower::PowerIta::setSwitchFreq(const Cosmos::Token&, double val, Core::ItaContext &cxt, bool vflg)
{
	AdaptXPower &par(static_cast<AdaptXPower&>(getParent()));
	if ((val < (par._minLim / 4) - 0.5) || // Set to default if out of consideration range.
		(val > (par._maxLim * 4) + 0.5)) val = par._dfltVal;

	while (val < (par._minLim-0.5)) val *= 2;  // Make a harmonic of requested frequency.
	while (val > (par._maxLim+0.5)) val /= 2;
	if (val < (par._minLim-0.5)) val = par._dfltVal;
	
	int hwval((int)(XCLKDCFREQ/val)); // Convert Freq to hw value.
	if (hwval < XCLKDCMIN) hwval = XCLKDCMIN;	// Do not allow lower  than Min
	if (hwval > XCLKDCMAX) hwval = XCLKDCMAX;	// Do not allow larger than Max

	if (vflg) return;			// Skip writing HW in validate mode.
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG1; // Freq control is in seg1 space.
	for(Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		reg.setRegisterBus(sItr.getInstrument().getRegisterBusByName("Seg1"));
		reg.write(CPIX::XCLKDCSYNC, hwval);
		hwc.usDelay() |= reg.getTag(0).get();
	}
}

void AdaptXPower::PowerIta::getSwitchFreq(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace PHX_XADAPTER::SEG1; // Freq control is in seg1 space.
	reg.setRegisterBus(hwc.getResource().getFirstResourceItem().getInstrument().getRegisterBusByIndex(1));
	int hwval(reg.read(CPIX::XCLKDCSYNC));
	if (hwval == 0) val = 0;
	else val = (XCLKDCFREQ/hwval); 	// Convert HW val to freq.
}

//-----------------------------------------------------------------------------
