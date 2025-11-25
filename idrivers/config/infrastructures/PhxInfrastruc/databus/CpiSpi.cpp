/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiSpi.h" // Assure can compile standalone.
#include "valgrind/memcheck.h"
#include <sstream>

#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::CpiSpi;
using Phoenix::CpiShadowSpi;

using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.

//-----------------------------------------------------------------------------
CpiSpi::CpiSpi(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus):
	SPI_Bus(name), _regBus(bus), _mutex(mu), _portId(pId),
	_funcOffset(0), _isRdRegReversed(false)
{
	if ((pId < 0) || (pId > 2))
		COSMOS_THROW(Cosmos::RuntimeError, "CpiSpi Illegal port", "");
}

CpiSpi::CpiSpi(Cosmos::Mutex &mu, int pId, const std::string &name, Core::RegisterBus &bus, unsigned int funcCsr, bool isRdRegReversed):
	SPI_Bus(name), _regBus(bus), _mutex(mu), _portId(pId),
	_funcOffset(funcCsr - SPI_CSR), _isRdRegReversed(isRdRegReversed)
{
	if ((pId < 0) || (pId > 2))
		COSMOS_THROW(Cosmos::RuntimeError, "CpiSpi Illegal port", "");
}

CpiSpi::~CpiSpi()
{
}

//-----------------------------------------------------------------------------
unsigned int CpiSpi::_calcFunc(unsigned int func)
{
	if (_isRdRegReversed) {
		if      (func == SPI_RD_DMA) func = SPI_RD;
		else if (func == SPI_RD)     func = SPI_RD_DMA;
	}
	return func + _funcOffset;
}

//-----------------------------------------------------------------------------
unsigned int CpiSpi::_calcSpeed(int speed)
{
	int rval(0); // Default to 10.42MHz
	_speed = 1302500; // Save speed (in bytes/sec) for block operations
	if      (speed > 29) {
	  _speed = 3906250; // Save speed (in bytes/sec) for block operations
	  rval = 2;	// Select 31.25MHz
	}
	else if (speed > 19) {
	  _speed = 2603750; // Save speed (in bytes/sec) for block operations
	  rval = 1;	// Select 20.83MHz
	}
	else if (speed <  9) {
	  _speed = 125000; // Slowest possible speed, 1Mhz, 125KBytes/sec
      rval = 3;	// Select slowest speed, whatever it is.
      if (speed < 5) rval |= 8; // Or in half speed select also.
	}
	return rval;
}

//-----------------------------------------------------------------------------
void CpiSpi::init(Core::HWContext &hwc, int speed, Core::SPI_Bus::SpiMode spiMode)
{
	int rval(_calcSpeed(speed));
	int mode(spiMode);
	mode <<= SPI_CSR_MODE_OFFSET;
	mode  &= SPI_CSR_MODE;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(SPI_WR), 0); 		// Assure ChipSelect is disabled.
	reg.write(_calcFunc(SPI_CSR), (SPI_CSR_RD_ERR  | SPI_CSR_WR_ERR  | // Clear errors
								   SPI_CSR_GLBL_WE | SPI_CSR_GLBL_OE |  // Enable output
								   SPI_CSR_MODE_WE | mode | // Select Mode
								   SPI_CSR_PORT_WE | ((_portId+1) << SPI_CSR_PORT_OFFSET) | // Select portId
								   SPI_CSR_SPEED_WE| (rval << SPI_CSR_SPEED_OFFSET)));	// Select speed.
	reg.write(_calcFunc(SPI_RD), 0); 		// Clear shift-in data.
	
	if (SPI_RD == _calcFunc(SPI_RD)) { // See if the CPI interface.
		// The Error bits for all serial interfaces must be cleared so mirror data represents our status.
		//  The mutex assures the user is in-control of what Serial interface (I2c,Spi,Jtag) is active.
		reg.write(I2C_CSR, (I2C_CSR_RD_ERR  | I2C_CSR_WR_ERR  |
							I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR));
		reg.write(JTAG_CSR, (JTAG_CSR_RD1_ERR  | JTAG_CSR_RD0_ERR | JTAG_CSR_WR_ERR));
	}
}

void CpiSpi::disable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.write(_calcFunc(SPI_WR), 0); 		// Assure ChipSelect is disabled.
	reg.write(_calcFunc(SPI_CSR), SPI_CSR_GLBL_WE | SPI_CSR_MODE_WE
                  | SPI_CSR_SPEED_WE | SPI_CSR_PORT_WE); // Then disable outputs. SPR191526 Make sure register is set to RESET state (important for complete HUT testing)
}

