/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SduPowerIta.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "registers/SDU.h"

using namespace LTXC;
using Phoenix::SduPower;

namespace {
	const double DefaultFreq(312.5e3);
	const double MinFreqLim (200.0e3);
	const double MaxFreqLim (400.0e3);

	const double CLKDCFREQ(1/10e-9); // 10ns LSB (100MHz).
	const int    CLKDCMIN(2);      // 2 lsbs min (50MHz).
	const int    CLKDCMAX(0xffff); // 65K max   (1.5kHz).
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
SduPower::SduPower(Core::InstrumentTypeInfo &tInfo):
	ItaConnect::InstrPowerIta::Factory(tInfo)
{
}

SduPower::~SduPower()
{
}

SduPower::PowerIta *SduPower::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
	PowerIta *dvr(static_cast<PowerIta*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new PowerIta(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
SduPower::PowerIta::PowerIta(SduPower &p):
	InstrPowerIta(p)
{
}

SduPower::PowerIta::~PowerIta()
{
}

void SduPower::PowerIta::setSwitchFreq(const Cosmos::Token&, double val, Core::ItaContext &cxt, bool vflg)
{
	if ((val < (MinFreqLim / 4)-0.5) || // Set to default if out of considerable range.
		(val > (MaxFreqLim * 4)+0.5)) val = DefaultFreq;

	while (val < (MinFreqLim-0.5)) val *= 2; // Make a harmonic of requested frequency.
	while (val > (MaxFreqLim+0.5)) val /= 2;

	int hwval((int)(CLKDCFREQ/val)); // Convert Freq to hw value.
	if (hwval < CLKDCMIN) hwval = CLKDCMIN;	// Do not allow lower  than Min
	if (hwval > CLKDCMAX) hwval = CLKDCMAX;	// Do not allow larger than Max

	if (vflg) return;			// Skip writing HW in validate mode.
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister()); // Freq control is in seg1 space.
	for(Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		reg.setRegisterBus(sItr.getInstrument().getRegisterBusByName("Seg1"));
		reg.write(SDU::SEG1::SDU::CLK_DCSYNC, hwval);
		hwc.usDelay() |= reg.getTag(0).get();
	}
}

void SduPower::PowerIta::getSwitchFreq(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());	// Freq control is in seg1 space.
	reg.setRegisterBus(hwc.getResource().getFirstResourceItem().getInstrument().getRegisterBusByName("Seg1"));
	int hwval(reg.read(SDU::SEG1::SDU::CLK_DCSYNC));
	if (hwval == 0) val = 0;
	else val = (CLKDCFREQ/hwval); 	// Convert HW val to freq.
}

//-----------------------------------------------------------------------------
