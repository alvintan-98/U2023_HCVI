/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "AdaptDPowerIta.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "registers/PHX_DADAPTER.h"

using namespace LTXC;
using Phoenix::AdaptDPower;

namespace {
	const double DefaultFreq(312.5e3);
	const double MinFreqLim (200.0e3);
	const double MaxFreqLim (400.0e3);

	const double DCLKDCFREQ(1/10e-9); // 10ns LSB (100MHz).
	const int    DCLKDCMIN(2);      // 2 lsbs min (50MHz).
	const int    DCLKDCMAX(0xffff); // 65K max   (1.5kHz).
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
AdaptDPower::AdaptDPower(Core::InstrumentTypeInfo &tInfo):
	ItaConnect::InstrPowerIta::Factory(tInfo)
{
}

AdaptDPower::~AdaptDPower()
{
}

AdaptDPower::PowerIta *AdaptDPower::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
	PowerIta *dvr(static_cast<PowerIta*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new PowerIta(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
AdaptDPower::PowerIta::PowerIta(AdaptDPower &p):
	InstrPowerIta(p)
{
}

AdaptDPower::PowerIta::~PowerIta()
{
}

void AdaptDPower::PowerIta::setSwitchFreq(const Cosmos::Token&, double val, Core::ItaContext &cxt, bool vflg)
{
	if ((val < (MinFreqLim / 4)-0.5) || // Set to default if out of consideration range.
		(val > (MaxFreqLim * 4)+0.5)) val = DefaultFreq;

	while (val < (MinFreqLim-0.5)) val *= 2; // Make a harmonic of requested frequency.
	while (val > (MaxFreqLim+0.5)) val /= 2;
	
	int hwval((int)(DCLKDCFREQ/val)); // Convert Freq to hw value.
	if (hwval < DCLKDCMIN) hwval = DCLKDCMIN;	// Do not allow lower  than Min
	if (hwval > DCLKDCMAX) hwval = DCLKDCMAX;	// Do not allow larger than Max

	if (vflg) return;			// Skip writing HW in validate mode.
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DADAPTER::SEG1; // Freq control is in seg1 space.
	for(Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		reg.setRegisterBus(sItr.getInstrument().getRegisterBusByName("Seg1"));
		reg.write(CPID::CLK_DCSYNC, hwval);
		hwc.usDelay() |= reg.getTag(0).get();
	}
}

void AdaptDPower::PowerIta::getSwitchFreq(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace PHX_DADAPTER::SEG1; // Freq control is in seg1 space.
	reg.setRegisterBus(hwc.getResource().getFirstResourceItem().getInstrument().getRegisterBusByIndex(1));
	int hwval(reg.read(CPID::CLK_DCSYNC));
	if (hwval == 0) val = 0;
	else val = (DCLKDCFREQ/hwval); 	// Convert HW val to freq.
}

//-----------------------------------------------------------------------------
