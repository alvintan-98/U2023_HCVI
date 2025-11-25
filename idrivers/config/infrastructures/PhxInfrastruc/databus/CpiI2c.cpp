/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "CpiI2c.h" // Assure can compile standalone.
#include <sstream>

#include "CpiRegisterBus.h"
#include "registers/CPIN_ONLY.h"
#include "valgrind/memcheck.h"

using namespace LTXC;
using Phoenix::CpiI2c;

using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.

//-----------------------------------------------------------------------------
CpiI2c::CpiI2c(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus, int funcOffset, Cosmos::BitMask const &ids) :
	I2C_Bus(name), _regBus(bus), _mutex(mu), _portId(pId), _funcOffset(funcOffset),
	_state(NeedsBusyWait), _lastStatus(0), _accumErrs(0), extraSetup(0)
{
	if (!ids[pId])
		COSMOS_THROW(Cosmos::RuntimeError, "CpiI2c Illegal port", "");
}

CpiI2c::~CpiI2c()
{
}

//-----------------------------------------------------------------------------
bool CpiI2c::_checkStatus(Core::Register &reg)
{
	if (_state == NeedsBusyWait)
		reg.read(_calcFunc(I2C_RD));	// Do a dummy read to trigger a busy wait.

	if (_state != ValidStatus) {
		_lastStatus = reg.read(_calcFunc(I2C_CSR));
		// Accum errors builds up all non-Nack type errors.
		_accumErrs |= (_lastStatus & (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | 
									  I2C_CSR_NSI_ERR | I2C_CSR_COL_ERR));
		_state = ValidStatus;
	}
	// Nack errors are included in status check.
	return (_lastStatus & (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | 
						   I2C_CSR_NSI_ERR | I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR)) == 0;
}

void CpiI2c::init(Core::HWContext &hwc, Core::I2C_Bus::Speed speed)
{
	int rval(0); // Default to 400K
	switch(speed) {
	case S1M:   rval= 2; break;
	case S4M:   rval= 3; break;
	case S100k: rval= 1; break;
	case S400k: rval= 0; break;
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

  if (extraSetup)
    extraSetup->preInit(reg);

	reg.write(_calcFunc(I2C_CSR), (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | // Clear errors & StateMachine.
								   I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR |
								   I2C_CSR_RST));
	reg.write(_calcFunc(I2C_RD), 0); 		// Clear shift-in data / write a different register.
	reg.write(_calcFunc(I2C_CSR), (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | // Clear errors again after SM clear
								   I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR |
								   I2C_CSR_PORT_WE | (_portId << I2C_CSR_PORT_OFFSET) | // Select portId
								   I2C_CSR_SPEED_WE| (rval   << I2C_CSR_SPEED_OFFSET)));	// Select speed.
	reg.write(_calcFunc(I2C_RD), 0); 		// Clear shift-in data.

	if (I2C_RD == _calcFunc(I2C_RD)) { // See if the CPI interface.
		// The Error bits for all serial interfaces must be cleared so mirror data represents our status.
		//  The mutex assures the user is in-control of what Serial interface (I2c,Spi,Jtag) is active.
		reg.write(SPI_CSR,  (SPI_CSR_RD_ERR  | SPI_CSR_WR_ERR));
		reg.write(JTAG_CSR, (JTAG_CSR_RD1_ERR  | JTAG_CSR_RD0_ERR | JTAG_CSR_WR_ERR));
	}
	_state = NeedsStatRead;		// Needs status Read.
	_accumErrs = 0;
}

void CpiI2c::disable(Core::HWContext &hwc)
{
  if (extraSetup) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);

    extraSetup->disable(reg);
  }
}

