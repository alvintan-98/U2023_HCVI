/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include "WDSPPciFE.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/i2c/I2cBus.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h"
#include <iomanip>
#include <fstream>
// PCI registers
#include <linux/pci_regs.h>

using namespace LTXC;
using WDSP_DIG::WDSPPciFE;

namespace {
	enum { 
		PlxCfgEepSize  = 16384,
		PlxCfgStart = 0,
		PlxCfgSize  = (PlxCfgEepSize-2048),
		PlxIdStart  = PlxCfgSize,
		PlxIdSize   = 256,
		PlxSpareStrt= (PlxIdStart+PlxIdSize),
		PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt),

	};

        enum {
	    GPIO_DIN_BITNO = 10, // GPIO SPI Data In
	    GPIO_DOUT_BITNO = 6, // GPIO SPI Data Out
	    GPIO_CCLK = 0x10, // GPIO #4 SPI Clk
	    GPIO_DOUT = (1 << GPIO_DOUT_BITNO),
	    GPIO_DIN = (1 << GPIO_DIN_BITNO),
	    GPIO_ACC = 0x80, // GPIO #7 Access
	    GPIO_CS = 0x20, // GPIO #5 Chip Select
	    GPIO_NCONFIG = 0x200 // GPIO #9 Config_N
	};
}

//-----------------------------------------------------------------------------
WDSPPciFE::WDSPPciFE(const Core::InstrumentInfo &iInfo, Phoenix::ClaimablePciDevice *cpiDev,
							   const Phoenix::ClaimablePciDevice::PciMap *dMap, Phoenix::InstrumentPciFabric *instFab):
        InstrumentModule(iInfo, "PCIeFrontEnd"),
	_plxSwitch(instFab ? &instFab->getSlotDevice() : 0),
	_bitBangSpi(_plxSwitch, _mutex),
	_cpiLoadPort(dMap ? new GpioLoadPort(_plxSwitch, _bitBangSpi) : 0),
	_cpiFabric(dMap ? new Phoenix::ICpi::SupportFabric(iInfo, *cpiDev, Phoenix::InstrumentPciFabric::NativeCPI, _cpiLoadPort) : 0),
	_plxEep(iInfo, PlxCfgEepSize, _plxSwitch),
	_codeFlash(iInfo, "CodeFlash", _bitBangSpi, 0x800000, 256, 5) // Limit to 5MHz
{
	Core::PciDevice *parDev(0);	
	// Find our (unclaimed) parent 8724 device.  DevID assures we will see parent before our cpiDev.
	if (dMap) {
		Phoenix::ClaimablePciDevice::PciMap parMap; // [bus#] = parentDevice.
		for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(dMap->begin()), etr(dMap->end()); itr != etr; ++itr) {
			Phoenix::ClaimablePciDevice *dev(itr->second);
			if (dev->getSBus()) { // Switch / bridge / port
				if (dev->getSBus() != cpiDev->getBus())
					parMap[dev->getSBus()] = dev;
				else {
					while (!dev->getNumBars()) {
						if (parMap.count(dev->getBus()))
							dev = parMap[dev->getBus()];
						else 
							break;
					}
					if (!dev->isClaimed() && (dev->getNumBars() > 0) && (dev->getDeviceID() == 0x8724))
						parDev = dev->claim(); // Found parent.  Claim it.
	
					break; // No need to scan list further.
				}
			}
		}
		if (parDev) {
			parDev->updateInstrInfo (iInfo, getName());
			_plxSwitch.updateDevice(*parDev);
			for (int i(0);i < 0x6000;i += 0x1000) {
		  	parDev->getBarSpace().wr8(i+0x72, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					    	| PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on upstream port
			}
		}
	}
        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PlxConfig", PlxCfgStart, PlxCfgSize));
        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PciFE-Id",  PlxIdStart,  PlxIdSize));   
        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "Plx-Spare", PlxSpareStrt,PlxSpareSize));
	_state = Instanciated;
}

WDSPPciFE::~WDSPPciFE()
{
	if (_cpiLoadPort) delete _cpiLoadPort;
	_cpiLoadPort = 0;

	if (_cpiFabric) delete _cpiFabric;
	_cpiFabric = 0;
}

void WDSPPciFE::finalizeConstruction()
{
	Core::InstrumentBusSM &busSM(getInstrInfo().getInstr().getBus());
	_plxSwitch.setRegisterBusName("Plx8724");
	Core::RegisterBus &plxBus(_plxSwitch.getRegisterBus());
	busSM.registerRegBus(plxBus);
}

Core::Eeprom *WDSPPciFE::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Code") return &_codeFlash;
	if (nameList && name.empty()) *nameList = "Code";
	return 0; 
}

bool WDSPPciFE::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
        if (!hwc.isSimMode() && !_plxSwitch.hasDevice()) {
		if (str) *str << getStateString(false);
		return false;
	}
	return getInstrInfo().getInstr().getBus().isAlive(hwc, str);
}

void WDSPPciFE::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode)
{								
	if (_state == Configured) 
		_state = isAlive(hwc) ? IsAlive : ConfigError;
}

// Initalize the WDSP (may occur multiple times after power-on).
void WDSPPciFE::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

