/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NightHawkPciFE.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <iomanip>
#include <fstream>
// PCI registers
#include <linux/pci_regs.h>

using namespace LTXC;
using ICpiSupport::NightHawkPciFE;

namespace {
	enum { 
		PlxCfgEepSize  = 16384,
		PlxCfgStart = 0,
		PlxCfgSize  = (PlxCfgEepSize-2048),
		PlxIdStart  = PlxCfgSize,
		PlxIdSize   = 256,
		PlxSpareStrt= (PlxIdStart+PlxIdSize),
		PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt),

		PLX_GPIO_DIR = 0x62C,
		PLX_GPIO_IN  = 0x63C,
		PLX_GPIO_OUT = 0x644,

		GPIO_LCRF_CFG_N  = 0x0080, // GPIO #7 == LCRF config pin, active low.
		GPIO_CPI_LCRF_N  = 0x0040, // GPIO #6 == Direct CPI-SPI[2] to LCRF Code Flash.
		GPIO_CPI_CFG_N   = 0x0020, // GPIO #5 == CPI config pin, active low.
		GPIO_SPI_CPI_N   = 0x0010, // GPIO #4 == Direct SPI to CPI Code Flash.
		GPIO_SPI_CPI_RD  = 0x0008, // GPIO #3 == SPI CPI code Data readback bit
		GPIO_SPI_DWRITE  = 0x0004, // GPIO #2 == SPI Data write bit
		GPIO_SPI_CLK     = 0x0002, // GPIO #1 == SPI Clk bit
		GPIO_SPI_CS_N    = 0x0001, // GPIO #0 == SPI ChipSelect/

		GPIO_CPI_PMASK   = 0x001F, // GPIO signals use for CPI programming.

	};
}

//-----------------------------------------------------------------------------
NightHawkPciFE::NightHawkPciFE(const Core::InstrumentInfo &iInfo, Phoenix::ClaimablePciDevice &cpiDev,
							   const Phoenix::ClaimablePciDevice::PciMap &dMap):
    InstrumentModule(iInfo, "PciFrontEnd"),
	_bitBangSpi(_plxSwitch),
	_lcrfLoadPort(iInfo, _plxSwitch, false),
	_cpiLoadPort(iInfo, _plxSwitch, true),
	_cpiFabric(iInfo, cpiDev, //Phoenix::InstrumentPciFabric::NativeCPI, &_loadPort),
			   // Hardwire to CPIn when protoboard goes away.
			   ((cpiDev.getDeviceID() == 0x8000) ? Phoenix::InstrumentPciFabric::NativeCPI
				: Phoenix::InstrumentPciFabric::XAdapter), &_cpiLoadPort),
	_plxEep(iInfo, PlxCfgEepSize, _plxSwitch),
	_codeFlash(iInfo, "CodeFlash", _bitBangSpi, 0x800000, 256, 5) // Limit to 5MHz
{
	Core::PciDevice *parDev(0);	
	// Find our (unclaimed) parent 8604 device.  DevID assures we will see parent before our cpiDev.
	Phoenix::ClaimablePciDevice::PciMap parMap; // [bus#] = parentDevice.
	for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(dMap.begin()), etr(dMap.end()); itr != etr; ++itr) {
		Phoenix::ClaimablePciDevice *dev(itr->second);
		if (dev->getSBus()) { // Switch / bridge / port
			if (dev->getSBus() != cpiDev.getBus())
				parMap[dev->getSBus()] = dev;
			else {
				while (!dev->getNumBars()) {
					if (parMap.count(dev->getBus()))
						dev = parMap[dev->getBus()];
					else 
						break;
				}
				if (!dev->isClaimed() && (dev->getNumBars() > 0) && (dev->getDeviceID() == 0x8604))
					parDev = dev->claim(); // Found parent.  Claim it.

				break; // No need to scan list further.
			}
		}
	}
	if (parDev) {
		parDev->updateInstrInfo (iInfo, getName());
		_plxSwitch.updateDevice(*parDev);

		parDev->getBarSpace().wr8(0x72, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					     | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on upstream port
		parDev->getBarSpace().wr8(0x1072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					     | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on CPI port
		parDev->getBarSpace().wr8(0x5072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					     | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on aux port

		iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PlxConfig", PlxCfgStart, PlxCfgSize));
		iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PciFE-Id",  PlxIdStart,  PlxIdSize));   
		iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "Plx-Spare", PlxSpareStrt,PlxSpareSize));
	}
	_state = Instanciated;
}

NightHawkPciFE::~NightHawkPciFE()
{
}