bool CpiI2c::hasError(Core::HWContext &hwc, std::string *str)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	_checkStatus(reg);

	// Look at Nack and accumulated errors.
	unsigned int allErrs = _lastStatus | _accumErrs;
	if (allErrs & (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  | 
				   I2C_CSR_NSI_ERR | I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR)) {
		if (str) {
			*str = "I2C["+name()+"]";
			if (allErrs & I2C_CSR_COL_ERR) *str += " I2C-Collison";
			if (allErrs & I2C_CSR_NAK_ERR) *str += " Device-NoAck";
			if (allErrs & I2C_CSR_RD_ERR)  *str += " RD";
			if (allErrs & I2C_CSR_WR_ERR)  *str += " WR";
			if (allErrs & I2C_CSR_NSI_ERR) *str += " NSI";
			*str += " error detected";
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

bool CpiI2c::hasCollision(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	_checkStatus(reg);
	return (_accumErrs & I2C_CSR_COL_ERR) != 0;
}

void CpiI2c::_rawWr(Core::Register &reg, const unsigned char data[], int sz, bool istrt, bool istop)
{
	for(int idx(0); idx < sz; ) {
		int wz = sz - idx;
		union {
			unsigned int  whole;
			unsigned char byte[4];
		} wdata;
		wdata.whole = 0;
		if (wz > 3) {
			wz   = 3;			// Limit to 3 bytes at a time.
			wdata.whole = *((const unsigned int*)&data[idx]);
			wdata.whole &= 0x00ffffff;
			idx += wz;
		}
		else 
			for(int i(0); i < wz; ++i, ++idx)
				wdata.byte[i] = data[idx];

		wdata.whole &= 0x00ffffff;
		wdata.whole |= I2C_WR_MODE | ((wz-1) << I2C_WR_SHFT_CNT_OFFSET);
		if (istrt)                wdata.whole |= I2C_WR_START; // Issue start before first byte.
		if (istop && (idx >= sz)) wdata.whole |= I2C_WR_STOP; // Issue stop after last byte.
		istrt = false;			// Clear for following loops.

		reg.write(_calcFunc(I2C_WR), wdata.whole); // Write data.
	}
	_state = NeedsBusyWait;
}

bool CpiI2c::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool istrt, bool istop)
{
	if (sz <= 0) return false;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(I2C_CSR), (I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR)); // Clear I2C device Collision & NAK error.
	_rawWr(reg, data, sz, istrt,istop);
	return _checkStatus(reg);
}

bool CpiI2c::read(Core::HWContext &hwc, unsigned char data[], int sz, bool istrt, bool istop)
{
	if (sz <= 0) return true;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	int idx(0);
	int dz(sz&~3);				// Get 32bit word size reads.
	while (idx < dz) {
		unsigned int wdata(0);	// Mode=0 for read, 0 count = 4bytes.
		int ridx(idx);
		idx += 4; // Inc here to see if last transaction.
		if (istrt)                wdata |= I2C_WR_START; // Issue start before first byte.
		if (istop && (idx >= sz)) wdata |= I2C_WR_STOP; // Issue stop after last byte.
		istrt = false;			// Clear for following transactions.
		wdata |= I2C_WR_SHFT_CNT | I2C_WR_RD_RST; // Shift 4 bytes is actually bit value 3 for shift count.
		reg.write(_calcFunc(I2C_WR), wdata);
		*((unsigned int*)(&data[ridx])) = reg.read(_calcFunc(I2C_RD));
	}
	sz &= 3;					// Get remaining bytes.
	if (sz > 0) {		 // Read remaining bytes for last transaction.
		unsigned int wdata(((sz-1) << I2C_WR_SHFT_CNT_OFFSET) | I2C_WR_RD_RST);
		if (istrt) wdata |= I2C_WR_START; // Issue start before first byte.
		if (istop) wdata |= I2C_WR_STOP | I2C_WR_RD_RST; // Issue stop after last byte.
		reg.write(_calcFunc(I2C_WR), wdata );
		union {
			unsigned int  whole;
			unsigned char byte[4];
		} rdata;
		rdata.whole = reg.read(_calcFunc(I2C_RD));
		for(int i(0); i < sz; ++idx, ++i)
			data[idx] = rdata.byte[i];
	}
	_state = NeedsStatRead; // Flow controlled with I2C_RD, need status update.
	return _checkStatus(reg);
}

//-----------------------------------------------------------------------------
bool CpiI2c::blockWrite(Core::HWContext &hwc,
						const unsigned char wcmd[], int wz,
						const unsigned char data[], int dz)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(I2C_CSR), (I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR)); // Clear I2C device Collision & NAK error.
        _rawWr(reg, wcmd, wz, true, false);
        _rawWr(reg, data, dz, false, true);
	return _checkStatus(reg);
}

bool CpiI2c::blockRead(Core::HWContext &hwc,
					   const unsigned char wcmd[], int wz,
					   const unsigned char rcmd[], int rz,
					   unsigned char data[], int dz)
{
	if (dz <= 0) return true;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(I2C_CSR), (I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR)); // Clear I2C device Collision & NAK error.
        _rawWr(reg, wcmd, wz, true, false);
        _rawWr(reg, rcmd, rz, true, false);

        return read(hwc, data, dz, false, true);
}

void CpiI2c::setExtraSetup(CpiI2c::ExtraSetup *setup)
{
  Cosmos::Mutex::Lock lock(_mutex);
  extraSetup = setup;
}

//-----------------------------------------------------------------------------
