/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Plx9656.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include <iomanip>
#include <sstream>

using namespace LTXC;
using Core::Plx9656;

namespace {
	// JTag interface control, 10MHz max, 5 bit instruction, no userCode.
	const std::string _dfltName("Plx9656");
	const Core::JTagDevice::DevControl _jtag9656(_dfltName, 10, 2, 0x01, 0x01, 0x3, 0x1);

	unsigned int EEP_MAXADDR = 0x7fff;

	//----------------------------------
	// Plx 9656 config space registers.
	unsigned int CFG32_VENDEV_ID   = 0x000; // 32bit register.
	unsigned int CFG32_VENDEV_VMASK   = 0x0000ffff; // Vendor Id mask
	unsigned int CFG32_VENDEV_DMASK   = 0xffff0000; // Device Id mask

	unsigned int CFG16_PCI_STAT    = 0x006; // 16bit register.
	unsigned int CFG16_PCI_STAT_MDPER = 0x0100; // Master Data ParityErr.
	unsigned int CFG16_PCI_STAT_STABT = 0x0800; // Signaled Target Abort.
	unsigned int CFG16_PCI_STAT_RTABT = 0x1000; // Recieved Target Abort.
	unsigned int CFG16_PCI_STAT_RMABT = 0x2000; // Recieved Master Abort.
	unsigned int CFG16_PCI_STAT_SSERR = 0x4000; // Signaled SystemErr.
	unsigned int CFG16_PCI_STAT_DPERR = 0x8000; // Detected ParityErr.

	unsigned int BAR0_SEEP_CTL     = 0x06c; // Bar0 Serial EEprom control.
	unsigned int BAR0_SEEP_CTL_EEDO_EN = 0x80000000; // VPD disable / Serial enable.

	unsigned int CFG16_VPD_CTL     = 0x04e; // 16bit register.
	unsigned int CFG16_VPD_CTL_AMSK  = EEP_MAXADDR;
	unsigned int CFG16_VPD_CTL_RWBSY = 0x8000;  // Rd/Wr-Control, Busy-Status.
	unsigned int CFG32_VPD_DATA    = 0x050; // 32bit register.
	unsigned int CFG32_VPD_DATA_MSK  = 0xffffffff;

	//----------------------------------
        unsigned int PCI_CNTRL = 0x6c;
        unsigned int CNTRL_EEDO_EN = 0x80000000;