void NightHawkPciFE::finalizeConstruction(Core::SPI_Bus &spi2)
{
	_bitBangSpi.finalize(spi2.getMutex()); 

	if (!_plxSwitch.hasDevice()) {
        _cpiLoadPort.finalize (_bitBangSpi.getNullBus()); 
		_lcrfLoadPort.finalize(_bitBangSpi.getNullBus());
		return;					// No PLX switch device, no bus / loadport to configure.
    }

	Core::InstrumentBusSM &busSM(getInstrInfo().getInstr().getBus());
	_plxSwitch.setRegisterBusName("Plx8604");
	Core::RegisterBus &plxBus(_plxSwitch.getRegisterBus());
	busSM.registerRegBus(plxBus);

	Core::RegisterBus &segBus(busSM.getRegisterBus("Seg1"));
	_cpiLoadPort.finalize (_bitBangSpi); 
	// This will use the internal CPI access interface.
	//  But this is a catch22 since CPI must be alive to use it.
	//_cpiLoadPort.finalize (*new GpioCodeSpi(spi2.getMutex(),segBus,_plxSwitch,true)); 
	_lcrfLoadPort.finalize(*new GpioCodeSpi(spi2.getMutex(),segBus,_plxSwitch,false)); 
}

Core::Eeprom *NightHawkPciFE::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code") return &_codeFlash;
	if (nameList && name.empty()) *nameList = "Code";
	return 0; 
}

bool NightHawkPciFE::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	if (!_plxSwitch.hasDevice()) {
		if (str) *str << getStateString(false);
		return false;
	}
	return getInstrInfo().getInstr().getBus().isAlive(hwc, str);
}

void NightHawkPciFE::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode)
{								
	if (_state == Configured) 
		_state = isAlive(hwc) ? IsAlive : ConfigError;
}

// Initalize the NightHawk (may occur multiple times after power-on).
void NightHawkPciFE::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void NightHawkPciFE::selfReset(Core::HWContext &hwc)
{
}

namespace {
	unsigned int _extractSwitchErr(Core::Plx8604::PortDataTable &portErrs, int port, 
								   std::string &estr, Core::Plx8604 &sdev) {
		Core::Plx8604::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end()) return 0;
		unsigned int err = itr->second;
		if (!err) return 0;
		itr->second = 0;		// Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}
}

