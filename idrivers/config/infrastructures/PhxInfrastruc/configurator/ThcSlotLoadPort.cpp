/*************************************************************************\    
* (c) Copyright 2002-2016 XCerra Corp, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
#include "ThcSlotLoadPort.h" // Assure can compile standalone.
#include "registers/THCTL.h"
#include <sstream>

using namespace LTXC;
using Phoenix::ThcSlotLoadPort;

/* Currently VTAP uses this assuming that the TH_SPI register in the VTMC is the same address offset
 * in the module as the THC on the DMDx THCTL. If this or the slot SPI selection method changes,
 * then subclass these to make a specific VTAP version with the correct register offset.
 */

namespace {
}

//-----------------------------------------------------------------------------
ThcSlotLoadPort::ThcSlotLoadPort(const Core::InstrumentInfo &iInfo, int sId, Core::RegisterBus &regBus):
	_spi(iInfo, sId, regBus)
{
	if ((sId < 0) || (sId > 20)) {
		std::stringstream detail;
		detail<<"Port# "<<sId;
		COSMOS_THROW(Cosmos::RuntimeError, (iInfo.getName()+"ThcSlotLoadPort Illegal port"), detail.str());
	}
}

ThcSlotLoadPort::~ThcSlotLoadPort()
{
}

//-----------------------------------------------------------------------------
ThcSlotLoadPort::SpiBus::SpiBus(const Core::InstrumentInfo &iInfo, int sId, Core::RegisterBus &regBus):
	CpiShadowSpi(iInfo), _thcRegBus(regBus), _slotId(sId)
{
}

ThcSlotLoadPort::SpiBus::~SpiBus()
{
}

//-----------------------------------------------------------------------------
void ThcSlotLoadPort::SpiBus::slotSelect(Core::HWContext &hwc, bool eeAcc)
{
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG2; // thcRegBus is the Segment2 bus.
	reg.setRegisterBus(_thcRegBus); // This is non-resource based bus.

	// Deselect internal FLASH and select desired slot
	//  First  assure the slot and internal is disabled.
	reg.write(THC::TH_SPI,    THC::TH_SPI_SLOT_WE | THC::TH_SPI_INTRN_WE);
	reg.write(CPIN::FPGA_REV, 0); // Dummy cycle to force small (20ns) delay.

	//  Second toggle the eeprom access to the slot interface.
	//   ** Must do with slot deselected to program eeprom.
	//      EEACCESS 0 with SLOTSELECT 1 will program FPGA.
	reg.write(THC::TH_SPI, THC::TH_SPI_EEACC_WE | (eeAcc ? THC::TH_SPI_EEACC : 0));
	reg.write(CPIN::FPGA_REV, 0); // Dummy cycle to force small (20ns) delay.

	//  Third  now we can enable the selected slot.
	if (_slotId == 20) // Internal FLASH
	  reg.write(THC::TH_SPI, THC::TH_SPI_INTRN_WE | THC::TH_SPI_INTRN); // Select internal FLASH
	else
	  reg.write(THC::TH_SPI, THC::TH_SPI_SLOT_WE | (1 << _slotId)); // Otherwise select slot
	Cosmos::MicroSecDelay::wait(reg.getTag(0).get()); // Assure Seg2 registers are programmed before switch over.
}

/*
  The following does the right steps to cause the CPI in a TH slot reload its FPGA.
  This is necessary to avoid power cycling the test head after reprogramming the CPI FPGA.
  The reload is done by the right combination of enabling the write chip select on the THCtl
  CPIN and the EEACCESS select on the THC FPGA.
*/
void ThcSlotLoadPort::SpiBus::triggerLoad(Core::HWContext &hwc)
{
	slotSelect(hwc, false);		// Select slot with EeAccess Off to trigger FPGA load.

	unsigned char dbuf[128];
	bzero(dbuf, sizeof(dbuf));	// create a dummy buffer of 1024 bits for a 100us program time,
	getShadow().init(hwc, 10);	// using a 10MHz bit clock.
	getShadow().write(hwc, dbuf,sizeof(dbuf), true); // Trigger a dummy write raising the CS.
	getShadow().read(hwc, dbuf,1, false); // Do a dummy read to assure the action is done, and clear the CS.

	disable(hwc); // Done disable everything.
}

//-----------------------------------------------------------------------------
void ThcSlotLoadPort::SpiBus::init(Core::HWContext &hwc, int speed, SpiMode mode)
{
	slotSelect(hwc, true); // Select slot with EeAccess ON for eeprom access.

	//  Lastly, let the spiBus driver initialize.
	getShadow().init(hwc, speed, mode); // defer to base object
}

void ThcSlotLoadPort::SpiBus::disable(Core::HWContext &hwc)
{
	//  First do a read hanshake to assure all data is transfered.
	getShadow().hasError(hwc); 
	//  Then let the spiBus driver disable itself.
	getShadow().disable(hwc); // defer to base object

	// Deselect THCport here
	Core::Register &reg(hwc.getRegister());
	using namespace THCTL::SEG2; // thcRegBus is the Segment2 bus.
	reg.setRegisterBus(_thcRegBus); // This is non-resource based bus.

	//  First  assure the slot is disabled.
	reg.write(THC::TH_SPI, THC::TH_SPI_SLOT_WE | THC::TH_SPI_INTRN_WE);
	reg.write(CPIN::FPGA_REV, 0); // Dummy cycle to force small (20ns) delay.

	//  Second toggle the eeprom access to the off mode.
	//   ** Must do with slot deselected to program eeprom.
	reg.write(THC::TH_SPI, THC::TH_SPI_EEACC_WE);
}

//-----------------------------------------------------------------------------