bool CpiSpi::hasError(Core::HWContext &hwc, std::string *str)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	reg.read(_calcFunc(SPI_RD)); // Do a dummy read to trigger a busy wait.
	int stat(reg.read(_calcFunc(SPI_CSR)));
	if (stat & (SPI_CSR_RD_ERR | SPI_CSR_WR_ERR)) {
		if (str) {
			*str = "SPI["+name()+"]";
			if (stat & SPI_CSR_RD_ERR)  *str += " RD";
			if (stat & SPI_CSR_WR_ERR)  *str += " WR";
			*str += " error detected";
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

void CpiSpi::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool carry)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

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

		wdata.whole |= SPI_WR_CS | (wz << SPI_WR_SHFT_CNT_OFFSET);
		reg.write(_calcFunc(SPI_WR), wdata.whole); // Write data.
	}
	if (!carry)
		reg.write(_calcFunc(SPI_WR), 0); // Done, disable CS.
}

void CpiSpi::read(Core::HWContext &hwc, unsigned char data[], int sz, bool carry)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	if (sz <= 0) {
		if (!carry) 
			reg.write(_calcFunc(SPI_WR), 0); // Done, disable CS.
		return;
	}

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} rdata;
	int idx(0);
	// 32_to_64_porting
	int az((4-(reinterpret_cast<uintptr_t>(&data[0]) & 3))&3); // #bytes to align buffer.
	if (az > sz) az = sz;
	sz -= az;				// Block bytes to read.
	if(az > 0) { // Read a few bytes to align the buffer.
		reg.write(_calcFunc(SPI_WR), SPI_WR_CS | SPI_WR_RD_RST | (az << SPI_WR_SHFT_CNT_OFFSET));
		rdata.whole = reg.read(_calcFunc(SPI_RD));
		for(int i(0); i < az; ++idx, ++i)
			data[idx] = rdata.byte[i];
	}
	int dz(sz/4);				// Get DMA word size.
	if (dz > 0) {
	  reg.write(_calcFunc(SPI_WR), SPI_WR_CS); // Assure CS is active.
	  // The following is for SPR169414.
	  // Since this same object is used on the SDU user SPI, we need to make sure
	  // the write is synchronized since the dmaRead below is controlled by the CPI
	  // and may execute before the write above is safely written to the SDU
	        reg.waitForTag(reg.getTag(0));
		Cosmos::ArrayOfInt aInt((int*)(&data[idx]), dz, false);
		reg.dmaRead(_calcFunc(SPI_RD_DMA), aInt);
		idx += dz*4;
	}
	sz &= 3;					// Get remaining bytes.
	if (sz > 0) {				// Read remaining bytes.
		reg.write(_calcFunc(SPI_WR), SPI_WR_CS | SPI_WR_RD_RST | (sz << SPI_WR_SHFT_CNT_OFFSET));
		rdata.whole = reg.read(_calcFunc(SPI_RD));
		for(int i(0); i < sz; ++idx,i++)
			data[idx] = rdata.byte[i];
	}
	if (!carry)
		reg.write(_calcFunc(SPI_WR), 0); // Done, disable CS.
}

//-----------------------------------------------------------------------------
void CpiSpi::blockWrite(Core::HWContext &hwc, const unsigned char wcmd[], int cz,
						const unsigned char data[], int dz)
{
	Core::DmaAccessBuffer dmaAccess(hwc.getRegister());
	Core::HWContext::RegisterPusher pushit(hwc, dmaAccess);
	dmaAccess.setRegisterBus(_regBus);
	write(hwc, wcmd, cz, true);
	write(hwc, data, dz, false);
	dmaAccess.doDma(); // Done, Dma the whole block to the HW.
}