bool NightHawkPciFE::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	Core::Plx8604::PortDataTable switchErrs;
	std::string estr;
	bool err(false);
	int stat(0);
	_plxSwitch.hasError(0,&switchErrs,true);
	// Check the CPU upstream port0 / Lane0
	if ((stat = _extractSwitchErr(switchErrs, 0, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"NightHawkFE[0]:CPU-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Check the CpiLink: Port1 / Lane4.  8604 hase port4/lane1 mapping.
	if ((stat = _extractSwitchErr(switchErrs, 1, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"NightHawkFE[4]:Cpi-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Check the DaisyChain link: Port5 / Lane5
	if ((stat = _extractSwitchErr(switchErrs, 5, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"NightHawkFE[5]:Link-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Grab any remaining unknown port errors.
	for(Core::Plx8604::PortDataTable::iterator itr(switchErrs.begin()), 
			eitr(switchErrs.end()); itr != eitr; ++itr) 
		if (itr->second != 0) {
			_plxSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
			std::stringstream msg; msg<<"NightHawkFE["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
		}

	if ((stat = _cpiFabric.hasError(&estr,true)) != 0) {
		std::stringstream msg; msg<<"NightHawk:CPI-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	return err;
}

void NightHawkPciFE::displayConfig(Core::HWContext &hwc, std::ostream &str, 
								   Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    const std::string &krev(_cpiFabric.kernelRev());
	int mFlgs = flgs;

	if (mFlgs & Core::ConfigDisplay::Config) {
		str<<offs<<*this;
        if (!krev.empty()) str<<" Kernel="<<krev;
		str<<"  ";
		isAlive(hwc, &str);
		str<<std::endl;
	}
	if (mFlgs & Core::ConfigDisplay::Extra) {
		bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
		_plxSwitch.displayConfig(str, doRaw, offs);
		// CpiFabric extra handled by BusSM module.
	}
	else if (mFlgs & Core::ConfigDisplay::Errors) {
		std::string estr;
		if (_plxSwitch.hasError(&estr)) { str<<offs<<_plxSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
		if (_cpiFabric.hasError(&estr)) { str<<offs<<_cpiFabric<<", Errs:"<<estr<<std::endl; estr=""; }
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
NightHawkPciFE::GpioLoadPort::GpioLoadPort(const Core::InstrumentInfo &iInfo, Core::Plx8604 &plx, bool flg):
	_spiBus(iInfo), _p8604(plx), _isCpi(flg)
{
}

NightHawkPciFE::GpioLoadPort::~GpioLoadPort()
{
}

void NightHawkPciFE::GpioLoadPort::triggerLoad(Core::HWContext &hwc)
{
	if (!_p8604.hasDevice()) 
		return;					// No PLX switch device, no bus / loadport to configure.

	unsigned int mask(_isCpi ? GPIO_CPI_CFG_N : GPIO_LCRF_CFG_N);
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x00A0);      // Set Cfg (inactive)
	if (_isCpi) reg.write(PLX_GPIO_DIR, 0x0800); // Enable output drive on GPIO 5 (CPI config)
	else        reg.write(PLX_GPIO_DIR, 0x8000); // Enable output drive on GPIO 7 (LCRF config)
	reg.write(PLX_GPIO_OUT, 0x0000);      // Set Cfg low (Active)
	Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
	reg.write(PLX_GPIO_OUT, 0x00A0);      // Set Cfg (inactive)
	reg.write(PLX_GPIO_DIR, 0);	           // Disable output.
	reg.write(PLX_GPIO_OUT, 0);            // Zero out all bits.
}

void NightHawkPciFE::GpioLoadPort::finalize(Core::SPI_Bus &sbus)
{
	_spiBus.setShadow(sbus);
}

//-----------------------------------------------------------------------------
NightHawkPciFE::GpioCodeSpi::GpioCodeSpi(Cosmos::Mutex &mu, Core::RegisterBus &bus, Core::Plx8604 &plx, bool icpi):
	CpiSpi(mu, (icpi?2:1), (icpi?"CpiCodeSpi":"LcrfCodeSpi"), bus),
	_p8604(plx), _isCpi(icpi)
{
}

NightHawkPciFE::GpioCodeSpi::~GpioCodeSpi()
{
}

void NightHawkPciFE::GpioCodeSpi::init (Core::HWContext &hwc, int spd, Core::SPI_Bus::SpiMode md)
{
	Phoenix::CpiSpi::init(hwc,spd,md);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	if (_isCpi) {
		reg.write(PLX_GPIO_DIR, 0x000);  // Clear drive control, default is CPI drive.
		reg.write(PLX_GPIO_OUT, 0x000);  // Clear GPIO
	}
	else {
		reg.write(PLX_GPIO_OUT,  0x000);  // Send LCRF SPI control to CPI.
		reg.write(PLX_GPIO_DIR, 0x2000);  // Drive Mux select[6].
	}

	unsigned int mask(_isCpi ? GPIO_SPI_CPI_N : GPIO_CPI_LCRF_N);
	unsigned int val (_isCpi ? GPIO_SPI_CPI_N : 0);
	_p8604.writeGPIO (hwc, mask, val);   // Set so CPI spi is in control.
	_p8604.setGPIOCtl(hwc, mask, mask);  // Enable CPI spi control.
}

void NightHawkPciFE::GpioCodeSpi::disable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_DIR, 0x000);  // Clear control, default is CPI/LCRF own there SPI
	reg.write(PLX_GPIO_OUT, 0x000);  // Clear GPIO

	CpiSpi::disable(hwc);
}

//-----------------------------------------------------------------------------
NightHawkPciFE::P8604_Spi::P8604_Spi(Core::Plx8604 &par):
	SPI_Bus("PlxCodeSpi"), _p8604(par), _mutex(0), _speed(0), _mode(0)
{
}

NightHawkPciFE::P8604_Spi::~P8604_Spi()
{
}

void NightHawkPciFE::P8604_Spi::finalize(Cosmos::Mutex &mu)
{
	_mutex = &mu;
}

bool NightHawkPciFE::P8604_Spi::hasError(Core::HWContext&, std::string*)
{
	return false;
}

void NightHawkPciFE::P8604_Spi::init (Core::HWContext &hwc, int mhz, Core::SPI_Bus::SpiMode mode)
{
	_speed = mhz;
	_mode  = mode;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
	reg.write(PLX_GPIO_DIR, 0x22a);  // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
	reg.write(PLX_GPIO_OUT, 0x001);  // Switch to GPIO Spi control, Clk 0, CS off.
}

void NightHawkPciFE::P8604_Spi::disable(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_DIR, 0x001);  // Clock 0, CS Off.
	reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
	reg.read(PLX_GPIO_IN);
	reg.write(PLX_GPIO_DIR, 0x000);  // Disable all output drive.
	reg.read(PLX_GPIO_IN);
}

void NightHawkPciFE::P8604_Spi::write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0, CS on.
	for(int i(0); i < size; ++i) {
		for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
			int dval((val&0x80) >> 5); // MSB first, DOUT is bit2 0x4.
			reg.write(PLX_GPIO_OUT, dval | 0x000);  // Clock 0,  Write bit, CS on.
			reg.write(PLX_GPIO_OUT, dval | 0x002);  // Clock 1,  Write bit, CS on.
		}
	}
	if (!maintainCs) 
		reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
}

void NightHawkPciFE::P8604_Spi::read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) 
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_p8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT,   0x002);  // Clock 1, CS on.
	for(int i(0); i < size; ++i) {
		unsigned char val(0);
		for(int j(8); --j >= 0; ) {
			reg.write(PLX_GPIO_OUT, 0x002);  // Clock 1,  CS on.
			reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0,  CS on, Data outputs on falling edge.
			reg.write(PLX_GPIO_OUT, 0x000);// Dummy delay for read.
			val <<= 1; // MSB first, DIN is bit3, 0x8
			int rv(reg.read(PLX_GPIO_IN));
			val |= (rv >> 3) & 1;
		}
		data[i] = val;
	}
	if (!maintainCs) 
		reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
}

//-----------------------------------------------------------------------------