	//----------------------------------
	unsigned int GPIO_CTL      = 0x0000000e;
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
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx9656::Plx9656(Core::PciDevice *dev):
	_eepMutex(__FILE__), _pci(dev), _piBus(0), _plBus(0), _intBus(0), _lclBus(0)
{
}

Plx9656::~Plx9656()
{
	if (_plBus) delete _plBus;
	if (_piBus) delete _piBus;
}

const std::string &Plx9656::getName() const
{
	if (_pci) return _pci->getName();
	return _dfltName;
}

Core::PciDevice &Plx9656::getPci() const
{
	if (_pci) return *_pci;
	return PciDevice::getNullDevice();
}

Core::RegisterBus &Plx9656::getRegisterBus(bool lBus)
{
	if (lBus) {
		if (!_lclBus) {
			_plBus  = new PlxRegisterBus(getPci(),"LclBus",2);
			_lclBus = &_plBus->registerToBusManager();
		}
		return *_lclBus;	
	}

	if (!_intBus) {
		_piBus  = new PlxRegisterBus(getPci(),"Plx9656",0);
		_intBus = &_piBus->registerToBusManager();
	}
	return *_intBus;	
}

const Core::JTagDevice::DevControl &Plx9656::getJTagDevControl()
{
	return _jtag9656;
}

//-----------------------------------------------------------------------------
Core::PciDevice::ErrorMask Plx9656::hasError(std::string *msg, bool clr) const 
{
	return getPci().hasError(msg, clr);
}

void Plx9656::displayConfig(std::ostream &ostr, bool detail, const std::string &offs) const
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
Plx9656::CfgEeprom::CfgEeprom(const Core::InstrumentInfo &iInfo, int memSize, Plx9656 &par):
	HwEeprom(iInfo, (par.getName()+":Eep"), memSize), _parent(par)
{
}

Plx9656::CfgEeprom::~CfgEeprom()
{
}

//-----------------------------------------------------------------------------
void Plx9656::CfgEeprom::_setAndWait(Core::PciDevice::ConfigSpace &cfg, unsigned int addr, bool rd)
{
	addr &= CFG16_VPD_CTL_AMSK;
	if (!rd) addr |= CFG16_VPD_CTL_RWBSY;
	cfg.wr16(CFG16_VPD_CTL, addr); // Set address which triggers operation.
	
	Cosmos::MicroSecDelay tout(8000); // 8ms timeout delay, worst-case write dly.
	Cosmos::CpuTickTime startTime;
	int checks(0);
	for(int trys(2); (trys > 0); ) {
		unsigned int rval(cfg.rd16(CFG16_VPD_CTL));
		if (rd) rval ^= CFG16_VPD_CTL_RWBSY;
		if (!(rval & CFG16_VPD_CTL_RWBSY)) return;
		Cosmos::MicroSecDelay::wait(250); // Wait 250us before rechecking.
		checks++;
		if (tout.isDone()) --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<"Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError, "Plx9656::CfgEeprom: Command wait timeout.", detail.str());
}
	
bool Plx9656::CfgEeprom::hasError(Core::HWContext &hwc, std::string *str)
{
	return false;
}

int Plx9656::CfgEeprom::eWrite(Core::HWContext &hwc, int addr, const unsigned char data[], int sz, bool,bool)
{
	if (sz <= 0) return 0;

	Cosmos::Mutex::Lock lock(_parent._eepMutex);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent.getRegisterBus(false));
	unsigned int savePciCntrl(reg.read(PCI_CNTRL));
	if (savePciCntrl & CNTRL_EEDO_EN) {
	  reg.write(PCI_CNTRL, savePciCntrl & ~CNTRL_EEDO_EN); // Must disable serial EEPROM access before VPD access can occur
	}
	// The eeprom is only accessed from the PCI ConfigSpace area.
	PciDevice::ConfigSpace &cfg(_parent.getPci().getConfigSpace());
	addr &= EEP_MAXADDR;		// Limit to 32k bytes.

	int idx(0);
	for(; idx < sz;) {
		unsigned char wrData[4];
		int bytes = addr & 3; // Handle unaligned address
		int algnAddr = addr & ~3;
		if (bytes != 0 || (idx+4 > sz)) {// If unaligned address or size, get EEPROM contents 
			_setAndWait(cfg, algnAddr, true); // first and overwrite selected bytes
			*(unsigned int *)wrData = cfg.rd32(CFG32_VPD_DATA);
		}
		addr += (4-bytes);
		for (;bytes < 4 && idx < sz;bytes++,idx++)
			wrData[bytes] = data[idx];
		cfg.wr32(CFG32_VPD_DATA, *(unsigned int *)wrData);
		_setAndWait(cfg, algnAddr, false);
	}
	return idx;
}

int Plx9656::CfgEeprom::eRead(Core::HWContext &hwc, int addr, unsigned char data[], int sz)
{
	if (sz <= 0) return 0;

	Cosmos::Mutex::Lock lock(_parent._eepMutex);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent.getRegisterBus(false));
	unsigned int savePciCntrl(reg.read(PCI_CNTRL));
	if (savePciCntrl & CNTRL_EEDO_EN) {
	  reg.write(PCI_CNTRL, savePciCntrl & ~CNTRL_EEDO_EN); // Must disable serial EEPROM access before VPD access can occur
	}
	// The eeprom is only accessed from the PCI ConfigSpace area.
	PciDevice::ConfigSpace &cfg(_parent.getPci().getConfigSpace());
	addr &= EEP_MAXADDR;		// Limit to 32k bytes.

	int idx(0);
	for(; idx < sz;) {
		int algnAddr = addr & ~3;
		_setAndWait(cfg, algnAddr, true);
		unsigned char rdData[4];
		*(unsigned int *)rdData = cfg.rd32(CFG32_VPD_DATA);
		int bytes = addr & 3; // Handle unaligned address
		addr += (4-bytes);
		for (;bytes < 4 && idx < sz;bytes++,idx++)
			data[idx] = rdData[bytes];
	}
	return idx;
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const Plx9656 &dev)
	{
		str<<dev.getPci().getName()<<" Plx9656:ID"<<std::setfill('0')<<std::hex
		   <<std::setw(5)<<dev.getPci().getPciId()<<std::setfill(' ')<<std::dec;
		return str;
	}
}}

//-----------------------------------------------------------------------------
