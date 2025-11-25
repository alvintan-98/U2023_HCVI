/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "instrument_generic/jtag/JTagMaster.h"
#include "CpiJTagPort.h" // Assure can compile standalone.
#include <sstream>

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiJTagPort;

using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.

//-----------------------------------------------------------------------------
CpiJTagPort::CpiJTagPort(Core::JTagMaster &jm, int pId, const std::string &name, Core::RegisterBus &bus):
	JTagPort(jm, pId, name), _regBus(bus)
{
	if ((pId < 1) || (pId > 2))
		COSMOS_THROW(Cosmos::RuntimeError, "CpiJTagPort Illegal port", "");
	registerPort();
}

CpiJTagPort::~CpiJTagPort()
{
}

//-----------------------------------------------------------------------------
int CpiJTagPort::init(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus); // Clear errors and select port.
	reg.write(_calcFunc(JTAG_CSR), (JTAG_CSR_RD1_ERR | JTAG_CSR_RD0_ERR | JTAG_CSR_WR_ERR |
									JTAG_CSR_GLBL_WE | (_id * JTAG_CSR_GLBL_OE0) |
									JTAG_CSR_PORT_WE | (_id * JTAG_CSR_PORT0_EN)));

	int mySpeed = setSpeed(hwc, -1); // Set maximum speed as determined by JTag chain

	// The Error bits for all serial interfaces must be cleared so mirror data represents our status.
	//  The mutex assures the user is in-control of what Serial interface (I2c,Spi,Jtag) is active.
	reg.write(I2C_CSR, (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | 
						I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR));
	reg.write(SPI_CSR, (SPI_CSR_RD_ERR  | SPI_CSR_WR_ERR));

	reg.write(SBUS_CTL, SBUS_CTL_ST_DSQ | SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP | SBUS_CTL_ST_STP_WE); // Must stall the status poller and data sequencer so it doesn't cause bus timeouts
	return mySpeed;
}

void CpiJTagPort::disable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	for (int i = 0;i < 10 && (reg.read(_calcFunc(JTAG_CSR)) & JTAG_CSR_BUSY); i++)
		Cosmos::MicroSecDelay::wait(100);
	reg.write(_calcFunc(JTAG_CSR), (JTAG_CSR_GLBL_WE | JTAG_CSR_PORT_WE)); // Then disable outputs.
	reg.write(SBUS_CTL, SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP_WE); // Re-enable status poller and data sequencer
}

bool CpiJTagPort::hasError(Core::HWContext &hwc, std::string *str)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.read(_calcFunc(JTAG_RD0)); // Do a dummy read to trigger a busy wait.
	int stat(reg.read(_calcFunc(JTAG_CSR)));
	if (stat & (JTAG_CSR_RD1_ERR | JTAG_CSR_RD0_ERR | JTAG_CSR_WR_ERR)) {
		if (str) {
			*str = "JTAG["+name()+"]";
			if (stat & JTAG_CSR_RD1_ERR) *str += " RD1";
			if (stat & JTAG_CSR_RD0_ERR) *str += " RD0";
			if (stat & JTAG_CSR_WR_ERR)  *str += " WR";
			*str += " error detected";
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

//-----------------------------------------------------------------------------
void CpiJTagPort::write(Core::HWContext &hwc, unsigned int data, bool)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(JTAG_WR), data);
}

unsigned int CpiJTagPort::read(Core::HWContext &hwc, int numBits) const
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	unsigned int rval(reg.read(_calcFunc((_id==1)?JTAG_RD0:JTAG_RD1)));
	rval >>= 32 - numBits; // Right justify the bits read.
	return rval;
}

// Implements block write by DMA to JTAG register
void CpiJTagPort::blockWrite(Core::HWContext &hwc, const Cosmos::ConstArrayOfInt& wrBuf)
{
	if (wrBuf.size() == 0)
		return;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus); // Clear errors and select port.
	Core::DmaAccessBuffer dmaBuff(reg); // Accumulate DMA operations in access buffer
	dmaBuff.setRegisterBus(_regBus); // Create DMA access
	dmaBuff.estDmaRate(_speedMhz/16);
	dmaBuff.postDmaWrite(_calcFunc(JTAG_WR), wrBuf);
	dmaBuff.postRead(_calcFunc(JTAG_WR));
	dmaBuff.doDma();
	reg.read(_calcFunc(JTAG_WR));
}

// Change speed of JTAG port
int CpiJTagPort::setSpeed(Core::HWContext &hwc, int speedMhz)
{
	if (speedMhz == -1)
		speedMhz = master().getMaxSpeed(*this);
	int sval(0), mhzClk(1);
	if      (speedMhz >= 20) sval = 2, mhzClk = 20;
	else if (speedMhz >= 10) sval = 1, mhzClk = 10;
	else if (speedMhz >=  5)  sval = 3, mhzClk = 5;
	_speedMhz = mhzClk * 1000000;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	for (int i = 0;i < 10 && (reg.read(_calcFunc(JTAG_CSR)) & JTAG_CSR_BUSY); i++)
		Cosmos::MicroSecDelay::wait(100);
	reg.write(_calcFunc(JTAG_CSR), JTAG_CSR_SPEED_WE| (sval << JTAG_CSR_SPEED_OFFSET));	// Select speed.

	return mhzClk;
}

//-----------------------------------------------------------------------------
