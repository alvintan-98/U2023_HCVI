/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Plx8112.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>
#include <sstream>

using namespace LTXC;
using Core::Plx8112;

namespace {
	// JTag interface control, 10MHz max, 5 bit instruction, no userCode.
	const std::string _dfltName("Plx8112");
	const Core::JTagDevice::DevControl _jtag8112(_dfltName, 10, 5, 0x01, 0x01, 0x3, 0x1);

	unsigned int DEV_STAT  = 0x006A;
	unsigned int DEV_ERRCORRECTABLE = 0x0001;
	unsigned int DEV_ERRNONFATAL    = 0x0002;
	unsigned int DEV_FATAL          = 0x0004;
	unsigned int DEV_UNSUP_REQST    = 0x0008;

	unsigned int EE_CTL      = 0x1004;
	unsigned int EE_CLKFREQ  = 0x1008;
	unsigned int PCI_CTL     = 0x100C;
	unsigned int GPIO_CTL    = 0x1020;
	unsigned int GPIO_STATUS = 0x1024;
	unsigned int CHIP_REV    = 0x1040;

        unsigned int PCI_TIMEO     = 0xFE0000;
	unsigned int SPI_WMASK     = 0x000000ff;
	unsigned int SPI_WMASK_LO  = 0;
	unsigned int SPI_RMASK     = 0x0000ff00;
	unsigned int SPI_RMASK_LO  = 8;
	unsigned int SPI_WCMD      = 0x00010000;
	unsigned int SPI_RCMD      = 0x00020000;
	unsigned int SPI_CHIPSEL   = 0x00040000;
	unsigned int SPI_BUSY      = 0x00080000;
	unsigned int SPI_VALID     = 0x00100000;
	unsigned int SPI_PRESENT   = 0x00200000;
	unsigned int SPI_CSACTIVE  = 0x00400000;
	unsigned int SPI_AWDTH     = 0x01800000;
	unsigned int SPI_AWDTH_LO  = 23;
	unsigned int SPI_RELOAD    = 0x80000000;
	unsigned int SPI_SPDSEL    = 0x00000007;
	unsigned int SPI_SPDSEL_LO = 0;

	unsigned int GPIO_DATA     = 0x0000000f;
	unsigned int GPIO_DATA_LO  = 0;
	unsigned int GPIO_OUTEN    = 0x000000f0;
	unsigned int GPIO_OUTEN_LO = 4;
	unsigned int GPIO_INTEN    = 0x00000f00;
	unsigned int GPIO_INTEN_LO = 8;
	unsigned int GPIO_MODE     = 0x00003000;
	unsigned int GPIO_MODE_LO  = 12;
	unsigned int GPIO_ISTAT    = 0x0000000f;
	unsigned int GPIO_ISTAT_LO = 0;

	unsigned int SPI_SPD_2M    = 0;	// <dflt> 2MHz clock speed
	unsigned int SPI_SPD_5M    = 1;
	unsigned int SPI_SPD_10M   = 3;
	unsigned int SPI_SPD_25M   = 6;
	unsigned int GPIO_IOMODE   = 0; //        GPIO[0-3] usable.
	unsigned int GPIO_LSTMODE  = 1; // <dflt> GPIO[1-3] usable, Link status on GPIO[0].
	unsigned int GPIO_TRNMODE  = 2; //        GPIO used for link training status readback.
	unsigned int GPIO_PMMODE   = 3; //        GPIO used for powerManagment status readback.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8112::Plx8112(Core::PciDevice *dev):
	_pci(dev), _plxBus(0), _regBus(0)
{
	_spi.setParent(*this);
}

Plx8112::~Plx8112()
{
	if (_plxBus) delete _plxBus;
}

const std::string &Plx8112::getName() const
{
	if (_pci) return _pci->getName();
	return _dfltName;
}

Core::PciDevice &Plx8112::getPci() const
{
	if (_pci) return *_pci;
	return PciDevice::getNullDevice();
}

Core::RegisterBus &Plx8112::getRegisterBus()
{
	if (!_regBus) {
		_plxBus = new PlxRegisterBus(getPci());
		_regBus = &_plxBus->registerToBusManager();
	}
	return *_regBus;	
}

Core::SPI_Bus &Plx8112::getSpiBus()
{
	return _spi;
}

const Core::JTagDevice::DevControl &Plx8112::getJTagDevControl()
{
	return _jtag8112;
}

//-----------------------------------------------------------------------------
void Plx8112::writeGPIO(Core::HWContext &hwc, unsigned int mask, unsigned int bits)
{
	mask &= GPIO_DATA;
	bits &= mask;
	mask <<= GPIO_OUTEN_LO;
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	reg.write(GPIO_CTL, (mask | bits));
}

unsigned int Plx8112::readGPIO(Core::HWContext &hwc, unsigned int mask)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	return reg.read(GPIO_CTL) & GPIO_DATA & mask;
}

unsigned int Plx8112::setBusTimeout(Core::HWContext &hwc) {
        // This protects access to the devices behind the bridge by setting the PCIe to PCI timeout to ~1ms, less than PCIe timeout
        unsigned int savePciCtl;
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	savePciCtl = reg.read(PCI_CTL);
	reg.write(PCI_CTL, PCI_TIMEO | (savePciCtl & 0xFF00FFFF));
	reg.read(PCI_CTL);
	Cosmos::MicroSecDelay::wait(100); // 100us configuration delay.
	return savePciCtl;
}

