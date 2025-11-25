/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DD1096JTag.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <sstream>

#include "registers/DPIN96.h"

using namespace LTXC;
using Diamond::DD1096_JTag;

using namespace DMD_DPIN96::DMD::DPIN96_BI;

//-----------------------------------------------------------------------------
DD1096_JTag::DD1096_JTag(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rbus):
	_mutex(__FILE__),
	_master(iInfo, "BI", _mutex),
	_biPort(_master, rbus)
{
}

DD1096_JTag::~DD1096_JTag()
{
}

void DD1096_JTag::finalizeConstruction()
{
	_master.configure(); // Configure JTag (without HW access).
	_master.getInstrInfo().getInstr().getBus().registerJTagPort(_biPort);
}

void DD1096_JTag::displayConfig(Core::HWContext &hwc, std::ostream &str, 
								Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	_master.displayConfig(hwc, str, flgs, offs);
}

//-----------------------------------------------------------------------------
DD1096_JTag::BiPort::BiPort(Core::JTagMaster &jm, Core::RegisterBus &bus):
	JTagPort(jm, 0, "BI"), _regBus(bus)
{
	registerPort();
}

DD1096_JTag::BiPort::~BiPort()
{
}

//-----------------------------------------------------------------------------
int DD1096_JTag::BiPort::init(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(BI_JTAG_CSR, 0x00);  // Set all bit to 0 prior to enable.
	reg.write(BI_JTAG_CSR, 0x90);  // Enable BI JTag output.
	_readData = 0;
	return 1;
}

void DD1096_JTag::BiPort::disable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(BI_JTAG_CSR, 0x00);  // Set all bit to 0 prior to disable.
	reg.write(BI_JTAG_CSR, 0x80); // Disable BI JTag output.
}

//-----------------------------------------------------------------------------
void DD1096_JTag::BiPort::write(Core::HWContext &hwc, unsigned int data, bool)
{

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	for(int numBits((data & 0xf0000) >> 16); (--numBits >= 0);  data >>= 1) {
		int wdat(0);
		if (data & 0x0100) wdat |= 1;  // TMS data.
		if (data & 0x0001) wdat |= 4;  // TDI data.
		reg.write(BI_JTAG_CSR, wdat); // Send out data.
		reg.write(BI_JTAG_CSR, wdat | 2); // Or in Clk.  _/
		int rdat(reg.read(BI_JTAG_CSR)); // Read TDO output (latched in on rising edge.

		// shift tdo into MSB of readData value.
		_readData >>= 1;
		_readData &= 0x7fffffff;
		if (rdat & 0x100) _readData |= 0x80000000;
	}
}

unsigned int DD1096_JTag::BiPort::read(Core::HWContext &hwc, int numBits) const
{
	unsigned int rval(_readData);
	rval >>= 32 - numBits; // Right justify the bits read.
	return rval;
}

//-----------------------------------------------------------------------------
