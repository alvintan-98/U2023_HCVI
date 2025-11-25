/*************************************************************************\    
* (c) Copyright 2011-2020 Cohu, Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or      *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Cohu, Inc.  All Rights Reserved.                                   *
\*************************************************************************/    
#include "CpiDcSyncControl.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using namespace Phoenix;
//using Phoenix::CpiDcSync_Control2;

namespace {
    const double CLKDCFREQ(1/10e-9); // 10ns LSB (100MHz).
    const int    CLKDCMIN(2);      // 2 lsbs min (50MHz).
    const int    CLKDCMAX(0xffff); // 65K max   (1.5kHz).

    int gethwVal(double minLim, double maxLim, double dfltVal, double val) {
	if ((val < (minLim / 4) - 0.5) || // Set to default if out of consideration range.
		(val > (maxLim * 4) + 0.5)) val = dfltVal;

	while (val < (minLim-0.5)) val *= 2;  // Make a harmonic of requested frequency.
	while (val > (maxLim+0.5)) val /= 2;
	if (val < (minLim-0.5)) val = dfltVal;
	
	int hwval((int)(CLKDCFREQ/val)); // Convert Freq to hw value.
	if (hwval < CLKDCMIN) hwval = CLKDCMIN;	// Do not allow lower  than Min
	if (hwval > CLKDCMAX) hwval = CLKDCMAX;	// Do not allow larger than Max
	return hwval;
    }
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
CpiDcSync_Control::CpiDcSync_Control(Core::InstrumentTypeInfo &tInfo, double min, double max, double dflt):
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

CpiDcSync_Control::~CpiDcSync_Control()
{
}

CpiDcSync_Control::PowerIta *CpiDcSync_Control::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
	CpiDcSync_Control::PowerIta *dvr(static_cast<CpiDcSync_Control::PowerIta*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new CpiDcSync_Control::PowerIta(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
CpiDcSync_Control::PowerIta::PowerIta(CpiDcSync_Control &p):
	InstrPowerIta(p)
{
}

CpiDcSync_Control::PowerIta::~PowerIta()
{
}

void CpiDcSync_Control::PowerIta::setSwitchFreq(const Cosmos::Token&, double val, Core::ItaContext &cxt, bool vflg)
{
	CpiDcSync_Control &par(static_cast<CpiDcSync_Control&>(getParent()));
	int hwval(gethwVal(par._minLim, par._maxLim, par._dfltVal, val)); // Convert Freq to hw value.

	if (vflg) return;			// Skip writing HW in validate mode.
	Core::HWContext &hwc(cxt.getHWContext());
	const Core::Resource &rsrc(hwc.getResource());
	if (rsrc.empty()) return; // No HW reference.

	Core::Register &reg(hwc.getRegister());	
	using namespace CPIN_ONLY::SEG0; // Freq control is in seg0 space.
	bool hasSlots(false);
	for(Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setRegisterBus(sItr.getInstrument().getRegisterBusByName("Seg0"));
		reg.write(CPIN::DCSYNC_CLK, hwval);
		hwc.usDelay() |= reg.getTag(0).get();
		hasSlots = true;
	}
	if (hasSlots) {
		//std::cout<<" PowerIta::setFreq:"<<hwc.getResource()<<std::endl;
		return; // Programmed after resource manager setup nothing more to do.
	}

	// Dc switcher setup can happen during initial HWProbe. 
	//  Resource manager not setup yet, need to determine instrument manually.
	Cosmos::BitMask rsrcMask, progSlots;
	rsrc.constructMask(rsrcMask, false); // Get raw mask, no sites setup yet anyway.
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	Core::TesterBus::InstrumentTable::InstrBaseList iList(iTbl.getInstruments());
	int maxSlot(iTbl.getAllSlots().last());
	for(Cosmos::BitMask::iterator bitr(rsrcMask.begin()); !bitr.atEnd(); ++bitr) {
		Core::Instrument *instr(iTbl.getInstrument(*bitr));
		if (!instr && (*bitr > maxSlot)) {
			for(unsigned int i(0); i < iList.size(); ++i) 
				if (*bitr == iList[i]->getBaseRsrc()) { // Must be baseRsrc if not the Slot#
					instr = &iList[i]->getInstrument();
					break;
				}
		}
		if (instr && !progSlots[instr->getSlotId()]) {
			reg.setRegisterBus(instr->getRegisterBusByName("Seg0"));
			reg.write(CPIN::DCSYNC_CLK, hwval);
			hwc.usDelay() |= reg.getTag(0).get();
			progSlots += instr->getSlotId(); // Only program once.
		}
	}
	//std::cout<<" PowerIta::setFreq: progSlots:"<<progSlots<<std::endl;
}

void CpiDcSync_Control::PowerIta::getSwitchFreq(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY::SEG0; // Freq control is in seg0 space.
	reg.setRegisterBus(hwc.getResource().getFirstResourceItem().getInstrument().getRegisterBusByName("Seg0"));
	int hwval(reg.read(CPIN::DCSYNC_CLK));
	if (hwval == 0) val = 0;
	else val = (CLKDCFREQ/hwval); 	// Convert HW val to freq.
}

//--------------------------------------------------------------------------------------------	
// The new CPI standard for DCSYNC control supports two different clocks, P and N using DCSYNC_CLK2
// If bit31 reads back 0, then it is supported (older CPI returns 0xdeadbad0 which has bit 31 set)
// CPIq does not have the mode pin readback (bit 31), so instruments based on CPIq must set nmin>0.0 to force
// using the new register. If the N module is not desired to be programmed, make sure nmax is 0.0.
CpiDcSync_Control2::CpiDcSync_Control2(Core::InstrumentTypeInfo &tInfo, enum syncPhase phase, double min, double max, double dflt,
				     enum syncPhase nphase, double nmin, double nmax, double ndflt):
    ItaConnect::InstrPowerIta::Factory(tInfo),
    _phase(phase), _nphase(nphase)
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
	if ((nmin > 99e3) && (nmax < 5e6) && (nmin < nmax) && (ndflt >= nmin) && (ndflt <= nmax)) {
		_nminLim  = nmin; // Full definition provided, use it.
		_nmaxLim  = nmax;
		_ndfltVal = ndflt;
	}
	else if (nmin > 399e3) { // Type2 default.
		_nminLim  = 400e3;
		_nmaxLim  = 780e3;
		_ndfltVal = 625e3;
	}
	else {
		_nminLim  = 0.0;  // Must specify something to use P module
		_nmaxLim  = 0.0;
		_ndfltVal = 0.0;
	}
}

CpiDcSync_Control2::~CpiDcSync_Control2()
{
}

CpiDcSync_Control2::PowerIta *CpiDcSync_Control2::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
        CpiDcSync_Control2::PowerIta *dvr(static_cast<CpiDcSync_Control2::PowerIta*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new CpiDcSync_Control2::PowerIta(*this));
	return dvr;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
CpiDcSync_Control2::PowerIta::PowerIta(CpiDcSync_Control2 &p):
	InstrPowerIta(p)
{
}

CpiDcSync_Control2::PowerIta::~PowerIta()
{
}

void CpiDcSync_Control2::PowerIta::setSwitchFreq(const Cosmos::Token&, double val, Core::ItaContext &cxt, bool vflg)
{
	CpiDcSync_Control2 &par(static_cast<CpiDcSync_Control2&>(getParent()));	
	int hwval(gethwVal(par._minLim, par._maxLim, par._dfltVal, val)); // Convert Freq to hw value.

	if (vflg) return;			// Skip writing HW in validate mode.
	Core::HWContext &hwc(cxt.getHWContext());
	const Core::Resource &rsrc(hwc.getResource());
	if (rsrc.empty()) return; // No HW reference.

	Core::Register &reg(hwc.getRegister());	
	using namespace CPIN_ONLY::SEG0; // Freq control is in seg0 space.
	bool hasSlots(false);
	for(Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		reg.setRegisterBus(sItr.getInstrument().getRegisterBusByName("Seg0"));
		bool sync2((reg.read(CPIN::DCSYNC_CLK2) & CPIN::DCSYNC_CLK2_MODE) == 0); // Will be true if extended DCSYNC control present
		if (sync2 || par._nminLim > 0.0) {
		    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_RST
			      | (3 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Reset both P&N
		    reg.write(CPIN::DCSYNC_CLK2, (1 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Select P
		    reg.write(CPIN::DCSYNC_CLK2, (par._phase << CPIN::DCSYNC_CLK2_PHASE_OFFSET) | CPIN::DCSYNC_CLK2_PHASE_WE); // Write clock phase
		    reg.write(CPIN::DCSYNC_CLK2, hwval | CPIN::DCSYNC_CLK2_CNT_WE); // Write value
		    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_EN | CPIN::DCSYNC_CLK2_EN_WE); // Enable output
		}
		else
		    reg.write(CPIN::DCSYNC_CLK, hwval);
		if (par._nmaxLim > 0.0) { // Instrument must think we have DCSYNC_CLK2, CPIq does not have readback, depend on instrument to tell us
		    int nhwval = gethwVal(par._nminLim, par._nmaxLim, par._ndfltVal, val);
		    reg.write(CPIN::DCSYNC_CLK2, (2 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Select N module
		    reg.write(CPIN::DCSYNC_CLK2, (par._nphase << CPIN::DCSYNC_CLK2_PHASE_OFFSET) | CPIN::DCSYNC_CLK2_PHASE_WE); // Write clock phase
		    reg.write(CPIN::DCSYNC_CLK2, nhwval | CPIN::DCSYNC_CLK2_CNT_WE); // Write value
		    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_EN | CPIN::DCSYNC_CLK2_EN_WE); // Enable output
		}
		hwc.usDelay() |= reg.getTag(0).get();
		hasSlots = true;
	}
	if (hasSlots) {
		//std::cout<<" PowerIta::setFreq:"<<hwc.getResource()<<std::endl;
		return; // Programmed after resource manager setup nothing more to do.
	}

	// Dc switcher setup can happen during initial HWProbe. 
	//  Resource manager not setup yet, need to determine instrument manually.
	Cosmos::BitMask rsrcMask, progSlots;
	rsrc.constructMask(rsrcMask, false); // Get raw mask, no sites setup yet anyway.
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	Core::TesterBus::InstrumentTable::InstrBaseList iList(iTbl.getInstruments());
	int maxSlot(iTbl.getAllSlots().last());
	for(Cosmos::BitMask::iterator bitr(rsrcMask.begin()); !bitr.atEnd(); ++bitr) {
		Core::Instrument *instr(iTbl.getInstrument(*bitr));
		if (!instr && (*bitr > maxSlot)) {
			for(unsigned int i(0); i < iList.size(); ++i) 
				if (*bitr == iList[i]->getBaseRsrc()) { // Must be baseRsrc if not the Slot#
					instr = &iList[i]->getInstrument();
					break;
				}
		}
		if (instr && !progSlots[instr->getSlotId()]) {
			reg.setRegisterBus(instr->getRegisterBusByName("Seg0"));
			bool sync2((reg.read(CPIN::DCSYNC_CLK2) & CPIN::DCSYNC_CLK2_MODE) == 0); // Will be true if extended DCSYNC control present
			if (sync2 || par._nminLim > 0.0) {
			    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_RST
				      | (3 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Reset both P&N
			    reg.write(CPIN::DCSYNC_CLK2, (1 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Select P
			    reg.write(CPIN::DCSYNC_CLK2, (par._phase << CPIN::DCSYNC_CLK2_PHASE_OFFSET) | CPIN::DCSYNC_CLK2_PHASE_WE); // Write clock phase
			    reg.write(CPIN::DCSYNC_CLK2, hwval | CPIN::DCSYNC_CLK2_CNT_WE); // Write value
			    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_EN | CPIN::DCSYNC_CLK2_EN_WE); // Enable output
			}
			else
			    reg.write(CPIN::DCSYNC_CLK, hwval);
			if (par._nmaxLim > 0.0) { // Instrument must think we have DCSYNC_CLK2, CPIq does not have readback, depend on instrument to tell us
			    int nhwval = gethwVal(par._nminLim, par._nmaxLim, par._ndfltVal, val);
			    reg.write(CPIN::DCSYNC_CLK2, (2 << CPIN::DCSYNC_CLK2_SEL_OFFSET) | CPIN::DCSYNC_CLK2_SEL_WE); // Select N module
			    reg.write(CPIN::DCSYNC_CLK2, (par._nphase << CPIN::DCSYNC_CLK2_PHASE_OFFSET) | CPIN::DCSYNC_CLK2_PHASE_WE); // Write clock phase
			    reg.write(CPIN::DCSYNC_CLK2, nhwval | CPIN::DCSYNC_CLK2_CNT_WE); // Write value
			    reg.write(CPIN::DCSYNC_CLK2, CPIN::DCSYNC_CLK2_EN | CPIN::DCSYNC_CLK2_EN_WE); // Enable output
			}
			hwc.usDelay() |= reg.getTag(0).get();
			progSlots += instr->getSlotId(); // Only program once.
		}
	}
	//std::cout<<" PowerIta::setFreq: progSlots:"<<progSlots<<std::endl;
}

void CpiDcSync_Control2::PowerIta::getSwitchFreq(const Cosmos::Token&, double &val, Core::ItaContext &cxt)
{
	CpiDcSync_Control2 &par(static_cast<CpiDcSync_Control2&>(getParent()));	
	Core::HWContext &hwc(cxt.getHWContext());
	Core::Register &reg(hwc.getRegister());
	using namespace CPIN_ONLY::SEG0; // Freq control is in seg0 space.
	reg.setRegisterBus(hwc.getResource().getFirstResourceItem().getInstrument().getRegisterBusByName("Seg0"));
	bool sync2((reg.read(CPIN::DCSYNC_CLK2) & CPIN::DCSYNC_CLK2_MODE) == 0); // Will be true if extended DCSYNC control present
	int hwval(0);
	if (sync2 || par._nmaxLim > 0.0)
	    hwval = reg.read(CPIN::DCSYNC_CLK2) & CPIN::DCSYNC_CLK2_CNT;
	else
	    hwval = reg.read(CPIN::DCSYNC_CLK);
	if (hwval == 0) val = 0;
	else val = (CLKDCFREQ/hwval); 	// Convert HW val to freq.
}

//-----------------------------------------------------------------------------