void CpiSpi::blockRead(Core::HWContext &hwc, const unsigned char wcmd[], int cz,
					   unsigned char data[], int dz)
{
	int const datasize = dz;
	if (dz <= 0) return;
	// 32_to_64_porting
	int az((4-(reinterpret_cast<uintptr_t>(&data[0]) & 3))&3); // #bytes to align buffer.
	if (az > dz) az = dz;
	dz -= az;				// Block bytes to read.
	int fz = dz%4;			// Remainder to read.
	dz /= 4;				// Words to read.

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} preAlign, remainder;
	Core::DmaAccessBuffer dmaAccess(hwc.getRegister());
	Core::HWContext::RegisterPusher pushit(hwc, dmaAccess);
	dmaAccess.setRegisterBus(_regBus);
	write(hwc, wcmd, cz, true);
	if (az) { // Read pre-align bytes if needed.
		dmaAccess.write(_calcFunc(SPI_WR), (SPI_WR_CS | SPI_WR_RD_RST | (az << SPI_WR_SHFT_CNT_OFFSET)));
		dmaAccess.postRead(_calcFunc(SPI_RD), preAlign.whole);
	}
	// Do bulk read as a posted DMA directly into user buffer.
	Cosmos::ArrayOfInt aInt((int*)(&data[az]), dz, false);
	if (dz) {
	        dmaAccess.estDmaRate(_speed); // DMA rate
	        dmaAccess.postDmaRead(_calcFunc(SPI_RD_DMA), aInt);
	}
	if (fz) { // Read final bytes if any.
		dmaAccess.write(_calcFunc(SPI_WR), (SPI_WR_CS | SPI_WR_RD_RST | (fz << SPI_WR_SHFT_CNT_OFFSET)));
		dmaAccess.postRead(_calcFunc(SPI_RD), remainder.whole);
	}
	dmaAccess.write(_calcFunc(SPI_WR), 0); // Done, disable CS.
	dmaAccess.doDma(); // All setup, Dma process the whole transaction.

	for(int i(0); i < az; ++i) // Move preAlign bytes to return buffer.
		data[i] = preAlign.byte[i];
	for(int i(az+dz*4), j=0; j < fz; ++i, ++j) // Move remaining bytes to return buffer.
		data[i] = remainder.byte[j];

 	VALGRIND_MAKE_MEM_DEFINED(data, datasize);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CpiShadowSpi::CpiShadowSpi(const Core::InstrumentInfo &iInfo):
	SPI_Bus("SPI:CodeShadow"), _iInfo(iInfo), _shadow(0)
{
}

CpiShadowSpi::~CpiShadowSpi() 
{
}

//-----------------------------------------------------------------------------
void CpiShadowSpi::setShadow(Core::SPI_Bus &bus)
{
	if (!_shadow) _shadow = &bus; // Set the shadow.
	else if (_shadow != &bus)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_iInfo.getName()+":CpiSpiShadow already configured"), 
					 ("PriorBus: "+_shadow->name()+", NewBus: "+bus.name()));
}

Core::SPI_Bus &CpiShadowSpi::getShadow() const
{
	if (_shadow) return *_shadow;
	COSMOS_THROW(Cosmos::RuntimeError, (_iInfo.getName()+":CpiSpiShadow not configured"),"");
}

bool CpiShadowSpi::hasShadow() const
{
        return (_shadow != NULL);
}

//-----------------------------------------------------------------------------
// All interfaces are simple pass thru.
Cosmos::Mutex &CpiShadowSpi::getMutex()
{ 
	return getShadow().getMutex();
}

void CpiShadowSpi::init (Core::HWContext &hwc, int speed, Core::SPI_Bus::SpiMode mode)
{ 
	getShadow().init(hwc, speed, mode); 
} 

void CpiShadowSpi::disable(Core::HWContext &hwc)
{
	getShadow().disable(hwc);
}

bool CpiShadowSpi::hasError(Core::HWContext &hwc, std::string *s)
{
	return getShadow().hasError(hwc, s);
}

void CpiShadowSpi::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool carry)
{
	getShadow().write(hwc, data, sz, carry); 
}

void CpiShadowSpi::read (Core::HWContext &hwc, unsigned char data[], int sz, bool carry) 
{
	getShadow().read (hwc, data, sz, carry);
}

void CpiShadowSpi::blockWrite(Core::HWContext &hwc, const unsigned char wcmd[], int cmdSz,
							  const unsigned char data[], int sz) 
{
	getShadow().blockWrite(hwc, wcmd, cmdSz, data, sz);
}

void CpiShadowSpi::blockRead(Core::HWContext &hwc, const unsigned char wcmd[], int cmdSz,
							 unsigned char data[], int sz)
{
	getShadow().blockRead(hwc, wcmd, cmdSz, data, sz);
}

//-----------------------------------------------------------------------------