// Reset from any condition.
void WDSPPciFE::selfReset(Core::HWContext &hwc)
{
}

namespace {
	unsigned int _extractSwitchErr(Core::Plx8724::PortDataTable &portErrs, int port, 
								   std::string &estr, Core::Plx8724 &sdev) {
		Core::Plx8724::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end()) return 0;
		unsigned int err = itr->second;
		if (!err) return 0;
		itr->second = 0;		// Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}
}

bool WDSPPciFE::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	Core::Plx8724::PortDataTable switchErrs;
	std::string estr;
	bool err(false);
	int stat(0);
	_plxSwitch.hasError(0,&switchErrs,true);
	// Check the CPU upstream port0 / Lane0
	if ((stat = _extractSwitchErr(switchErrs, 0, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"WDSPFE[0]:CPU-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Check the CpiLink: Port2
	if ((stat = _extractSwitchErr(switchErrs, 2, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"WDSPFE[2]:Cpi-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Seg1 DFA link: Port9
	if ((stat = _extractSwitchErr(switchErrs, 9, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"WDSPFE[9]:Link-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Seg2 DFA link: Port10
	if ((stat = _extractSwitchErr(switchErrs, 10, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"WDSPFE[10]:Link-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Grab any remaining unknown port errors.
	for(Core::Plx8724::PortDataTable::iterator itr(switchErrs.begin()), 
			eitr(switchErrs.end()); itr != eitr; ++itr) 
		if (itr->second != 0) {
			_plxSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
			std::stringstream msg; msg<<"WDSPFE["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
		}

	if (_cpiFabric)
		if ((stat = _cpiFabric->hasError(&estr,true)) != 0) {
			std::stringstream msg; msg<<"WDSP:CPI-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true;
		}

	return err;
}

void WDSPPciFE::displayConfig(Core::HWContext &hwc, std::ostream &str, 
								   Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	const std::string &krev(_cpiFabric ? _cpiFabric->kernelRev() : "");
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
		if (_cpiFabric && _cpiFabric->hasError(&estr)) { str<<offs<<*_cpiFabric<<", Errs:"<<estr<<std::endl; estr=""; }
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
WDSPPciFE::GpioLoadPort::GpioLoadPort(Core::Plx8724 &plx, Core::SPI_Bus &spiBus):
	_p8724(plx), _spiBus(spiBus)
{
}

WDSPPciFE::GpioLoadPort::~GpioLoadPort()
{
}

void WDSPPciFE::GpioLoadPort::triggerLoad(Core::HWContext &hwc)
{
	if (!_p8724.hasDevice()) 
		return;				 // No PLX switch device, no bus / loadport to configure.

	_p8724.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
	_p8724.setGPIOCtl(hwc, GPIO_NCONFIG, true); // Enable output drive on GPIO 5 (CPI config)
	_p8724.writeGPIO(hwc, GPIO_NCONFIG, 0x00ll);  // Set Cfg low (Active)
	Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
	_p8724.writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
	_p8724.setGPIOCtl(hwc, GPIO_NCONFIG, false); // Disable output
}

WDSPPciFE::P8724_Spi::P8724_Spi(Core::Plx8724 &par, Cosmos::Mutex &mutex):
	SPI_Bus("PlxCodeSpi"), _p8724(par), _mutex(mutex), _speed(0), _mode(0)
{
}

WDSPPciFE::P8724_Spi::~P8724_Spi()
{
}

bool WDSPPciFE::P8724_Spi::hasError(Core::HWContext&, std::string*)
{
	return false;
}

void WDSPPciFE::P8724_Spi::init (Core::HWContext &hwc, int mhz, Core::SPI_Bus::SpiMode mode)
{
	_speed = mhz;
	_mode  = mode;
	_p8724.writeGPIO(hwc, GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
	_p8724.setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, true); // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
	_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS); // Switch to GPIO Spi control, Clk 0, CS off.
}

void WDSPPciFE::P8724_Spi::disable(Core::HWContext &hwc)
{
	_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, CS Off.
	_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
	_p8724.readGPIO(hwc, 0ll);
	_p8724.setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, false); // Disable all output drive.
	_p8724.readGPIO(hwc, 0ll);
}

void WDSPPciFE::P8724_Spi::write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs)
{
	_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0, CS on.
	for(int i(0); i < size; ++i) {
		for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
			int dval(((val&0x80) >> 7) << GPIO_DOUT_BITNO); // MSB first
			_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | 0x00ll);  // Clock 0,  Write bit, CS on.
			_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | GPIO_CCLK);  // Clock 1,  Write bit, CS on.

		}
	}
	if (!maintainCs) 
	        _p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.
}

void WDSPPciFE::P8724_Spi::read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) 
{
	_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
	for(int i(0); i < size; ++i) {
		unsigned char val(0);
		for(int j(8); --j >= 0; ) {
		        _p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
			_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0,  CS on, Data outputs on falling edge.
			_p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Dummy delay for read.

			val <<= 1; // MSB first, DIN is bit1, 0x1
			int rv(_p8724.readGPIO(hwc, GPIO_DIN));  // read data
			val |= (rv >> GPIO_DIN_BITNO) & 1;

		}
		data[i] = val;
	}
	if (!maintainCs) 
	        _p8724.writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.
}