void Plx8112::clrBusTimeout(Core::HWContext &hwc, unsigned int savePciCtl) {
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	reg.write(PCI_CTL, savePciCtl);
	reg.read(PCI_CTL);
	Cosmos::MicroSecDelay::wait(100); // 100us configuration delay.
}

//-----------------------------------------------------------------------------
Core::PciDevice::ErrorMask Plx8112::hasError(std::string *msg, bool clr) const 
{
	return getPci().hasError(msg, clr);
}

void Plx8112::displayConfig(std::ostream &ostr, bool detail, const std::string &offs) const
{
	std::string emsg;
	ostr<<offs<<*this;
	if (!_pci) ostr<<" **NO PCI DEVICE**";
	else 
		for(int i(0); i < 6; ++i)
			if (getPci().getBarSize(i) > 0) {
				unsigned int bar(getPci().getConfigSpace().rd32(0x10+i*4));
				ostr<<" "<<((bar&1)?"IO[":"BAR[")<<i<<"]="<<std::hex<<bar
					<<"["<<getPci().getBarSize(i)<<"]"<<std::dec;

			}
	if (hasError(&emsg)) ostr <<", Errs:"<<emsg;
	ostr<<std::endl;
	if (hasDevice() && detail)
		getPci().getConfigSpace().displayConfig(ostr, true, offs+" ");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8112::Spi::Spi():
	SPI_Bus("Plx8112:SpiBus"), _mutex(__FILE__), _parent(0)
{
}

Plx8112::Spi::~Spi()
{
}

void Plx8112::Spi::setParent(Plx8112 &p)
{
	_parent = &p;
}

Plx8112 &Plx8112::Spi::getParent() const
{
	if (_parent) return *_parent;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "Plx8112:SPI:getBarSpace() Parent 8112 device not available", "");
}

//-----------------------------------------------------------------------------
void Plx8112::Spi::init(Core::HWContext &hwc, int speed, SPI_Bus::SpiMode mode)
{
	if (mode != SPIMode0) {
		std::stringstream detail;
		detail<<"Requested mode="<<mode<<", Plx8112:SPI only supports mode=0";
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Plx8112:SPI:init() Non supported SpiMode requested", detail.str());
	}

	int rval(SPI_SPD_5M); // Default to 5MHz
	if      (speed > 24) rval = SPI_SPD_25M;	// Select 25MHz
	else if (speed >  9) rval = SPI_SPD_10M;	// Select 10MHz
	else if (speed <  5) rval = SPI_SPD_2M;	// Select 2MHz Slowest
	rval <<= SPI_SPDSEL_LO;

	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getParent().getRegisterBus());
	reg.write(EE_CTL, 0); // Assure CS is disabled.
	reg.write(EE_CLKFREQ, rval);
}

void Plx8112::Spi::disable(Core::HWContext &hwc)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getParent().getRegisterBus());
	reg.write(EE_CTL, 0); // Assure CS is disabled.
}

unsigned int Plx8112::Spi::_waitReady(Core::Register &reg)
{
	Cosmos::MicroSecDelay tout(10); // 10us timeout delay.
	while (true) {
		unsigned int rval(reg.read(EE_CTL));
		if ((rval & SPI_BUSY) == 0) return rval;
		if (tout.isDone()) 
			return reg.read(EE_CTL); // Do last read after time-out.
	}
}

bool Plx8112::Spi::hasError(Core::HWContext &hwc, std::string *str)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getParent().getRegisterBus());
	unsigned int hwval(_waitReady(reg));
	bool err(false);
	if ((hwval & SPI_BUSY) != 0) {
		if (str) *str+= "stuckBusy";
		err = true;
	}
	if ((hwval & SPI_PRESENT) == 0) {
		if (str) {
			if (err) *str += ", ";
			*str+= "SpiDevice not present";
		}
		err = true;
	}
	else if ((hwval & SPI_VALID) == 0) {
		if (str) {
			if (err) *str += ", ";
			*str+= "SpiEeprom not valid";
		}
		err = true;
	}
	return err;
}

void Plx8112::Spi::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool carry)
{
	if (sz <= 0) return;

	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getParent().getRegisterBus());
	_waitReady(reg);
	for(int idx(0); idx < sz; ++idx) {
		reg.write(EE_CTL, (SPI_CHIPSEL | SPI_WCMD | data[idx]));
		_waitReady(reg);
	}
	if (!carry)					// Done, disable CS.
		reg.write(EE_CTL, 0);
}

void Plx8112::Spi::read(Core::HWContext &hwc, unsigned char data[], int sz, bool carry)
{
	if (sz <= 0) return;

	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getParent().getRegisterBus());
	_waitReady(reg);
	for(int idx(0); idx < sz; ++idx) {
		reg.write(EE_CTL, (SPI_CHIPSEL | SPI_RCMD));
		data[idx] = (unsigned char)((_waitReady(reg) & SPI_RMASK) >> SPI_RMASK_LO);
	}
	if (!carry)					// Done, disable CS.
		reg.write(EE_CTL, 0);
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const Plx8112 &dev)
	{
		str<<dev.getPci().getName()<<" Plx8112:ID"<<std::setfill('0')<<std::hex
		   <<std::setw(5)<<dev.getPci().getPciId()<<std::setfill(' ')<<std::dec;
		return str;
	}
}}

//-----------------------------------------------------------------------------
